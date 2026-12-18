# Jam Hubbers

Jogo curto (3 a 5 min) de investigação e puzzles em primeira pessoa, 3D com visual PSX. Um investigador precisa abrir o cofre de um quarto de hotel viajando entre três épocas do mesmo lugar.

Game Jam Hub São Paulo Games. Tema: **Futuro alternativo, o amanhã reimaginado por vocês**.
Entrega: **19/12/2026, 15h**. Build final validada até 14h30.

**Situação (v0.5.0, 18/12):** quarto em blocos, puzzle de teste, visual PSX, interface revista e áudio provisório. Faltam os puzzles e textos do Luiz, a arte da equipe e o playtest humano. Detalhes em [TASKS.md](TASKS.md).

## Onde está cada assunto

| Quero saber... | Documento |
|---|---|
| O que é o jogo e o que falta decidir | [GAME_DESIGN.md](GAME_DESIGN.md) |
| Planta do quarto com medidas | [LEVEL_LAYOUT.md](LEVEL_LAYOUT.md) |
| Como entregar e importar modelos, texturas e áudio | [ASSETS.md](ASSETS.md) |
| Como criar item, documento, puzzle ou porta | [GAMEPLAY_SYSTEMS.md](GAMEPLAY_SYSTEMS.md) |
| Como o código está organizado | [TECHNICAL_ARCHITECTURE.md](TECHNICAL_ARCHITECTURE.md) |
| Por que foi feito assim | [DECISIONS.md](DECISIONS.md) |
| O que fazer agora | [TASKS.md](TASKS.md) |
| Como testar, gerar e entregar builds | [TESTING.md](TESTING.md) |
| O que mudou em cada versão | [CHANGELOG.md](CHANGELOG.md) |
| Regras e comandos para o agente de IA (Codex) | [AGENTS.md](../AGENTS.md) |

## Abrir o projeto

1. Unreal Engine **5.7.4**.
2. Abra `Jam_Hubbers.uproject`. O mapa inicial é `Content/Jam/Maps/L_Hotel_Persistent`.
3. Se pedir para recompilar módulos, é preciso ter o Visual Studio 2022 com C++. Sem ele, peça ao Diogo a pasta `Binaries` atualizada.
4. Play.

| Tecla | Ação |
|---|---|
| WASD, mouse | Andar, olhar |
| E | Interagir, avançar a abertura, fechar documento, jogar de novo no final |
| Clique esquerdo | Avançar o texto durante a abertura |
| Scroll | Trocar item (ou documento, no diário) |
| Tab ou J | Abrir e fechar o diário |
| Ctrl ou C | Agachar |
| Esc ou P | Pausar, voltar, pular a abertura (no editor, use P: o Esc encerra o Play) |
| Mouse, ou setas e Enter | Escolher nos menus, na porta e no teclado do cofre |
| 0 a 9, Backspace | Digitar e apagar a senha do cofre |

## Testar uma build e enviar arte

No Windows, baixe o ZIP da build que o Diogo compartilhar no Drive, extraia a pasta inteira e abra `Windows/Jam_Hubbers.exe`. O playtest usa a build empacotada. Git, Git LFS e Unreal Editor são dispensáveis nessa etapa. Se o Windows apontar falta de componentes, rode o instalador em `Windows/Engine/Extras/Redist/en-us`, quando incluído no pacote.

Jogue até o cofre. Envie ao Diogo a versão testada, o que aconteceu e como repetir o problema. Uma captura ajuda a identificar a época e o objeto. O roteiro completo fica em [TESTING.md](TESTING.md).

Envie cada modelo em FBX, as texturas em PNG separado e o áudio em WAV pelo canal combinado com o Diogo. Use os nomes por época, as medidas em centímetros e o pivô de [ASSETS.md](ASSETS.md). Nas revisões, mantenha o nome do arquivo. O Diogo importa e testa as peças no projeto.

## Equipe

- **Diogo (Tonny):** programação, UI, integração de assets, builds e publicação no Google Drive.
- **Luiz:** game design, narrativa, puzzles, documentos e validação das interações.
- **Felipe e Thiago:** assets 3D e ambientes. Enviam os arquivos ao Diogo, conforme [ASSETS.md](ASSETS.md). Felipe pode cuidar de música e áudio, se houver tempo.
