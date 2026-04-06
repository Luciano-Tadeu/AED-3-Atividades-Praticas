#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
  int valor;
  struct nodo *esq;
  struct nodo *dir;    
} Nodo;

Nodo* criarNodo(int v){

    Nodo *p = (Nodo*)malloc(sizeof(Nodo));

    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;

    return p;

}

void mostrarAtual(Nodo *p){

    if(p){

        if(p->dir){
            printf("\t%d\n", p->dir->valor);
        }
        else{
            printf("\t#\n");
        }
        printf("%d\n", p->valor);
        if(p->esq){
            printf("\t%d\n", p->esq->valor);
        }
        else{
            printf("\t#\n");
        }

    }else{
        printf("#\n");
    }

}

void mostrarTudo(Nodo *p, int nivel){

    if(p){
        if(p->dir) mostrarTudo(p->dir, nivel+1);
        for(int i=0; i<nivel; i++) printf("\t");
        printf("%d\n", p->valor);
        if(p->esq) mostrarTudo(p->esq, nivel+1);

    }else{
        printf("#");
    }

}

void remover(Nodo *p){
    if(p){
        if(p->dir) remover(p->dir);
        if(p->esq) remover(p->esq);
        free(p);
    }
}

int main(){

    int op, esc, v;
    Nodo *raiz = NULL, *atual = NULL, *aux;

    do{
        printf("1 - mostrar nodo atual\n");
        printf("2 - criar novo nodo\n");
        printf("3 - navegar\n");
        printf("4 - excluir nodo\n");
        printf("5 - mostrar arvore inteira\n");
        printf("0 - mostrar nodo atual\n");
        printf("operacao: ");
        scanf("%d", &op);

        switch (op)
        {
        case 1:
            mostrarAtual(atual);
            break;
        case 2:
            printf("\nInforme um valor (int): ");
            scanf("%d", &v);
            aux = criarNodo(v);
            if(raiz == NULL){
                raiz = aux;
                atual = raiz;
            }else{
                printf("Informe: \n");
                printf("\t1 - esquerda\n");
                printf("\t2 - direita\n");
                printf("opcao: ");
                scanf("%d", &esc);
                if(esc == 1 && atual->esq == NULL) atual->esq = aux;
                else if(esc == 2 && atual->dir == NULL) atual->dir = aux;
                else{
                    printf("\nOperacao invalida!\n");
                    free(aux);
                }
            }
            break;
        case 3:
            if(atual){
                printf("Informe: \n");
                printf("\t1 - navegar para a esquerda\n");
                printf("\t2 - navegar para a direita\n");
                printf("\t3 - navegar para a raiz\n");
                printf("opcao: ");
                scanf("%d", &esc);
                if(esc == 1 && atual->esq) atual = atual->esq;
                else if(esc == 2 && atual->dir) atual = atual->esq;
                else if(esc == 3) atual = raiz;
                else printf("\nOperacao invalida!");
            }else{
                printf("\nOperacao invalida!");
            }
            break;
        case 4:
        if(atual == raiz){
            printf("Informe: \n");
            printf("\t1 - Remover a raiz\n");
            printf("\t2 - Cancelar operação\n");
            printf("opcao: ");
            scanf("%d", &esc);
            if(esc == 1) remover(raiz);
            else if(esc == 2) printf("Operacao cancelada!");
            else printf("Operacao invalida!");
        }
        else{
            printf("Informe: \n");
            printf("\t1 - excluir a esquerda\n");
            printf("\t2 - excluir a direita\n");
            printf("opcao: ");
            scanf("%d", &esc);
            if(esc == 1) remover(atual->esq);
            else if(esc == 2) remover(atual->dir);
            else printf("Operacao invalida!");
        }
            break;
        case 5:
            mostrarTudo(raiz, 0);
            break;
        case 0:
            printf("Saindo...");
            break;
        default:
            printf("Operacao invalida!");
            break;
        }
        printf("\n\n----------------------------------------------\n");
    }while (op);

}