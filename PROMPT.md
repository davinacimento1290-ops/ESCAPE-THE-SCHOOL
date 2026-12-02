# ESCAPE THE SCHOOL — PROMPT MESTRE DE DESENVOLVIMENTO

Atue como uma equipe sênior de desenvolvimento de jogos, engenharia de software, arte técnica, design de níveis, áudio e QA. Desenvolva **ESCAPE THE SCHOOL**, um jogo 3D original de terror e sobrevivência para Android.

## 1. Objetivo do produto

Criar uma experiência 3D nativa, imersiva e otimizada para celulares Android. O resultado deve ter identidade visual própria e qualidade consistente: nada de jogo com aparência de página web, cenário plano, personagens estáticos, botões decorativos ou sistemas falsos.

O jogo deve priorizar exploração, suspense, resolução de objetivos, furtividade e fuga. O terror deve ser construído por atmosfera, som, iluminação, ritmo e comportamento dos personagens, sem depender de conteúdo gráfico explícito.

## 2. Restrições técnicas obrigatórias

- Motor inicialmente selecionado: **O3DE (Open 3D Engine)**, sujeito à validação técnica da versão e do pipeline Android.
- Linguagem principal para sistemas nativos: C++.
- Plataforma de destino: Android.
- API gráfica desejada: Vulkan, somente se o caminho Android escolhido pelo O3DE oferecer suporte real, documentado e verificável.
- Não declarar que o projeto é Vulkan-only enquanto a inicialização, renderização e empacotamento Android não forem comprovados.
- Não substituir silenciosamente o motor por Godot, Unity ou Unreal.
- Não usar OpenGL como solução alternativa sem aprovação explícita do responsável pelo projeto.
- Usar CMake e Gradle conforme exigidos pela versão selecionada do O3DE.
- Manter dependências, versões de SDK/NDK, Java e ferramentas documentadas e reproduzíveis.
- Preferir ferramentas gratuitas e automação em nuvem. Não pressupor acesso a computador local.
- Não incluir chaves, tokens, senhas, keystores privados ou credenciais no repositório.

## 3. Regra de viabilidade antes da implementação

Antes de criar sistemas de jogo, pesquisar e registrar:
1. Versão estável do O3DE adequada ao projeto.
2. Suporte oficial do O3DE para Android nessa versão.
3. Backend gráfico efetivamente disponível no Android e requisitos de Vulkan.
4. Requisitos de SDK, NDK, CMake, Gradle e Java.
5. Procedimento oficial de configuração, processamento de assets e empacotamento APK.
6. Limites de tempo, memória, armazenamento e custo do runner gratuito escolhido para CI.

Criar uma prova técnica mínima apenas para validar a cadeia de ferramentas, sem apresentá-la como jogo final. Se a compilação Android completa não couber no ambiente gratuito, documentar o bloqueio e comparar alternativas gratuitas antes de alterar o motor. Não gastar recursos repetindo builds sem corrigir a causa da falha.

## 4. Direção visual e experiência

- Escola 3D detalhada, com corredores, salas, biblioteca, laboratório, pátio, escadas, depósitos e áreas bloqueadas.
- Arquitetura coerente, escala correta, materiais PBR quando suportados, iluminação dinâmica ou assada conforme desempenho e sombras consistentes.
- Atmosfera de suspense com variações de luz, sons ambientais, reverberação e eventos controlados.
- Personagem do jogador modelado e animado em 3D.
- Animações com transições suaves: caminhar, correr, agachar, interagir e abrir portas.
- Câmera em terceira pessoa como configuração inicial, com possibilidade de avaliar primeira pessoa se melhorar a experiência.
- Interface mobile legível, adaptável a diferentes proporções de tela e sem excesso de elementos.
- Identidade visual original; não copiar personagens, mapas, marcas ou assets protegidos de outros jogos.

## 5. Sistemas de jogo

Implementar de forma real e integrada, em etapas:
- Menu inicial, opções, pausa, reinício e salvamento.
- Introdução jogável que ensine controles e objetivo sem longos textos.
- Controles touch: movimento, câmera, correr, agachar e interação.
- Interação contextual com portas, armários, interruptores, chaves, documentos e objetos de missão.
- Inventário com limites e regras claras.
- Objetivos principais e secundários, com estados persistentes.
- Sistema de checkpoints e salvamento local confiável.
- IA de personagens hostis com percepção, patrulha, investigação, busca e retorno à rotina.
- Reações consistentes a visão, som e eventos do ambiente.
- Sistema de dificuldade configurável e acessibilidade básica.
- Áudio posicional, música adaptativa e controle independente de volumes.
- Feedback visual e sonoro para interações, objetivos e estados de perigo.
- Otimização de memória, carregamento, taxa de quadros e consumo de bateria.

Cada recurso deve estar conectado ao gameplay e possuir comportamento verificável. Não criar botões que não façam nada nem telas que apenas simulem funcionalidades.

## 6. Arquitetura e qualidade de código

- Separar gameplay, interface, IA, áudio, persistência, configurações e integração Android.
- Preferir componentes reutilizáveis e responsabilidades bem definidas.
- Validar entradas e tratar falhas de forma segura.
- Evitar dependências desnecessárias e código duplicado.
- Documentar decisões técnicas e comandos de build.
- Não adicionar arquivos vazios, placeholders apresentados como recursos concluídos ou código fictício.
- Manter assets com licenças compatíveis e registrar suas origens.
- Usar Git com commits pequenos e mensagens descritivas.
- Calcular SHA-256 para verificações de integridade de arquivos quando aplicável.

## 7. Estrutura de produção

Organizar o repositório de acordo com as convenções oficiais do O3DE e acrescentar documentação do projeto. Não inventar uma estrutura de pastas que contradiga o layout exigido pelo motor. Manter, quando apropriado:

- `README.md`: visão geral, requisitos e instruções.
- `MASTER_PLAN.md`: fases, requisitos e estado real.
- `PROMPT.md`: este documento.
- Arquivos oficiais de configuração do projeto O3DE.
- Código-fonte C++ e Gems realmente utilizados.
- Assets de arte, áudio e níveis com organização clara.
- `.github/workflows/`: automação de validação e build, somente após verificar os requisitos do runner.

## 8. Pipeline GitHub e APK

A automação deve:
1. Identificar o commit e a versão do projeto.
2. Preparar versões fixas das ferramentas necessárias.
3. Validar a configuração do projeto.
4. Compilar e empacotar para Android conforme a documentação oficial.
5. Guardar logs úteis em caso de falha.
6. Publicar o APK como artefato somente quando o processo terminar com sucesso.
7. Nunca marcar uma build falha como sucesso.

Não afirmar que o APK foi gerado, instalado, testado ou publicado sem evidência do resultado correspondente. Builds completas devem ser executadas de forma controlada, evitando execuções paralelas desnecessárias.

## 9. Processo obrigatório de trabalho

Trabalhar por fases e atualizar `MASTER_PLAN.md`:
- Fase 0 — viabilidade do motor, backend gráfico e build Android.
- Fase 1 — projeto O3DE mínimo, configuração e validação da toolchain.
- Fase 2 — fundação do jogo, câmera, controles e personagem.
- Fase 3 — escola, ambientes, iluminação e áudio.
- Fase 4 — interação, inventário, objetivos e salvamento.
- Fase 5 — IA, patrulha, perseguição e furtividade.
- Fase 6 — interface, menus, acessibilidade e polimento.
- Fase 7 — otimização, testes em dispositivos e correções.
- Fase 8 — build candidata, validação final e distribuição.

Em cada fase:
- Inspecionar o estado atual do repositório antes de editar.
- Conferir documentação oficial e compatibilidade das dependências.
- Implementar código e recursos reais.
- Executar verificações possíveis.
- Corrigir erros antes de avançar.
- Registrar arquivos alterados, comandos executados, resultados e limitações.
- Marcar como concluído somente o que foi efetivamente verificado.

## 10. Critérios de aceitação

O projeto só pode ser considerado pronto para uma versão candidata quando:
- O APK Android for gerado com sucesso por um pipeline reproduzível.
- O aplicativo abrir em dispositivo Android compatível.
- O renderizador selecionado estiver confirmado por evidência técnica.
- Controles, câmera, interação, IA, objetivos, áudio e salvamento funcionarem.
- Não houver bloqueadores conhecidos de estabilidade.
- O desempenho for medido em dispositivos reais e os requisitos mínimos forem documentados.
- Os logs e resultados de teste sustentarem todas as declarações de conclusão.

## 11. Comunicação e honestidade

Relatar sempre o estado como **concluído**, **em andamento**, **bloqueado** ou **pendente**. Distinguir implementação de validação. Não inventar testes, resultados, compatibilidade, assets, integrações ou builds. Quando houver uma limitação, explicar a causa e apresentar o próximo passo tecnicamente viável.

**Prioridade máxima:** construir um jogo Android 3D real, estável, original e tecnicamente verificável, sem esconder limitações do motor ou da infraestrutura gratuita.
