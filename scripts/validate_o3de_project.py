#!/usr/bin/env python3
"""Fast metadata, layout and editor-script syntax audit for ESCAPE THE SCHOOL."""

from __future__ import annotations

import json
import sys
import subprocess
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
    if "WhiteBox" not in project.get("gem_names", []):
        fail("WhiteBox is not enabled in project.json")
    if gem.get("gem_name") != "SchoolGameplay":
        fail("Gem/gem.json gem_name must be SchoolGameplay")

    required = [
        "CMakeLists.txt",
        "ESCAPE_THE_SCHOOL_Dependencies.xml",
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
        "Gem/Include/SchoolGameplay/PlayerAnimationComponent.h",
        "Gem/Source/PlayerAnimationComponent.cpp",
        "Gem/Source/SchoolGameplayModule.cpp",
        "docs/MOBILE_HUD_AND_CHARACTER.md",
        ".github/workflows/o3de-structure-check.yml",
        "Editor/Scripts/CreateCameraCollisionLab.py",
        "Editor/Scripts/CreateSchoolEnvironment.py",
        "Levels/SchoolEnvironment/README.md",
        "scripts/build_android.sh",
        "scripts/check_android_runner.sh",
        ".github/workflows/android-build.yml",
        "docs/ANDROID_BUILD_PREPARATION.md",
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

    # Guard against a component file being present but not wired into the build/module.
    animation_header = (ROOT / "Gem/Include/SchoolGameplay/PlayerAnimationComponent.h").read_text(encoding="utf-8")
    animation_source = (ROOT / "Gem/Source/PlayerAnimationComponent.cpp").read_text(encoding="utf-8")
    gem_cmake = (ROOT / "Gem/CMakeLists.txt").read_text(encoding="utf-8")
    gem_sources = (ROOT / "Gem/schoolgameplay_files.cmake").read_text(encoding="utf-8")
    module_source = (ROOT / "Gem/Source/SchoolGameplayModule.cpp").read_text(encoding="utf-8")
    touch_source = (ROOT / "Gem/Source/TouchControlComponent.cpp").read_text(encoding="utf-8")
    control_bus = (ROOT / "Gem/Include/SchoolGameplay/PlayerControlBus.h").read_text(encoding="utf-8")

    for token, source, label in (
        ("PlayerAnimationComponent", animation_header, "animation header"),
        ("SetNamedParameterFloat", animation_source, "animation driver"),
        ("SetNamedParameterBool", animation_source, "animation driver"),
        ("Gem::EMotionFX.Static", gem_cmake, "Gem CMake dependency"),
        ("Source/PlayerAnimationComponent.cpp", gem_sources, "Gem source registration"),
        ("PlayerAnimationComponent::CreateDescriptor()", module_source, "Gem module registration"),
        ("TouchZone::Interact", touch_source, "touch interaction zone"),
        ("TouchZone::Pause", touch_source, "touch pause zone"),
        ("OnInteractInput", control_bus, "player control bus"),
        ("OnPauseInput", control_bus, "player control bus"),
    ):
        if token not in source:
            fail(f"missing {label} registration or behavior: {token}")

    editor_script = ROOT / "Editor/Scripts/CreateSchoolEnvironment.py"
    try:
        compile(editor_script.read_text(encoding="utf-8"), str(editor_script), "exec")
    except (OSError, SyntaxError) as exc:
        fail(f"invalid Python syntax in {editor_script.relative_to(ROOT)}: {exc}")

    build_script = ROOT / "scripts/build_android.sh"
    for shell_script in (ROOT / "scripts/build_android.sh", ROOT / "scripts/check_android_runner.sh"):
        try:
            subprocess.run(["bash", "-n", str(shell_script)], check=True, capture_output=True, text=True)
        except (OSError, subprocess.CalledProcessError) as exc:
            detail = getattr(exc, "stderr", "") or str(exc)
            fail(f"invalid shell syntax in {shell_script.relative_to(ROOT)}: {detail}")

    print("O3DE metadata, source layout, Editor Python and Android shell syntax: OK")
    print("Note: this audit does not run Editor APIs, configure CMake, compile O3DE, package Android, or test a device.")


if __name__ == "__main__":
    main()
