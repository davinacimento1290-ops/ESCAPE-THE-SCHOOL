# Direção visual — ESCAPE THE SCHOOL

## Referência de qualidade
O objetivo é alcançar uma apresentação de jogo 3D mobile de alto padrão, tomando como referência apenas o nível de acabamento percebido em jogos como Free Fire: personagem 3D completo, câmera de jogo, cenários com profundidade, materiais, iluminação, sombras, animações e HUD integrado.

A referência não autoriza copiar personagens, roupas, mapas, interface, marca, sons ou outros assets de Free Fire. ESCAPE THE SCHOOL terá identidade visual original e manterá seu gênero de terror e sobrevivência escolar.

## O que não será aceito
- Jogo web, HTML/CSS/Canvas ou WebView como substituto da engine 3D.
- Cenário 2D com imagens planas fingindo profundidade.
- Personagens estáticos ou construídos com cubos como arte final.
- Botões sem comportamento, telas falsas ou gameplay simulado.
- Iluminação chapada, materiais sem resposta visual ou câmera sem acompanhamento do personagem.

## Padrão visual desejado
- Personagem 3D com malha, materiais, rig e animações.
- Câmera de terceira pessoa com enquadramento cinematográfico e controle responsivo.
- Escola construída em geometria 3D modular, com salas conectadas e objetos em escala coerente.
- Materiais PBR e texturas com níveis de detalhe adequados ao dispositivo.
- Iluminação e sombras ajustadas ao backend gráfico realmente suportado.
- Pós-processamento moderado, atmosfera, partículas e áudio espacial quando compatíveis com o desempenho.
- HUD mobile limpo, integrado e com controles touch que acionam sistemas reais.

## Metas de desempenho
A qualidade deve ser escalável. Criar perfis gráficos (baixo, médio e alto) somente depois que o renderizador e os dispositivos-alvo forem validados. Priorizar estabilidade, carregamento previsível, memória controlada e taxa de quadros consistente.

## Pipeline de arte
Antes de integrar qualquer asset:
1. Confirmar formato e compatibilidade com a versão do O3DE.
2. Conferir escala, pivôs, materiais, UVs, rig e animações quando aplicável.
3. Processar pelo Asset Processor para a plataforma alvo.
4. Verificar aparência no renderer do jogo.
5. Otimizar malhas, texturas e materiais para Android.

Nenhum asset de referência deve ser tratado como asset final do jogo sem revisão e licença adequada.

## Estado atual
Esta direção foi documentada. Ainda não há personagem, cenário, animações, HUD ou APK implementados/validados no repositório.
