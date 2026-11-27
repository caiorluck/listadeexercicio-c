#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contato
{
    char nome[50];
    char telefone[20];

    struct Contato *proximo;
} Contato;

void lerTexto(char *destino, int tamanho)
{
    fgets(destino, tamanho, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}

void cadastrarContato(Contato **inicio)
{
    Contato *novo = (Contato *)malloc(sizeof(Contato));
    Contato *atual;

    if (novo == NULL)
    {
        printf("Erro de alocacao\n");
        return;
    }

    printf("Nome: ");
    lerTexto(novo->nome, sizeof(novo->nome));
    printf("Telefone: ");
    lerTexto(novo->telefone, sizeof(novo->telefone));
    novo->proximo = NULL;

    if (*inicio == NULL)
    {
        *inicio = novo;
    }
    else
    {
        atual = *inicio;
        while (atual->proximo != NULL)
        {
            atual = atual->proximo;
        }
        atual->proximo = novo;
    }

    printf("Contato cadastrado\n");
}

Contato *buscarContato(Contato *inicio, const char *nome)
{
    Contato *atual = inicio;

    while (atual != NULL)
    {
        if (strcmp(atual->nome, nome) == 0)
        {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

void removerContato(Contato **inicio, const char *nome)
{
    Contato *atual = *inicio;
    Contato *anterior = NULL;

    while (atual != NULL && strcmp(atual->nome, nome) != 0)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL)
    {
        printf("Contato nao encontrado\n");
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
    printf("Contato removido\n");
}

void listarContatos(Contato *inicio)
{
    Contato *atual = inicio;

    if (inicio == NULL)
    {
        printf("Agenda vazia\n");
        return;
    }

    while (atual != NULL)
    {
        printf("Nome: %s | Telefone: %s\n", atual->nome, atual->telefone);
        atual = atual->proximo;
    }
}

void liberarContatos(Contato **inicio)
{
    Contato *atual = *inicio;
    Contato *proximo;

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
    Contato *agenda = NULL;
    Contato *encontrado;
    char nome[50];
    char entrada[10];
    int opcao;

    do
    {
        printf("\n===== AGENDA TELEFONICA =====\n");
        printf("1 - Cadastrar contato\n");
        printf("2 - Buscar contato\n");
        printf("3 - Remover contato\n");
        printf("4 - Listar contatos\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        lerTexto(entrada, sizeof(entrada));
        opcao = atoi(entrada);

        switch (opcao)
        {
            case 1:
                cadastrarContato(&agenda);
                break;
            case 2:
                printf("Nome: ");
                lerTexto(nome, sizeof(nome));
                encontrado = buscarContato(agenda, nome);
                if (encontrado != NULL)
                {
                    printf("Nome: %s | Telefone: %s\n", encontrado->nome, encontrado->telefone);
                }
                else
                {
                    printf("Contato nao encontrado\n");
                }
                break;
            case 3:
                printf("Nome: ");
                lerTexto(nome, sizeof(nome));
                removerContato(&agenda, nome);
                break;
            case 4:
                listarContatos(agenda);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida\n");
        }
    } while (opcao != 0);

    liberarContatos(&agenda);
    return 0;
}
