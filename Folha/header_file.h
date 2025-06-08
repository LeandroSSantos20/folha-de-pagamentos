#ifndef HEADER_FILE_H
#define HEADER_FILE_H

//Typedef para a struct que conterá as informações dos funcionários
typedef struct Funcionario Funcionario; 

//Typedef para a struct que conterá o início da fila que conterá os funcionários
typedef struct Empresa Empresa;

//Função para criar a struct que conterá o início da lista
Empresa *criarEmpresa();

//Função para armazenar os funcionários cadastrados na empresa dentro da lista
void extrairFuncionarios(Empresa *empresa);

//Função para cadastrar funcionário na empresa por meio da lista
void cadastrarFuncionario(Empresa *empresa, int id, const char *nome, const char *cargo, float salario, int planoSaude);

//Função que listará os funcionários cadastrados
void listarFuncionarios(Empresa *empresa);

//Função para limpar a lista que conterá todos os funcionários cadastrados
void limparFuncionarios(Empresa *empresa);

#endif