#ifndef ARVORE_H
#define ARVORE_H

#include <stdint.h>

//estrutura para arquivo binario
struct s_no
{
    int32_t chave:30;
    int32_t reservado:2; /* sem uso */
    struct s_no* esq;
    struct s_no* dir;
};

//estrutura para arquivo binario
struct s_arq_no {
    int32_t chave:30;
    uint32_t esq:1;
    uint32_t dir:1;
};

struct s_no* CriarNo(int32_t valor);
void ImprimirPreOrdem(struct s_no* raiz);
void simetrico(struct s_no* raiz);
void Pos_Ordem(struct s_no* raiz);
struct s_no* minimo(struct s_no *raiz);
struct s_no* MAX(struct s_no *raiz);

void JInsercao_arvore(struct s_no **raiz, int chave);
void Jbusca_arvore(int chave, struct s_no **raiz, int *f);
struct s_no* JapenasBuscar(struct s_no *raiz, int chave);

void JSalvarArvore(struct s_no *raiz, const char *nome_arquivo);
struct s_no* JLerArvore(const char *nome_arquivo);

struct s_no* JSucessor(struct s_no* raiz, int chave);
struct s_no* JPredessor(struct s_no* raiz, int chave);

void JDesalocarArvore(struct s_no *raiz);
void JremoverChave(struct s_no **raiz, int chave);
void JTransplant (struct s_no **raiz, struct s_no *pai, struct s_no *u, struct s_no *v);
#endif