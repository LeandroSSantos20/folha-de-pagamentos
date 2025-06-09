#include <stdio.h>
#include <iso646.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "configura_empresa.c"

//struct que auxiliará na hora de cadastrar um funcionário
typedef struct{
    int id;
    char nome[100];
    char cargo[100];
    float salario;
    int planoSaude;
}dadosContrato;

//função para limpar o buffer de memória
void limparBuffer(){
    while(getchar() != '\n' and getchar() != EOF);
}

int main(){
    int opcao;
    bool loop = true;
    dadosContrato contrato;
    Empresa *empresa = criarEmpresa(); //cria a empresa
    extrairFuncionarios(empresa); //extrairá os funcionários cadastrados na empresa

    do{
        printf("\n========MENU PRINCIPAL========\n");
        printf("(1) Cadastrar funcionario\n");
        printf("(2) Ver funcionarios cadastrados\n");
        printf("(3) Pagar funcionario\n");
        printf("(4) Exibir folha de pagamentos\n");
        printf("(5) Exibir historico de pagamentos\n");
        printf("(6) Sair\n");
        printf("Informe aqui: ");
        scanf("%i", &opcao);
        limparBuffer();
        system("cls");

        switch (opcao)
        {
        case 1:
            //aqui será referente à função de cadastro
            printf("Informe o ID do funcionario: ");
            scanf("%i", &contrato.id);
            limparBuffer();

            printf("Informe o nome do funcionario: ");
            fgets(contrato.nome, 100, stdin);
            contrato.nome[strcspn(contrato.nome, "\n")] = 0;

            printf("Informe o cargo do funcionario: ");
            fgets(contrato.cargo, 100, stdin);
            contrato.cargo[strcspn(contrato.cargo, "\n")] = 0;
            
            printf("Informe o salario do funcionario: ");
            scanf("%f", &contrato.salario);
            limparBuffer();

            do{
                printf("O funcionario possui plano de saude?[1-sim / 2-nao]: ");
                scanf("%i", &contrato.planoSaude);
                limparBuffer();

                if(contrato.planoSaude != 1 and contrato.planoSaude != 2){
                    printf("Opcao invalida! Tente novamente.\n");
                    sleep(2);
                    system("cls");
                }else break;

                system("cls");

            }while(true);

            cadastrarFuncionario(empresa, contrato.id, contrato.nome, contrato.cargo, contrato.salario, contrato.planoSaude);
            break;
            
        case 2:
            //aqui será referente à função de listar os funcionários
            listarFuncionarios(empresa);
            break;
        case 3:
            //aqui será referente à função de pagamento do funcionário
            break;
        case 4:
            //aqui será referente à função de exibição da folha de pagamentos
        case 5: 
            //aqui será referente à função de exibição do histórico de pagamentos
            break;
        case 6:
            //aqui será referente à função de sair do programa
            limparFuncionarios(empresa);
            loop = false;

            break;
        default:
            break;
        }
    }while(loop);

    return 0;
}
