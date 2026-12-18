# Testes, build e entrega

Os comandos rodam no PowerShell, na pasta do projeto, com o **Unreal Editor fechado**.

## 1. Regras dos sistemas (cerca de 15 s)

São sete: inventário, progresso, documentos, puzzle, épocas, cofre com senha e visibilidade por fato. Os testes estão em `Source/Jam_Hubbers/Testing/JamTests.cpp`. Com o editor aberto: Tools > Session Frontend > Automation, filtro `Jam`.

```powershell
& "C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\Jam_Hubbers.uproject" /Engine/Maps/Entry -ExecCmds="Automation RunTests Jam.;Quit" -unattended -nullrhi -abslog="$PWD\Saved\Logs\JamTests.log"
```

```powershell
Select-String Saved\Logs\JamTests.log -Pattern "Test Completed"
```

## 2. Vertical slice automática (cerca de 30 s)

O jogo se joga sozinho: passa pelo menu, pela abertura e pela pausa, confere Tab, Ctrl e W, mede a altura da câmera ao agachar e o alcance da interação, mira em cada objeto, aperta E, escolhe épocas, erra e acerta a senha, abre o cofre, reinicia, volta ao menu e sai. Passa se o log tiver `JAMSMOKE RESULT: PASS`. As imagens ficam em `Saved/JamSmoke`. Não mexa no teclado **nem no mouse** durante o teste.

```powershell
& "C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\Jam_Hubbers.uproject" -game -JamSmoke -windowed -ResX=1280 -ResY=720 -abslog="$PWD\Saved\Logs\JamSmoke.log"
```

Se ele terminar sem nenhuma linha `RESULT`, rode de novo antes de procurar defeito: mexer no mouse ou no teclado interrompe o teste.

Para testar a build, abra o `Jam_Hubbers.exe` com `-JamSmoke -windowed -ResX=1280 -ResY=720`.

Ele procura as Actor Tags `Slice.*` do conteúdo de teste. Quando os puzzles definitivos entrarem, atualize a lista `Steps` em `JamSmokeTest.cpp`.

### Desempenho

Para comparar desempenho, acrescente `-ExecCmds="csvprofile frames=3000"` ao JamSmoke em 1280×720. Em `Saved/Profiling/CSV`, descarte os 300 primeiros quadros. Referência v0.4.0 em 18/12, RTX A2000, editor em -game, 7/7 e JamSmoke aprovados. Média de 97,66 FPS, mediana de FrameTime 9,75 ms e GPUTime 9,22 ms. Meta com o mesmo quarto e percurso de até 10,73 ms de mediana e pelo menos 60 FPS.

### Resultado da v0.5.0 em 18/12

Compilação, 7/7 regras e JamSmoke aprovados em `-game` e no pacote Development 720p. A interface também passou em 1080p no `-game`. No mesmo ensaio de 720p, média de 99 FPS, mediana de 9,93 ms por quadro (+1,8%), p95 de 10,77 ms e mediana de GPU 9,41 ms. A amostra cobre os primeiros 3.000 quadros com descarte dos 300 iniciais.

Com os campos de som vazios, a partida terminou normalmente. A troca de Confirm por Focus via configuração foi confirmada no log e revertida. No executável, `-LogCmds="LogJam Verbose"` registrou os 11 sons, incluindo uma coleta, um puzzle, um cofre e quatro viagens. Falta a escuta humana. O teste de arte repetiu o preparo de uma textura em cópia temporária, conferiu material, tag e bloqueio de Pawn e Visibility. FBX finais pendentes.

## 3. Gerar a build

```powershell
.\Tools\build.ps1 -Version 0.5.0
```

- Sai em `Builds\JamHubbers_v<versão>_<data>_dev`, com um `.zip` ao lado.
- A final usa `-Shipping`: sem log, sem console e sem `-JamSmoke`. Teste antes a versão Development do mesmo conteúdo.
- Antes, coloque o mesmo número em `ProjectVersion`, no `Config/DefaultGame.ini`.
- Versões: `0.x` para playtest, `1.0.0` para a entrega.
- Se falhar, abra o `.log` ao lado da pasta e procure por `Error:`.

## 4. Roteiro manual, fora do editor

Última rodada humana registrada por Diogo na v0.3.2. Para a v0.5.0, reservar de 3 a 5 minutos.

- [ ] Começar com o mouse. Avançar por clique e E. Pausar e retomar com teclado e mouse. Conferir foco com o cursor parado.
- [ ] Tentar a porta antes da nota. Ler a nota, visitar a Devastação, coletar o fusível e voltar. Ouvir os ambientes e conferir se há estalos ou sons sobrepostos.
- [ ] Resolver o painel. Conferir o X, viajar à Recuperação e ler o código. Alternar documentos com a roda e conferir a leitura sobre fundos claros e escuros.
- [ ] Tentar senha incorreta, apagar um dígito e usar mouse e teclado para abrir o cofre. Reiniciar e conferir o inventário, diário e ambiente inicial.

### Histórico de playtest

- [x] Abre com dois cliques, sem erro, de preferência em **outro PC**.
- [x] Andar, olhar, agachar e colidir parecem corretos. Não dá para sair do quarto.
  - Obs. v0.3.1: não ficava mais baixo ao agachar, só mais lento. **Corrigido na v0.3.2:** a câmera desce de 165 para 75 cm.
  - Obs. v0.3.1: colisão grande demais, sem encostar nos objetos. **Corrigido na v0.3.2:** a câmera agora para a 25 cm do objeto (antes, 47 cm).
- [x] Cofre, painel e porta bloqueados mostram a mensagem de falha.
- [ ] Nota, porta para a Devastação, fusível, porta para o Cyberpunk, painel, porta para a Recuperação, documento com a senha, cofre, tela final.
- [ ] Abertura, escolha de época e teclado do cofre funcionam com o mouse.
- [ ] O fusível usado continua no canto da tela, com um X.
- [x] Só dá para interagir de perto.
  - Obs. v0.3.1: interagia de muito longe. **Corrigido na v0.3.2:** alcance de 1,5 m, antes 2,5 m.
- [ ] Scroll troca entre dois ou mais itens e entre documentos no diário.
  - Obs.: já há dois documentos no diário na v0.4.0. Ainda há só um item; a troca de itens é coberta pelo teste de regras.
- [x] Viajar rápido e apertar E várias vezes na porta não trava.
- [x] Jogar de novo começa do zero.
- [x] Menu e pausa funcionam com o **mouse**. Ao voltar ao jogo, o cursor some e a câmera responde.
- [ ] Alguém que nunca viu o jogo termina sem ajuda. Anote o tempo e onde travou.
  - Obs.: só mais perto da versão final.

## 5. Entregar para a equipe

1. Registre a versão no [CHANGELOG.md](CHANGELOG.md).
2. Suba o `.zip` na pasta de builds do Google Drive. É manual: nada é publicado automaticamente.
3. Avise a equipe com a versão e o que testar.

**Entrega final:** conteúdo congelado às 13h30, build Shipping testada até 14h30, envio antes das 15h. Guarde a última build boa até o fim.

## 6. Cópia de segurança

O projeto está só neste PC, que é compartilhado. A cada versão, com o editor fechado, copie para o Google Drive ou um pen drive: `Binaries`, `Config`, `Content`, `Docs`, `Source`, `Tools`, `Jam_Hubbers.uproject`, `AGENTS.md`, `CLAUDE.md` e `.mcp.json`. Inclua a pasta oculta `.git`: sem ela, o histórico de versões se perde. Não copie `Builds`, `Intermediate`, `Saved` nem `DerivedDataCache`: são grandes e podem ser gerados de novo.
