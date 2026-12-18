# Changelog

## 0.2.0 (18/12/2026)

**Adicionado**
- Menu inicial, com o quarto ao fundo, e pausa (Esc ou P) com continuar, reiniciar, menu principal e sair.
- Esc na tela final volta ao menu.
- O teste automático agora percorre os menus.

**Limitações conhecidas**
- Sem áudio, opções ou save.
- Uso do mouse ainda não testado por uma pessoa. Testada só no PC de desenvolvimento.

## 0.1.0 (18/12/2026)

Primeira build jogável de ponta a ponta, só com placeholders.

**Adicionado**
- Módulo C++ com progressão, inventário, diário, linha do tempo, interação, puzzles, cofre e HUD.
- Mapa `L_Hotel_Persistent` com três épocas de teste e um puzzle provisório (fusível no painel).
- Testes automáticos de regras e da slice completa (`-JamSmoke`), script de build e documentação.

**Alterado**
- Mapa inicial e GameMode do projeto agora são os de `Content/Jam`.
- Ray Tracing e Virtual Shadow Maps desligados; as segundas travavam a GPU.

**Limitações conhecidas**
- Sem menu, pausa, áudio ou save. Para sair: Alt+F4.
- Scroll e mouse ainda não foram testados por uma pessoa.
- Testada só no PC de desenvolvimento.
