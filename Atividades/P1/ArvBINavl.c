#include <stdio.h>
#include <stdlib.h>

typedef struct nodo{
    int valor;
    struct nodo *esq;
    struct nodo *dir;
    struct nodo *pai;
    int h;
} Nodo;

Nodo* criarNodo(int v);
Nodo* buscar(Nodo *raiz, int v);
void mostrarArvore(Nodo *p, int nivel);
Nodo* inserirNodo(Nodo *raiz, int v);
Nodo* excluir(Nodo *raiz, int v);
int fb(Nodo *p);
Nodo* rotEsq(Nodo *raiz);
Nodo* rotDir(Nodo *raiz);
Nodo* rotEsqDir(Nodo *raiz);
Nodo* rotDirEsq(Nodo *raiz);
Nodo* balancear(Nodo *raiz);

Nodo* criarNodo(int v){
    Nodo *p = (Nodo*)malloc(sizeof(Nodo));
    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;
    p->pai = NULL;
    p->h = 0;
    return p;
}

int fb(Nodo *p){ // fun��o de balanceamento
    if(!p->dir && !p->esq) return 0;
    else if(p->dir && p->esq) return p->esq->h - p->dir->h;
    else{
        if(p->dir) return 0 - p->dir->h;
        else return p->esq->h;
    }
}

Nodo* rotDir(Nodo *raiz){
    Nodo *a = raiz->esq;
    Nodo *b = a->dir;
    raiz->esq = b;
    a->dir = raiz;


    int he = (raiz->esq)? raiz->esq->h : 0;
    int hd = (raiz->dir)? raiz->dir->h : 0;
    raiz->h = ((he < hd)? hd : he) + 1;
    a->h = raiz->h + 1;

    return a;
}

Nodo* rotEsq(Nodo *raiz){
    Nodo *a = raiz->dir;
    Nodo *b = a->esq;
    raiz->dir = b;
    a->esq = raiz;

    int he = (raiz->esq)? raiz->esq->h : 0;
    int hd = (raiz->dir)? raiz->dir->h : 0;
    raiz->h = ((he < hd)? hd : he) + 1;
    a->h = raiz->h + 1;

    return a;
}

Nodo* rotEsqDir(Nodo *raiz){
    raiz->esq = rotEsq(raiz->esq);
    return rotDir(raiz);
}

Nodo* rotDirEsq(Nodo *raiz){
    raiz->dir = rotDir(raiz->dir);
    return rotEsq(raiz);
}

Nodo* balancear(Nodo *raiz){

    int he = (raiz->esq)? raiz->esq->h : 0;
    int hd = (raiz->dir)? raiz->dir->h : 0;
    raiz->h = (he > hd? he : hd) + 1;    

    if(fb(raiz) > 1){
        if(fb(raiz->esq) > 0){
            return rotDir(raiz);
        }
        else return rotEsqDir(raiz);
    }
    else if(fb(raiz) < -1){
        if(fb(raiz->dir) < 0){
            return rotEsq(raiz);
        }
        else return rotDirEsq(raiz);
    }

    return raiz;
}

void mostraArvore(Nodo *p, int nivel){
    int i;
    if(p){
        mostraArvore(p->dir,nivel+1);
        printf("\n");
        for(i=0;i<nivel;i++)
            printf("\t");
        printf("%i [%i|%i]\n",p->valor,p->h,fb(p));
        mostraArvore(p->esq,nivel+1);
    }
}

Nodo* inserirNodo(Nodo *raiz, int v){
    if(!raiz){
        raiz = criarNodo(v);
        raiz->h = 1;
        return raiz;
    }else{
        if(v < raiz->valor){
            raiz->esq = inserirNodo(raiz->esq,v);
            raiz->esq->pai = raiz;
        }else{
            raiz->dir = inserirNodo(raiz->dir,v);
            raiz->dir->pai = raiz;
        }
    }

    return balancear(raiz);
}

Nodo* buscar(Nodo *raiz, int v){
    if(raiz){
        if(v == raiz->valor){
            return raiz;
        }else if(v < raiz->valor){
            return buscar(raiz->esq, v);
        }else
            return buscar(raiz->dir, v);
    }else
        return NULL;
}

Nodo* excluir(Nodo *raiz, int v){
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



int main(){
    Nodo *raiz = NULL, *aux = NULL;
    int op, v;

    do{
        mostraArvore(raiz,0);
        printf("\n--------------------------------------------------\n");
        printf("1 - inserir novo nodo\n");
        printf("2 - excluir nodo\n");
        printf("3 - buscar nodo\n");
        printf("0 - sair\n");
        printf("opcao: ");
        scanf("%d",&op);

        switch(op){
        case 1:
            printf("Informe o valor (int): ");
            scanf("%d",&v);
            raiz = inserirNodo(raiz,v);
            break;
        case 2:
            printf("Informe o valor (int): ");
            scanf("%d",&v);
             // completar
            break;
        case 3:
            printf("Informe o valor (int): ");
            scanf("%d",&v);
            if(aux = buscar(raiz,v))
                printf("valor encontrado\n");
            else
                printf("valor nao pertence a arvore\n");
            break;
        case 0:
            printf("saindo...\n");
            break;
        default:
            printf("opcao invalida\n");
        }
        printf("\n\n\n");
    }while(op!=0);

    return 0;
}