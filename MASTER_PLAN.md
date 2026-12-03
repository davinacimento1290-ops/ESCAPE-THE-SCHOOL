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
| 0 | Validar O3DE, Android, backend gráfico e build em nuvem gratuita | Em andamento — documentação oficial e template DefaultProject consultados; CI Android ainda não validada |
| 1 | Projeto O3DE real, configuração e compilação mínima Android | Em andamento — manifesto, CMake e Gem C++ adicionados; configuração/build com engine ainda pendentes |
| 2 | Personagem 3D, câmera e controles | Em andamento — movimento relativo à câmera enviado ao PhysX Character Controller, gravidade, velocidade terminal, sprint e stamina adicionados em código; câmera orbital agora tem sphere cast PhysX para obstrução, retração imediata e recuperação gradual; tudo aguarda compilação e validação em cena; input touch pendente |
| 3 | Primeiro ambiente escolar 3D e pipeline de assets | Pendente — não iniciar antes da validação da base |
| 4 | Interação, inventário, objetivos e salvamento | Pendente |
| 5 | IA de ameaça e furtividade | Pendente |
| 6 | Menus, áudio, efeitos e polimento visual | Pendente |
| 7 | Otimização e testes em dispositivos | Pendente |
| 8 | Build candidata e validação final | Pendente |

## Viabilidade técnica já verificada
A documentação oficial atual do O3DE informa:
- O backend Vulkan do Atom RHI suporta Android; a documentação do RHI indica Android como plataforma Vulkan.
- O pipeline pré-configurado de baixo custo é o pipeline padrão para Android e iOS. Portanto, o objetivo é qualidade visual alta dentro do orçamento mobile, não presumir que todos os efeitos do pipeline desktop estarão disponíveis.
- O empacotamento Android usa Gradle, CMake e código Java/C++; também exige SDK/NDK, Ninja e processamento de assets pelo Asset Processor antes de gerar o projeto Android.
- As consultas físicas PhysX do O3DE incluem sphere casts, que varrem um volume ao longo de uma direção e são adequados para detectar obstruções com volume, em vez de usar apenas um raio fino.

Fontes oficiais:
- https://docs.o3de.org/docs/atom-guide/dev-guide/rhi/
- https://docs.o3de.org/docs/atom-guide/dev-guide/render-pipelines/
- https://docs.o3de.org/docs/user-guide/platforms/android/
- https://docs.o3de.org/docs/user-guide/interactivity/physics/nvidia-physx/scene-queries/

## Restrições e critérios
- Motor escolhido inicialmente: O3DE. Não trocar por Godot, Unity ou Unreal sem autorização.
- Android é o alvo principal.
- Vulkan é o backend gráfico pretendido para Android; ainda falta validar a versão escolhida do motor e uma build executável.
- Não usar OpenGL como fallback sem autorização explícita.
- Não usar WebView, HTML ou canvas para simular o jogo 3D.
- Antes de adicionar arquivos de engine, confirmar convenções e versões oficiais do O3DE.
- Não criar placeholders vazios nem alegar que sistemas existem sem implementação.
- Não afirmar build, instalação ou teste sem logs/evidência.
- Priorizar ferramentas e runners gratuitos; medir os limites reais antes de prometer build completa.

## Registro de execução
Documentação de O3DE Android/Vulkan e do pipeline mobile foi consultada. Nenhuma build Android, execução em dispositivo ou sistema jogável foi confirmada ainda.

## Atualização de implementação — 2026-12-02

Arquivos adicionados ao repositório:
- `project.json` e `CMakeLists.txt`: base de projeto O3DE seguindo o template oficial DefaultProject.
- `cmake/EngineFinder.cmake`: mecanismo oficial de descoberta/registro de engine.
- `Gem/`: Gem C++ `SchoolGameplay`, com arquivos CMake e suporte PAL para Android, Linux e Windows.
- `PlayerControlBus`: contrato de input por entidade para movimento, câmera, corrida e movimento furtivo.
- `PlayerMovementComponent`: deslocamento relativo à câmera, orientação na direção do movimento, sprint com consumo/recuperação de stamina e ritmo furtivo configurável.
- `ThirdPersonCameraComponent`: câmera orbital suavizada com yaw/pitch e consultas sphere cast PhysX para evitar obstáculos.
- `docs/PLAYER_CAMERA_IMPLEMENTATION.md`: requisitos de configuração, parâmetros iniciais, comportamento e limitações da câmera e do personagem.

**Limitações explícitas:** movimentação e colisão da câmera estão implementadas no código-fonte, mas ainda não foram compiladas ou testadas numa cena O3DE. A detecção de contato vertical do personagem é provisória e precisa ser validada contra chão, teto, rampas, degraus e bordas. A câmera consulta a cena física padrão; uma cena personalizada exigirá configuração adicional. Wrappers de Editor, input touch, prefab, personagem animado e cenário ainda não existem. Não há APK nem teste em dispositivo.

### Auditoria automatizada adicionada

Foi adicionado `.github/workflows/o3de-structure-check.yml` com o script `scripts/validate_o3de_project.py`. Essa verificação cobre os manifestos JSON e a presença dos arquivos-base do Gem. Ela não substitui a configuração CMake nem a compilação O3DE. Até esta revisão, não foi obtido um registro de execução do workflow; portanto, a auditoria automatizada também permanece sem validação observada.
