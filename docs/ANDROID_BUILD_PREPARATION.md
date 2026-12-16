# Preparação da compilação Android — O3DE 26.05.0

## Estado real

- Pipeline: preparado no repositório.
- Compilação C++: ainda não confirmada.
- APK: ainda não gerado.
- Teste em Android: pendente.

## Runner usado

O workflow `.github/workflows/android-build.yml` usa o runner Sengi `sengi-basic-8-ubuntu-2404`. Esse é o runner provisionado pela conta/serviço Sengi, não um runner GitHub-hosted genérico.

O workflow não consegue:
- iniciar ou registrar uma máquina Sengi;
- liberar créditos da conta;
- corrigir indisponibilidade do serviço;
- garantir que o runner esteja online quando o job for solicitado.

Se o job ficar em **Queued/Waiting for a runner** e depois for cancelado, verifique no run o texto de conclusão e o nome/label do runner. Sem um runner Sengi elegível, o job não começa e as etapas de bootstrap não executam. Aumentar `timeout-minutes` não resolve fila sem runner.

## Alteração para evitar filas desnecessárias

A exportação Android agora é somente manual (`workflow_dispatch`). Isso evita disparar uma instalação completa de engine/toolchain em cada commit do código.

A validação rápida fica em `.github/workflows/o3de-project-audit.yml`, executada em `ubuntu-24.04` para push/PR. Ela verifica estrutura e sintaxe, não compila O3DE e não gera APK.

## Recursos necessários

O job Android exige Linux x86_64, O3DE 26.05.0 e ferramentas host pré-compiladas, Android SDK/NDK, JDK 17, Gradle 8.10.2, CMake 3.30+ e Ninja. O script de verificação exige por padrão pelo menos 16 GiB de RAM e 40 GiB livres em disco. Não reduza esses limites sem medir os recursos disponíveis e testar o build.

## Como executar

1. Confirmar no painel do Sengi que existe runner elegível e disponível para o projeto.
2. Confirmar que a cota/créditos de execução estão disponíveis.
3. Abrir **GitHub → Actions → O3DE Android build**.
4. Selecionar **Run workflow** na branch `main`.
5. Verificar o log da primeira etapa, que registra runner, CPU, RAM e espaço livre.
6. Se terminar com sucesso, baixar `escape-the-school-android-profile`.

## Diagnóstico de cancelamento

- **Queued/Waiting for runner:** o runner Sengi não foi atribuído; problema de disponibilidade/cota/label.
- **Bootstrap falha:** consultar o primeiro comando com erro na instalação O3DE/SDK/NDK.
- **Preflight falha:** o log informa qual dependência ou recurso está abaixo do mínimo.
- **Export/Gradle falha:** usar o primeiro erro real de CMake/Asset Processor/Gradle; não tratar um timeout genérico como erro de código.
- **Cancelado manualmente ou por política externa:** conferir o motivo de conclusão no run; o workflow não pode sobrescrever políticas externas.

Para identificar a causa específica de um run cancelado, é necessário o ID ou link desse run e seus logs. O repositório não fornece acesso ao painel de créditos do Sengi.

## Variáveis

O workflow atual instala as ferramentas no job e não exige os antigos caminhos de runner self-hosted. A versão do SDK/NDK/Gradle é declarada em `scripts/bootstrap_sengi_android.sh`.

## Limites

O workflow Android ainda depende da disponibilidade do runner Sengi. O projeto não tem APK confirmado. Uma exportação bem-sucedida também não prova que o jogo funciona em aparelho; Vulkan, touch, câmera, assets e gameplay precisam de teste físico.
