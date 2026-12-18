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

## 3. Gerar a build

Para comparar desempenho, acrescente `-ExecCmds="csvprofile frames=3000"` ao JamSmoke em 1280×720. Em `Saved/Profiling/CSV`, descarte os 300 primeiros quadros. Referência v0.4.0 em 18/12, RTX A2000, editor em -game, 7/7 e JamSmoke aprovados. Média de 97,66 FPS, mediana de FrameTime 9,75 ms e GPUTime 9,22 ms. Meta com o mesmo quarto e percurso de até 10,73 ms de mediana e pelo menos 60 FPS.

```powershell
.\Tools\build.ps1 -Version 0.5.0
```

- Sai em `Builds\JamHubbers_v<versão>_<data>_dev`, com um `.zip` ao lado.
- A final usa `-Shipping`: sem log, sem console e sem `-JamSmoke`. Teste antes a versão Development do mesmo conteúdo.
- Antes, coloque o mesmo número em `ProjectVersion`, no `Config/DefaultGame.ini`.
- Versões: `0.x` para playtest, `1.0.0` para a entrega.
- Se falhar, abra o `.log` ao lado da pasta e procure por `Error:`.

## 4. Roteiro manual, fora do editor

Última rodada: Diogo, v0.3.2, 18/12. O que é novo na v0.4.0 está desmarcado.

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
