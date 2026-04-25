#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Conta
{
    int numero;
    char nome[50];
    char senha[20];
    float saldo;
};

// ===============================
// CRIAR CONTA
// ===============================
void criarConta()
{
    FILE *arquivo;

    arquivo = fopen("contas.dat", "ab");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    struct Conta novaConta;

    printf("\n=== CRIAR CONTA ===\n");

    printf("Numero da conta: ");
    scanf("%d", &novaConta.numero);

    printf("Nome do cliente: ");
    scanf(" %[^\n]", novaConta.nome);

    printf("Crie uma senha: ");
    scanf("%s", novaConta.senha);

    novaConta.saldo = 0;

    fwrite(&novaConta, sizeof(struct Conta), 1, arquivo);

    fclose(arquivo);

    printf("Conta criada com sucesso!\n");
}

// ===============================
// LISTAR CONTAS
// ===============================
void listarContas()
{
    FILE *arquivo;

    arquivo = fopen("contas.dat", "rb");

    if(arquivo == NULL)
    {
        printf("Nenhuma conta encontrada.\n");
        return;
    }

    struct Conta conta;

    printf("\n=== CONTAS CADASTRADAS ===\n");

    while(fread(&conta, sizeof(struct Conta), 1, arquivo))
    {
        printf("\nConta: %d\n", conta.numero);
        printf("Cliente: %s\n", conta.nome);
        printf("Saldo: R$ %.2f\n", conta.saldo);
    }

    fclose(arquivo);
}

// ===============================
// LOGIN
// ===============================
int login(struct Conta *contaLogada)
{
    FILE *arquivo;

    arquivo = fopen("contas.dat", "rb");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo!\n");
        return 0;
    }

    int numero;
    char senha[20];

    printf("\n=== LOGIN ===\n");

    printf("Numero da conta: ");
    scanf("%d", &numero);

    printf("Senha: ");
    scanf("%s", senha);

    struct Conta conta;

    while(fread(&conta, sizeof(struct Conta), 1, arquivo))
    {
        if(conta.numero == numero &&
           strcmp(conta.senha, senha) == 0)
        {
            *contaLogada = conta;

            fclose(arquivo);

            printf("Login realizado com sucesso!\n");

            return 1;
        }
    }

    fclose(arquivo);

    printf("Conta ou senha incorretas.\n");

    return 0;
}

// ===============================
// DEPOSITAR
// ===============================
void depositar(struct Conta *contaLogada)
{
    FILE *arquivo;

    arquivo = fopen("contas.dat", "rb+");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    float valor;

    printf("\nValor do deposito: ");
    scanf("%f", &valor);

    struct Conta conta;

    while(fread(&conta, sizeof(struct Conta), 1, arquivo))
    {
        if(conta.numero == contaLogada->numero)
        {
            conta.saldo += valor;

            fseek(arquivo, -sizeof(struct Conta), SEEK_CUR);

            fwrite(&conta, sizeof(struct Conta), 1, arquivo);

            // atualiza conta em memória
            contaLogada->saldo = conta.saldo;

            printf("Deposito realizado!\n");

            fclose(arquivo);
            return;
        }
    }

    fclose(arquivo);
}

// ===============================
// SACAR
// ===============================
void sacar(struct Conta *contaLogada)
{
    FILE *arquivo;

    arquivo = fopen("contas.dat", "rb+");

    if(arquivo == NULL)
    {
        printf("Erro ao abrir arquivo!\n");
        return;
    }

    float valor;

    printf("\nValor do saque: ");
    scanf("%f", &valor);

    struct Conta conta;

    while(fread(&conta, sizeof(struct Conta), 1, arquivo))
    {
        if(conta.numero == contaLogada->numero)
        {
            if(conta.saldo >= valor)
            {
                conta.saldo -= valor;

                fseek(arquivo, -sizeof(struct Conta), SEEK_CUR);

                fwrite(&conta, sizeof(struct Conta), 1, arquivo);

                // atualiza memória
                contaLogada->saldo = conta.saldo;

                printf("Saque realizado!\n");
            }
            else
            {
                printf("Saldo insuficiente!\n");
            }

            fclose(arquivo);
            return;
        }
    }

    fclose(arquivo);
}

// ===============================
// MENU DA CONTA
// ===============================
void menuConta(struct Conta *contaLogada)
{
    int opcao;

    do
    {
        printf("\n=== AREA DO CLIENTE ===\n");

        printf("Cliente: %s\n", contaLogada->nome);
        printf("Saldo: R$ %.2f\n", contaLogada->saldo);

        printf("\n1 - Depositar\n");
        printf("2 - Sacar\n");
        printf("0 - Logout\n");

        printf("Escolha: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                depositar(contaLogada);
                break;

            case 2:
                sacar(contaLogada);
                break;

            case 0:
                printf("Logout realizado.\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);
}

// ===============================
// MAIN
// ===============================
int main()
{
    int opcao;

    do
    {
        printf("\n=== SISTEMA BANCARIO ===\n");

        printf("1 - Criar conta\n");
        printf("2 - Listar contas\n");
        printf("3 - Login\n");
        printf("0 - Sair\n");

        printf("Escolha: ");
        scanf("%d", &opcao);

        switch(opcao)
        {
            case 1:
                criarConta();
                break;

            case 2:
                listarContas();
                break;

            case 3:
            {
                struct Conta contaLogada;

                if(login(&contaLogada))
                {
                    menuConta(&contaLogada);
                }

                break;
            }

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while(opcao != 0);

    return 0;
}
