#include <stdio.h>
#include <stdlib.h>

#define MAX 100 // Capacidade mínima exigida

// Variáveis globais para facilitar o controle da fila
int heap[MAX];
int tamanho = 0;

// Função auxiliar para trocar dois valores no vetor
void troca(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Restaura a propriedade do Max-Heap de baixo para cima (Inserção)
void subir(int i) {
    int pai = (i - 1) / 2;
    
    // Se não estiver na raiz e o valor for maior que o do pai, troca
    if (i > 0 && heap[i] > heap[pai]) {
        troca(&heap[i], &heap[pai]);
        subir(pai); // Chamada recursiva para continuar subindo
    }
}

// Restaura a propriedade do Max-Heap de cima para baixo (Remoção)
void descer(int i) {
    int maior = i;
    int esq = 2 * i + 1;
    int dir = 2 * i + 2;

    // Verifica se o filho esquerdo existe e se é maior que o elemento atual
    if (esq < tamanho && heap[esq] > heap[maior]) {
        maior = esq;
    }
    // Verifica se o filho direito existe e se é maior que o maior até agora
    if (dir < tamanho && heap[dir] > heap[maior]) {
        maior = dir;
    }

    // Se o maior não for a própria raiz(i), troca e continua descendo
    if (maior != i) {
        troca(&heap[i], &heap[maior]);
        descer(maior);
    }
}

// Insere um novo elemento na Fila de Prioridades
void inserir(int valor) {
    if (tamanho == MAX) {
        printf("Fila cheia!\n");
        return;
    }
    heap[tamanho] = valor; // Insere no final
    subir(tamanho);        // Organiza subindo
    tamanho++;
}

// Remove o elemento de maior prioridade (a raiz)
void remover() {
    if (tamanho == 0) {
        printf("Fila vazia!\n");
        return;
    }
    // Substitui a raiz pelo último elemento
    heap[0] = heap[tamanho - 1];
    tamanho--;
    descer(0); // Organiza descendo
}

// Exibe a árvore tombada (filho direito em cima, raiz no meio, filho esquerdo embaixo)
void exibir_arvore(int index, int nivel) {
    if (index < tamanho) {
        exibir_arvore(2 * index + 2, nivel + 1); // Percorre a direita
        
        // Imprime a tabulação proporcional ao nível
        for (int i = 0; i < nivel; i++) {
            printf("\t");
        }
        printf("%d\n", heap[index]); // Imprime o nó
        
        exibir_arvore(2 * index + 1, nivel + 1); // Percorre a esquerda
    }
}

int main() {
    int op, valor;

    do {
        // Exibe a árvore antes do menu, conforme exigido
        exibir_arvore(0, 0);
        
        printf("Menu\n");
        printf("1 - Inserir\n");
        printf("2 - Remover\n");
        printf("0 - Sair\n");
        printf("op: ");
        scanf("%d", &op);

        if (op == 1) {
            printf("Informe um valor (int): ");
            scanf("%d", &valor);
            inserir(valor);
            printf("\n"); // Linha em branco exigida após a execução
        } 
        else if (op == 2) {
            if (tamanho == 0) {
                printf("Fila vazia!\n");
            } else {
                remover();
            }
            printf("\n"); // Linha em branco exigida após a execução
        } 
        else if (op == 0) {
            printf("Saindo...\n");
        } 
        else {
            printf("Opcao invalida!\n");
            printf("\n"); // Linha em branco exigida após opção inválida
        }

    } while (op != 0);

    return 0;
}