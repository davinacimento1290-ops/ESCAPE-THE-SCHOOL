# ESCAPE THE SCHOOL — MASTER PLAN

## Visão do produto

Jogo 3D original de exploração, suspense e sobrevivência escolar para Android, em terceira pessoa. A referência é qualidade de produção mobile 3D: personagem rigado, cenário tridimensional, materiais, iluminação, sombras, animações, câmera e interface nativa. A identidade, personagens, mapas e assets serão originais.

**Não é um jogo web.** Não usar HTML/CSS/Canvas como renderizador principal.

## Direção gráfica

- Personagem humanoide original, rig completo e animações de idle, caminhada, corrida, furtividade e interação.
- Cenários escolares modulares com geometria real e materiais PBR.
- Iluminação atmosférica, sombras e efeitos escaláveis para Android.
- Câmera terceira pessoa com colisão e controles touch.
- HUD mobile integrado, com safe areas e botões legíveis.
- Escalabilidade gráfica; estabilidade e responsividade têm prioridade.

## Sistemas de jogo

1. Aplicação Android O3DE.
2. Personagem, câmera e controle PhysX.
3. HUD touch: joystick, câmera, correr, furtividade, interagir e pausar.
4. Cenário escolar modular com colisões.
5. Portas, chaves, armários, interruptores e itens.
6. Inventário, objetivos e progressão.
7. IA de ameaça com estados de patrulha, investigação, busca e perseguição fictícia.
8. Checkpoints e salvamento local.
9. Menus, configurações e acessibilidade.
10. Áudio, iluminação, efeitos e otimização.

## Fases e estado

| Fase | Entrega | Estado |
|---|---|---|
| 0 | Validar O3DE, Android, Vulkan e build em nuvem | Em andamento — O3DE 26.05.0 definido; runner Sengi configurado no workflow, disponibilidade real ainda precisa ser confirmada |
| 1 | Projeto O3DE e compilação Android | Pipeline configurado; C++ ainda não compilado; APK não gerado |
| 2 | Personagem, câmera e controles | Movimento PhysX e câmera em código; roteamento multitouch ampliado; falta HUD visual, personagem rigado e validação runtime |
| 3 | Ambiente escolar | Gerador de blockout criado; ainda precisa ser executado e validado no Editor |
| 4 | Interação, inventário e salvamento | Pendente |
| 5 | IA de ameaça | Pendente |
| 6 | Menus, áudio e polimento | Pendente |
| 7 | Otimização e testes em dispositivos | Pendente |
| 8 | Build candidata e validação final | Pendente |

## Baseline técnico

- Engine: O3DE 26.05.0.
- Plataforma principal: Android.
- Renderizador pretendido: Atom / Vulkan; ainda não verificado em aparelho.
- Física: PhysX Character Controller.
- Animação: EMotionFX.
- UI: LyShine.
- Build: GitHub Actions + runner Sengi `sengi-basic-8-ubuntu-2404`.
- Toolchain Android: SDK API 35, NDK 27.2.12479018, JDK 17, Gradle 8.10.2, CMake 4.2.3, Ninja.

## Registro de implementação

### Gameplay C++

- `PlayerControlBus`: contrato de input desacoplado da UI.
- `PlayerMovementComponent`: movimento relativo à câmera, corrida, stamina, furtividade e movimento pelo PhysX Character Controller.
- `ThirdPersonCameraComponent`: órbita, yaw/pitch, sphere cast do foco até a câmera e sweep do caminho de deslocamento.
- `TouchControlComponent`: multitouch para joystick lógico, câmera, corrida, furtividade, interação e pausa. As regiões são lógicas; o canvas visual ainda não existe.
- `PlayerAnimationComponent`: mede velocidade horizontal e, quando encontra um AnimGraph no mesmo entity, envia `Speed`, `IsMoving`, `IsSprinting` e `IsStealth`.
- `SchoolGameplayModule`, CMake e listas de fontes registram o novo componente e a dependência EMotionFX.

### Conteúdo e assets

- `Editor/Scripts/CreateSchoolEnvironment.py`: gerador do blockout escolar com WhiteBox e colisores PhysX; ainda não executado no Editor.
- `Levels/SchoolEnvironment/README.md`: especificação do nível.
- `tests/camera_collision/README.md`: matriz de testes da câmera.

## Limitações explícitas

- Nenhum C++ foi compilado contra O3DE 26.05.0 após estas alterações.
- O driver EMotionFX não substitui o modelo 3D, rig, clipes, Motion Set ou AnimGraph. Esses assets ainda precisam ser importados e configurados.
- O HUD visível ainda precisa de um canvas LyShine autorado; as zonas multitouch são apenas a camada de entrada.
- Os eventos de interação e pausa estão disponíveis no PlayerControlBus, mas os sistemas de gameplay que os consomem ainda precisam ser implementados.
- O blockout não é arte final: faltam móveis, materiais PBR finais, iluminação artística e props interativos.
- A câmera, o movimento, o input simultâneo e a animação precisam ser testados em runtime.
- Não há APK confirmado nem teste em dispositivo.

## Próximos passos obrigatórios

1. Confirmar que o runner Sengi está online e tem recursos suficientes.
2. Executar a auditoria leve no GitHub Actions.
3. Rodar o build C++ da Gem e corrigir erros reais de compilação.
4. Importar um modelo humanoide original rigado, clipes, Motion Set e AnimGraph.
5. Criar o canvas LyShine com joystick, look, sprint, stealth, interact, pause, objetivo, stamina e inventário; ligar visual e regiões touch.
6. Implementar consumidores dos eventos de interação/pausa.
7. Executar o blockout no Editor e validar colisões.
8. Gerar APK e testar instalação, Vulkan, controles e gameplay em Android real.

## GitHub Actions

- `.github/workflows/o3de-structure-check.yml`: runner GitHub-hosted leve para validar estrutura, scripts e registros de fontes em push/PR.
- `.github/workflows/android-build.yml`: export Android manual no runner Sengi. O job Android não será automaticamente enfileirado em cada commit. Se o runner Sengi estiver indisponível ou sem créditos, o job manual ainda poderá ficar aguardando; o workflow não consegue iniciar um runner Sengi nem provisionar créditos.
- Auditoria estática não é build. Build concluído não é teste em dispositivo.

## Pipeline Android

- `scripts/bootstrap_sengi_android.sh`: instala O3DE 26.05.0, Python gerenciado, Android SDK/NDK, Gradle e CMake no runner.
- `scripts/check_android_runner.sh`: valida engine, SDK/NDK, JDK, CMake, Gradle, RAM, disco e AssetProcessor.
- `scripts/build_android.sh`: executa export Android e recolhe APKs com SHA-256.
- `docs/ANDROID_BUILD_PREPARATION.md`: pré-requisitos e limites do runner.

**Estado atual:** arquivos enviados ao GitHub; compilação C++ e APK ainda não confirmados.
