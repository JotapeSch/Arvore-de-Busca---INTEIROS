#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "print-ab.h"
#include "arvore.h"

void menu(struct s_no *raiz){
    int opcao, chave, sub_opcao;
    char nome_arquivo[50];
    struct s_no *temp = NULL;


    while(1){
        printf("---------------------------------------\n");
        printf("    Arvore Binaria de Busca - inteiros    ");
        printf("\n---------------------------------------\n");

        if(raiz){
            imprime_arvore(raiz);
            printf("\n");
        } else {
            printf("Arvore completamente vazia\n");
        }

        printf("\n------------------ MENU ------------------\n");
        printf("1. Busca pela maior e menor chave na arvore\n");
        printf("2. Busca por uma chave com valor x\n");
        printf("3. Busca pelo sucessor e predecessor de uma chave com valor x\n");
        printf("4. Insercao e remocao de uma chave com valor x\n");
        printf("5. Impressao dos nos da arvore em pre-ordem, em ordem simetrica e em pos-ordem\n");
        printf("6. Leitura e gravacao da arvore em arquivo formato binario usando percurso em pre-ordem.\n");
        printf("7. Desalocacao da arvore\n");
        printf("------------------------------------------\n");
        printf("Escolha uma opcao: ");
        if(scanf("%d", &opcao) != 1) continue;

        switch(opcao){
            case 1:
                if(raiz == NULL){
                    printf("Arvore completamente vazia\n");
                } else {
                    printf("Menor chave: %d\n", minimo(raiz)->chave);
                    printf("Maior chave: %d\n", MAX(raiz)->chave);
                }
                printf("\n\n\n");
                break;
            
            case 2:
                printf("Digite a chave para fazer uma BUSCA: ");
                scanf("%d", &chave);
                temp = JapenasBuscar(raiz, chave);
                if(temp){
                    printf("Chave %d foi encontrada na arvore!\n", chave);
                } else {
                    printf("Chave %d nao foi encontrada\n", chave);
                }
                printf("\n\n\n");
                break;
            case 3: 
                printf("Digite a chave: ");
                scanf("%d", &chave);

                temp = JPredessor(raiz, chave);
                if(temp){
                    printf("Predecessor de %d eh %d\n", chave, temp->chave);
                } else {
                    printf("\nNao tem nenhum predecessor de %d", chave);
                }

                temp = JSucessor(raiz, chave);
                if(temp){
                    printf("Sucessor de %d eh %d\n", chave, temp->chave);
                } else {
                    printf("Nao tem nenhum sucessor de %d\n", chave);
                }
                printf("\n\n\n");
                break;
            case 4:
                printf("\nO que deseja fazer?\n[1] Inserir nova chave\n[2] Remover uma chave\nOpcao: ");
                scanf("%d", &sub_opcao);
                
                if (sub_opcao == 1) {
                    printf("Digite a chave para INSERIR: ");
                    scanf("%d", &chave);
                    JInsercao_arvore(&raiz, chave);
                } else if (sub_opcao == 2) {
                    printf("Digite a chave para REMOVER: ");
                    scanf("%d", &chave);
                    temp = JapenasBuscar(raiz, chave);
                    if (temp) {
                        JremoverChave(&raiz, chave);
                        printf("Chave %d removida com sucesso!\n", chave);
                    } else {
                        printf("Chave nao encontrada para remocao!\n");
                    }
                } else {
                    printf("Opcao invalida!\n");
                }
                printf("\n\n\n");
                break;
            case 5:
                printf("\nPre-ordem: "); ImprimirPreOrdem(raiz);
                printf("\nOrdem Simetrica: "); simetrico(raiz);
                printf("\nPos-ordem: "); Pos_Ordem(raiz);
                printf("\n");
                break;
            case 6:
                printf("\nO que deseja fazer?\n[1] LER de arquivo (Carregar)\n[2] GRAVAR em arquivo (Salvar)\nOpcao: ");
                scanf("%d", &sub_opcao);
                
                if (sub_opcao == 1) {
                    printf("Digite o nome do arquivo para ler (ex: 15.bin): ");
                    scanf("%s", nome_arquivo);
                    temp = JLerArvore(nome_arquivo);
                    if (temp) {
                        JDesalocarArvore(raiz); // Limpa a árvore atual antes de carregar a nova
                        raiz = temp;
                    }
                } else if (sub_opcao == 2) {
                    printf("Digite o nome do arquivo para gravar (ex: saida.bin): ");
                    scanf("%s", nome_arquivo);
                    JSalvarArvore(raiz, nome_arquivo);
                } else {
                    printf("Opcao invalida!\n");
                }
                printf("\n\n\n");
                break;
            case 7:
                JDesalocarArvore(raiz);
                printf("Memoria liberada. Encerrando...\n");
                exit(0);
            default:
                printf("Opcao invalida!\n");
                break;
        }
    }
}



int main (){
    struct s_no* raiz = NULL;
    menu(raiz);
    

    


    return 0;
}