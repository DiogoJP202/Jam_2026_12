# Entrega de assets

Felipe e Thiago enviam os arquivos ao Diogo, que importa e monta na Unreal. Ninguém mais precisa abrir o projeto.

Mande **cada peça assim que ficar pronta**, sem esperar o conjunto. O conteúdo congela em **19/12 às 13h30**.

## Como enviar

| Tipo | Formato |
|---|---|
| Modelo 3D | `.fbx`, um arquivo por objeto |
| Textura | `.png` separado, com o mesmo nome do modelo |
| Áudio | `.wav` |

**Nome:** `SM_Epoca_Objeto`, sem espaço nem acento. A época é `Cyber`, `Devast`, `Recup` ou `Comum` (serve para as três). Exemplos: `SM_Cyber_Cama.fbx` e `T_Cyber_Cama.png`. Para áudio, `S_Epoca_Nome.wav`.

Corrigiu uma peça? Mande com o **mesmo nome**: ela substitui a anterior sem remontar nada.

## Regras do modelo

- **Tamanho real, em centímetros**, com escala aplicada antes de exportar.
- **Origem (pivô) no centro da base**, no chão. Exceções: a tampa do cofre (na dobradiça) e objetos de parede (no centro das costas).
- Respeite as medidas abaixo nas três épocas. Uma cama destruída pode ser mais baixa ou torta, mas não ocupar mais chão: o jogador viaja sem sair do lugar e ficaria preso.
- Nada no chão a menos de 1,5 m da entrada.
- Faces viradas para fora (normais corretas) e um só material por objeto, se possível.

**Sugestão para o visual PSX**, a ajustar entre vocês: até cerca de 500 triângulos por móvel, texturas de 128 ou 256 px, poucas cores, luz e sujeira pintadas na própria textura.

## Lista de peças

Posições em [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md). Medidas em largura x profundidade x altura, em cm.

| Peça | Tamanho | Observação |
|---|---|---|
| Cofre, corpo | 50 x 50 x 50 | Peça principal do jogo. Aparece nas três épocas |
| Cofre, tampa | 50 x 5 x 50 | **Arquivo separado**, porque ela gira. Pivô na dobradiça |
| Porta de entrada | 100 x 20 x 210 | É a porta temporal |
| Mesa de escritório | 300 x 80 x 76 | O cofre fica em cima |
| Paredes, piso e teto | Quarto de 1100 x 570 x 300 | Basta a textura: a estrutura em blocos já existe |
| Janela | Vão de 900 x 200, a 60 do chão | Moldura |
| Paisagem da janela | Imagem larga, proporção 4,5 por 1 | Uma por época. É o que mais diferencia as três |
| Cama de casal | até 170 x 210 x 50 | Largura x comprimento, já com a estrutura. A cabeceira pode ser mais alta |
| Criado-mudo | 60 x 50 x 60 | |
| Sofá | 162 x 71 x 90 | |
| TV e rack | 90 x 40 x 105 | Rack de 50 e tela de 55 de altura |
| Balcão da cozinha | 355 x 80 x 100 | |
| Bar na parede | 250 x 25 | Prateleiras a 140 e 190 do chão |
| Banheiro | 282 x 170 x 300 | A planta não define as peças de dentro |

Cada peça precisa de uma versão por época ou de uma versão `Comum`. Os itens dos puzzles entram aqui quando o Luiz os definir.

**Ordem sugerida**, para o jogo ficar apresentável mesmo se faltar tempo:

1. Texturas de parede, piso e teto e a paisagem da janela, nas três épocas.
2. Cofre, porta e mesa.
3. Cama, sofá, TV e balcão.
4. Criado-mudo, bar, banheiro e objetos soltos.

## Como importar (Diogo)

1. Arraste os arquivos para `Content/Jam/Art/<Epoca>`. Na importação, desligue **Nanite** e deixe a colisão automática ligada.
2. Selecione as texturas de cor `T_*` em `Content/Jam/Art/<Epoca>`. Em **Tools > Execute Python Script**, escolha `Tools/prepare_art.py`. Ele salva as texturas sRGB em `Nearest` e cria ou atualiza `MI_*` na mesma pasta com o parâmetro `Cor` de `M_JamArt`. Materiais de outro pai são preservados. Aplique a instância ao mesh e confira se o ator ainda tem um material de teste em **Override Materials**.
3. Abra o sublevel da época (`L_Cyberpunk`, `L_Devastation` ou `L_Recovery`), selecione o bloco e troque o **Static Mesh**.
4. **Volte a escala para 1, 1, 1.** Os blocos são cubos esticados, e o modelo novo herdaria a distorção.
5. Ajuste o Z. O pivô dos blocos é no centro e o do modelo é na base: móvel no chão fica com Z = 0; o cofre, com Z = 76, em cima da mesa.
6. No cofre, troque também o `Door Mesh`, com escala 1, e posicione o `Hinge` na dobradiça. Repita nos três sublevels.
7. Em item coletável, o modelo vai no campo `Mesh` do Data Asset, não no mapa.
8. Em **Collision**, confira bloqueio de `Pawn` e `Visibility`. Dê Play, confira o `[E]`, a passagem de 80 cm e os 1,5 m livres na entrada nas três épocas. Preserve classe, Actor Tags `Slice.*`, fatos e condições. Para revisões, use **Reimport** no asset existente.

## Conferência antes de enviar

- [ ] Nome no padrão
- [ ] Medida certa, escala aplicada
- [ ] Pivô no lugar certo
- [ ] Textura enviada junto
- [ ] Modelo próprio ou com licença que permita o uso. Se for de terceiros, mande o link e o autor para os créditos
