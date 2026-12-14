# Estrutura de Dados - Terceira nota - Implementação de A*

Társis Lima Gomes da Silva

20250019910

Implementação do algoritmo A* para encontrar o menor caminho entre dois pontos
numa grade com obstáculos. O programa lê o mapa, a posição inicial e a final, e
imprime o comprimento do caminho, o mapa desenhado com o caminho marcado, e
quantas posições o algoritmo explorou.

Vídeo: https://drive.google.com/file/d/1L0A9i8fI6IILAT_3YiqHu5HYrl5yvh9l/

## Compilar

```
gcc -Wall -Wextra -std=c11 -o aestrela main.c aestrela.c
```

## Executar

Há duas formas de rodar:

### Com arquivo de entrada, para evitar erros de digitação

Salve as dimensões, o mapa e as coordenadas, respectivamente, num arquivo `.txt` e rode:

```
./aestrela < mapa.txt
```

### Digitando pelo terminal

Rode `./aestrela` e o programa vai pedir cada informação:

```
Largura e altura: 5 5
Mapa ('#' parede, '.' livre):
.....
.###.
.....
.###.
.....
Inicio (x y): 0 0
Fim (x y): 4 4
```

## Formato da entrada

Na ordem:

1. `L C` — largura e altura do mapa (dois inteiros).
2. `C` linhas, cada uma com `L` caracteres:
   - `#` = parede
   - `.` = livre
3. `x y` — posição inicial (coluna, linha). Contando de 0.
4. `x y` — posição final.

O mapa precisa caber em 100×100. Início e fim precisam estar em células livres.

## Exemplo

Rodando `./aestrela` e inserindo as informações uma por uma:

```
Largura e altura: 5 5
Mapa ('#' parede, '.' livre):
.....
.###.
.....
.###.
.....
Inicio (x y): 0 0
Fim (x y): 4 4
```

Ou com o arquivo `mapa.txt`:

```
5 5
.....
.###.
.....
.###.
.....
0 0
4 4
```

E rodando `./aestrela < mapa.txt`,

A saída é a mesma:

```
Comprimento do menor caminho: 8
Posicoes exploradas: 19
A****
.###*
....*
.###*
....B
```

O comprimento é 8, que é a distância de Manhattan entre `(0,0)` e `(4,4)`
(`|4-0| + |4-0| = 8`). Existem dois caminhos ótimos — descer pela coluna 0 ou
subir pela coluna 4 — e o programa pode escolher qualquer um dos dois,
dependendo do desempate na fila de prioridade. Ambos têm comprimento 8 e não
atravessam parede. O número de posições exploradas também pode variar por causa
desse desempate.

## Organização do código

- `aestrela.h` — tipos (`Ponto`, `Mapa`, `Resultado`), protótipos da fila de
  prioridade e da função principal.
- `aestrela.c` — fila de prioridade (vetor ordenado), heurística de Manhattan,
  `obter_vizinhos`, `a_estrela` e `desenhar_mapa`.
- `main.c` — leitura da entrada e impressão do resultado.

A fila de prioridade foi adaptada do exemplo `06-fila-prioridade` do repositório
da disciplina. Troquei o `char *nome` do paciente por um `Ponto`, e a lógica de
ordenação ficou a mesma (vetor crescente, maior prioridade no fim). Como a fila
remove o maior e o A* precisa do menor `f`, insiro com prioridade negativa.
