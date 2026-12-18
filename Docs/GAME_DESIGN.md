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
- O cofre é o objetivo final. Abre com senha em um teclado numérico.
- Distribuição inicial do quarto: [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md). Há uma só entrada, e o cofre fica na mesa de escritório.

**Ciclo:** explorar, encontrar itens e documentos, interpretar pistas, viajar, usar o que encontrou em outra época, desbloquear, abrir o cofre.

**MVP:** as três épocas, pelo menos um puzzle que exija viajar, cofre com desfecho, do início ao fim sem travar.

## Respostas do Luiz (18/12)

| # | Pergunta | Resposta | No jogo |
|---|---|---|---|
| 2 | O cofre usa senha digitada? | Sim, teclado numérico | Pronto. Falta a senha definitiva (hoje, 4071) |
| 4 | O item some depois de usado? | Não. Ganha um X quando sua utilidade acaba | Pronto |
| 5 | Como cada época é desbloqueada? | Pelos puzzles, quando o protagonista descobre para qual ano ir | Pronto; depende dos puzzles |
| 6 | Destino fixo ou escolhido? | O jogador escolhe, entre os anos que já conhece | Pronto: a porta abre a escolha |
| 7 | O cofre aparece nas três épocas? | Sim | Pronto. Aberto em uma, aberto em todas |
| 8 | Mudar algo numa época altera outra? | Sim | Pronto: componente `Fact Visibility` |
| 10 | Pular faz parte do jogo? | Não | Já estava desligado |

## Como está o protótipo

Serve só para testar os sistemas; nada disto é design definido.

1. **Cyberpunk:** ler a nota no criado-mudo libera a Devastação. Cofre e painel recusam.
2. **Devastação:** pegar o fusível na mesa libera a Recuperação.
3. **Cyberpunk:** usar o fusível no painel. Ele ganha o X.
4. **Recuperação:** aparece no criado-mudo um documento com a senha.
5. Digitar a senha no cofre, em qualquer época, termina o jogo.

## Texto de abertura (Luiz)

Aparece depois de **Começar**, um trecho por pausa. Fica em Project Settings > Game > Jam > `Intro Lines`.

> 18 de dezembro, 2080
>
> Você foi contratado por um cliente misterioso para recuperar um item dentro de um cofre.
>
> O cofre está em um quarto de hóspedes dentro do hotel Ocean View, descubra como abri-lo dentro de versões deste mesmo quarto ao longo do tempo.
>
> Ele sabe que você tem todo tempo do mundo...

## Pendente

| # | Pergunta | Provisório no protótipo | Custo de mudar |
|---|---|---|---|
| 1 | Quais são os puzzles e em que ordem? | Um puzzle de teste (fusível no painel) | Só configuração |
| 3 | O que há no cofre e como termina? | Tela de texto | Texto: pouco. Cena final: a definir |
| 9 | O que causou o colapso? | Indefinido | Só texto |
| 11 | Qual é o ano de cada época? E 2080 é qual delas? | A porta mostra "Cyberpunk", "Devastação" e "Recuperação" | Só texto, em `Period Names` |
| 12 | Qual é a senha do cofre e onde ela é descoberta? | 4071, em um documento de teste na Recuperação | Só configuração |

Dúvida de texto: em "todo tempo do mundo", o uso mais comum é "todo **o** tempo do mundo". Está como o Luiz enviou, até ele confirmar.

Para cada puzzle, o Luiz precisa informar: objeto e época, item exigido, pista exigida, o que ele libera e os textos de sucesso e falha.
