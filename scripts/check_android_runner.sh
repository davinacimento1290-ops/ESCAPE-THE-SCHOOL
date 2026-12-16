#!/usr/bin/env bash
set -Eeuo pipefail

fail() { echo "::error::$*" >&2; exit 1; }
warn() { echo "::warning::$*" >&2; }
need() { command -v "$1" >/dev/null 2>&1 || fail "Ferramenta ausente no runner: $1"; }

ENGINE="${O3DE_ENGINE_PATH:-}"
SDK="${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}"
NDK_VERSION="${ANDROID_NDK_VERSION:-}"
API_LEVEL="${ANDROID_API_LEVEL:-35}"
MIN_FREE_GIB="${ANDROID_MIN_FREE_GIB:-20}"
MIN_RAM_GIB="${ANDROID_MIN_RAM_GIB:-8}"

[[ "$(uname -s)" == "Linux" ]] || fail "O runner precisa ser Linux."
[[ "$(uname -m)" == "x86_64" ]] || fail "O runner precisa ser Linux x86_64."
[[ -n "$ENGINE" && -f "$ENGINE/engine.json" ]] || fail "O3DE_ENGINE_PATH deve apontar para a raiz da distribuição O3DE 26.05.0."
[[ -x "$ENGINE/scripts/o3de.sh" ]] || fail "CLI scripts/o3de.sh não encontrado."
[[ -n "$SDK" && -d "$SDK" ]] || fail "ANDROID_SDK_ROOT não aponta para um Android SDK instalado."
[[ -n "$NDK_VERSION" && -d "$SDK/ndk/$NDK_VERSION" ]] || fail "ANDROID_NDK_VERSION não corresponde a uma pasta NDK instalada."
[[ -d "$SDK/platforms/android-$API_LEVEL" ]] || fail "Android SDK Platform $API_LEVEL ausente."
[[ -d "$SDK/build-tools" ]] || fail "Android SDK Build Tools ausente."

need java
need cmake
need ninja
need gradle
need python3
need git
need sdkmanager

JAVA_MAJOR="$(java -version 2>&1 | sed -n '1s/.*version "\([0-9]*\).*/\1/p')"
[[ "$JAVA_MAJOR" =~ ^[0-9]+$ ]] || fail "Não foi possível identificar a versão do Java."
(( JAVA_MAJOR >= 17 )) || fail "JDK 17 ou superior é necessário; encontrado Java $JAVA_MAJOR."

CMAKE_VERSION="$(cmake --version | awk 'NR==1 {print $3}')"
CMAKE_MAJOR="${CMAKE_VERSION%%.*}"
CMAKE_REST="${CMAKE_VERSION#*.}"
CMAKE_MINOR="${CMAKE_REST%%.*}"
(( CMAKE_MAJOR > 3 || (CMAKE_MAJOR == 3 && CMAKE_MINOR >= 30) )) || fail "CMake 3.30+ necessário; encontrado $CMAKE_VERSION."

GRADLE_VERSION="$(gradle --version | awk '/^Gradle / {print $2; exit}')"
GRADLE_MAJOR="${GRADLE_VERSION%%.*}"
GRADLE_REST="${GRADLE_VERSION#*.}"
GRADLE_MINOR="${GRADLE_REST%%.*}"
(( GRADLE_MAJOR > 8 || (GRADLE_MAJOR == 8 && GRADLE_MINOR >= 1) )) || fail "Gradle 8.1+ necessário; encontrado $GRADLE_VERSION."

RAM_KIB="$(awk '/MemTotal:/ {print $2}' /proc/meminfo)"
RAM_GIB=$((RAM_KIB / 1024 / 1024))
if (( RAM_GIB < MIN_RAM_GIB )); then fail "RAM insuficiente: ${RAM_GIB} GiB; mínimo para o perfil Basic 2: ${MIN_RAM_GIB} GiB."; fi
if (( RAM_GIB < 12 )); then warn "Runner com ${RAM_GIB} GiB de RAM: compilação limitada a baixa paralelização; pode haver pressão de memória." ; fi

FREE_KIB="$(df -Pk "${GITHUB_WORKSPACE:-$PWD}" | awk 'NR==2 {print $4}')"
FREE_GIB=$((FREE_KIB / 1024 / 1024))
(( FREE_GIB >= MIN_FREE_GIB )) || fail "Disco livre insuficiente: ${FREE_GIB} GiB; mínimo configurado para o perfil Basic 2: ${MIN_FREE_GIB} GiB."

# --skip-build-tools exige que os binários host do O3DE já existam na distribuição.
APB="$(find "$ENGINE" -type f \( -name AssetProcessorBatch -o -name AssetProcessorBatch.exe \) -print -quit)"
[[ -n "$APB" ]] || fail "AssetProcessorBatch não encontrado na distribuição O3DE. Instale o pacote SDK completo ou ajuste o pipeline antes de compilar."

echo "Runner Android pré-verificado."
echo "O3DE: $ENGINE"
echo "Android SDK: $SDK"
echo "Android NDK: $NDK_VERSION"
echo "API: $API_LEVEL"
echo "Java: $JAVA_MAJOR | CMake: $CMAKE_VERSION | Gradle: $GRADLE_VERSION"
echo "RAM: ${RAM_GIB} GiB | Disco livre: ${FREE_GIB} GiB"
echo "AssetProcessorBatch: $APB"
