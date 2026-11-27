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

void inserirOrdenado(No **inicio, int valor)
{
    No *novo = criarNo(valor);
    No *atual;

    if (*inicio == NULL || valor < (*inicio)->dado)
    {
        novo->proximo = *inicio;
        *inicio = novo;
        return;
    }

    atual = *inicio;
    while (atual->proximo != NULL && atual->proximo->dado < valor)
    {
        atual = atual->proximo;
    }

    novo->proximo = atual->proximo;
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
    int valor;

    printf("Digite valores para inserir em ordem (0 para sair):\n");

    while (1)
    {
        printf("Valor: ");
        scanf("%d", &valor);

        if (valor == 0)
        {
            break;
        }

        inserirOrdenado(&lista, valor);
        exibirLista(lista);
    }

    liberarLista(&lista);
    return 0;
}
