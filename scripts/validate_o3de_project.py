#!/usr/bin/env python3
"""Fast metadata/structure audit for the ESCAPE THE SCHOOL O3DE project."""

from __future__ import annotations

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def fail(message: str) -> None:
    print(f"ERROR: {message}", file=sys.stderr)
    raise SystemExit(1)


def read_json(relative: str) -> dict:
    path = ROOT / relative
    if not path.is_file():
        fail(f"missing {relative}")
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        fail(f"invalid {relative}: {exc}")


def require_file(relative: str) -> None:
    path = ROOT / relative
    if not path.is_file() or path.stat().st_size == 0:
        fail(f"missing or empty required file: {relative}")


def main() -> None:
    project = read_json("project.json")
    gem = read_json("Gem/gem.json")

    if project.get("project_name") != "ESCAPE_THE_SCHOOL":
        fail("project.json project_name must be ESCAPE_THE_SCHOOL")
    if "Gem" not in project.get("external_subdirectories", []):
        fail("project.json must register the Gem external subdirectory")
    if "SchoolGameplay" not in project.get("gem_names", []):
        fail("SchoolGameplay is not enabled in project.json")
    if gem.get("gem_name") != "SchoolGameplay":
        fail("Gem/gem.json gem_name must be SchoolGameplay")

    required = [
        "CMakeLists.txt",
        "cmake/EngineFinder.cmake",
        "Gem/CMakeLists.txt",
        "Gem/schoolgameplay_files.cmake",
        "Gem/schoolgameplay_shared_files.cmake",
        "Gem/Platform/Android/PAL_android.cmake",
        "Gem/Platform/Android/schoolgameplay_android_files.cmake",
        "Gem/Platform/Android/schoolgameplay_shared_android_files.cmake",
        "Gem/Include/SchoolGameplay/PlayerControlBus.h",
        "Gem/Include/SchoolGameplay/PlayerMovementComponent.h",
        "Gem/Include/SchoolGameplay/ThirdPersonCameraComponent.h",
        "Gem/Source/PlayerMovementComponent.cpp",
        "Gem/Source/ThirdPersonCameraComponent.cpp",
        "Gem/Source/SchoolGameplayModule.cpp",
    ]
    for relative in required:
        require_file(relative)

    for list_file in (
        "Gem/schoolgameplay_files.cmake",
        "Gem/schoolgameplay_shared_files.cmake",
        "Gem/Platform/Android/schoolgameplay_android_files.cmake",
        "Gem/Platform/Android/schoolgameplay_shared_android_files.cmake",
    ):
        content = (ROOT / list_file).read_text(encoding="utf-8")
        if "${" in content:
            fail(f"unexpanded template token in {list_file}")

    print("O3DE project metadata and required source layout: OK")
    print("Note: this audit does not configure CMake, compile O3DE, package Android, or test a device.")


if __name__ == "__main__":
    main()
