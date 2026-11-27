#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

No *criarNo(int valor)
{
    No *novo = (No *)malloc(sizeof(No));

    if (novo == NULL)
    {
        printf("Erro de alocacao\n");
        exit(1);
    }

    novo->dado = valor;
    novo->proximo = NULL;
    return novo;
}

void inserirFinal(No **inicio, int valor)
{
    No *novo = criarNo(valor);
    No *atual;

    if (*inicio == NULL)
    {
        *inicio = novo;
        return;
    }

    atual = *inicio;
    while (atual->proximo != NULL)
    {
        atual = atual->proximo;
    }

    atual->proximo = novo;
}

void exibirLista(No *inicio)
{
    No *atual = inicio;

    while (atual != NULL)
    {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }
    printf("NULL\n");
}

void unirListas(No **lista1, No *lista2)
{
    No *atual;

    if (*lista1 == NULL)
    {
        *lista1 = lista2;
        return;
    }

    atual = *lista1;
    while (atual->proximo != NULL)
    {
        atual = atual->proximo;
    }

    atual->proximo = lista2;
}

void liberarLista(No **inicio)
{
    No *atual = *inicio;
    No *proximo;

    while (atual != NULL)
    {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    *inicio = NULL;
}

int main(void)
{
    No *lista1 = NULL;
    No *lista2 = NULL;
    int i;

    for (i = 1; i <= 3; i++)
    {
        inserirFinal(&lista1, i * 10);
        inserirFinal(&lista2, (i + 3) * 10);
    }

    printf("Lista 1: ");
    exibirLista(lista1);
    printf("Lista 2: ");
    exibirLista(lista2);

    unirListas(&lista1, lista2);
    lista2 = NULL;

    printf("Resultado: ");
    exibirLista(lista1);

    liberarLista(&lista1);
    return 0;
}
