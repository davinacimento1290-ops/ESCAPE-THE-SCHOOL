# O3DE Android baseline

## Intended engine version

- Intended baseline: **O3DE 26.05.0**.
- The project has not yet been configured or compiled against this release. Compatibility is pending until an O3DE configure/build log is available.
- The C++ project and Gem structure follow the official O3DE `DefaultProject` template conventions.

## Android toolchain requirements

The current O3DE Android documentation describes a Gradle-based package pipeline using CMake for native C++, Java for the Android application, Android SDK/NDK, and Ninja. The current documentation specifies CMake 3.30.0 or newer and Android Gradle Plugin/Gradle 8.1 or newer. Android assets must be processed by Asset Processor with the Android platform enabled before Android project generation.

## Rendering target

Android Vulkan is the intended renderer target. The existence of Vulkan support in O3DE documentation does not prove that this project's Android APK initializes Vulkan successfully. That must be verified from an actual Android build and device/runtime logs.

## CI limitation

The repository currently has a metadata/structure audit only. It is not an O3DE build workflow. A full engine build has not been attempted; memory, storage, execution-time and availability constraints on free hosted runners must be measured before promising an APK artifact.

## Official references

- https://docs.o3de.org/docs/user-guide/platforms/android/
- https://docs.o3de.org/docs/user-guide/build/templates/
- https://docs.o3de.org/docs/user-guide/programming/components/create-component/
