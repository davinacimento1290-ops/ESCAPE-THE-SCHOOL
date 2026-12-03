# ESCAPE THE SCHOOL — MASTER PLAN

## Visão do produto
Jogo 3D de terror e sobrevivência para Android, em terceira pessoa, com apresentação de jogo mobile 3D de alto padrão. A referência de qualidade visual é a sensação de produção de um battle royale mobile como Free Fire: personagens 3D completos, cenário tridimensional, materiais, iluminação, sombras, animações, câmera e interface nativa. A identidade, os personagens, os mapas e os elementos de ESCAPE THE SCHOOL serão originais; não copiar assets, marcas ou conteúdo de Free Fire.

**Não é um jogo web.** Não usar HTML/CSS/Canvas como renderizador do jogo, nem substituir a engine por uma página web. A experiência principal deve ser renderizada em 3D pelo motor selecionado.

## Direção gráfica
- Câmera de terceira pessoa com personagem visível e animação contínua.
- Modelos 3D com silhuetas e proporções coerentes; evitar bonecos primitivos/blocos como arte final.
- Cenários escolares com geometria real, profundidade, corredores conectados e objetos interativos.
- Materiais PBR, texturas, iluminação e sombras conforme o backend e o orçamento de desempenho Android.
- Animações de locomoção, corrida, agachamento, interação e reações.
- Efeitos atmosféricos e áudio espacial para suspense.
- Interface mobile integrada ao jogo, com hierarquia visual e controles touch funcionais.
- Escalabilidade gráfica para diferentes capacidades de Android; qualidade alta não pode comprometer estabilidade.

## Sistemas de jogo
1. Aplicação Android e inicialização do projeto O3DE.
2. Câmera terceira pessoa e controle do personagem.
3. Input touch: joystick virtual, câmera, correr, agachar e interagir.
4. Cenário escolar modular com colisões e navegação.
5. Interação contextual: portas, chaves, armários, interruptores e itens.
6. Inventário, objetivos e progressão.
7. IA de ameaça: patrulha, percepção abstrata de visão/ruído, investigação e perseguição fictícia.
8. Checkpoints e salvamento local.
9. Menus, pausa, configurações e acessibilidade.
10. Áudio, iluminação, efeitos e otimização.

## Fases e estado

| Fase | Entrega | Estado |
|---|---|---|
| 0 | Validar O3DE, Android, backend gráfico e build em nuvem | Em andamento — baseline 26.05.0 definido; auditoria SHA-256 aprovada; runner dedicado ainda não configurado |
| 1 | Projeto O3DE real, configuração e compilação mínima Android | Pipeline e script de export Android preparados; engine/SDK no runner, compilação C++ e APK ainda pendentes |
| 2 | Personagem 3D, câmera e controles | Em andamento — movimentação PhysX, câmera com dois sphere casts e adaptador multi-touch Android adicionados em código; aguardam compilação e testes; HUD touch ainda pendente |
| 3 | Primeiro ambiente escolar 3D e pipeline de assets | Em andamento — gerador do blockout SchoolEnvironment adicionado; ainda não executado no Editor nem validado |
| 4 | Interação, inventário, objetivos e salvamento | Pendente |
| 5 | IA de ameaça e furtividade | Pendente |
| 6 | Menus, áudio, efeitos e polimento visual | Pendente |
| 7 | Otimização e testes em dispositivos | Pendente |
| 8 | Build candidata e validação final | Pendente |

## Baseline técnico
- Engine: O3DE **26.05.0**.
- Plataforma principal: Android.
- Backend gráfico pretendido: Vulkan via Atom RHI.
- A engine precisa estar instalada/registrada para o projeto; não basta ter o repositório do jogo.
- O pipeline Android requer Android SDK/NDK, JDK, Gradle/Android Gradle Plugin, CMake 3.30+ e Ninja, além do Asset Processor com a plataforma Android habilitada.
- O build Android ainda não foi executado. O workflow manual está em `.github/workflows/android-build.yml`; requer runner Linux dedicado com O3DE 26.05.0 e toolchain Android já instalados.

Fontes oficiais:
- https://docs.o3de.org/docs/release-notes/2605-0-release-notes/
- https://docs.o3de.org/docs/user-guide/platforms/android/
- https://docs.o3de.org/docs/user-guide/build/configure-and-build/
- https://docs.o3de.org/docs/user-guide/interactivity/physics/nvidia-physx/scene-queries/
- https://docs.o3de.org/docs/user-guide/interactivity/input/
- https://docs.o3de.org/docs/user-guide/editor/editor-automation/

## Restrições e critérios
- Motor escolhido: O3DE. Não trocar por Godot, Unity ou Unreal sem autorização.
- Android é o alvo principal.
- Vulkan é o backend gráfico pretendido; ainda falta validar inicialização e renderização numa build executável.
- Não usar OpenGL como fallback sem autorização explícita.
- Não usar WebView, HTML ou canvas para simular o jogo 3D.
- Não criar placeholders vazios nem alegar que sistemas existem sem implementação.
- Não afirmar build, instalação ou teste sem logs/evidência.
- Priorizar ferramentas e runners gratuitos; medir limites reais antes de prometer build completa.
- O blockout escolar foi autorizado antes da validação completa da base; ele não substitui os testes pendentes de câmera, movimento e controles.

## Registro de execução

### Implementação de gameplay
- `PlayerControlBus`: contrato de input por entidade para movimento, câmera, corrida e movimento furtivo.
- `PlayerMovementComponent`: movimento relativo à câmera, corrida com stamina, ritmo furtivo e gravidade enviada ao PhysX Character Controller.
- `ThirdPersonCameraComponent`: órbita de terceira pessoa, yaw/pitch, sphere cast do foco até a câmera e segundo sphere cast no caminho de movimento para evitar cortar cantos.
- `TouchControlComponent`: leitura de até dez canais touch O3DE; joystick lógico na metade esquerda, câmera por arrasto na direita e zonas reservadas para corrida/furtividade no canto inferior direito.
- `Editor/Scripts/CreateCameraCollisionLab.py`: script de Editor para criar sala de teste com colisores PhysX estáticos, paredes, porta, canto em L e moldura de porta.
- `Editor/Scripts/CreateSchoolEnvironment.py`: script de Editor para criar o blockout arquitetônico escolar com White Box e colisores PhysX.
- `Levels/SchoolEnvironment/README.md`: especificação do nível e procedimento de geração.
- `tests/camera_collision/README.md`: instruções de geração e matriz de testes.

### Limitações explícitas
- O código C++ de gameplay foi enviado ao GitHub, mas não foi compilado contra O3DE 26.05.0.
- O script da sala de testes não foi executado no Editor; a geração e os nomes de componentes precisam ser confirmados.
- O script SchoolEnvironment foi adicionado, mas ainda não foi executado. A disponibilidade do WhiteBox Gem, o método de escala e os componentes de colisão precisam ser verificados no Editor.
- O cenário é blockout: materiais PBR finais, móveis detalhados, iluminação artística, portas animadas e objetos interativos ainda não existem.
- O adaptador touch ainda não tem HUD visível; joystick e botões gráficos, safe areas e ação de interação estão pendentes.
- A câmera ainda precisa ser testada em runtime para verificar cantos, portas, lintéis, props dinâmicos e a própria cápsula do jogador.
- O estado de contato vertical do personagem usa uma heurística ainda não validada.
- Não há APK nem teste em dispositivo.

## Próximos passos obrigatórios
1. Obter uma distribuição O3DE 26.05.0 compatível com o runner e registrar a engine.
2. Confirmar os Gems WhiteBox e PhysX e executar o gerador SchoolEnvironment no Editor.
3. Corrigir eventuais incompatibilidades do script e validar geometria e colisões.
4. Executar configure/build CMake da Gem e do GameLauncher, corrigindo erros reais de compilação.
5. Executar o script CreateCameraCollisionLab.py e rodar a matriz de câmera; corrigir falhas e repetir.
6. Integrar o adaptador touch com a cena, validar dois dedos simultâneos em Android e criar HUD touch visível.
7. Só então avançar para assets finais, interações e progressão.
8. Gerar e testar o APK em dispositivo Android.

## Auditoria automatizada
`.github/workflows/o3de-structure-check.yml` valida manifestos e presença de arquivos. Ela não configura CMake, não compila a engine e não gera APK. Uma execução desse workflow não pode ser tratada como aprovação de runtime.


### Preparação do pipeline Android (2026-12-02)
- Adicionado `scripts/build_android.sh`: valida variáveis e ferramentas Android, configura o O3DE CLI, chama o fluxo oficial `export_source_android.py` em perfil `profile` com assets PAK e recolhe os APKs gerados com checksum SHA-256.
- Adicionado `.github/workflows/android-build.yml`: workflow manual, checkout SHA-256, auditoria de metadados, execução do script e publicação do APK como artefato por 14 dias.
- Adicionado `docs/ANDROID_BUILD_PREPARATION.md`: requisitos do runner, variáveis necessárias, procedimento de execução e limitações.
- O workflow usa labels de runner `self-hosted, linux, x64, o3de-26.05-android`. Não foi configurado runner remoto nem instalada a engine.
- O pipeline depende de uma distribuição SDK O3DE 26.05.0 com ferramentas host pré-compiladas. A execução usa `--skip-build-tools` para não tentar compilar a engine inteira no job.
- **Estado:** arquivos preparados no GitHub; workflow Android ainda não executado; não há APK.
