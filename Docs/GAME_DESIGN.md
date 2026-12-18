# Game design

Responsável: Luiz. Este documento separa o que está confirmado do que é provisório. O código não decide design.

## Confirmado

- Primeira pessoa, sem combate nem perseguição.
- Três épocas do mesmo quarto, com a mesma estrutura espacial:

| Época | Ambiente |
|---|---|
| Cyberpunk | Cidade tecnológica, chuva, neon, quarto relativamente intacto |
| Devastação | Depois de uma catástrofe: destruição, fumaça e fogo se for viável |
| Recuperação | Natureza retomando o lugar, sol, resquícios de tecnologia |

- A viagem no tempo precisa ser necessária para resolver os puzzles, não só trocar o cenário.
- Itens e progresso acompanham o jogador entre as épocas.
- Documentos são separados dos itens utilizáveis.
- O cofre é o objetivo final.
- Distribuição inicial do quarto: [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md). Há uma só entrada, e o cofre fica na mesa de escritório.

**Ciclo:** explorar, encontrar itens e documentos, interpretar pistas, viajar, usar o que encontrou em outra época, desbloquear, abrir o cofre.

**MVP:** as três épocas, pelo menos um puzzle que exija viajar, cofre com desfecho, do início ao fim sem travar.

## Pendente

O protótipo usa o valor provisório até o Luiz decidir.

| # | Pergunta | Provisório no protótipo | Custo de mudar |
|---|---|---|---|
| 1 | Quais são os puzzles e em que ordem? | Um puzzle de teste (fusível no painel) | Só configuração |
| 2 | O cofre usa senha digitada? | Não, abre por condição | Código novo: teclado numérico |
| 3 | O que há no cofre e como termina? | Tela de texto | Texto: pouco. Cena final: a definir |
| 4 | O item some depois de usado? | Sim | Opção por puzzle |
| 5 | Como cada época é desbloqueada? | Ler a nota libera a Devastação; pegar o fusível libera a Recuperação | Só configuração |
| 6 | A porta leva a uma época fixa ou o jogador escolhe? | Uma porta só, que leva à próxima época desbloqueada, em ciclo | Destino fixo: só configuração. Tela de escolha: código novo |
| 7 | O cofre aparece nas três épocas? | Só na Cyberpunk | Só configuração |
| 8 | Mudar algo numa época altera outra? | Não | Pequeno ajuste de código |
| 9 | O que causou o colapso? | Indefinido | Só texto |
| 10 | Pular faz parte do jogo? | Não, desligado | Uma opção no `BP_JamCharacter` |

Para cada puzzle, o Luiz precisa informar: objeto e época, item exigido, pista exigida, o que ele libera e os textos de sucesso e falha.
