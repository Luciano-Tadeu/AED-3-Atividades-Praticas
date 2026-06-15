#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int heap[MAX];
int tamanho = 0;

void trocar(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void subir(int i){
    int pai = (i-1)/2;

    if(i > 0 && heap[i] > heap[pai]){
        trocar(&heap[i], &heap[pai]);
        subir(pai);
    }
}

void descer(int i){
    int maior = i;
    int esq = 2*i + 1;
    int dir = 2*i + 2;

    if(esq < tamanho && heap[esq] > heap[maior]){
        maior = esq;
    }
    if(dir < tamanho && heap[dir] > heap[maior]){
        maior = dir;
    }

    if(maior != i){
        trocar(&heap[i], &heap[maior]);
        descer(maior);
    }
}

void inserir(int i){
    if(tamanho == MAX){
        printf("Fila Cheia!");
        return;
    }
    heap[tamanho] = i;
    subir(tamanho);
    tamanho++;
}

int remover(){
    int temp = heap[0];
    heap[0] = heap[tamanho - 1];
    tamanho--;
    descer(0);
    return temp;
}

void exibir(int index, int nivel){
    if(index < tamanho){
        exibir(index*2 + 2, nivel + 1);
        for(int i = 0; i <= nivel; i++) printf("\t");
        printf("%d\n", heap[index]);
        exibir(index*2 + 1, nivel + 1);
    }
}

int main(void){

    int op;

    do
    {
        printf("\n");
        exibir(0, 0);
        printf("\nMenu\n 1 - Inserir\n 2 - Remover\n 0 - Sair \nop: ");
        scanf("%d", &op);
        getchar();

        switch (op)
        {
        case 1:
            printf("\nInforme um valor (int): ");
            scanf("%d", &op);
            getchar();
            inserir(op);
            op = 999;
            break;
        case 2:
            if(tamanho <= 0) printf("\nFila vazia!");
            else remover();
            break;
        case 0:
            printf("\nSaindo...");
            break;
        default:
            printf("\nOpcao invalida!");
            break;
        }


    } while (op != 0);
    
}