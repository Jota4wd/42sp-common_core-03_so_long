# so_long

O **so_long** é um projeto da 42SP focado em **computação gráfica básica 2D** com a biblioteca **MiniLibX**.
O objetivo é controlar o personagem em um mapa `.ber`, coletar todos os itens (`C`) e alcançar a saída (`E`).

---

## Compilação

Pré-requisitos no Linux (Debian/Ubuntu): compilador C (`cc`), `make` e pacotes de desenvolvimento X11 (`libx11-dev` e `libxext-dev`).

```bash
make        # gera o executável so_long (parte obrigatória)
make bonus  # gera o executável so_long_bonus (parte bônus)
```

Regras disponíveis no `Makefile`: `all`, `bonus`, `clean`, `fclean`, `re`.

---

## Como usar

```bash
./so_long map_valido.ber
./so_long_bonus map_valido_bonus.ber
```

---

## Controles

- **Mandatory:** `W`, `A`, `S`, `D` para mover; `ESC` ou clique no `X` da janela para sair.
- **Bônus:** `W`, `A`, `S`, `D` ou **setas direcionais** para mover; `ESC` ou clique no `X` da janela para sair.

A cada movimento válido, o total de movimentos é exibido no terminal (e também na janela no modo bônus).

---

## Regras dos mapas (`.ber`)

- Deve ser **retangular** e totalmente cercado por paredes (`1`).
- Não deve conter linhas vazias.
- Deve conter exatamente `1` jogador (`P`), `1` saída (`E`) e pelo menos `1` coletável (`C`).
- Deve haver um caminho válido até todos os coletáveis e até a saída.
- Caracteres permitidos:
  - `0` — espaço vazio
  - `1` — parede
  - `C` — coletável
  - `E` — saída
  - `P` — posição inicial do jogador
  - `X` — inimigo (apenas no modo bônus)

Em caso de mapa ou argumento inválido, o programa encerra retornando `Error` seguido da descrição do problema.

---

## Parte Bônus

- Inimigos em patrulha (`X`) que encerram o jogo ao tocar no jogador.
- Animação de sprites do jogador.
- Contador de movimentos e coletáveis exibido diretamente na janela.

---

## Estrutura do projeto

```text
.
├── Makefile
├── includes/
├── srcs/
├── srcs_bonus/
├── textures/
├── minilibx/
├── libft/
└── map*.ber
```
