
# so_long

O **so_long** é um projeto da 42SP focado em **computação gráfica básica**, utilizando a biblioteca **MiniLibX**.
O objetivo é criar um pequeno jogo 2D onde o jogador deve coletar todos os itens do mapa e, após isso, alcançar a saída.

Este projeto introduz conceitos fundamentais de renderização, eventos e validação de mapas, mantendo o foco em código limpo e gerenciamento correto de recursos em C.

---

## 🎮 Descrição (Mandatory)

- O jogo é apresentado em **visão 2D**
- O jogador deve:
  - coletar todos os itens (`C`)
  - alcançar a saída (`E`) após coletar tudo
- O mapa é carregado a partir de um arquivo `.ber`
- O jogo **não é em tempo real**
- Cada movimento incrementa um contador exibido no terminal

---

## 🧠 Conceitos aprendidos

Durante o desenvolvimento deste projeto, trabalhei principalmente com:

- Uso da **MiniLibX**
- Gerenciamento de janelas e eventos
- Renderização de imagens (sprites / tiles)
- Leitura e validação de arquivos
- Parsing e validação de mapas
- Verificação de caminho válido (flood fill)
- Organização de projetos com múltiplos assets
- Gerenciamento rigoroso de memória
- Escrita de código conforme a **Norma da 42**

Esse projeto deixa claro que gráfico sem validação vira bug visual — ou *segfault elegante*.

---

## 🛠️ Compilação

O projeto contém um `Makefile` com as regras obrigatórias.

```bash
make
```
Isso irá gerar o executável:

-   `so_long`


----------

## ▶️ Como usar

O programa recebe um **mapa no formato `.ber`** como argumento:
```bash
`./so_long maps/mapa_exemplo.ber`
```
O jogo será aberto em uma nova janela.

----------

## 🎯 Controles (Mandatory)

-   `W` / `A` / `S` / `D` — movimentação

-   `ESC` — fecha a janela e encerra o programa corretamente

-   Clique no `X` da janela — encerra o programa corretamente


A cada movimento, o número de movimentos é exibido no terminal.

----------

## 🗺️ Mapas (Mandatory)

Os mapas seguem regras bem definidas:

-   Devem ser **retangulares**

-   Devem ser **cercados por paredes (`1`)**

-   Devem conter exatamente:

    -   1 jogador (`P`)

    -   1 saída (`E`)

    -   Pelo menos 1 coletável (`C`)

-   Caracteres válidos:

    -   `0` — espaço vazio

    -   `1` — parede

    -   `C` — coletável

    -   `E` — saída

    -   `P` — jogador


Exemplo de mapa válido:
```bash
111111
1P0C01
100001
1C0E01
111111
```

O programa valida:
-   formato do mapa
-   caracteres inválidos
-   quantidade de elementos obrigatórios
-   existência de um caminho válido para coletar todos os itens e alcançar a saída

Em caso de erro, o programa encerra corretamente e exibe:
```bash
Error
```

----------

## 🧪 Testes

O projeto inclui mapas de teste separados para facilitar a validação, como:

-   mapas válidos

-   mapas inválidos

-   casos limite (mapas mínimos, mapas sem caminho válido, etc.)


Esses mapas são usados apenas para testes e não fazem parte da execução normal do jogo.

----------

## ⭐ Parte Bônus (Opcional)

A parte bônus **só é avaliada se a parte obrigatória estiver perfeita**.

Possíveis bônus implementados incluem:

-   inimigos que encerram o jogo ao contato

-   animações de sprites

-   contador de movimentos exibido diretamente na janela


Esses recursos são isolados da parte obrigatória e não interferem na validação do mandatory.

----------

## 📁 Estrutura do projeto
```bash
.
├── Makefile
├── so_long.c
├── includes/
│   └── so_long.h
├── src/
├── maps/
│   ├── valid/
│   └── invalid/
├── textures/
├── mlx/
└── libft/
```

A separação entre código, mapas e assets facilita testes, manutenção e leitura do projeto.

----------

## 🧩 Observações finais

Este projeto faz parte da minha formação na **42SP** e está disponível aqui como parte do meu portfólio pessoal.

O foco foi entregar um projeto:

-   funcional
-   bem validado
-   organizado
-   e alinhado com os requisitos do enunciado

Não é um jogo complexo — mas é uma base sólida para projetos gráficos mais avançados.
