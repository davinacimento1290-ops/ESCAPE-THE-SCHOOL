# ESCAPE THE SCHOOL

Jogo 3D original de exploração e suspense escolar para Android, desenvolvido com **Open 3D Engine (O3DE)** e C++.

- Não é um jogo web e não usa HTML/Canvas/WebView como renderizador.
- Personagens, mapas, identidade e assets serão originais.
- O backend gráfico Android pretendido é Vulkan, sujeito à validação no dispositivo.

## Estrutura atual

- `project.json`: manifesto do projeto O3DE.
- `Gem/`: Gem C++ `SchoolGameplay`.
- `PlayerMovementComponent`: movimento de personagem integrado ao PhysX Character Controller.
- `ThirdPersonCameraComponent`: câmera orbital com consultas de colisão.
- `TouchControlComponent`: roteamento multitouch para movimento, câmera, corrida, furtividade, interação e pausa.
- `PlayerAnimationComponent`: driver EMotionFX que envia velocidade e estados de locomoção ao AnimGraph.
- `docs/MOBILE_HUD_AND_CHARACTER.md`: arquitetura, mapa de controles e requisitos pendentes para HUD visual e personagem rigado.
- `MASTER_PLAN.md`: fases e estado real do projeto.

## Linha de base técnica

- Engine: O3DE 26.05.0.
- Plataforma: Android.
- Linguagem: C++.
- Física: PhysX Character Controller.
- Animação: EMotionFX.
- UI prevista: LyShine.
- Renderização pretendida: Atom / Vulkan.

## Estado real

**Em desenvolvimento.** O driver de animação e o roteamento multitouch foram adicionados ao código. Ainda faltam o modelo humanoide rigado, clipes de animação, Motion Set, AnimGraph autorado e o canvas visual do HUD. Os componentes ainda precisam ser compilados contra O3DE 26.05.0 e validados em runtime.

Não há APK confirmado nem teste em dispositivo.

## GitHub Actions

- `.github/workflows/o3de-structure-check.yml`: auditoria leve em runner GitHub-hosted para cada push/PR.
- `.github/workflows/android-build.yml`: exportação Android manual no runner Sengi `sengi-basic-8-ubuntu-2404`. O job exige que esse runner esteja disponível; o workflow não consegue provisionar o serviço Sengi nem liberar créditos.

A auditoria de estrutura não compila O3DE nem gera APK.
