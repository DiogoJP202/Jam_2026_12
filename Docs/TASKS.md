# Tarefas

Prioridades: **P0** sem isso não há jogo, **P1** faz o jogo ser bom, **P2** só se sobrar tempo.
"Validado" quer dizer testado na build empacotada pelo teste automático, salvo indicação.

## Marcos

| Quando | O quê | Situação |
|---|---|---|
| 18/12, 20h30 | Build jogável de ponta a ponta | Feito com placeholders (v0.4.0) |
| 18/12, 15h55 | Build Development v0.5.0 | 7/7, JamSmoke no pacote e integridade do ZIP aprovados |
| 19/12, 13h30 | Conteúdo congelado | |
| 19/12, 14h30 | Build final validada | |
| 19/12, 15h | **Entrega** | |

## Agora

1. **Luiz:** responder às perguntas em aberto, começando pela 1 (puzzles e ordem).
2. **Felipe e Thiago:** enviar as primeiras peças, na ordem de [ASSETS.md](ASSETS.md).
3. **Diogo:** montar a arte e os puzzles conforme chegarem e repetir a validação.
4. **Diogo:** fazer o playtest manual e copiar a v0.5.0 com `.git` para fora deste PC.

## P0: base técnica

- [x] Andar, interagir com E, agachar e abrir o diário: validado com teclas simuladas
- [x] Interação, prompts e mensagens de falha: validado
- [x] Itens, inventário e documentos: validado
- [x] Viagem entre as três épocas, com bloqueio e fade: validado
- [x] Progressão, puzzle configurável, cofre, tela final e reinício: validado
- [x] Processo de build: validado
- [x] Playtest humano da v0.3.1: menu, mouse, viagem, slice e reinício aprovados (Diogo)
- [X] Conferir na v0.3.2 o agachar, a colisão e o alcance da interação (Diogo)
- [X] Abrir a build em outro PC (Diogo)
- [X] Copiar o projeto para fora deste PC a cada versão, como descrito em [TESTING.md](TESTING.md) (Diogo)

- [ ] Copiar a v0.4.0 para fora deste PC, com a pasta `.git` (Diogo)

## P0: conteúdo

- [x] Respostas 2, 4, 5, 6, 7, 8 e 10 e texto de abertura (Luiz)
- [x] Teclado do cofre, X nos itens, escolha de época, cofre nas três épocas, mudanças entre épocas e abertura: validado
- [ ] Responder às perguntas 1, 3, 9, 11 e 12 de [GAME_DESIGN.md](GAME_DESIGN.md) (Luiz). **A 1 bloqueia os puzzles**
- [ ] Conferir na v0.4.0 a abertura, o teclado e a escolha de época com o mouse, e o scroll entre dois documentos (Diogo)
- [ ] Montar os puzzles definitivos e remover os de teste, como em [GAMEPLAY_SYSTEMS.md](GAMEPLAY_SYSTEMS.md) (Diogo)
- [ ] Colocar senha definitiva, anos das épocas e nome do jogo (Diogo, com os dados do Luiz)
- [x] Greybox com a planta da equipe nas três épocas: validado
- [x] Medidas de [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md) aprovadas
- [ ] Modelar e enviar as peças ao Diogo, na ordem de [ASSETS.md](ASSETS.md) (Felipe, Thiago)
- [ ] Importar e montar a arte nas três épocas (Diogo)
- [ ] Textos dos documentos e do desfecho (Luiz)
- [ ] Playtest com alguém que nunca viu o jogo
- [ ] Build final `-Shipping` testada e entregue até 15h (Diogo)

## P1

- [ ] Medir desempenho com a arte real. Na v0.5.0, média de 99 fps em -game em 1280x720 na RTX A2000, com o quarto quase vazio. Se cair, reduzir ou desligar o Lumen
- [x] Visual PSX com grade de 240 linhas e paleta reduzida. Aplicar Nearest nas texturas ao importar.
- [x] Áudio configurável com sons provisórios de ambiente, viagem, coleta, cofre e interface
- [ ] Ouvir a mixagem e trocar provisórios quando chegarem os sons finais
- [x] Menu inicial e pausa com sair do jogo: validado com teclado e mouse
- [x] HUD e menus com identidade visual comum
- [ ] Material de apresentação, que vale 20 pontos

## P2

- [ ] Item selecionado aparece na mão do personagem (pedido do Diogo)
- [ ] Chuva, fogo e fumaça
- [ ] Animação da porta e do cofre
- [ ] Corredor entre as épocas
- [ ] Remover do projeto os assets do template que não são usados
