#!/usr/bin/env bash
set -Eeuo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
ENGINE="${O3DE_ENGINE_PATH:-}"
SDK="${ANDROID_SDK_ROOT:-${ANDROID_HOME:-}}"
NDK_VERSION="${ANDROID_NDK_VERSION:-}"
API_LEVEL="${ANDROID_API_LEVEL:-35}"
GRADLE_HOME="${GRADLE_HOME:-}"
MIN_FREE_GIB="${ANDROID_MIN_FREE_GIB:-8}"
BUILD_DIR="${ANDROID_BUILD_PATH:-$ROOT/build/android}"
ARTIFACT_DIR="${ANDROID_ARTIFACT_DIR:-$ROOT/artifacts}"
fail() { echo "::error::$*" >&2; exit 1; }
need() { command -v "$1" >/dev/null 2>&1 || fail "Ferramenta ausente: $1"; }

[[ -n "$ENGINE" && -d "$ENGINE" ]] || fail "Defina O3DE_ENGINE_PATH para O3DE 26.05.0."
[[ -f "$ENGINE/engine.json" ]] || fail "Raiz da engine inválida: engine.json ausente."
[[ -x "$ENGINE/scripts/o3de.sh" ]] || fail "scripts/o3de.sh ausente ou sem permissão."
if [[ ! -x "$ENGINE/python/python.sh" ]]; then
  [[ -f "$ENGINE/python/get_python.sh" ]] || fail "Python gerenciado ausente e get_python.sh não encontrado."
  bash "$ENGINE/python/get_python.sh"
fi
[[ -x "$ENGINE/python/python.sh" ]] || fail "O bootstrap do Python O3DE terminou sem criar python/python.sh."
"$ENGINE/python/python.sh" --version
[[ -n "$SDK" && -d "$SDK" ]] || fail "Defina ANDROID_SDK_ROOT."
[[ -n "$NDK_VERSION" ]] || fail "Defina ANDROID_NDK_VERSION com a revisão instalada."
[[ -d "$SDK/ndk/$NDK_VERSION" ]] || fail "NDK $NDK_VERSION não encontrado em $SDK/ndk."
[[ -n "${JAVA_HOME:-}" && -d "$JAVA_HOME" ]] || fail "JAVA_HOME ausente ou inválido."
need java
need cmake
need ninja
need gradle
need python3
[[ -n "$GRADLE_HOME" && -x "$GRADLE_HOME/bin/gradle" ]] || fail "GRADLE_HOME não aponta para o Gradle instalado pelo bootstrap."
export GRADLE_HOME PATH="$GRADLE_HOME/bin:$PATH"
[[ "$(gradle --version | awk '/^Gradle / {print $2; exit}')" == "8.10.2" ]] || fail "O Gradle ativo não é 8.10.2."
cmake --version | head -n 1
java -version 2>&1 | head -n 1
gradle --version | grep -m1 '^Gradle '
ninja --version
FREE_KB="$(df -Pk "$ROOT" | awk 'NR==2 {print $4}')"
[[ "$FREE_KB" =~ ^[0-9]+$ ]] || fail "Não foi possível medir o espaço livre."
(( FREE_KB >= MIN_FREE_GIB * 1024 * 1024 )) || fail "São necessários pelo menos ${MIN_FREE_GIB} GiB livres; disponíveis: $((FREE_KB / 1024 / 1024)) GiB."

export ANDROID_HOME="$SDK" ANDROID_SDK_ROOT="$SDK" O3DE_ENGINE_PATH="$ENGINE" O3DE_PROJECT_PATH="$ROOT"
O3DE="$ENGINE/scripts/o3de.sh"

# GitHub-hosted runners are ephemeral: register the installed engine and this
# checkout on every run before export-project resolves the project by name.
echo "=== Registering O3DE engine and project ==="
"$O3DE" register --this-engine
"$O3DE" register --project-path "$ROOT"

EXPORT_CLI="$ENGINE/scripts/o3de/o3de/export_project.py"
[[ -f "$EXPORT_CLI" ]] || fail "O3DE export CLI não encontrado: $EXPORT_CLI"
sudo -n python3 "$ROOT/scripts/patch_o3de_headless_export.py" "$EXPORT_CLI"
mkdir -p "$ROOT/build" "$ROOT/Platform/Android"

# Keep Android settings project-scoped. O3DE 26.05 expects the project's
# Platform/Android/android_project.json; --global writes only user-wide
# settings and leaves that project file absent, so export cannot generate Gradle.
echo "=== Configuring Android settings for this project ==="
"$O3DE" android-configure -p "$ROOT" --set-value "sdk.root=$SDK"
"$O3DE" android-configure -p "$ROOT" --set-value "platform.sdk.api=$API_LEVEL"
"$O3DE" android-configure -p "$ROOT" --set-value "ndk.version=$NDK_VERSION"
"$O3DE" android-configure -p "$ROOT" --set-value "android.gradle.plugin=8.1.0"
"$O3DE" android-configure -p "$ROOT" --set-value "gradle.home=$GRADLE_HOME"
"$O3DE" android-configure -p "$ROOT" --validate
"$O3DE" android-configure -p "$ROOT" --list | tee "$ROOT/build/android-settings.txt"
grep -F "gradle.home = $GRADLE_HOME" "$ROOT/build/android-settings.txt" >/dev/null || fail "O3DE não confirmou gradle.home=$GRADLE_HOME."
# android-configure valida e persiste as configurações do projeto. A geração\n# do projeto Gradle Android acontece durante export-project, portanto não\n# exigir android_project.json nesta etapa de configuração.

EXPORT_SCRIPT="$ENGINE/scripts/o3de/ExportScripts/export_source_android.py"
[[ -f "$EXPORT_SCRIPT" ]] || fail "Export script Android não encontrado: $EXPORT_SCRIPT"
ASSET_PROCESSOR_DIR="$ENGINE/bin/Linux/profile/Default"
[[ -x "$ASSET_PROCESSOR_DIR/AssetProcessorBatch" ]] || fail "AssetProcessorBatch não encontrado no SDK O3DE: $ASSET_PROCESSOR_DIR"
rm -rf "$BUILD_DIR" "$ARTIFACT_DIR"
mkdir -p "$BUILD_DIR" "$ARTIFACT_DIR" "$ROOT/build/tools/bin"
ln -sfn "$ASSET_PROCESSOR_DIR" "$ROOT/build/tools/bin/profile"
[[ -x "$ROOT/build/tools/bin/profile/AssetProcessorBatch" ]] || fail "Não foi possível disponibilizar AssetProcessorBatch para a exportação Android."
cd "$ROOT"
"$O3DE" export-project \
  -es "$EXPORT_SCRIPT" \
  -pp "$ROOT" \
  -abp "$BUILD_DIR" \
  -ll INFO \
  -cfg profile \
  --asset-mode PAK \
  --seedlist "$ROOT/AssetBundling/SeedLists/Startup.seed" \
  --build-assets \
  --skip-build-tools

mapfile -t APK_FILES < <(find "$BUILD_DIR" -type f -name '*.apk' -not -path '*/intermediates/*' -print | sort)
(("${#APK_FILES[@]}" > 0)) || fail "O processo terminou sem produzir APK."
for apk in "${APK_FILES[@]}"; do
  cp "$apk" "$ARTIFACT_DIR/"
  echo "APK gerado: $ARTIFACT_DIR/$(basename "$apk")"
done
sha256sum "$ARTIFACT_DIR"/*.apk | tee "$ARTIFACT_DIR/SHA256SUMS.txt"
