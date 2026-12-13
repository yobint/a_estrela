#include "aestrela.h"
#include <stdlib.h>
#include <limits.h>
#include <stdio.h>



/*Fila de prioridade*/

struct fila_prioridade {
    int qtd;
    int capacidade;
    struct {
        Ponto ponto;
        int prioridade;
    } *dados;
};

FilaPrio* cria_FilaPrio(int capacidade) {
    FilaPrio *fp;
    if (capacidade <= 0) return NULL;

    fp = malloc(sizeof(struct fila_prioridade));
    if (fp == NULL) return NULL;

    fp->dados = malloc(capacidade * sizeof(*fp->dados));
    if (fp->dados == NULL) {
        free(fp);
        return NULL;
    }

    fp->capacidade = capacidade;
    fp->qtd = 0;
    return fp;
}

void libera_FilaPrio(FilaPrio* fp) {
    if (fp == NULL) return;
    free(fp->dados);
    free(fp);
}

int tamanho_FilaPrio(FilaPrio* fp) {
    if (fp == NULL) return -1;
    return fp->qtd;
}

int estaCheia_FilaPrio(FilaPrio* fp) {
    if (fp == NULL) return -1;
    return (fp->qtd == fp->capacidade);
}

int estaVazia_FilaPrio(FilaPrio* fp) {
    if (fp == NULL) return -1;
    return (fp->qtd == 0);
}

int insere_FilaPrio(FilaPrio* fp, Ponto ponto, int prioridade) {
    int i;
    if (fp == NULL) return 0;
    if (fp->qtd == fp->capacidade) return 0;

    i = fp->qtd - 1;
    while (i >= 0 && fp->dados[i].prioridade >= prioridade) {
        fp->dados[i + 1] = fp->dados[i];
        i--;
    }

    fp->dados[i + 1].ponto = ponto;
    fp->dados[i + 1].prioridade = prioridade;
    fp->qtd++;
    return 1;
}

int remove_FilaPrio(FilaPrio* fp) {
    if (fp == NULL || fp->qtd == 0) return 0;
    fp->qtd--;
    return 1;
}

int consulta_FilaPrio(FilaPrio* fp, Ponto *ponto) {
    if (fp == NULL || fp->qtd == 0 || ponto == NULL) return 0;
    *ponto = fp->dados[fp->qtd - 1].ponto;
    return 1;
}

void libera_resultado(Resultado *r) {
    free(r->caminho);
    r->caminho = NULL;
    r->tamanho = 0;
    r->nos_explorados = 0;
}

/* Heurística de Manhattan */

static int heuristica(Ponto a, Ponto b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    return dx + dy;
}

/*Para obter os vizinhos:*/

static int obter_vizinhos(const Mapa *m, Ponto atual, Ponto *viz) {
    int qtd = 0;
    int nx, ny;

    // Lados
    nx = atual.x + 1;
    ny = atual.y;
    if (nx >= 0 && nx < m->largura &&
        ny >= 0 && ny < m->altura &&
        m->celulas[ny][nx] == 0) {
        viz[qtd].x = nx;
        viz[qtd].y = ny;
        qtd = qtd + 1;
    }

    nx = atual.x - 1;
    ny = atual.y;
    if (nx >= 0 && nx < m->largura &&
        ny >= 0 && ny < m->altura &&
        m->celulas[ny][nx] == 0) {
        viz[qtd].x = nx;
        viz[qtd].y = ny;
        qtd = qtd + 1;
    }

    // baixo
    nx = atual.x;
    ny = atual.y + 1;
    if (nx >= 0 && nx < m->largura &&
        ny >= 0 && ny < m->altura &&
        m->celulas[ny][nx] == 0) {
        viz[qtd].x = nx;
        viz[qtd].y = ny;
        qtd = qtd + 1;
    }

    // cima
    nx = atual.x;
    ny = atual.y - 1;
    if (nx >= 0 && nx < m->largura &&
        ny >= 0 && ny < m->altura &&
        m->celulas[ny][nx] == 0) {
        viz[qtd].x = nx;
        viz[qtd].y = ny;
        qtd = qtd + 1;
    }

    return qtd;
}

/* A* */

Resultado a_estrela(const Mapa *m, Ponto ini, Ponto fim) {
    Resultado r;
    r.caminho = NULL;
    r.tamanho = 0;
    r.nos_explorados = 0;

    int g[MAPA_MAX_LINHAS][MAPA_MAX_COLUNAS];
    Ponto anterior[MAPA_MAX_LINHAS][MAPA_MAX_COLUNAS];
    int x, y, i;

    for (y = 0; y < m->altura; y++) {
        for (x = 0; x < m->largura; x++) {
            g[y][x] = INT_MAX;
            anterior[y][x].x = -1;
            anterior[y][x].y = -1;
        }
    }

    FilaPrio *fila = cria_FilaPrio(MAPA_MAX_LINHAS * MAPA_MAX_COLUNAS);
    if (fila == NULL) return r;

    g[ini.y][ini.x] = 0;
    
    // fila remove o maior, então precisa de prioridade negativa para remover o menor
    insere_FilaPrio(fila, ini, -heuristica(ini, fim));

    while (!estaVazia_FilaPrio(fila)) {
        Ponto atual;
        consulta_FilaPrio(fila, &atual);
        remove_FilaPrio(fila);

        r.nos_explorados = r.nos_explorados + 1;

        if (atual.x == fim.x && atual.y == fim.y) {
            break;
        }

        Ponto viz[4];
        int qtd = obter_vizinhos(m, atual, viz);

        for (i = 0; i < qtd; i++) {
            Ponto prox = viz[i];
            int novo_custo = g[atual.y][atual.x] + 1;

            if (novo_custo < g[prox.y][prox.x]) {
                g[prox.y][prox.x] = novo_custo;
                anterior[prox.y][prox.x] = atual;

                int prio = novo_custo + heuristica(prox, fim);
                insere_FilaPrio(fila, prox, -prio);
            }
        }
    }

    if (g[fim.y][fim.x] != INT_MAX) {
        int tamanho_caminho = 0;
        Ponto p = fim;

        while (p.x != -1 && p.y != -1) {
            tamanho_caminho++;
            p = anterior[p.y][p.x];
        }

        r.caminho = malloc(tamanho_caminho * sizeof(Ponto));
        if (r.caminho == NULL) {
            libera_FilaPrio(fila);
            return r;
        }

        r.tamanho = tamanho_caminho;
        p = fim;
        for (i = tamanho_caminho - 1; i >= 0; i--) {
            r.caminho[i] = p;
            p = anterior[p.y][p.x];
        }
    }
    libera_FilaPrio(fila);
    return r;
}

/* Gerar caminho/resposta no mapa em grade */
void desenhar_mapa(const Mapa *m, const Resultado *r, Ponto ini, Ponto fim) {
    char tela[MAPA_MAX_LINHAS][MAPA_MAX_COLUNAS];
    int x, y, i;

    for (y = 0; y < m->altura; y++) {
        for (x = 0; x < m->largura; x++) {
            if (m->celulas[y][x] == 1) {
                tela[y][x] = '#';
            } else {
                tela[y][x] = '.';
            }
        }
    }

    for (i = 0; i < r->tamanho; i++) {
        tela[r->caminho[i].y][r->caminho[i].x] = '*';
    }

    // Início e fim por último, para não serem sobrescritos pelo caminho
    tela[ini.y][ini.x] = 'A';
    tela[fim.y][fim.x] = 'B';

    for (y = 0; y < m->altura; y++) {
        for (x = 0; x < m->largura; x++) {
            printf("%c", tela[y][x]);
        }
        printf("\n");
    }
}

