# SchoolEnvironment

Primeiro blockout arquitetônico do ESCAPE THE SCHOOL para O3DE 26.05.0.

## Arquivo do gerador
`Editor/Scripts/CreateSchoolEnvironment.py`

## Nível gerado pelo Editor
`Levels/SchoolEnvironment/`

## Layout incluído
- Fundação e piso principal de 36 m x 24 m.
- Casca externa com entrada principal.
- Corredor central longitudinal.
- Quatro salas na ala norte.
- Salas, administração e área comum na ala sul.
- Aberturas de portas e vergas.
- Colunas e balcões de referência para recepção, biblioteca e refeitório.

## Como gerar
1. Abra o projeto com O3DE 26.05.0.
2. Confirme que os Gems **WhiteBox** e **PhysX** estão habilitados.
3. Abra **Tools > Other > Python Scripts** ou a Python Console do Editor.
4. Execute `Editor/Scripts/CreateSchoolEnvironment.py`.
5. Salve o nível e confira a geometria no viewport e as colisões em Game Mode.

## Estado real
Este é um blockout 3D inicial, não a arte final. O script foi adicionado ao repositório, mas ainda não foi executado no Editor. A geração do nível, os nomes dos componentes, o método de escala e as colisões precisam ser confirmados no O3DE 26.05.0. Não há ainda materiais PBR finais, portas animadas, móveis detalhados, iluminação artística, personagem posicionado ou APK.
