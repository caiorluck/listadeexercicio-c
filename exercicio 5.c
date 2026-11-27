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

void removerInicio(No **inicio)
{
    No *removido;

    if (*inicio == NULL)
    {
        printf("Lista vazia\n");
        return;
    }

    removido = *inicio;
    *inicio = removido->proximo;
    free(removido);

    printf("Removido o primeiro elemento\n");
    exibirLista(*inicio);
}

void removerFinal(No **inicio)
{
    No *atual;

    if (*inicio == NULL)
    {
        printf("Lista vazia\n");
        return;
    }

    if ((*inicio)->proximo == NULL)
    {
        free(*inicio);
        *inicio = NULL;
    }
    else
    {
        atual = *inicio;
        while (atual->proximo->proximo != NULL)
        {
            atual = atual->proximo;
        }

        free(atual->proximo);
        atual->proximo = NULL;
    }

    printf("Removido o ultimo elemento\n");
    exibirLista(*inicio);
}

void removerValor(No **inicio, int valor)
{
    No *atual = *inicio;
    No *anterior = NULL;

    while (atual != NULL && atual->dado != valor)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL)
    {
        printf("Valor %d nao encontrado\n", valor);
        return;
    }

    if (anterior == NULL)
    {
        *inicio = atual->proximo;
    }
    else
    {
        anterior->proximo = atual->proximo;
    }

    free(atual);

    printf("Removido o valor %d\n", valor);
    exibirLista(*inicio);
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
    int i;
    int valor;
    int opcao;

    for (i = 1; i <= 6; i++)
    {
        inserirFinal(&lista, i * 10);
    }

    exibirLista(lista);

    do
    {
        printf("\n1 - Remover inicio\n");
        printf("2 - Remover final\n");
        printf("3 - Remover valor\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
            case 1:
                removerInicio(&lista);
                break;
            case 2:
                removerFinal(&lista);
                break;
            case 3:
                printf("Valor: ");
                scanf("%d", &valor);
                removerValor(&lista, valor);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida\n");
        }
    } while (opcao != 0);

    liberarLista(&lista);
    return 0;
}
