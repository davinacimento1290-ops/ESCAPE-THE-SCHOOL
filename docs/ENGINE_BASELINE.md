# O3DE Android baseline

## Pinned engine release

- Engine release: **O3DE 26.05.0**.
- This is the project baseline, not proof that the project has been configured or compiled against the release.
- The engine distribution must be installed/registered on the build host. A repository checkout of the game alone is insufficient.
- Compatibility remains pending until the Gem and GameLauncher have a successful CMake configure/build log using this exact release.

## Android toolchain

The O3DE Android pipeline uses Gradle for the final APK, CMake for native C++, and Java for the Android application. The documented toolchain includes:
- Android SDK and a compatible Android NDK.
- JDK compatible with the installed Android SDK/Gradle.
- Android Gradle Plugin 8.1+ and Gradle 8.1+ in the current project-generation pipeline.
- CMake 3.30.0+.
- Ninja on PATH.
- Android assets processed by Asset Processor with Android enabled before project generation.

## Rendering target

Android Vulkan is the intended renderer target through Atom RHI. Documentation support does not prove that this project initializes Vulkan on a device. That requires an APK and runtime logs from Android.

## CI and resource limitation

The repository currently has a metadata/structure audit only. It is not an O3DE build workflow. A full engine build from source is resource intensive; a cloud runner must have a compatible prebuilt O3DE 26.05.0 distribution and the required third-party packages, SDK/NDK, Java, Gradle, CMake and Ninja. Do not promise a free hosted APK build until those requirements are measured on the actual runner.

## Official references

- https://docs.o3de.org/docs/release-notes/2605-0-release-notes/
- https://docs.o3de.org/docs/user-guide/platforms/android/
- https://docs.o3de.org/docs/user-guide/build/configure-and-build/
- https://docs.o3de.org/docs/welcome-guide/requirements/
