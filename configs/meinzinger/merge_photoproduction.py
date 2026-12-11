#!/usr/bin/env python3
"""Add the direct and resolved ZEUS photoproduction spectra (requires YODA 2)."""

import argparse
import math
from pathlib import Path
import re

import yoda


SCALE_WEIGHT = re.compile(
    r"(?P<scales>(?P<me>ME\.|)MUR=[^_\]]+__(?P=me)MUF=[^_\]]+)"
    r"(?:__(?P=me)LHAPDF(?:\.BEAM[12])?=-?\d+)*\]"
)
BEAMS = "/TMP/_BEAMPZ"
RAW_XSEC = "/RAW/_XSEC"


def read_component(filename):
    objects = yoda.read(str(filename))
    # Put the raw event weights in pb before adding the two processes.
    norm = objects[RAW_XSEC].val() / objects["/RAW/_EVTCOUNT"].sumW()
    component = {}
    for path, obj in objects.items():
        base, bracket, weight = path.partition("[")
        if bracket:
            if weight.startswith("EXTRA__"):
                continue
            match = SCALE_WEIGHT.fullmatch(weight)
            if not match:
                raise ValueError(f"{filename}: unexpected weight in {path}")
            path = f"{base}[{match['scales']}]"
            obj.setPath(path)
        if path in component:
            raise ValueError(f"{filename}: multiple objects map to {path}")
        if base.startswith("/RAW/") and base != RAW_XSEC:
            obj.scaleW(norm)
        elif base == "/_EVTCOUNT":
            obj.scale(norm)
        component[path] = obj
    return component


def merge(direct, resolved):
    if missing := direct.keys() ^ resolved.keys():
        raise ValueError(f"Unmatched object paths: {', '.join(sorted(missing))}")
    for path, obj in direct.items():
        other = resolved[path]
        if type(obj) is not type(other):
            raise ValueError(f"Different object types at {path}")
        if path == BEAMS:
            if obj.xEdges() != other.xEdges() or obj.vals() != other.vals():
                raise ValueError("The beam metadata differ")
        elif path.partition("[")[0] == RAW_XSEC:
            # YODA treats the unnamed raw cross-section errors as correlated.
            down, up = (math.hypot(a, b) for a, b in zip(obj.totalErr(), other.totalErr()))
            obj += other
            obj.setErr((-down, up))
        else:
            # The finalized ZEUS spectra are absolute, not unit-normalized.
            obj += other
        direct[path] = obj
    return direct


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("direct", type=Path)
    parser.add_argument("resolved", type=Path)
    parser.add_argument("-o", "--output", type=Path, default=Path("Ana-combined.yoda.gz"))
    args = parser.parse_args()
    if args.output.resolve() in {args.direct.resolve(), args.resolved.resolve()}:
        parser.error("The output must not overwrite an input")
    try:
        result = merge(read_component(args.direct), read_component(args.resolved))
        yoda.write(result, str(args.output))
    except (ValueError, KeyError, ZeroDivisionError, yoda.Exception) as exc:
        parser.exit(1, f"{exc}\n")


if __name__ == "__main__":
    main()
