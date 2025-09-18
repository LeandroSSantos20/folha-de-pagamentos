#include <stdio.h>
#include <stdlib.h>
#include <iso646.h>
#include <string.h>
#include "header_file.h"

struct Funcionario{
    int id;
    char nome[100];
    char cargo[100];
    float salario;
    int planoSaude; //se tiver plano de saúde, terá o valor 1. Caso contrário, terá o valor 2;

    struct Funcionario *prox;
};

struct Empresa{
    struct Funcionario *inicio;
};

//Função para criar a struct que conterá o início da lista
Empresa *criarEmpresa()
{
    Empresa *construir = (Empresa *)malloc(sizeof(Empresa));
    if(not construir){
        printf("\nERRO: A Empresa nao foi criada.\n");
        exit(0);
    }
    construir->inicio = NULL;
    return construir;
}

//Função para armazenar os funcionários cadastrados na empresa dentro da lista
void extrairFuncionarios(Empresa *empresa)
{
    FILE *arquivo = fopen("funcionarios_cadastrados.txt", "r");
    if(not arquivo){
        printf("\nERRO: Nem um funcionario cadastado.\n");
        return;
    }
    //conterá os dados referentes ao funcionários analizados
    char dados[300];
    
    while(fgets(dados, 300, arquivo) != NULL){
        Funcionario *atual = (Funcionario *)malloc(sizeof(Funcionario));
        char *token;

        token = strtok(dados, "|");
        atual->id = atoi(token);

        token = strtok(NULL, "|");
        strcpy(atual->nome, token);

        token = strtok(NULL, "|");
        strcpy(atual->cargo, token);

        token = strtok(NULL, "|");
        atual->salario = atof(token);

        token = strtok(NULL, "\n");
        atual->planoSaude = atoi(token);

        atual->prox = empresa->inicio;
        empresa->inicio = atual;
    }
    fclose(arquivo);
}

//Função para armazenar os dados do fucionário cadastrado tanto no arquivo .txt quanto na lista
void cadastrarFuncionario(Empresa *empresa, int id, const char *nome, const char *cargo, float salario, int planoSaude)
{
    if(empresa == NULL){
        printf("\nERRO: Empresa nao criada.\n");
        return;
    }

    FILE *arquivo = fopen("funcionarios_cadastrados.txt", "a");
    if(not arquivo){
        printf("ERRO: O arquivo nao foi criado.\n");
    }

    Funcionario *funcionario = (Funcionario *)malloc(sizeof(Funcionario));
    if(not funcionario){
        printf("ERRO: Erro na locacao de memoria.\n");

    }

    funcionario->id = id;
    strcpy(funcionario->nome, nome);
    strcpy(funcionario->cargo, cargo);
    funcionario->salario = salario;
    funcionario->planoSaude = planoSaude;

    funcionario->prox = empresa->inicio;
    empresa->inicio = funcionario;

    fprintf(arquivo, "%i|%s|%s|%.2f|%i", funcionario->id, funcionario->nome, funcionario->cargo, funcionario->salario, funcionario->planoSaude);
    fclose(arquivo);
}

//Função que listará os funcionários cadastrados
void listarFuncionarios(Empresa *empresa)
{
    if(not empresa->inicio){
        printf("\nERRO: Nao ha funcionarios cadastrados\n");
    }

    printf("\n========FUNCIONARIOS CADASTRADOS========\n");
    Funcionario *atual = empresa->inicio;
    while(atual){
        printf("ID: %i\nNome: %s\nCargo: %s\nSalario: %f\nPlano de saude: ", atual->id, atual->nome, atual->cargo, atual->salario);

        if(atual->planoSaude == 1){
            printf("Sim\n");
        } else{
            printf("Nao\n");
        }
        printf("----------------------------------\n");
        atual = atual->prox;
    }
}

//Função para limpar a lista que contem todos os funcionários cadastrados
void limparFuncionarios(Empresa *empresa)
{
    Funcionario *atual = empresa->inicio;
    empresa->inicio = atual->prox;

    if(atual == NULL){
        return;
    }

    while(atual != NULL){
        free(atual);
        atual = empresa->inicio;
        empresa->inicio = atual->prox; //nesta parte aqui, você poderia colocar como sendo também assim: empresa->inicio = empresa->prox.
    }
}
