# Tarefas

Prioridades: **P0** sem isso não há jogo, **P1** faz o jogo ser bom, **P2** só se sobrar tempo.
"Validado" quer dizer testado na build empacotada pelo teste automático, salvo indicação.

## Marcos

| Quando | O quê | Situação |
|---|---|---|
| 18/12, 20h30 | Build jogável de ponta a ponta | Feito com placeholders (v0.3.2) |
| 19/12, 13h30 | Conteúdo congelado | |
| 19/12, 14h30 | Build final validada | |
| 19/12, 15h | **Entrega** | |

## P0: base técnica

- [x] Andar, interagir com E, agachar e abrir o diário: validado com teclas simuladas
- [x] Interação, prompts e mensagens de falha: validado
- [x] Itens, inventário e documentos: validado
- [x] Viagem entre as três épocas, com bloqueio e fade: validado
- [x] Progressão, puzzle configurável, cofre, tela final e reinício: validado
- [x] Processo de build: validado
- [x] Playtest humano da v0.3.1: menu, mouse, viagem, slice e reinício aprovados (Diogo)
- [ ] Conferir na v0.3.2 o agachar, a colisão e o alcance da interação (Diogo)
- [ ] Abrir a build em outro PC (Diogo)
- [ ] Copiar o projeto para fora deste PC a cada versão, como descrito em [TESTING.md](TESTING.md) (Diogo)

## P0: conteúdo

- [ ] Responder às perguntas 1 a 6 de [GAME_DESIGN.md](GAME_DESIGN.md) (Luiz) **bloqueia os puzzles**
- [ ] Montar os puzzles definitivos e remover os de teste (Diogo)
- [x] Greybox com a planta da equipe nas três épocas: validado
- [x] Medidas de [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md) aprovadas
- [ ] Modelar e enviar as peças ao Diogo, na ordem de [ASSETS.md](ASSETS.md) (Felipe, Thiago)
- [ ] Importar e montar a arte nas três épocas (Diogo)
- [ ] Textos dos documentos e do desfecho (Luiz)
- [ ] Teclado numérico, só se o cofre usar senha (Diogo)

## P1

- [ ] Medir desempenho com a arte real. Hoje: cerca de 90 fps em 1280x720 na RTX A2000, com o quarto quase vazio. Se cair, reduzir ou desligar o Lumen
- [ ] Visual PSX: resolução baixa, texturas sem filtro, poucas cores
- [ ] Áudio: ambiente por época, porta, coleta, cofre
- [x] Menu inicial e pausa com sair do jogo: validado com teclado e mouse
- [ ] HUD com a identidade visual do jogo
- [ ] Material de apresentação, que vale 20 pontos

## P2

- [ ] Item selecionado aparece na mão do personagem (pedido do Diogo)
- [ ] Chuva, fogo e fumaça
- [ ] Animação da porta e do cofre
- [ ] Corredor entre as épocas
- [ ] Remover do projeto os assets do template que não são usados
