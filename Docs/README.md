# Jam Hubbers

Jogo curto (3 a 5 min) de investigação e puzzles em primeira pessoa, 3D com visual PSX. Um investigador precisa abrir o cofre de um quarto de hotel viajando entre três épocas do mesmo lugar.

Game Jam Hub São Paulo Games. Tema: **Futuro alternativo, o amanhã reimaginado por vocês**.
Entrega: **19/12/2026, 15h**. Build final validada até 14h30.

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

## Abrir o projeto

1. Unreal Engine **5.7.4**.
2. Abra `Jam_Hubbers.uproject`. O mapa inicial é `Content/Jam/Maps/L_Hotel_Persistent`.
3. Se pedir para recompilar módulos, é preciso ter o Visual Studio 2022 com C++. Sem ele, peça ao Diogo a pasta `Binaries` atualizada.
4. Play.

| Tecla | Ação |
|---|---|
| WASD, mouse | Andar, olhar |
| E | Interagir, fechar documento, jogar de novo no final |
| Scroll | Trocar item (ou documento, no diário) |
| Tab ou J | Abrir e fechar o diário |
| Ctrl ou C | Agachar |
| Esc ou P | Pausar, voltar (no editor, use P: o Esc encerra o Play) |

## Equipe

- **Diogo (Tonny):** programação, UI, integração de assets, builds e publicação no Google Drive.
- **Luiz:** game design, narrativa, puzzles, documentos e validação das interações.
- **Felipe e Thiago:** assets 3D e ambientes. Enviam os arquivos ao Diogo, conforme [ASSETS.md](ASSETS.md). Felipe pode cuidar de música e áudio, se houver tempo.
