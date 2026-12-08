#include <stdio.h>
#include "lista.h"

void listar(Apresentacao *p) {
    for (int i = 1; i <= get_total(p); i++) {
        if (i == get_posicao(p)) {
            printf("  > %d. %s\n", i, titulo_na_posicao(p, i));
        } else {
            printf("    %d. %s\n", i, titulo_na_posicao(p, i));
        }
    }
    printf("\n");
}

int main() {
    Apresentacao *p = criar_apresentacao();
    printf("Vazia? %d\n\n", esta_vazia(p));
    adicionar_slide(p, "Capa", "Trabalho de Estrutura de Dados", "");
    adicionar_slide(p, "Agenda", "Lista duplamente encadeada", "");
    adicionar_slide(p, "Conclusao", "Obrigado!", "");
    printf("Depois de adicionar 3 slides:\n");
    listar(p);
    retroceder(p);
    printf("Retrocedeu (atual: %s, texto: %s):\n", get_titulo(p), get_texto(p));
    listar(p);
    mover_para_frente(p);
    printf("Moveu 'Agenda' para frente:\n");
    listar(p);
    ir_para_posicao(p, 1);
    printf("Foi para o slide 1:\n");
    listar(p);
    remover_slide_atual(p);
    printf("Removeu o slide atual:\n");
    listar(p);
    destruir_apresentacao(p);
    return 0;
}
