#include <stdio.h>
#include <stdlib.h>

typedef struct No
{
    int dado;
    struct No *proximo;
} No;

typedef struct Estatisticas
{
    int quantidade;
    int maior;
    int menor;
    int soma;
    float media;
} Estatisticas;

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

Estatisticas calcularEstatisticas(No *inicio)
{
    Estatisticas est = {0, 0, 0, 0, 0.0f};
    No *atual = inicio;

    if (inicio == NULL)
    {
        return est;
    }

    est.maior = inicio->dado;
    est.menor = inicio->dado;

    while (atual != NULL)
    {
        est.quantidade++;
        est.soma += atual->dado;

        if (atual->dado > est.maior)
        {
            est.maior = atual->dado;
        }

        if (atual->dado < est.menor)
        {
            est.menor = atual->dado;
        }

        atual = atual->proximo;
    }

    est.media = (float)est.soma / est.quantidade;
    return est;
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
    Estatisticas est;
    int valor;

    printf("Digite valores (0 para sair):\n");

    while (1)
    {
        printf("Valor: ");
        scanf("%d", &valor);

        if (valor == 0)
        {
            break;
        }

        inserirFinal(&lista, valor);
    }

    if (lista == NULL)
    {
        printf("Lista vazia\n");
        return 0;
    }

    exibirLista(lista);

    est = calcularEstatisticas(lista);

    printf("Quantidade: %d\n", est.quantidade);
    printf("Maior valor: %d\n", est.maior);
    printf("Menor valor: %d\n", est.menor);
    printf("Soma: %d\n", est.soma);
    printf("Media: %.2f\n", est.media);

    liberarLista(&lista);
    return 0;
}
