# Como adicionar conteúdo

Nada aqui exige programar. Use como exemplo os objetos de teste em `Content/Jam`.

## A ideia central: fatos

O progresso é uma lista de **fatos**, que são Gameplay Tags: "a nota foi lida", "o painel foi resolvido". Um objeto pode **exigir** fatos e **conceder** fatos. É assim que tudo se conecta.

| Prefixo | Significa |
|---|---|
| `Item.*` | Item já coletado |
| `Doc.*` | Documento já lido |
| `Puzzle.*` | Puzzle resolvido |
| `Period.Cyberpunk`, `Period.Devastation`, `Period.Recovery` | Época desbloqueada |
| `Game.SafeOpened`, `Game.Completed` | Cofre aberto, jogo concluído |

**Criar um fato:** Project Settings > Project > Gameplay Tags > Manage Gameplay Tags. Ex.: `Puzzle.Banheiro.Espelho`.

## Item

1. Crie a tag `Item.Nome`.
2. Duplique `Data/Items/DA_Item_TesteFusivel`. Preencha tag, nome, descrição e, se houver, ícone e mesh.
3. Abra o sublevel da época e arraste um **Item Pickup** (Place Actors > All Classes). Em `Item`, escolha o Data Asset.

## Documento

1. Crie a tag `Doc.Nome`.
2. Duplique `Data/Documents/DA_Doc_TesteNota`. `Sort Order` define a posição no diário.
3. Arraste um **Document Pickup** e escolha o `Document`. Ele continua no lugar para releitura; ligue `Hide When Solved` para sumir.

## Puzzle

Arraste um **Puzzle Interactable** e configure:

| Campo | Para quê |
|---|---|
| `Prompt` | Texto da mira, ex.: "Examinar painel" |
| `Condition > Required Facts` | Pistas, puzzles ou itens necessários antes |
| `Condition > Blocked Facts` | Fatos que impedem a interação |
| `Required Item` | Item que precisa estar **selecionado** |
| `Last Item Use` | Ligado: foi o último uso, e o item ganha o X. Desligue se ele ainda servir em outro puzzle |
| `Solved Fact` | Tag única deste puzzle. **Sempre preencha** |
| `Granted Facts` | O que mais ele libera, ex.: `Period.Recovery` |
| `Success Message`, `Fail Message` | Textos para o jogador |

Resolvido uma vez, ele sai da mira e não pode ser repetido. Para som, luz ou animação, crie um Blueprint filho e use os eventos **On Solved** e **On Failed**. Em `On Solved`, `Restored` verdadeiro significa que já estava resolvido quando o jogador voltou à época: mostre o resultado sem tocar o som de novo.

## Porta temporal

Arraste um **Time Door**. Com `Player Chooses` ligado (padrão), ela mostra as épocas que o jogador já conhece, menos a atual. Desligue para usar um destino fixo em `Target Period`. Sem destino liberado, aparece a `Fail Message`.

**Liberar uma época:** um puzzle, item ou documento que revele o ano concede `Period.Devastation` ou `Period.Recovery` em `Granted Facts`. Os nomes mostrados ficam em Project Settings > Game > Jam > `Period Names`.

## Uma época que muda outra

O progresso é um só para as três épocas. Há dois jeitos de usar isso:

- **Mesmo objeto em várias épocas:** use o mesmo `Solved Fact` em todos. Resolvido em uma, resolvido nas outras. É assim que o cofre funciona.
- **Algo aparece ou some:** selecione qualquer ator do mapa, clique em **Add > Fact Visibility** e preencha `Visible When`. `Required Facts` faz aparecer; `Blocked Facts` faz sumir. Serve para móveis, luzes, itens e efeitos.

Exemplo no protótipo: o documento com a senha só existe na Recuperação depois que o painel é ligado no Cyberpunk.

## Cofre

**Safe Interactable**: igual a um puzzle, com tampa e senha. Cumpridas as condições, ele abre o teclado numérico; a senha fica em `Code`, só com dígitos, e vazia dispensa o teclado. Ao trocar a senha, altere os **três** cofres, um em cada sublevel. `Open Rotation` é a rotação da tampa aberta, em torno do componente `Hinge`. `Completes Game` mostra a tela final.

## Trocar o conteúdo de teste

Quando os puzzles do Luiz chegarem, monte os novos e depois remova:

| O quê | Onde |
|---|---|
| `Teste_Nota`, `Teste_Painel` | `L_Cyberpunk` |
| `Teste_Fusivel` | `L_Devastation` |
| `Teste_Codigo` | `L_Recovery` |
| `DA_Doc_TesteNota`, `DA_Doc_TesteCodigo`, `DA_Item_TesteFusivel` | `Content/Jam/Data` |
| Tags `*.Teste.*` | `Config/DefaultGameplayTags.ini` |

- `Teste_Cofre` e `Porta_Entrada` **ficam**. Troque nos três cofres a `Condition` (hoje `Puzzle.Teste.Painel`), o `Code` (hoje 4071) e a `Fail Message`.
- A nota e o fusível de teste liberam épocas. Algum objeto novo precisa conceder `Period.Devastation` e `Period.Recovery`.
- No teste automático, coloque Actor Tags `Slice.*` nos objetos novos. Em `JamSmokeTest.cpp`, atualize a lista `Steps`, as teclas da senha em `AnswerScreen` e as conferências que citam `Puzzle.Teste.Painel`.

## Regras para a arte

Formatos, nomes, lista de peças e importação em [ASSETS.md](ASSETS.md).

- Cada época é um sublevel: `L_Cyberpunk`, `L_Devastation`, `L_Recovery`. A luz da época fica no próprio sublevel.
- O mapa persistente guarda só o ponto de início e um piso invisível de segurança.
- Paredes, portas e móveis grandes na **mesma posição** nas três épocas: o jogador não sai do lugar ao viajar.
- **1,5 m livre** diante das portas em todas as épocas, sem escombros, para ninguém aparecer preso.
- Escala: 1 unidade = 1 cm. Medidas e posições em [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md).
- Meshes precisam de colisão para bloquear o jogador e a mira.

## Ajustar o jogador

| O quê | Onde | Valor |
|---|---|---|
| Alcance da interação | `BP_JamPlayerController > Interaction > Interaction Distance` | 150 cm a partir dos olhos |
| Quanto a câmera desce ao agachar | `BP_JamPlayerController > Crouch Camera Drop` | 90 cm |
| Largura do corpo | `BP_JamCharacter > Capsule Radius` | 25 cm (raio) |

Os olhos ficam a 165 cm do chão. Por isso, **para pegar um objeto baixo no chão, o jogador precisa agachar**. Para pegar em pé, coloque-o sobre um móvel.

## Nome do jogo e texto de abertura

Project Settings > Game > Jam: `Game Title`, `Intro Lines` (um trecho por pausa) e `Intro Pause Seconds`.

## Trocar o visual da interface

Crie um Widget Blueprint com a classe pai `JamHUDWidget`, use os mesmos nomes de widget (`PromptText`, `MessageText`, `ItemText`, `ItemIcon`, `Panel`, `PanelTitle`, `PanelBody`, `PanelHint`, `Crosshair`) e escolha-o em `BP_JamPlayerController > HUD Class`. Os que faltarem são ignorados.

O menu inicial e a pausa funcionam igual: classe pai `JamMenuWidget`, widgets `TitleText`, `PlayButton`, `ResumeButton`, `RestartButton`, `MainMenuButton` e `QuitButton`, e o campo `Menu Class`. A escolha de época (`JamTravelWidget`, campo `Travel Class`) e o teclado (`JamKeypadWidget`, campo `Keypad Class`, botões `Digit0` a `Digit9`) seguem a mesma ideia; os nomes estão em `JamChoiceWidgets.h`.
