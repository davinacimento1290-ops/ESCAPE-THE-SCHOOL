# ESCAPE THE SCHOOL

Jogo 3D original de terror e sobrevivência escolar para Android, desenvolvido com **Open 3D Engine (O3DE)** e C++.

- Não é um jogo web e não usa HTML/Canvas/WebView como renderizador.
- A referência de acabamento visual é apenas uma referência de qualidade mobile 3D; personagens, mapas, identidade e assets serão originais.
- O backend gráfico Android pretendido é Vulkan, sujeito à validação do pacote final e do dispositivo.

## Estrutura atual

- `project.json`: manifesto do projeto O3DE.
- `CMakeLists.txt` e `cmake/EngineFinder.cmake`: entrada de configuração e descoberta da engine.
- `Gem/`: Gem C++ `SchoolGameplay`.
- `Gem/Source/PlayerMovementComponent.cpp`: deslocamento inicial relativo à câmera.
- `Gem/Source/ThirdPersonCameraComponent.cpp`: câmera orbital suavizada.
- `Gem/Include/SchoolGameplay/PlayerControlBus.h`: contrato de input desacoplado da interface.
- `docs/PLAYER_CAMERA_IMPLEMENTATION.md`: como os componentes funcionam e o que ainda falta.
- `MASTER_PLAN.md`: fases e estado real do projeto.

## Linha de base técnica

O projeto está sendo preparado para a linha O3DE 26.05.0. A compatibilidade exata ainda precisa ser confirmada por configuração e compilação com essa versão. A documentação Android atual exige toolchain O3DE/Android, Gradle, CMake 3.30+ e Ninja; o Asset Processor também precisa processar os assets para Android antes da geração do pacote.

## Estado real

**Em andamento.** O manifesto, CMake e os componentes C++ iniciais foram adicionados. Ainda não existe uma build O3DE confirmada, personagem animado, prefab de jogador, HUD touch, integração de colisão/gravidade com PhysX, APK ou teste em aparelho.

A movimentação atual altera o transform do personagem; não deve ser considerada um controlador físico final. Veja `docs/PLAYER_CAMERA_IMPLEMENTATION.md`.

## Validação

O workflow de auditoria de estrutura verifica os manifestos e a presença dos arquivos principais. Ele **não compila a engine nem gera APK**. O pipeline Android foi preparado, mas ainda depende de um runner dedicado; não há APK gerado.
