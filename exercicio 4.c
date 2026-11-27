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

    printf("Lista: ");
    while (atual != NULL)
    {
        printf("%d -> ", atual->dado);
        atual = atual->proximo;
    }
    printf("NULL\n");
}

No *buscar(No *inicio, int valor, int *posicao)
{
    No *atual = inicio;
    int indice = 0;

    while (atual != NULL)
    {
        if (atual->dado == valor)
        {
            *posicao = indice;
            return atual;
        }

        atual = atual->proximo;
        indice++;
    }

    *posicao = -1;
    return NULL;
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
    No *lista = NULL;
    No *encontrado;
    int valor;
    int posicao;
    int i;
    int valores[] = {10, 25, 30, 47, 52};

    for (i = 0; i < 5; i++)
    {
        inserirFinal(&lista, valores[i]);
    }

    exibirLista(lista);

    printf("Valor a buscar: ");
    scanf("%d", &valor);

    encontrado = buscar(lista, valor, &posicao);

    if (encontrado != NULL)
    {
        printf("Valor %d encontrado no endereco %p\n", valor, (void *)encontrado);
        printf("Posicao na lista: %d (comecando em 0)\n", posicao);
    }
    else
    {
        printf("Valor %d nao existe na lista (NULL)\n", valor);
    }

    liberarLista(&lista);
    return 0;
}
