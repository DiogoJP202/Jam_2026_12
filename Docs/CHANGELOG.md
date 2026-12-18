# Changelog

## 0.5.0 (18/12/2026)

- Efeito PSX ajustável, luzes por época e HUD em resolução de saída.
- Menus, seletor e teclado com foco em ciano. Avisos com fundo escuro. Clique esquerdo também avança a abertura.
- Três ambiências e oito efeitos provisórios próprios. Sons e volumes em Project Settings > Game > Jam > Audio.
- Material base e script para configurar texturas de cor em lote.
- O quarto em blocos, o fusível, a senha e o desfecho continuam provisórios.

## 0.4.0 (18/12/2026)

Decisões do Luiz aplicadas.

**Adicionado**
- Texto de abertura depois de Começar.
- Teclado numérico no cofre, com mouse ou teclado.
- Escolha da época ao usar a porta, só entre as já conhecidas.
- Objetos que aparecem ou somem conforme o que foi feito em outra época.

**Alterado**
- O cofre existe nas três épocas.
- O item usado continua no inventário, marcado com um X.

**Corrigido**
- Um menu aberto sob o cursor parado não muda mais o botão em foco.

## 0.3.2 (18/12/2026)

**Corrigido**, a partir do playtest da 0.3.1
- Agachar agora abaixa a câmera.
- O jogador chega mais perto dos objetos: corpo mais fino e câmera centralizada.
- Interação só de perto: 1,5 m em vez de 2,5 m.

## 0.3.1 (18/12/2026)

**Alterado**
- Cama de casal (170 x 210 cm) no lugar da de solteiro, e criado-mudo 10 cm mais perto da janela, nas três épocas.

## 0.3.0 (18/12/2026)

**Alterado**
- Quarto refeito nas três épocas com a planta da equipe: janela, mesa com cofre, sofá, TV, balcão, bar, cama, criado-mudo e banheiro.
- Uma só porta de entrada, que leva à próxima época desbloqueada. O destino fixo continua disponível.

**Limitações conhecidas**
- As mesmas da 0.2.0.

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
