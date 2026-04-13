#include <stdio.h>
#include <stdlib.h>

typedef struct nodo {
  int valor;
  struct nodo *esq;
  struct nodo *dir;    
} Nodo;

typedef struct item{
    Nodo *r;
    struct item *ant;
} ITEM;

typedef struct {
    ITEM* topo;
} PILHA;

typedef struct fila{
    Nodo *p;
    struct fila *prox;
    
} FILA;

void inic(PILHA *p){
    p->topo = NULL;
}

ITEM* criarItem(Nodo *r){
    ITEM* novo = (ITEM*)malloc(sizeof(ITEM));
    if(novo){
        novo->r = r;
        novo->ant = NULL;
    }
    return novo;
}

void empilhar(PILHA *p, Nodo *r){
    ITEM* novo = criarItem(r);
    if(!novo) return;
    novo->ant = p->topo;
    p->topo = novo;
}

ITEM* desempilhar(PILHA *p){
    if(p->topo){
        ITEM *exc = p->topo;
        p->topo = p->topo->ant;
        return exc;
    }
    return NULL;
}

void liberarPilha(PILHA *p){
    ITEM *aux = p->topo;
    while(aux){
        ITEM* exc = aux;
        aux  = aux->ant;
        free(exc);
    }
    p->topo = NULL;
}

FILA* enfileirar(Nodo* no, FILA* inicio){
    FILA *aux = (FILA*)malloc(sizeof(FILA));
    aux->p = no;
    aux->prox = NULL;

    if(!inicio) inicio = aux;
    else{
        FILA *
        x = inicio;
        while (x->prox) x = x->prox;
        x->prox = aux;
    }
    return inicio;
}

FILA *desenfileirar(FILA *inicio){
    if(inicio){
        FILA *aux = inicio;
        inicio = inicio->prox;
        free(aux);
        return inicio;
    }
    return NULL;
}

Nodo* criarNodo(int v){

    Nodo *p = (Nodo*)malloc(sizeof(Nodo));

    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;

    return p;

}

void mostrarAtual(Nodo *p){

    if(p){

        if(p->dir) printf("\t%d\n", p->dir->valor);
        else printf("\t#\n");
        printf("%d\n", p->valor);
        if(p->esq) printf("\t%d\n", p->esq->valor);
        else printf("\t#\n");
        
    }else printf("#\n");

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

Nodo* remover(Nodo *p){
    if(p){
        if(p->dir) remover(p->dir);
        if(p->esq) remover(p->esq);
        free(p);
    }
    return NULL;
}

Nodo* buscarProf(Nodo *p, int v){
    if(!p) return NULL;
    else if(p->valor == v) return p;
    else {
        Nodo *aux = buscarProf(p->esq, v);
        if(aux) return aux;
        return buscarProf(p->dir, v);
    }
}

Nodo *buscarLarg(FILA *inicio, int v){
    if(!inicio) return NULL;
    else{
        if(inicio->p->valor == v){
            Nodo* aux = inicio->p;
            while(inicio) inicio = desenfileirar(inicio);
            return aux;
        }else{
            if(inicio->p->esq) inicio = enfileirar(inicio->p->esq, inicio);
            if(inicio->p->dir) inicio = enfileirar(inicio->p->dir, inicio);
            inicio = desenfileirar(inicio);
            return buscarLarg(inicio, v);
        }
    }
    return NULL;
}

int main(){

    int op, esc, v;
    Nodo *raiz = NULL, *atual = NULL, *aux;
    PILHA pilha;
    FILA *inicio = NULL;

    inic(&pilha);

    do{
        printf("1 - mostrar nodo atual\n");
        printf("2 - criar novo nodo\n");
        printf("3 - navegar\n");
        printf("4 - excluir nodo\n");
        printf("5 - mostrar arvore inteira\n");
        printf("6 - buscar\n");
        printf("0 - sair\n");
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
                printf("\t3 - subir nível\n");
                printf("\t4 - navegar para a raiz\n");
                printf("opcao: ");
                scanf("%d", &esc);
                if(esc == 1 && atual->esq){
                    empilhar(&pilha, atual);
                    atual = atual->esq;
                }
                else if(esc == 2 && atual->dir){
                    empilhar(&pilha, atual);
                    atual = atual->dir;
                }
                else if(esc == 3){
                    ITEM *removido = desempilhar(&pilha);
                    if (removido) {
                        atual = removido->r;
                        free(removido);
                    } else {
                        printf("\nVoce ja esta na raiz!");
                    }
                }
                else if(esc == 4){
                    liberarPilha(&pilha);
                    atual = raiz;
                }
                else printf("\nOperacao invalida!");
            }else{
                printf("\nOperacao invalida!");
            }
            break;
        case 4:
            printf("Informe: \n");
            printf("\t1 - excluir a esquerda\n");
            printf("\t2 - excluir a direita\n");
            printf("\t3 - excluir atual\n");
            printf("\t4 - excluir raiz\n");
            printf("opcao: ");
            scanf("%d", &esc);
            if(esc == 1) atual->esq = remover(atual->esq);
            else if(esc == 2) atual->dir = remover(atual->dir);
            else if(esc == 3) {
                if (atual == NULL) {
                    printf("Nada para excluir.\n");
                } else if (atual == raiz) {
                    raiz = remover(raiz);
                    atual = NULL;
                    liberarPilha(&pilha);
                } else {
                    ITEM *itemPai = desempilhar(&pilha);
                    if (itemPai) {
                        Nodo *pai = itemPai->r;
                        
                        if (pai->esq == atual) {
                            pai->esq = remover(atual);
                        } else if (pai->dir == atual) {
                            pai->dir = remover(atual);
                        }
                        
                        atual = pai;
                        
                        free(itemPai);
                        printf("Nodo excluido. Voce voltou para o pai: %d\n", atual->valor);
                    }
                }
            }
            else if(esc == 4) {
                raiz = remover(raiz);
                atual = NULL; 
                liberarPilha(&pilha);
            }
            else printf("Opcao invalida!");
            break;
        case 5:
            mostrarTudo(raiz, 0);
            break;
        case 6:
            printf("Informe: \n");
            printf("\t1 - profundidade\n");
            printf("\t2 - largura\n");
            printf("opcao: ");
            scanf("%d", &esc);

            
            if(!raiz) printf("Operacao invalida!");
            else if(esc == 1){
                printf("Informe o valor (int): \t");
                scanf("%d", &v);
                aux = buscarProf(raiz, v);
                if(aux) printf("Valor %d encontrado no endereco %p", aux->valor, aux);
                else printf("Valor não existe!");
            }else if(esc == 2){
                inicio = enfileirar(raiz, inicio);
                printf("Informe o valor (int): \t");
                scanf("%d", &v);
                aux = buscarLarg(inicio, v);
                if(aux) printf("Valor %d encontrado no endereco %p", aux->valor, aux);
                else printf("Valor não existe!");
                inicio = desenfileirar(inicio);
            }
            else printf("Operacao invalida!");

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

    raiz = remover(raiz);
    liberarPilha(&pilha);

}
