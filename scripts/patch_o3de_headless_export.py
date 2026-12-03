#!/usr/bin/env python3
"""Make O3DE 26.05 export-project safe on headless Linux runners."""
from pathlib import Path
import os
import platform
import sys

if len(sys.argv) != 2:
    raise SystemExit("usage: patch_o3de_headless_export.py /path/to/export_project.py")

target = Path(sys.argv[1])
if not target.is_file():
    raise SystemExit(f"O3DE export CLI not found: {target}")

source = target.read_text(encoding="utf-8")
old = "    if args.configure:\n        if tkinter_installed and tkinter_tix_installed:\n"
new = "    if args.configure and (platform.system() != 'Linux' or os.environ.get('DISPLAY')):\n        if tkinter_installed and tkinter_tix_installed:\n"

if new in source:
    print("O3DE headless export compatibility patch already applied.")
elif old in source:
    target.write_text(source.replace(old, new, 1), encoding="utf-8")
    print("Applied headless export compatibility patch to O3DE 26.05.0.")
else:
    raise SystemExit("Unsupported O3DE export_project.py layout; refusing unsafe patch.")
