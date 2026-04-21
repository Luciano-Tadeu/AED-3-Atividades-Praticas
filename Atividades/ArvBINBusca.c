#include<stdio.h>
#include<stdlib.h>


typedef struct nodo{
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

void mostrarTudo(Nodo* p, int nivel){
    if(p){
        int i=0;
        if(p->dir)
            mostrarTudo(p->dir, nivel+1);
        while(i<nivel){
            printf("\t");
            i++;
        }
        printf("%d\n",p->valor);

        if(p->esq)
            mostrarTudo(p->esq, nivel+1);
    }
}

Nodo* buscar(int v, Nodo *raiz){
    if(raiz){
        if(raiz->valor == v) return raiz;
        else if(raiz->valor < v) return buscar(v, raiz->dir);
        else return buscar(v, raiz->esq);
    }
    else return NULL;
}

Nodo* excluirNodo(int v, Nodo *raiz) {
    if (!raiz) return NULL; 
    if (v < raiz->valor) {
        raiz->esq = excluirNodo(v, raiz->esq);
    } 
    else if (v > raiz->valor) {
        raiz->dir = excluirNodo(v, raiz->dir);
    } 
    else {

        if (!raiz->esq) {
            Nodo *temp = raiz->dir; 
            free(raiz);             
            return temp;            
        } 
        else if (!raiz->dir) {
            Nodo *temp = raiz->esq; 
            free(raiz);             
            return temp;           
        }


        Nodo *temp = raiz->esq;
        while (temp->dir) {
            temp = temp->dir;
        }

        raiz->valor = temp->valor;

        raiz->esq = excluirNodo(temp->valor, raiz->esq);
    }

    return raiz;
}

void inserir(Nodo *p, Nodo *raiz){
    if(p->valor >= raiz->valor){
        if(!raiz->dir) raiz->dir = p;
        else inserir(p, raiz->dir);
    }
    else{
        if(!raiz->esq) raiz->esq = p;
        else inserir(p, raiz->esq);
    }
}

int main(){
    int op, v;
    Nodo *raiz = NULL, *p;
    do{
        mostrarTudo(raiz, 0);
        printf("Opcoes:\n");
        printf("1 - inserir nodo\n");
        printf("2 - excluir nodo\n");
        printf("3 - buscar\n");
        printf("0 - sair\n");
        printf("op: ");
        scanf("%d", &op);

        switch(op){
            case 1:
                printf("Informe o valor (int): ");
                scanf("%d", &v);

                p = criarNodo(v);
                if(raiz){ 
                    inserir(p, raiz);
                }else{ 
                    raiz = p;
                }
                break;
            case 2:
                printf("Informe o valor (int):");
                scanf("%d", &v);
                raiz = excluirNodo(v, raiz);
                break;
            case 3:
                printf("Informe o valor (int): ");
                scanf("%d", &v);
                p = buscar(v, raiz);
                if(p) printf("valor encontrado\n");
                else printf("valor nao pertence a arvore\n");
                break;              
            case 0:
                printf("saindo...\n");
                break;
            default:
                printf("opcao invalida\n");
        }
        printf("\n\n\n\n\n");
    }while(op);

    return 0;
}