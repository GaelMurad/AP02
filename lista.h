#ifndef LISTA_H
#define LISTA_H
#define TAM_CAMPO 256

typedef struct {
    char titulo[TAM_CAMPO];
    char texto[TAM_CAMPO];
    char imagem[TAM_CAMPO];
} Conteudo;

typedef struct Slide {
    Conteudo dados;
    struct Slide *anterior;
    struct Slide *proximo;
} Slide;

typedef struct {
    Slide *inicio;
    Slide *fim;
    Slide *atual;
    int tamanho;
    int posicao;
} Apresentacao;

Apresentacao *criar_apresentacao(void);
void destruir_apresentacao(Apresentacao *p);
int esta_vazia(Apresentacao *p);
int adicionar_slide(Apresentacao *p, const char *titulo, const char *texto, const char *imagem);
int remover_slide_atual(Apresentacao *p);
int editar_slide_atual(Apresentacao *p, const char *titulo, const char *texto, const char *imagem);
int avancar(Apresentacao *p);
int retroceder(Apresentacao *p);
int ir_para_posicao(Apresentacao *p, int pos);
int mover_para_frente(Apresentacao *p);
int mover_para_tras(Apresentacao *p);
const char *get_titulo(Apresentacao *p);
const char *get_texto(Apresentacao *p);
const char *get_imagem(Apresentacao *p);
const char *titulo_na_posicao(Apresentacao *p, int pos);
int get_total(Apresentacao *p);
int get_posicao(Apresentacao *p);

#endif
