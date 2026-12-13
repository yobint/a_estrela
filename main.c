#include "aestrela.h"
#include <stdio.h>

int main(void) {
    Mapa m;
    Ponto ini, fim;
    Resultado r;
    int x, y;

    printf("Largura e altura: ");
    scanf("%d %d", &m.largura, &m.altura);
    getchar();

    if (m.largura <= 0 || m.altura <= 0) {
        printf("Dimensoes invalidas.\n");
        return 1;
    }
    
    if (m.largura > MAPA_MAX_COLUNAS || m.altura > MAPA_MAX_LINHAS) {
        printf("Mapa maior que o limite (%dx%d).\n",
               MAPA_MAX_COLUNAS, MAPA_MAX_LINHAS);
        return 1;
    }

    printf("Mapa ('#' parede, '.' livre):\n");
    for (y = 0; y < m.altura; y++) {
        for (x = 0; x < m.largura; x++) {
            if (getchar() == '#') {
                m.celulas[y][x] = 1;
            } else {
                m.celulas[y][x] = 0;
            }
        }
        getchar();  // consome o '\n' do fim da linha
    }

    printf("Inicio (x y): ");
    scanf("%d %d", &ini.x, &ini.y);
    printf("Fim (x y): ");
    scanf("%d %d", &fim.x, &fim.y);

    r = a_estrela(&m, ini, fim);

    if (r.tamanho > 0) {
        printf("Comprimento do menor caminho: %d\n", r.tamanho - 1);
    } else {
        printf("Nao ha caminho possivel.\n");
    }
    printf("Posicoes exploradas: %d\n", r.nos_explorados);

    desenhar_mapa(&m, &r, ini, fim);

    libera_resultado(&r);
    return 0;
}