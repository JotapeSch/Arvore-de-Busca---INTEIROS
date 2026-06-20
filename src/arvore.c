#include <stdio.h>
#include <stdlib.h>
#include "arvore.h"


//Funcao que cria um no, tanto faz se eh a raiz da arvore, ou apenas uma raiz
struct s_no* CriarNo(int32_t valor){
    struct s_no *novo_no = (struct s_no*) malloc (sizeof(struct s_no));
    if(novo_no){
        novo_no->chave = valor;
        novo_no->reservado = 0;
        novo_no->esq = NULL;
        novo_no->dir = NULL;    
    }
    return novo_no;
}

//Procedimento que imprime em Pre-Ordem
void ImprimirPreOrdem(struct s_no* raiz){
    if(raiz != NULL){
        printf("%d ", raiz->chave);
        ImprimirPreOrdem(raiz->esq);
        ImprimirPreOrdem(raiz->dir);
    }
}

//procedimento que imprime em ordfem simetrica
void simetrico(struct s_no* raiz){
    if(raiz){
        if(raiz->esq){
            simetrico(raiz->esq);
        }
        printf("%d ", raiz->chave);
        if(raiz->dir){
            simetrico(raiz->dir);
        }
    }
}

//procedimento que imprime em pos-ordem
void Pos_Ordem(struct s_no* raiz){
    if(raiz){
        if(raiz->esq){
            Pos_Ordem(raiz->esq);
        }
        if(raiz->dir){
            Pos_Ordem(raiz->dir);
        }

        printf("%d ", raiz->chave); 
    }

}

//Funcao que recebe a raiz e acha o minimo, retornando o no do minimo
struct s_no *minimo(struct s_no *raiz){
    if(raiz){
        while(raiz->esq != NULL){
            raiz = raiz->esq;
        }
    }

    return raiz;
}

//Funcao que recebe a raiz e acha o maximo, retornando o no do maximo
struct s_no *MAX (struct s_no *raiz){
    if(raiz){
        while(raiz->dir){
            raiz = raiz->dir;
        }
    }
    return raiz;
    
}

//funcao apenas pra buscar a arvore, nao faz insercao e nem remocao, apenas busca
struct s_no* JapenasBuscar(struct s_no *raiz, int chave){
    struct s_no *pt = raiz;
    int f = 0;
    Jbusca_arvore(chave, &pt, &f);
    if(f == 1){
        return pt;
    }
    return NULL;
}


//Funcao que retorna a posicao da chave que estamos procurando
void Jbusca_arvore(int chave, struct s_no **raiz, int *f){
    if (*raiz == NULL){
        *f = 0; // arvore vazia
    } else if(chave == (*raiz)->chave){
        *f = 1; // foi encontrado
    } else if(chave < (*raiz)->chave){
        if((*raiz)->esq == NULL){
            *f = 2; //nao foi encontrado a esquerda
        } else {
            *raiz = (*raiz)->esq;
                Jbusca_arvore(chave, raiz, f);
        }
 
    } else if((*raiz)->dir == NULL){
        *f = 3; // nao foi encontrado a direita
    } else {
        *raiz = (*raiz)->dir;
        Jbusca_arvore(chave, raiz, f);
    }
}

void JInsercao_arvore(struct s_no **raiz, int chave){
    struct s_no *pt = *raiz;
    int f = 0;
    Jbusca_arvore(chave, &pt, &f);

    if(f == 1){
        printf("Insercao invalida");
        return;
    } else {
        struct s_no *pt1 = CriarNo(chave);
    
    
        if(f == 0){
            *raiz = pt1; //vazio
        } else if(f == 2){
            pt->esq = pt1; // insere na esquerda
        } else if(f == 3){
            pt->dir = pt1; //insere na direita
        }
    }

}

//preciso desenvolver as funcoes de predecessor e sucessor...
//predecessor de acordo com os slides eh so ir tudo pra esquerda
//sucessor eh so ir tudo pra direita
struct s_no* JSucessor(struct s_no* raiz, int chave){
    struct s_no *sucessor = NULL;
    struct s_no *atual = raiz;
    
    while(atual != NULL){
        if(chave < atual->chave){
            sucessor = atual;
            atual = atual->esq;
        } else if(chave > atual->chave){
            atual = atual->dir; //vamos descendo o quanto der aqui, para direita obviamente
        } else {
            //se chegou aqui, achou a chave, se tiver subarvore, o sucessor esta la
            if(atual->dir != NULL){
                sucessor = minimo(atual->dir);
                break;
            }
        }
    }
    return sucessor;
}

//funcao predecessor, aonde iremos tudo para a esquerda e fazendo a comparacao de maneira oposta ao sucessor
//funcao retorna um no do tipo s_no
struct s_no* JPredessor(struct s_no* raiz, int chave){
    struct s_no *predecessor = NULL;
    struct s_no *atual = raiz;
    while(atual){
        if(chave > atual->chave){
            predecessor = atual;
            atual = atual->dir;
        } else if (chave < atual->chave){
            atual = atual->esq;
        } else {
            if(atual->esq){
                predecessor = MAX(atual->esq);
            }
            break;
        }
    }
    return predecessor;

}


//FUNCOES PARA GRAVAR E LER EM ARVQUIVOS
//GRAVAR
// Função auxiliar recursiva de gravação
void GravarPreOrdem(struct s_no *raiz, FILE *arq) {
    if (raiz == NULL) return;

    struct s_arq_no no_arq;
    no_arq.chave = raiz->chave;
    no_arq.esq = (raiz->esq != NULL) ? 1 : 0;
    no_arq.dir = (raiz->dir != NULL) ? 1 : 0;

    // Grava exatamente a struct no arquivo
    fwrite(&no_arq, sizeof(struct s_arq_no), 1, arq);

    // Desce recursivamente em pré-ordem
    GravarPreOrdem(raiz->esq, arq);
    GravarPreOrdem(raiz->dir, arq);
}


//funcao que salva a arvore no arquivo
void JSalvarArvore(struct s_no *raiz, const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "wb"); // "wb" = write binary
    if (!arq) {
        printf("Erro ao criar o arquivo binario.\n");
        return;
    }
    GravarPreOrdem(raiz, arq);
    fclose(arq);
    printf("Arvore salva com sucesso em %s!\n", nome_arquivo);
}


//Leitura
// Função auxiliar recursiva de leitura
struct s_no* LerPreOrdem(FILE *arq) {
    struct s_arq_no no_arq;
    
    // Tenta ler 1 struct do arquivo. Se retornar algo diferente de 1, acabou o arquivo.
    if (fread(&no_arq, sizeof(struct s_arq_no), 1, arq) != 1) {
        return NULL;
    }

    // Cria o nó na memória
    struct s_no *novo = CriarNo(no_arq.chave);

    // Se o bit indicar que tem filho, chama a recursão e já conecta o ponteiro
    if (no_arq.esq == 1) {
        novo->esq = LerPreOrdem(arq);
    }
    if (no_arq.dir == 1) {
        novo->dir = LerPreOrdem(arq);
    }

    return novo; // Retorna o nó montado para a chamada anterior
}

struct s_no* JLerArvore(const char *nome_arquivo) {
    FILE *arq = fopen(nome_arquivo, "rb"); // "rb" = read binary
    if (!arq) {
        printf("Erro: Arquivo %s nao encontrado.\n", nome_arquivo);
        return NULL;
    }
    
    struct s_no *nova_raiz = LerPreOrdem(arq);
    fclose(arq);
    printf("Arvore carregada com sucesso de %s!\n", nome_arquivo);
    
    return nova_raiz;
}



//procedimento responsavel por desalocar a arvore
//bem simples, nao retorna nada por ser procedimento e apenas recebe a raiz
void JDesalocarArvore(struct s_no *raiz){
    if(raiz){
        JDesalocarArvore(raiz->esq);
        JDesalocarArvore(raiz->dir);
        free(raiz);
    }
}


//funcao transplant do slide
void JTransplant (struct s_no **raiz, struct s_no *pai, struct s_no *u, struct s_no *v){
    if(pai == NULL){
        *raiz = v; //v se torna a raiz
    } else if(u == pai->esq){
        pai->esq = v; // no u era o  filho esquerda, ai colocamos o v na esqueda
    } else {
        pai->dir = v; // u era filho direito, e agora o v ficou na direita
    }
}

//funcao remocao de chave, adaptado, n fazendo o campo pai na struct
void JremoverChave(struct s_no **raiz, int chave){
    struct s_no *z = *raiz;
    struct s_no *pai = NULL;

    while(z && z->chave != chave){
        pai = z; //guardamos o pai, antes de desce, pq senao, em algum momento vai se perder - OBS: desenhar isso aqui novamente
        if(chave < z->chave){
            z = z->esq;
        } else {
            z = z->dir;
        }
    }

    if(z == NULL){
        return; // se z for NULL, achamos nada
    }

    //aplicacao do algoritmo tree-delete do slide
// Linha 1 e 2: if z.left == NIL
    if(z->esq == NULL){
        JTransplant(raiz, pai, z, z->dir);
    } else if(z->dir == NULL){ // Linha 3 e 4: elseif z.right == NIL
        JTransplant(raiz, pai, z, z->esq);
    } else {
        //pelo fato de ter criado a variavel como pai, estava me confundindo, especificando acima, o pai eh paiDeZ
        // Linha 5: y = Tree-Minimum(z.right)
        struct s_no *paiDeY = z;
        struct s_no *y = z->dir;
        while(y->esq){
            paiDeY = y;
            y = y->esq;
        }
        // Linha 6 SLIDE: if y.p != z
        if(paiDeY != z) {
            // Linha 7: Transplant(T, y, y.right)
            JTransplant(raiz, paiDeY, y, y->dir); 
            // Linha 8: y.right = z.right
            y->dir = z->dir;
            //LINHA 9 NAO EH NECESSARIA POR QUE NAO TEMOS O PONTEIRO USADO NO SLDIE
        }
        // Linha 10: Transplant(T, z, y)
        JTransplant(raiz, pai, z, y);
        // Linha 11: y.left = z.left
        y->esq = z->esq;
    }
    free(z);

}