# Preparação da compilação Android — O3DE 26.05.0

## Estado real

- Pipeline de build: preparado no repositório.
- Compilação C++ contra O3DE 26.05.0: ainda não executada.
- APK: ainda não gerado.
- Teste em Android: pendente.

O workflow é manual e usa um runner Linux dedicado. Ele não usa o runner padrão ubuntu-latest, porque a distribuição pré-compilada do O3DE exige cerca de 40 GB de espaço em disco e a compilação/Asset Processor precisam de espaço adicional. A documentação oficial lista também 16 GB de RAM como requisito mínimo do O3DE.

## Ambiente exigido no runner

Preparar um runner Linux x86_64 com:

1. Distribuição SDK O3DE 26.05.0 instalada e registrada.
2. Pelo menos 20 GiB livres no início do job (mais espaço é recomendado para cache e assets).
3. 16 GiB de RAM ou mais.
4. Android SDK com a plataforma API 35 instalada e licenças aceitas.
5. Android NDK instalado.
6. JDK, Gradle 8.1+, CMake 3.30+ e Ninja no PATH.
7. Ferramentas host do O3DE (incluindo Asset Processor Batch) presentes na distribuição SDK.

O runner deve receber as labels self-hosted, linux, x64 e o3de-26.05-android.

## Pré-verificação automática do runner

Antes de chamar a exportação, o workflow executa `scripts/check_android_runner.sh`. O script recusa o build se o host não for Linux x86_64, se faltar engine/SDK/NDK, Android Platform, Build Tools, JDK 17+, CMake 3.30+, Gradle 8.1+, Ninja, sdkmanager ou AssetProcessorBatch. Por padrão exige pelo menos 16 GiB de RAM e 40 GiB livres em disco. Esses limites podem ser ajustados com `ANDROID_MIN_RAM_GIB` e `ANDROID_MIN_FREE_GIB` no ambiente do runner, mas reduzi-los pode fazer o build falhar por falta de recursos.

## Como conectar um runner

1. É necessária uma máquina Linux x86_64 própria ou uma VM cloud compatível. A máquina precisa permanecer ligada enquanto o job roda.
2. No GitHub, abrir **Settings → Actions → Runners → New self-hosted runner** e selecionar Linux x64.
3. Seguir os comandos apresentados pelo próprio GitHub para baixar e configurar o runner. O token de registro é temporário: não o colocar no repositório, em arquivos versionados ou em logs.
4. Ao configurar o runner, adicionar a label personalizada `o3de-26.05-android` e confirmar que as labels `self-hosted`, `linux` e `x64` também estão presentes.
5. Instalar e validar o O3DE e a toolchain Android conforme as seções acima. Depois, criar as quatro Actions Variables indicadas abaixo.
6. Só então abrir **Actions → O3DE Android build → Run workflow**.

Não registrar um runner pessoal em máquina usada para executar código de pull requests de terceiros. O job executa scripts do repositório com as permissões do runner.

## Variáveis do repositório

Em Settings → Secrets and variables → Actions → Variables, definir:

| Nome | Valor |
|---|---|
| O3DE_ENGINE_PATH | Caminho absoluto da raiz da instalação O3DE 26.05.0 |
| ANDROID_SDK_ROOT | Caminho absoluto do Android SDK |
| ANDROID_NDK_VERSION | Revisão exata da pasta instalada em $ANDROID_SDK_ROOT/ndk/ |
| ANDROID_API_LEVEL | 35 (opcional; padrão 35) |

Não guardar senhas nem keystore em Variables. Para um APK de desenvolvimento, o Gradle pode usar a assinatura debug padrão. Uma chave de publicação deve ser configurada separadamente como secret e nunca enviada ao Git.

## Execução

Depois que um runner com as labels acima estiver online:

1. Abrir Actions → O3DE Android build.
2. Escolher Run workflow na branch main.
3. Aguardar as etapas de configuração, exportação e Gradle.
4. Baixar o artefato escape-the-school-android-profile se o job terminar com sucesso.

O script chama o fluxo oficial o3de export-project com export_source_android.py, perfil profile e assets em PAK. Ele usa --skip-build-tools, portanto pressupõe que a distribuição SDK já tenha as ferramentas host pré-compiladas. Se elas estiverem ausentes, o job falhará explicitamente; não será iniciada uma recompilação integral da engine.

## Limites

- O workflow não instala nem baixa a engine automaticamente e não cria nem registra o runner.
- Não cria um runner, não configura uma máquina cloud e não contorna limites de armazenamento/CPU/RAM do GitHub.
- O workflow só pode iniciar quando houver um runner compatível conectado. Sem esse runner, o job ficará aguardando um runner compatível e não haverá APK.
- Uma compilação bem-sucedida ainda não comprova câmera, controles touch, Vulkan ou gameplay em aparelho real; isso exige teste de instalação e runtime.

## Referências oficiais

- https://o3debinaries.org/download/linux.html
- https://docs.o3de.org/docs/user-guide/platforms/android/
- https://docs.o3de.org/docs/user-guide/project-config/cli-reference/
- https://docs.o3de.org/docs/user-guide/packaging/project-export/project-export-android/
- https://www.docs.o3de.org/docs/welcome-guide/requirements/
