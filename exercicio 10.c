#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Tarefa
{
    int id;
    char descricao[100];
    int concluida;

    struct Tarefa *proximo;
} Tarefa;

void lerTexto(char *destino, int tamanho)
{
    fgets(destino, tamanho, stdin);
    destino[strcspn(destino, "\n")] = '\0';
}

int lerInteiro(void)
{
    char entrada[20];

    lerTexto(entrada, sizeof(entrada));
    return atoi(entrada);
}

void cadastrarTarefa(Tarefa **inicio, int *proximoId)
{
    Tarefa *nova = (Tarefa *)malloc(sizeof(Tarefa));
    Tarefa *atual;

    if (nova == NULL)
    {
        printf("Erro de alocacao\n");
        return;
    }

    printf("Descricao: ");
    lerTexto(nova->descricao, sizeof(nova->descricao));

    nova->id = *proximoId;
    nova->concluida = 0;
    nova->proximo = NULL;
    (*proximoId)++;

    if (*inicio == NULL)
    {
        *inicio = nova;
    }
    else
    {
        atual = *inicio;
        while (atual->proximo != NULL)
        {
            atual = atual->proximo;
        }
        atual->proximo = nova;
    }

    printf("Tarefa cadastrada com o ID %d\n", nova->id);
}

void exibirTarefa(Tarefa *tarefa)
{
    printf("[%d] %s - %s\n", tarefa->id, tarefa->descricao,
           tarefa->concluida ? "Concluida" : "Pendente");
}

void listarTarefas(Tarefa *inicio)
{
    Tarefa *atual = inicio;

    if (inicio == NULL)
    {
        printf("Nenhuma tarefa cadastrada\n");
        return;
    }

    while (atual != NULL)
    {
        exibirTarefa(atual);
        atual = atual->proximo;
    }
}

Tarefa *localizarTarefa(Tarefa *inicio, int id)
{
    Tarefa *atual = inicio;

    while (atual != NULL)
    {
        if (atual->id == id)
        {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

void concluirTarefa(Tarefa *inicio, int id)
{
    Tarefa *tarefa = localizarTarefa(inicio, id);

    if (tarefa == NULL)
    {
        printf("Tarefa nao encontrada\n");
        return;
    }

    tarefa->concluida = 1;
    printf("Tarefa marcada como concluida\n");
}

void removerTarefa(Tarefa **inicio, int id)
{
    Tarefa *atual = *inicio;
    Tarefa *anterior = NULL;

    while (atual != NULL && atual->id != id)
    {
        anterior = atual;
        atual = atual->proximo;
    }

    if (atual == NULL)
    {
        printf("Tarefa nao encontrada\n");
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
    printf("Tarefa removida\n");
}

void liberarTarefas(Tarefa **inicio)
{
    Tarefa *atual = *inicio;
    Tarefa *proximo;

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
    Tarefa *lista = NULL;
    Tarefa *encontrada;
    int proximoId = 1;
    int opcao;
    int id;

    do
    {
        printf("\n===== LISTA DE TAREFAS =====\n");
        printf("1 - Cadastrar tarefa\n");
        printf("2 - Listar tarefas\n");
        printf("3 - Localizar tarefa por ID\n");
        printf("4 - Marcar tarefa como concluida\n");
        printf("5 - Remover tarefa\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        opcao = lerInteiro();

        switch (opcao)
        {
            case 1:
                cadastrarTarefa(&lista, &proximoId);
                break;
            case 2:
                listarTarefas(lista);
                break;
            case 3:
                printf("ID: ");
                id = lerInteiro();
                encontrada = localizarTarefa(lista, id);
                if (encontrada != NULL)
                {
                    exibirTarefa(encontrada);
                }
                else
                {
                    printf("Tarefa nao encontrada\n");
                }
                break;
            case 4:
                printf("ID: ");
                id = lerInteiro();
                concluirTarefa(lista, id);
                break;
            case 5:
                printf("ID: ");
                id = lerInteiro();
                removerTarefa(&lista, id);
                break;
            case 0:
                printf("Liberando memoria e encerrando...\n");
                break;
            default:
                printf("Opcao invalida\n");
        }
    } while (opcao != 0);

    liberarTarefas(&lista);
    return 0;
}
