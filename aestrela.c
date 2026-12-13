#include "aestrela.h"
#include <stdlib.h>
#include <math.h>

/* ============================================================
   Fila de prioridade sobre vetor ordenado
   (baseado em Ensino-UFPB/exemplosed1, 06-fila-prioridade)
   ============================================================ */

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

/* ============================================================
   Destruicao do resultado do A*
   ============================================================ */

void libera_resultado(Resultado *r) {
    free(r->caminho);
    r->caminho = NULL;
    r->tamanho = 0;
    r->nos_explorados = 0;
}