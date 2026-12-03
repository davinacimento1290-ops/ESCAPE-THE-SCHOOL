#!/usr/bin/env bash
set -Eeuo pipefail
fail() { echo "::error::$*" >&2; exit 1; }

sudo apt-get update
sudo apt-get install -y --no-install-recommends ca-certificates curl unzip zip git python3 python3-venv python3-pip openjdk-17-jdk pkg-config ninja-build

WORK="$RUNNER_TEMP/o3de-android-bootstrap"
mkdir -p "$WORK"
cd "$WORK"

O3DE_DEB="o3de_2605_0.deb"
O3DE_URL="https://o3debinaries.org/main/Latest/Linux/$O3DE_DEB"
curl -fL --retry 3 "$O3DE_URL" -o "$O3DE_DEB"
curl -fL --retry 3 "$O3DE_URL.sha256" -o "$O3DE_DEB.sha256"
EXPECTED="$(awk 'NF {print $1; exit}' "$O3DE_DEB.sha256")"
[[ "$EXPECTED" =~ ^[0-9a-fA-F]{64}$ ]] || fail "Checksum oficial O3DE inválido."
printf '%s  %s\n' "$EXPECTED" "$O3DE_DEB" | sha256sum -c -
sudo apt-get install -y "./$O3DE_DEB"

ENGINE="$(find /opt/O3DE -type f -name engine.json -printf '%h\n' 2>/dev/null | head -n 1)"
[[ -n "$ENGINE" && -x "$ENGINE/scripts/o3de.sh" ]] || fail "O3DE 26.05.0 não foi instalado corretamente."

# O pacote O3DE contém o bootstrapper, mas não baixa automaticamente o Python
# gerenciado pela engine. O CLI o3de.sh depende desse runtime.
PYTHON_BOOTSTRAP="$ENGINE/python/get_python.sh"
[[ -f "$PYTHON_BOOTSTRAP" ]] || fail "Bootstrapper Python do O3DE ausente: $PYTHON_BOOTSTRAP"
echo "=== Instalando o Python gerenciado pelo O3DE ==="
bash "$PYTHON_BOOTSTRAP"
O3DE_PYTHON="$ENGINE/python/python.sh"
[[ -x "$O3DE_PYTHON" ]] || fail "O3DE Python não foi instalado: $O3DE_PYTHON"
"$O3DE_PYTHON" --version
echo "O3DE Python pronto: $O3DE_PYTHON"

SDK="$RUNNER_TEMP/android-sdk"
TOOLS_ZIP="commandlinetools-linux-15859902_latest.zip"
curl -fL --retry 3 "https://dl.google.com/android/repository/$TOOLS_ZIP" -o "$TOOLS_ZIP"
printf '%s  %s\n' "4e4c464f145a7512b57d088ac6c278c03c9eea610886b35a5e0804e74eedf583" "$TOOLS_ZIP" | sha256sum -c -
mkdir -p "$SDK/cmdline-tools/latest"
unzip -q "$TOOLS_ZIP" -d "$WORK/android-cli"
cp -a "$WORK/android-cli/cmdline-tools/." "$SDK/cmdline-tools/latest/"
export ANDROID_HOME="$SDK" ANDROID_SDK_ROOT="$SDK"
export PATH="$SDK/cmdline-tools/latest/bin:$PATH"
yes | sdkmanager --licenses >/dev/null || true
sdkmanager --install "platform-tools" "platforms;android-35" "build-tools;35.0.0" "ndk;27.2.12479018"

GRADLE_VERSION="8.10.2"
GRADLE_ZIP="gradle-$GRADLE_VERSION-bin.zip"
curl -fL --retry 3 "https://services.gradle.org/distributions/$GRADLE_ZIP" -o "$GRADLE_ZIP"
GRADLE_SHA="$(curl -fsSL "https://services.gradle.org/distributions/$GRADLE_ZIP.sha256" | tr -d '[:space:]')"
[[ "$GRADLE_SHA" =~ ^[0-9a-fA-F]{64}$ ]] || fail "Checksum Gradle indisponível."
printf '%s  %s\n' "$GRADLE_SHA" "$GRADLE_ZIP" | sha256sum -c -
unzip -q "$GRADLE_ZIP" -d "$WORK"

python3 -m venv "$WORK/cmake-venv"
"$WORK/cmake-venv/bin/pip" install --disable-pip-version-check "cmake==4.2.3"

JAVA_HOME="$(dirname "$(dirname "$(readlink -f "$(command -v javac)")")")"
[[ -x "$JAVA_HOME/bin/java" ]] || fail "JAVA_HOME inválido."
{
  echo "O3DE_ENGINE_PATH=$ENGINE"
  echo "O3DE_PYTHON=$O3DE_PYTHON"
  echo "ANDROID_SDK_ROOT=$SDK"
  echo "ANDROID_HOME=$SDK"
  echo "ANDROID_NDK_VERSION=27.2.12479018"
  echo "ANDROID_API_LEVEL=35"
  echo "JAVA_HOME=$JAVA_HOME"
} >> "$GITHUB_ENV"
{
  echo "$WORK/gradle-$GRADLE_VERSION/bin"
  echo "$WORK/cmake-venv/bin"
  echo "$SDK/cmdline-tools/latest/bin"
  echo "$SDK/platform-tools"
} >> "$GITHUB_PATH"

echo "GRADLE_HOME=$WORK/gradle-$GRADLE_VERSION" >> "$GITHUB_ENV"
echo "=== Bootstrap verificado ==="
java -version
"$WORK/gradle-$GRADLE_VERSION/bin/gradle" --version | grep -m1 '^Gradle '
"$WORK/cmake-venv/bin/cmake" --version | head -n 1
"$O3DE_PYTHON" --version
sdkmanager --list_installed | grep -E 'platforms;android-35|build-tools;35.0.0|ndk;27.2.12479018'
find "$ENGINE" -type f -name AssetProcessorBatch -print -quit | grep -q . || fail "AssetProcessorBatch ausente no pacote O3DE."
echo "Bootstrap O3DE + Python + Android concluído."
