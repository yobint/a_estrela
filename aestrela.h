#ifndef AESTRELA_H
#define AESTRELA_H


#define MAPA_MAX_LINHAS  100
#define MAPA_MAX_COLUNAS 100

typedef struct {
    int x;
    int y;
} Ponto;

typedef struct {
    Ponto *caminho;
    int tamanho;
    int nos_explorados;
} Resultado;

typedef struct {
    int largura;
    int altura;
    int celulas[MAPA_MAX_LINHAS][MAPA_MAX_COLUNAS];
} Mapa;

typedef struct fila_prioridade FilaPrio;

FilaPrio* cria_FilaPrio(int capacidade);
void libera_FilaPrio(FilaPrio* fp);
int tamanho_FilaPrio(FilaPrio* fp);
int estaCheia_FilaPrio(FilaPrio* fp);
int estaVazia_FilaPrio(FilaPrio* fp);
int insere_FilaPrio(FilaPrio* fp, Ponto ponto, int prioridade);
int remove_FilaPrio(FilaPrio* fp);
int consulta_FilaPrio(FilaPrio* fp, Ponto *ponto);

Resultado a_estrela(const Mapa *m, Ponto ini, Ponto fim);
void desenhar_mapa(const Mapa *m, const Resultado *r, Ponto ini, Ponto fim);
void libera_resultado(Resultado *r);

#endif