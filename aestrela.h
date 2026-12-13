#ifndef AESTRELA_H
#define AESTRELA_H

typedef struct {
    int x;
    int y;
} Ponto;

typedef struct {
    Ponto *caminho;
    int tamanho;
    int nos_explorados;
} Resultado;

void libera_resultado(Resultado *r);

typedef struct fila_prioridade FilaPrio;

FilaPrio* cria_FilaPrio(int capacidade);
void libera_FilaPrio(FilaPrio* fp);
int estaVazia_FilaPrio(FilaPrio* fp);
int insere_FilaPrio(FilaPrio* fp, Ponto ponto, int prioridade);
int remove_FilaPrio(FilaPrio* fp);
int consulta_FilaPrio(FilaPrio* fp, Ponto *ponto);

#endif