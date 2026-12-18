# Decisões técnicas

Decisões de game design pendentes ficam em [GAME_DESIGN.md](GAME_DESIGN.md).

| # | Decisão | Por quê | Alternativas descartadas |
|---|---|---|---|
| 1 | Lógica em C++, conteúdo em Blueprint e Data Assets | Compila e testa por linha de comando, sem montar grafos à mão | Só Blueprint: cada sistema viraria trabalho manual no editor |
| 2 | Level Streaming com três sublevels sempre carregados | Um arquivo por época, sem tela de carregamento, jogador e progresso não saem do lugar | Troca de mapas: carregamento e estado a reconstruir. Data Layers: exige World Partition. Tudo em um mapa: arte misturada |
| 3 | Progresso como Gameplay Tags | Lista no editor, sem erro de digitação, sem motor de quests | Enum ou strings soltas |
| 4 | Objetos leem o estado no `BeginPlay` | O streaming reexecuta `BeginPlay`; guardar no ator seria frágil | Estado só no ator |
| 5 | Template intacto, com classes filhas em `Content/Jam` | Dá para voltar ao original a qualquer momento | Editar os Blueprints do template |
| 6 | HUD montado em C++, substituível por Widget Blueprint | Funciona já; o visual definitivo ainda está em aberto | Esperar a UI final |
| 7 | **Virtual Shadow Maps desligadas** | Com elas, a GPU travou no início do jogo em 2 de 2 execuções (page fault em `VirtualShadowMapProjection`, RTX A2000, driver 596.71). Desligadas, não travou mais | Trocar o driver: PC da escola, e o problema poderia voltar no PC da banca |
| 8 | Ray Tracing desligado | Desnecessário para o visual PSX; mudar depois recompilaria os shaders | Manter ligado |
| 9 | Lumen mantido por enquanto | Boa luz sem bake. Reavaliar se a build ficar lenta em PC mais fraco | Desligar sem medir |
| 10 | Só o Diogo edita o projeto; a equipe envia arquivos a ele | Escolha do Diogo. Evita conflito em arquivos binários e dispensa a equipe de instalar a Unreal | Diversion: o plano da conta não permitia commits |
| 11 | Pulo desligado | O jogo é de exploração em um quarto; evita sair do cenário. Confirmado pelo Luiz | Manter; é só uma opção |
| 12 | Commits locais por etapa e remoto `origin` no GitHub | O Git LFS guarda mapas e assets. O push depende de pedido do Diogo. A cópia externa segue o roteiro de [TESTING.md](TESTING.md). | Publicação automática |
| 13 | Uma época altera outra por fatos, com o componente `Fact Visibility` | Qualquer ator reage sem código novo, e o progresso já é global | Lógica específica em cada puzzle |
| 14 | O objeto pede a tela (`OpenScreen`) e o controller a abre | Porta e cofre não conhecem a UI, e a tela pode ser trocada | Cada objeto criar o próprio widget |
| 15 | Conteúdo de teste criado por script Python | Repetível e revisável em texto | Montar à mão no editor |
| 16 | Grade PSX no volume `PSX_Global` do mapa persistente, após tonemapping | HUD nítida e um único efeito para as épocas. Em `Materials/PSX/MI_JamPSX`, Rows 240, Levels 32 e Dither 0,65. O teste a 720p mediu 9,77 ms contra 9,79 ms em 360 linhas. Escolhemos 240 pelo pixel mais visível. Peso zero no material desliga a grade. | Reduzir resolução interna depende do upscaler. Deformar vértices pode abrir frestas. |
| 17 | Sons opcionais em JamSettings e reprodução no controller | Os sons podem ser substituídos por configuração e o ciclo do mapa encerra o ambiente. | Um componente por objeto repetiria sons ao voltar à época. |
