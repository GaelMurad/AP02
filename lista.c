#include <stdio.h>
#include <stdlib.h>
#include "lista.h"

Apresentacao *criar_apresentacao(void) {
    Apresentacao *p = (Apresentacao *) malloc(sizeof(Apresentacao));
    if (p == NULL) return NULL;
    p->inicio = NULL;
    p->fim = NULL;
    p->atual = NULL;
    p->tamanho = 0;
    p->posicao = 0;
    return p;
}

void destruir_apresentacao(Apresentacao *p) {
    Slide *aux = p->inicio;
    while (aux != NULL) {
        Slide *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    free(p);
}

int esta_vazia(Apresentacao *p) {
    return p->tamanho == 0;
}

int adicionar_slide(Apresentacao *p, const char *titulo, const char *texto, const char *imagem) {
    Slide *novo = (Slide *) malloc(sizeof(Slide));
    if (novo == NULL) return 0;
    snprintf(novo->dados.titulo, TAM_CAMPO, "%s", titulo);
    snprintf(novo->dados.texto, TAM_CAMPO, "%s", texto);
    snprintf(novo->dados.imagem, TAM_CAMPO, "%s", imagem);
    novo->proximo = NULL;
    novo->anterior = p->fim;
    if (p->fim == NULL) {
        p->inicio = novo;
    } else {
        p->fim->proximo = novo;
    }
    p->fim = novo;
    p->atual = novo;
    p->tamanho++;
    p->posicao = p->tamanho;
    return 1;
}

int remover_slide_atual(Apresentacao *p) {
    if (esta_vazia(p)) return 0;
    Slide *remover = p->atual;
    if (remover->anterior != NULL) {
        remover->anterior->proximo = remover->proximo;
    } else {
        p->inicio = remover->proximo;
    }
    if (remover->proximo != NULL) {
        remover->proximo->anterior = remover->anterior;
        p->atual = remover->proximo;
    } else {
        p->fim = remover->anterior;
        p->atual = remover->anterior;
        p->posicao--;
    }
    free(remover);
    p->tamanho--;
    return 1;
}

int editar_slide_atual(Apresentacao *p, const char *titulo, const char *texto, const char *imagem) {
    if (esta_vazia(p)) return 0;
    snprintf(p->atual->dados.titulo, TAM_CAMPO, "%s", titulo);
    snprintf(p->atual->dados.texto, TAM_CAMPO, "%s", texto);
    snprintf(p->atual->dados.imagem, TAM_CAMPO, "%s", imagem);
    return 1;
}

int avancar(Apresentacao *p) {
    if (esta_vazia(p) || p->atual->proximo == NULL) return 0;
    p->atual = p->atual->proximo;
    p->posicao++;
    return 1;
}

int retroceder(Apresentacao *p) {
    if (esta_vazia(p) || p->atual->anterior == NULL) return 0;
    p->atual = p->atual->anterior;
    p->posicao--;
    return 1;
}

int ir_para_posicao(Apresentacao *p, int pos) {
    if (pos < 1 || pos > p->tamanho) return 0;
    Slide *aux = p->inicio;
    for (int i = 1; i < pos; i++) {
        aux = aux->proximo;
    }
    p->atual = aux;
    p->posicao = pos;
    return 1;
}

void trocar(Slide *a, Slide *b) {
    Conteudo temp = a->dados;
    a->dados = b->dados;
    b->dados = temp;
}

int mover_para_frente(Apresentacao *p) {
    if (esta_vazia(p) || p->atual->proximo == NULL) return 0;
    trocar(p->atual, p->atual->proximo);
    p->atual = p->atual->proximo;
    p->posicao++;
    return 1;
}

int mover_para_tras(Apresentacao *p) {
    if (esta_vazia(p) || p->atual->anterior == NULL) return 0;
    trocar(p->atual, p->atual->anterior);
    p->atual = p->atual->anterior;
    p->posicao--;
    return 1;
}

const char *get_titulo(Apresentacao *p) {
    if (esta_vazia(p)) return "";
    return p->atual->dados.titulo;
}

const char *get_texto(Apresentacao *p) {
    if (esta_vazia(p)) return "";
    return p->atual->dados.texto;
}

const char *get_imagem(Apresentacao *p) {
    if (esta_vazia(p)) return "";
    return p->atual->dados.imagem;
}

const char *titulo_na_posicao(Apresentacao *p, int pos) {
    if (pos < 1 || pos > p->tamanho) return "";
    Slide *aux = p->inicio;
    for (int i = 1; i < pos; i++) {
        aux = aux->proximo;
    }
    return aux->dados.titulo;
}

int get_total(Apresentacao *p) {
    return p->tamanho;
}

int get_posicao(Apresentacao *p) {
    return p->posicao;
}
