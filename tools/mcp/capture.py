#!/usr/bin/env python3
"""Argument validation and stdout capture around a handler call.

Two jobs, both about failing locally:

* every call is validated against the schema the server advertises, so a typo in
  an argument is rejected at the boundary with a list of the names it could not
  place, instead of being silently ignored and producing a plausible wrong
  answer;
* every handler is assumed to print. Existing tools in this project write their
  human output to stdout, and one stray print would corrupt the JSON-RPC stream.
  Output is captured and returned alongside the result, never leaked to the wire.
"""
from __future__ import annotations

import contextvars
import io
import shlex
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from concurrent.futures import TimeoutError as FutureTimeout

JSON_TYPES = {
    "string": str,
    "integer": int,
    "number": (int, float),
    "boolean": bool,
    "object": dict,
    "array": list,
}


class CaptureTimeout(Exception):
    pass


# The same idea under two names across tools: `body_report` takes `src` while
# `unit_sections`/`diff_report` take `source`, `artifact` takes `kind` while the lane briefs
# said `what`, and `relocations` was written `relocs` in a brief. Accept the alias when the
# tool advertises only the canonical name, so a correct call is never rejected on a name.
ALIASES = {
    "src": "source",
    "source": "source",
    "what": "kind",
    "relocs": "relocations",
    # `src` is spelled `src` in most schemas and `source` in a few, so a caller that writes
    # `srcs` (plural, the body_sweep habit) silently lost its sources and the tool then failed
    # deep inside with "nothing to sweep" (lane226 #682).
    "srcs": "src",
    "sources": "source",
    # `probe_body` documents `file` as an alias of `src` and then answered "need src or text"
    # for it (lane241 #726).
    "file": "src",
    "path": "src",
}


def validate_args(args: dict, schema: dict) -> dict:
    """Reject unknown/ill-typed arguments; fill nothing, default nothing."""
    props = schema.get("properties", {})
    required = schema.get("required", [])
    if not isinstance(args, dict):
        raise ValueError("arguments must be an object")
    if not schema.get("additionalProperties", False) is False:
        pass
    else:
        for key in list(args):
            target = ALIASES.get(key)
            if target and key not in props and target in props and target not in args:
                value = args.pop(key)
                if target == "kind" and isinstance(value, str) and \
                        value in ("relocs", "reloc", "relocation"):
                    value = "relocations"
                args[target] = value
    unknown = sorted(set(args) - set(props))
    if unknown:
        known = ", ".join(sorted(props)) or "(none)"
        if schema.get("additionalProperties", False) is False:
            # A near-miss is the common case (srcs/src, flag/flags): name the closest accepted
            # key so the caller fixes it at the call instead of getting a deep failure with a
            # traceback from inside the tool (lane226 #682).
            import difflib  # noqa: PLC0415
            hint = ""
            for key in unknown[:2]:
                close = difflib.get_close_matches(key, list(props), n=1, cutoff=0.6)
                if close:
                    hint += f"; did you mean `{close[0]}` for `{key}`?"
            raise ValueError(f"unknown argument(s): {', '.join(unknown)}; accepted: {known}"
                             f"{hint}")
        # A schema that permits extras still must not let a typo of a known key vanish.
        import difflib as _dl  # noqa: PLC0415
        typos = [k for k in unknown
                 if _dl.get_close_matches(k, list(props), n=1, cutoff=0.6)]
        if typos:
            raise ValueError(f"unknown argument(s) that look like a typo: {', '.join(typos)}; "
                             f"accepted: {known}")
    missing = [key for key in required if key not in args]
    if missing:
        raise ValueError(f"missing required argument(s): {', '.join(missing)}")
    for key, value in args.items():
        spec = props.get(key, {})
        want = spec.get("type")
        if isinstance(want, list):
            # A union such as ["integer","string"]: accept any member.
            if not any((isinstance(value, JSON_TYPES[t]) if t in JSON_TYPES else False)
                       for t in want if t != "boolean"):
                raise ValueError(f"{key}: expected one of {', '.join(want)}, "
                                 f"got {type(value).__name__}")
            continue
        # `flags` is an array in every schema, but callers habitually pass the command-line
        # string ("-O4,p -sdata 0 -sdata2 0"). mwcc then saw one token and refused with
        # "Unknown option 'p -sdata 0 -sdata2 0'". Split it at the boundary.
        if want == "array" and isinstance(value, str) and \
                (spec.get("items") or {}).get("type") == "string":
            value = args[key] = shlex.split(value)
        if want in JSON_TYPES:
            # bool is a subclass of int: without this, true would pass as 1.
            is_bool = isinstance(value, bool)
            if is_bool and want != "boolean":
                raise ValueError(f"{key}: expected {want}, got boolean")
            if not isinstance(value, JSON_TYPES[want]):
                raise ValueError(f"{key}: expected {want}, got {type(value).__name__}")
            if want == "array":
                item_type = (spec.get("items") or {}).get("type")
                if item_type in JSON_TYPES:
                    for index, item in enumerate(value):
                        item_bool = isinstance(item, bool)
                        if (item_bool and item_type != "boolean") or (
                                not item_bool and not isinstance(item, JSON_TYPES[item_type])):
                            raise ValueError(
                                f"{key}[{index}]: expected {item_type}, "
                                f"got {type(item).__name__}")
        enum = spec.get("enum")
        if enum is not None and value not in enum:
            raise ValueError(f"{key}: expected one of {', '.join(map(str, enum))}")
    return args


class _ThreadStdout:
    """sys.stdout that sends writes to the calling thread's buffer when one is bound.

    `contextlib.redirect_stdout` swaps the PROCESS-GLOBAL sys.stdout, so it is only
    correct while exactly one handler runs. The server now runs several at once: two
    redirects would share one StringIO and hand one lane's `[stdout]` block to
    another. This proxy is installed once; each calling thread binds its own buffer,
    and a thread with none of its own (the server's own prints, a stray library)
    falls through to the stream it wrapped.
    """

    def __init__(self, fallback) -> None:
        self._fallback = fallback
        self.local = threading.local()

    def write(self, text):  # noqa: ANN001, ANN201 - mirrors io.TextIOBase
        buf = getattr(self.local, "buffer", None)
        if buf is not None:
            return buf.write(text)
        return self._fallback.write(text)

    def flush(self) -> None:
        buf = getattr(self.local, "buffer", None)
        target = buf if buf is not None else self._fallback
        try:
            target.flush()
        except (AttributeError, ValueError):
            pass

    def writable(self) -> bool:
        return True

    def isatty(self) -> bool:
        return False

    def __getattr__(self, name: str):
        # encoding, errors, fileno, buffer ... belong to the wrapped stream.
        return getattr(self._fallback, name)


ROUTER: _ThreadStdout | None = None


def install_stdout_router(fallback=None) -> _ThreadStdout:
    """Install the per-thread stdout proxy once; return it. Safe to call twice."""
    global ROUTER
    if ROUTER is not None:
        return ROUTER
    ROUTER = _ThreadStdout(fallback if fallback is not None else sys.stdout)
    sys.stdout = ROUTER
    return ROUTER


def _invoke(fn, args: dict) -> tuple[object, str]:
    router = install_stdout_router()
    buf = io.StringIO()
    previous = getattr(router.local, "buffer", None)
    router.local.buffer = buf
    try:
        data = fn(**args)
    finally:
        router.local.buffer = previous
        # A nested call's output belongs to the outer capture too, or it would vanish.
        if previous is not None:
            previous.write(buf.getvalue())
    return data, buf.getvalue()


def call(fn, args: dict, timeout_s: float | None, abandon: bool = True) -> tuple[object, str]:
    """Run a handler with stdout captured; enforce a wall-clock ceiling.

    `abandon=False` is for the compute lane only. A Python thread cannot be killed, so
    timing out an in-process handler does not stop it: `shutdown(wait=False)` freed the
    worker while the compile kept writing build/, and the next call on the single
    compute worker started a second compile over the same tree. Measured twice on
    2026-11-09 with `body_sweep` at exactly its 900s ceiling. When abandonment is
    disabled the call waits the overrun out and reports it, so the lane stays exclusive.
    """
    if timeout_s is None:
        return _invoke(fn, args)
    pool = ThreadPoolExecutor(max_workers=1)
    try:
        # contextvars do NOT cross a ThreadPoolExecutor boundary. Without this, a handler
        # ran in a fresh context and every measurement it made was attributed to the
        # default "mcp" instead of the tool the dispatcher tagged (found by asking the
        # server, not by calling the handler in-process).
        ctx = contextvars.copy_context()
        future = pool.submit(ctx.run, _invoke, fn, args)
        try:
            return future.result(timeout=timeout_s)
        except SystemExit as exc:  # a CLI-shaped handler's error path, never a reason to die
            raise RuntimeError(f"handler aborted: {exc}") from None
        except FutureTimeout as exc:
            if not abandon:
                data, captured = future.result()
                note = (f"[capture] handler exceeded its {timeout_s:.0f}s ceiling; "
                        f"the compute lane stayed busy until it finished")
                return data, (captured + "\n" + note if captured else note)
            raise CaptureTimeout(
                f"handler exceeded {timeout_s:.0f}s; long work belongs in a job tool"
            ) from exc
    finally:
        # The thread may still be running; do not wait for it to finish, the
        # caller has already been told this call failed.
        pool.shutdown(wait=False, cancel_futures=True)
