# Arquitetura

Lógica em C++ (`Source/Jam_Hubbers`), conteúdo em Data Assets e Blueprints (`Content/Jam`). O template First Person continua intacto e fornece câmera e movimento. As justificativas estão em [DECISIONS.md](DECISIONS.md).

## Dependências

```
UI (JamHUDWidget) ──> JamPlayerController ──> InteractionComponent ──> interface JamInteractable
        │                      │                                              ▲
        │                      │                     PuzzleInteractable e filhos (objetos do mapa)
        ▼                      ▼                                              │
   Inventory      Journal      Timeline   <───────────────────────────────────┘
        └────────────┴────────────┴──> Progress (fonte de verdade)
```

Os subsistemas não conhecem a UI nem os objetos do mapa: eles emitem eventos.

## Responsabilidades

| Classe | Faz | Eventos |
|---|---|---|
| `ProgressSubsystem` | Guarda os fatos, avalia condições, reinicia a partida | `OnFactAdded`, `OnRunReset` |
| `InventorySubsystem` | Itens, seleção, itens usados | `OnInventoryChanged` |
| `JournalSubsystem` | Documentos encontrados, pedido de leitura | `OnDocumentOpened` |
| `TimelineSubsystem` | Época atual, desbloqueio, fade, troca de sublevel | `OnTransitionStarted`, `OnPeriodChanged`, `OnTransitionFinished` |
| `InteractionComponent` | Line trace por timer, foco e execução | `OnFocusChanged`, `OnFeedback` |
| `PuzzleInteractable` | Condição, item, fatos, estado resolvido | `OnSolved`, `OnFailed` (Blueprint) |
| `ItemPickup`, `DocumentPickup`, `TimeDoor`, `SafeInteractable` | Especializam só a ação (`JamObjects`) | os do pai |
| `JamPlayerController` | Input, tela atual, bloqueio de controle, HUD | `OnScreenChanged` |
| `JamHUDWidget` | Apresentação provisória | nenhum |
| `FactVisibilityComponent` | Mostra ou esconde o ator conforme os fatos | nenhum |
| `JamMenuWidget`, `JamTravelWidget`, `JamKeypadWidget` | Telas com botões, filhas de `JamButtonWidget`; chamam o `JamPlayerController` | nenhum |
| `JamSettings` | Nome do jogo, abertura, épocas, sublevels e tempos (`DefaultGame.ini`) | nenhum |
| `JamTests`, `JamSmokeTest` | Testes de regras e o jogo que se joga sozinho (`-JamSmoke`) | nenhum |

## Fluxos

**Interação:** E, `TryInteract`, `Interact` no objeto, verifica item e condição, executa a ação da subclasse, grava os fatos, devolve a mensagem para a UI.

**Cofre:** cumprida a condição, `Interact` devolve `OpenScreen = Keypad`. O teclado envia a senha ao `JamPlayerController`, que chama `SubmitCode` no cofre. Senha certa segue o caminho normal de um puzzle resolvido.

**Viagem:** `TimeDoor` devolve `OpenScreen = Travel`, e a escolha do jogador vira um pedido ao `TimelineSubsystem`. Com destino fixo, a porta pede direto. Ele recusa se a época estiver bloqueada ou se já houver viagem. Escurece, troca a visibilidade dos sublevels, espera ficarem visíveis, segura `HoldSeconds`, clareia. O controle fica bloqueado durante todo o processo.

**Estado entre épocas:** os sublevels ficam sempre carregados, mas o `BeginPlay` dos atores **roda de novo** cada vez que a época volta a ser visível. Por isso, cada objeto consulta o `ProgressSubsystem` no `BeginPlay`. Um Blueprint novo que guarde estado deve fazer o mesmo.

**Abertura:** `StartRun` mostra os trechos de `IntroLines`, um por pausa, e depois libera o jogo.

**Telas:** `EJamScreen` no `JamPlayerController` define o que aparece e o que cada tecla faz. O menu inicial é uma tela sobre o próprio quarto, sem mapa separado. Um objeto que precisa de uma tela (porta, cofre) devolve `OpenScreen` no resultado da interação, sem conhecer a UI.

**Reinício:** `RestartRun` e `ReturnToMainMenu` limpam o progresso (inventário e diário escutam `OnRunReset`) e recarregam o mapa. O primeiro usa a opção de URL `SkipMenu` para ir direto ao jogo, sem menu nem abertura.

## Áudio

Em Project Settings > Game > Jam > Audio, `Ambience` escolhe um loop por época e `Sounds` associa cada ação a um som. Há volumes de ambiente, efeitos e interface. Campo vazio fica em silêncio. Importe WAVs em `Content/Jam/Audio` para entrarem no pacote e ligue `Looping` nas ambiências. Os 11 sons da v0.5.0 são sínteses provisórias próprias.

O controller reduz o ambiente ao iniciar a viagem e troca o loop em `OnPeriodChanged`. A interação informa `SuccessSound`. Abrir seletor ou teclado é neutro. Senha errada toca `Invalid` no envio. Restaurar objetos e alternar itens não repete o som de coleta.

## Cuidados

- Época nova ou sublevel renomeado: atualize `JamSettings`, a janela Levels do mapa persistente e `MapsToCook` em `DefaultGame.ini`.
- Mudança em `.h` exige fechar o editor e compilar. Mudança só em `.cpp` pode usar Live Coding (Ctrl+Alt+F11).
- Não religue `r.Shadow.Virtual.Enable`: travou a GPU neste PC (ver DECISIONS).
- Não há save em disco: fechar o jogo perde a partida.
