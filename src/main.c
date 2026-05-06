#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

typedef struct {
    struct ListNode *inicio;
} Lista;

void CriarLista(Lista *lista) {
    lista->inicio = NULL;
}


struct ListNode* removeElements(struct ListNode* head, int val) {

    struct ListNode aux;
    aux.next = head;

    struct ListNode *atual = &aux;

    while (atual->next != NULL) {
        if (atual->next->val == val) {
            struct ListNode *temp = atual->next;
            atual->next = temp->next;
            free(temp); 
        } else {
            atual = atual->next;
        }
    }
    return aux.next;
}


void Inserir(Lista *lista, int num) {

    struct ListNode *novo = (struct ListNode*)malloc(sizeof(struct ListNode));

    if (!novo) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->val = num;
    novo->next = NULL;

    if (lista->inicio == NULL) {
        lista->inicio = novo;
    } else {
        struct ListNode *aux = lista->inicio;

        while (aux->next != NULL) {
            aux = aux->next;
        }

        aux->next = novo;
    }
}


void Imprimir(Lista *lista) {
    struct ListNode *aux = lista->inicio;

    while (aux) {
        printf("%d -> ", aux->val);
        aux = aux->next;
    }
    printf("NULL\n");
}

void Liberar(Lista *lista) {
    struct ListNode *aux = lista->inicio;

    while (aux != NULL) {
        struct ListNode *temp = aux;
        aux = aux->next;
        free(temp);
    }

    lista->inicio = NULL;
}

int main() {

    Lista lista;
    CriarLista(&lista);

    Inserir(&lista, 1);
    Inserir(&lista, 3);
    Inserir(&lista, 5);
    Inserir(&lista, 5);
    Inserir(&lista, 1);
    Inserir(&lista, 5);

    printf("Lista original:\n");
    Imprimir(&lista);

    int val = 5;
    lista.inicio = removeElements(lista.inicio, val);

    printf("\nLista apos remover %d:\n", val);
    Imprimir(&lista);

    Liberar(&lista);

    return 0;
}
