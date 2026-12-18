# Instruções para o agente

Você assume um projeto em andamento. Leia este arquivo inteiro e depois [Docs/TASKS.md](Docs/TASKS.md), que diz o que falta. Converse e documente em **português (pt-BR)**.

## O projeto

Jogo curto de investigação e puzzles em primeira pessoa, visual PSX, feito em **Unreal Engine 5.7.4** para uma game jam de dois dias. O jogador abre o cofre de um quarto de hotel viajando entre três épocas do mesmo quarto.

**Entrega: 19/12/2026, 15h.** Conteúdo congela às 13h30; build final validada até 14h30.

**Situação em 18/12 (v0.4.0):** todos os sistemas funcionam de ponta a ponta com blocos no lugar da arte e um puzzle de teste. Faltam os puzzles do Luiz, a arte do Felipe e do Thiago, áudio e visual PSX.

**Equipe:** Diogo (Tonny) programa e é o único que abre o projeto; é com ele que você fala. Luiz decide design, narrativa e puzzles. Felipe e Thiago fazem a arte 3D e enviam os arquivos ao Diogo.

## Regras do Diogo

- **Design é do Luiz.** Não invente puzzles, textos, finais nem respostas para o que está em "Pendente" no [GAME_DESIGN.md](Docs/GAME_DESIGN.md). Se precisar de um valor para testar, marque como provisório.
- **Simples primeiro.** Nada de save, multiplayer, sistema de quests ou abstração para uso futuro. Evite Event Tick, hard references e casts repetidos.
- Puzzle novo entra por configuração, não por código específico.
- **Não declare nada pronto sem testar.** O que só compilou é "compilado, não testado".
- **Nunca faça push, crie repositório remoto nem publique arquivos** sem o Diogo pedir. Builds vão para o Google Drive pela mão dele.
- **Não use Diversion** (`dv`). Foi abandonado. A pasta `.diversion/` e o `.dvignore` são sobras: ignore-os. Se este arquivo voltar a falar em Diversion, foi regerado pela ferramenta: restaure-o pelo git.
- Não feche o Unreal Editor do Diogo. Se ele estiver aberto e você precisar dele fechado, peça.
- Não altere `Content/FirstPerson` nem outros assets do template. O conteúdo do jogo fica em `Content/Jam`.
- Não edite `.uasset` e `.umap` como arquivo. Use o editor ou o Python do editor.
- Decisões seguras e reversíveis: tome e informe. Pergunte só o que muda o rumo.
- Para trabalho manual no editor, dê ao Diogo instruções curtas e exatas, com nomes de menus e campos.

## Documentos

| Assunto | Arquivo |
|---|---|
| Design confirmado e pendente | [Docs/GAME_DESIGN.md](Docs/GAME_DESIGN.md) |
| Tarefas e prazos | [Docs/TASKS.md](Docs/TASKS.md) |
| Classes, fluxos e cuidados | [Docs/TECHNICAL_ARCHITECTURE.md](Docs/TECHNICAL_ARCHITECTURE.md) |
| Criar item, documento, puzzle, porta e cofre | [Docs/GAMEPLAY_SYSTEMS.md](Docs/GAMEPLAY_SYSTEMS.md) |
| Medidas e coordenadas do quarto | [Docs/LEVEL_LAYOUT.md](Docs/LEVEL_LAYOUT.md) |
| Receber e importar arte | [Docs/ASSETS.md](Docs/ASSETS.md) |
| Testar, gerar build e entregar | [Docs/TESTING.md](Docs/TESTING.md) |
| Motivo das decisões técnicas | [Docs/DECISIONS.md](Docs/DECISIONS.md) |
| Histórico de versões | [Docs/CHANGELOG.md](Docs/CHANGELOG.md) |

Mudou o comportamento? Atualize o documento correspondente na mesma tarefa. Mantenha os textos curtos: a equipe toda lê. Em `TASKS.md` e `TESTING.md`, **não desfaça marcações do Diogo**.

## Onde está o quê

| Caminho | Conteúdo |
|---|---|
| `Source/Jam_Hubbers/Systems` | Subsistemas: progresso, inventário, diário, linha do tempo |
| `Source/Jam_Hubbers/Interaction` | Interação, puzzle, item, documento, porta, cofre, visibilidade por fato |
| `Source/Jam_Hubbers/Player` | `JamPlayerController`: input, telas e fluxo da partida |
| `Source/Jam_Hubbers/UI` | HUD, menus, escolha de época e teclado do cofre |
| `Source/Jam_Hubbers/Testing` | Testes de regras e o jogo que se joga sozinho |
| `Content/Jam` | Mapas, Blueprints, Data Assets, input e materiais de teste |
| `Config/DefaultGame.ini` | Versão, texto de abertura, nomes das épocas, mapas do pacote |
| `Config/DefaultGameplayTags.ini` | Fatos do conteúdo |
| `Tools/build.ps1` | Gera a build e o `.zip` |
| `Tools/create_test_slice.py` | Como o conteúdo de teste foi criado. Recusa rodar se os mapas existirem |
| `Tools/unreal_mcp/server.py` | Servidor MCP que conversa com o editor aberto |

## Comandos

PowerShell 5.1, na raiz do projeto. `&&` não funciona nele. Compilar, testar e empacotar exigem o **editor fechado**.

**Compilar:**

```powershell
& "C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\Build.bat" Jam_HubbersEditor Win64 Development -Project="$PWD\Jam_Hubbers.uproject" -WaitMutex
```

**Testar e empacotar:** comandos em [Docs/TESTING.md](Docs/TESTING.md). Antes de entregar uma versão: compile, rode os testes de regras, rode a slice automática, gere a build e rode a slice de novo no `.exe` gerado.

**Rodar Python no editor, sem abrir a janela:**

```powershell
& "C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "$PWD\Jam_Hubbers.uproject" /Engine/Maps/Entry -ExecutePythonScript="CAMINHO_DO_SCRIPT.py" -unattended -nosplash -nop4 -abslog="$PWD\Saved\Logs\JamContent.log"
```

Leia o resultado no log, filtrando por `LogPython`. Para aproveitar as funções de `create_test_slice.py` (`interactive`, `safe`, `door`, `visible_when`, `tags`, `box`) sem recriar o conteúdo:

```python
ns = {"__name__": "jam_layout"}  # diferente de __main__, para main() nao rodar
exec(compile(open(path, encoding="utf-8").read(), path, "exec"), ns)
```

**Git:** não está no PATH. Use o do GitHub Desktop:

```powershell
$git = (Get-ChildItem "$env:LOCALAPPDATA\GitHubDesktop\app-*\resources\app\git\cmd\git.exe" | Select-Object -Last 1).FullName; & $git status
```

Repositório na branch `main`, com o remoto `origin` em `https://github.com/DiogoJP202/Jam_2026_12.git`. As regras do Git LFS para `.uasset` e `.umap` ficam em `.gitattributes`. Em cada clone, instale o Git LFS e rode `git lfs install --local`. Os arquivos ignorados neste PC estão em `.git/info/exclude`. Faça um commit local a cada etapa validada, com mensagem em português. Faça push somente se o Diogo pedir.

## Falar com o editor aberto (opcional)

O servidor em `Tools/unreal_mcp/server.py` oferece `unreal_status`, `execute_python`, `list_actors`, `list_assets` e `read_log`. O `.mcp.json` da raiz serve ao Claude Code. No Codex, o Diogo acrescenta em `~/.codex/config.toml` e reinicia o Codex:

```toml
[mcp_servers.unreal]
command = 'C:\Program Files\Epic Games\UE_5.7\Engine\Binaries\ThirdParty\Python3\Win64\python.exe'
args = ['C:\Users\Aluno\Documents\Hubbers_Jam02\Jam_Hubbers\Tools\unreal_mcp\server.py']
```

O servidor foi testado fora do Claude; a ligação com o Codex, ainda não. Sem ele, tudo funciona pelos comandos acima.

A Unreal e o compilador gravam fora da pasta do projeto. Se um comando falhar por permissão no sandbox do Codex, peça aprovação em vez de contornar.

## Armadilhas já encontradas

- **Não ligue `r.Shadow.Virtual.Enable`.** Travou a GPU neste PC em 2 de 2 execuções.
- **Não use `-nullrhi` em script que crie ou altere materiais:** o editor fecha com erro. Nos testes de regras, pode usar.
- O `BeginPlay` dos atores de uma época **roda de novo** a cada viagem. Estado fica no `ProgressSubsystem`, nunca só no ator.
- O cofre existe nos três sublevels. Trocou senha, condição ou modelo? Troque nos três.
- Mudança em `.h` exige fechar o editor e compilar.
- A slice automática usa janela, teclado e mouse reais: ninguém pode mexer no PC por cerca de 30 s. Se ela parar sem `RESULT`, rode de novo antes de procurar defeito.
- A slice procura as Actor Tags `Slice.*`. Ao trocar os puzzles de teste, siga "Trocar o conteúdo de teste" em [Docs/GAMEPLAY_SYSTEMS.md](Docs/GAMEPLAY_SYSTEMS.md).
- O PC é compartilhado e o projeto só existe nele. A cada versão, lembre o Diogo da cópia externa.
