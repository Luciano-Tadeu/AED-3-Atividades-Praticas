#include <stdio.h>
#include <stdlib.h>

typedef struct nodo{
    int valor;
    struct nodo *esq;
    struct nodo *dir;
    struct nodo *pai;
} Nodo;

Nodo* criarNodo(int v){
    Nodo *p = (Nodo*)malloc(sizeof(Nodo));
    p->valor = v;
    p->esq = NULL;
    p->dir = NULL;
    p->pai = NULL;
    return p;
}

Nodo* inserirNodo(Nodo *p, int v, int e){
    Nodo *novo = criarNodo(v);

    if(!p) return novo;

    switch (e)
    {
    case 1:
        if(!p->esq){
            p->esq = novo;
            novo->pai = p;
            return p;   
        }
        else printf("Valor inválido\n");
        break;
    case 2:
        if (!p->dir)
        {
            p->dir = novo;
            novo->pai = p;
            return p;
        }
        else printf("Valor inválido\n");
        break;
    default:
        printf("Valor inválido\n");
        break;
    }
    return novo;
}

Nodo* navegar(Nodo *p, int e){

    if(!p) return NULL;
    
    switch (e)
    {
    case 1:
        if(p->esq){
            return p->esq;
            break;
        }
        else{
            printf("Valor inválido\n");
            break;
        }
    case 2:
        if(p->dir){
            return p->dir;
            break;
        }
        else{
            printf("Valor inválido\n");
            break;
        }
    case 3:
        if (p->pai)
        {
            return p->pai;
            break;
        }   
        else{
            printf("Valor inválido\n");
            break;
        }
    default:
        printf("Valor inválido\n");
        break;
    }

    return p;

}

int removerNodo(Nodo **p){
    if(*p){
            removerNodo(&(*p)->esq);
            removerNodo(&(*p)->dir);
            free(*p);
            *p = NULL;
            return 1;
        }
    return 0;
}

void mostrarArvore(Nodo *p, int nivel){
    if(p){
        for(int i = 0; i < nivel; i++) printf("  ");
        printf("%d\n", p->valor);
        mostrarArvore(p->esq, nivel + 1);
        mostrarArvore(p->dir, nivel + 1);
    }
}

void limparTerminal(){
    for(int i = 0; i < 50; i++) printf("\n");
}

int main(void){

    int e, v, removed;
    Nodo *raiz = NULL, *atual = NULL;
    

    

    do
    {
        printf("\n1 - mostrar nodo atual\n 2 - criar novo nodo\n 3 - navegar\n 4 - excluir nodo\n 5 - mostrar arvore inteira\n 0 - sair\n");
        scanf("%d", &e);
        getchar();

        switch (e)
        {
        case 0:
            return 0;
            break;
        case 1:
            limparTerminal();
            if(atual) printf("Valor do nodo atual: %d\n filho esquerdo: %d\n filho direito: %d\n", atual->valor, atual->esq ? atual->esq->valor : 0, atual->dir ? atual->dir->valor : 0);
            else printf("Opção inválida\n");
            printf("Digite 7 para retornar ao menu: ");
            scanf("%d", &e);
            getchar();
            break;
        case 2: 
            limparTerminal();
            printf("Digite o valor do nodo: ");
            scanf("%d", &v);
            getchar();
            if(!raiz){
                raiz = criarNodo(v);
                atual = raiz;
            } 
            else
            {
                printf("Digite 1 para criar nodo à esquerda ou 2 para criar nodo à direita: ");
                scanf("%d", &e);
                getchar();
                inserirNodo(atual, v, e);
            }
            printf("Digite 7 para retornar ao menu: ");
            scanf("%d", &e);
            getchar();
            break;
        case 3:
            limparTerminal();
            printf("Digite 1 para navegar à esquerda, 2 para navegar à direita ou 3 para navegar ao pai: ");
            scanf("%d", &e);
            atual = navegar(atual, e);
            printf("\nDigite 7 para retornar ao menu: ");
            scanf("%d", &e);
            getchar();
            break;
        case 4:
            limparTerminal();
            if (atual == NULL) {
                printf("A arvore esta vazia!\n");
                break;
            }
            printf("Digite 1 para excluir o filho à esquerda, 2 para excluir o filho à direita ou 3 para excluir o nodo atual: ");
            scanf("%d", &e);
            getchar();
            switch (e)
            {
            case 1: //filho esquerda
                removed = removerNodo(&(atual)->esq);
                break;
            case 2: //filho direita
                removed = removerNodo(&(atual)->dir);
                break;
            case 3: //nó atual
                struct nodo *temp = atual->pai;

                if (temp != NULL) {
                    if (temp->esq == atual) {
                        removed = removerNodo(&(temp->esq));
                    } else if (temp->dir == atual) {
                        removed = removerNodo(&(temp->dir));
                    }
                } 
                else 
                {
                    removed = removerNodo(&raiz);
                }

                atual = temp;   
                break;
            default:
                removed = 0;
                break;
            }
            if (removed == 1) printf("Nodo removido com sucesso\n");
            else printf("Opção inválida\n");
            printf("Digite 7 para retornar ao menu: ");
            scanf("%d", &e);
            getchar();
            break;
        case 5:
            mostrarArvore(raiz, 0);
            printf("Digite 7 para retornar ao menu: ");
            scanf("%d", &e);
            getchar();
            break;
        case 7:
            limparTerminal();
            break;
        default:
            printf("Opção inválida\n");
            break;
        }
    }while (e != 0);
    
    


    return 0;
}