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
| 0 | Validar O3DE, Android, backend gráfico e build em nuvem gratuita | Pendente |
| 1 | Projeto O3DE real, configuração e compilação mínima Android | Pendente |
| 2 | Personagem 3D, câmera e controles | Pendente |
| 3 | Primeiro ambiente escolar 3D e pipeline de assets | Pendente |
| 4 | Interação, inventário, objetivos e salvamento | Pendente |
| 5 | IA de ameaça e furtividade | Pendente |
| 6 | Menus, áudio, efeitos e polimento visual | Pendente |
| 7 | Otimização e testes em dispositivos | Pendente |
| 8 | Build candidata e validação final | Pendente |

## Restrições e critérios
- Motor escolhido inicialmente: O3DE. Não trocar por Godot, Unity ou Unreal sem autorização.
- Android é o alvo principal.
- Vulkan é uma meta sujeita à confirmação técnica do caminho Android da versão selecionada; não declarar Vulkan-only sem evidência.
- Não usar OpenGL como fallback sem autorização explícita.
- Não usar WebView, HTML ou canvas para simular o jogo 3D.
- Antes de adicionar arquivos de engine, confirmar convenções e versões oficiais do O3DE.
- Não criar placeholders vazios nem alegar que sistemas existem sem implementação.
- Não afirmar build, instalação ou teste sem logs/evidência.
- Priorizar ferramentas e runners gratuitos; medir os limites reais antes de prometer build completa.

## Registro de execução
Nenhuma build Android ou execução em dispositivo foi confirmada ainda. A criação deste plano não significa que os sistemas do jogo já estejam implementados.
