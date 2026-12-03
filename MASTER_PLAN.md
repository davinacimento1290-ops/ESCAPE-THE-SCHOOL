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
| 0 | Validar O3DE, Android, backend gráfico e build em nuvem gratuita | Em andamento — baseline 26.05.0 definido; ambiente de build e CI ainda não validados |
| 1 | Projeto O3DE real, configuração e compilação mínima Android | Em andamento — manifesto, CMake e Gem C++ adicionados; configuração/build com engine ainda pendentes |
| 2 | Personagem 3D, câmera e controles | Em andamento — movimentação PhysX, câmera com dois sphere casts e adaptador multi-touch Android adicionados em código; aguardam compilação e testes de cena/dispositivo; interface visual touch ainda pendente |
| 3 | Primeiro ambiente escolar 3D e pipeline de assets | Pendente — não iniciar antes da validação da base |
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
- O3DE Android usa Gradle para o APK, CMake para código nativo e Java para o app Android.
- O build Android ainda não foi executado.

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
- Nenhum cenário escolar deve começar antes da validação da câmera, movimentação e controles.

## Registro de execução

### Implementação de gameplay
- `PlayerControlBus`: contrato de input por entidade para movimento, câmera, corrida e movimento furtivo.
- `PlayerMovementComponent`: movimento relativo à câmera, corrida com stamina, ritmo furtivo e gravidade enviada ao PhysX Character Controller.
- `ThirdPersonCameraComponent`: órbita de terceira pessoa, yaw/pitch, sphere cast do foco até a câmera e segundo sphere cast no caminho de movimento para evitar cortar cantos.
- `TouchControlComponent`: leitura de até dez canais touch O3DE; joystick lógico na metade esquerda, câmera por arrasto na direita e zonas reservadas para corrida/furtividade no canto inferior direito.
- `Editor/Scripts/CreateCameraCollisionLab.py`: script de Editor para criar sala de teste com colisores PhysX estáticos, paredes, porta, canto em L e moldura de porta.
- `tests/camera_collision/README.md`: instruções de geração e matriz de testes.

### Limitações explícitas
- Os arquivos acima foram enviados ao GitHub, mas não foram compilados contra O3DE 26.05.0.
- O script da sala de testes não foi executado no Editor; a geração e os nomes de componentes precisam ser confirmados.
- O adaptador touch ainda não tem HUD visível; joystick e botões gráficos, safe areas e ação de interação estão pendentes.
- A câmera ainda precisa ser testada em runtime para verificar cantos, portas, lintéis, props dinâmicos e a própria cápsula do jogador.
- O estado de contato vertical do personagem usa uma heurística ainda não validada.
- Não há APK nem teste em dispositivo.

## Próximos passos obrigatórios
1. Obter uma distribuição O3DE 26.05.0 compatível com o runner e registrar a engine.
2. Executar configure/build CMake da Gem e do GameLauncher, corrigindo erros reais de compilação.
3. Executar o script `CreateCameraCollisionLab.py` no Editor e corrigir problemas de geração.
4. Rodar a matriz de câmera; corrigir os casos de falha e repetir.
5. Integrar o adaptador touch com a cena e validar dois dedos simultâneos em Android.
6. Criar HUD touch visível e só então marcar os controles como completos.
7. Somente após aprovação das etapas acima, iniciar o cenário escolar.

## Auditoria automatizada
`.github/workflows/o3de-structure-check.yml` valida manifestos e presença de arquivos. Ela não configura CMake, não compila a engine e não gera APK. Uma execução desse workflow não pode ser tratada como aprovação de runtime.
