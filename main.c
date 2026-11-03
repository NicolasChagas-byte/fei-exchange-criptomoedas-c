#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_MAX_INVESTIDOR 100 // numero maximo de investidor presente nos arquivos

// Taxas de COMPRA das criptomoedas
#define COMPRA_BITCOIN 0.02
#define COMPRA_ETHEREUM 0.01
#define COMPRA_RIPPLE 0.01

// Taxa de VENDA das criptomoedas
#define VENDA_BITCOIN 0.03
#define VENDA_ETHEREUM 0.02
#define VENDA_RIPPLE 0.01

typedef struct{
    char cpf[12]; // 11 digitos mais o '\0', por isso 12 posicoes
    char nome[50];
    char email[100];
    char senha[7]; // 6 digitos mais o '\0', por isso 7 posicoes
    double reais, bitcoin, ethereum, ripple;
}Investidor;

int carregar_investidores(Investidor lista[]) // Lê o arquivo para o vetor e devolve quantos investidores foram lidos
{
    FILE *f = fopen("investidores.txt", "r");

    // Checar se o arquivo existe ou se abre com algum investidor, se nao ele retorna 0 investidores
    if(f == NULL){
        printf("Erro: nao foi possivel abrir investidores.txt\n");
        return 0;
    }

    // Esse while roda a quantidade total de investidores no arquivo
    // O fscanf em %11[^;] lê até 11 caracteres, parando no primeiro ; O [^;] significa “qualquer caractere exceto ;”
    // No final o == 8 resolve o problema de ter os oito campos tudo certos para poder imprimir, se tiver menos devolve menos de 8 e o loop acaba
    int total = 0;
    while(total < NUM_MAX_INVESTIDOR &&
            fscanf(f, " %11[^;];%49[^;];%99[^;];%6[^;];%lf;%lf;%lf;%lf",
                    lista[total].cpf, lista[total].nome, lista[total].email, lista[total].senha,
                    &lista[total].reais, &lista[total].bitcoin, &lista[total].ethereum, &lista[total].ripple) == 8){
        total++;
    }

    fclose(f);
    return total;
}
void salvar_investidores(Investidor lista[], int total) // Reescreve o arquivo inteiro com o que está no vetor
{
    FILE *f = fopen("investidores.txt", "w");
    if (f == NULL){
        printf("Erro: nao foi possivel abrir o investidores.txt\n");
        return;
    }
    for (int i = 0; i < total; i++){
        fprintf(f, "%s;%s;%s;%s;%.2f;%.8f;%.8f;%.8f\n",
                lista[i].cpf, lista[i].nome, lista[i].email, lista[i].senha,
                lista[i].reais, lista[i].bitcoin, lista[i].ethereum, lista[i].ripple);
    }

    fclose(f);
}
void limpar_buffer() // Descarta o que sobrou no teclado depois de um scanf (evita ler lixo na proxima entrada)
{
    int c;

    // getchar() le um caractere por vez; o laco para quando chega no Enter ('\n') ou no fim da entrada (EOF)
    while((c = getchar()) != '\n' && c != EOF);
}
int fazer_login(Investidor lista[], int total) // Pede CPF e senha (ate 3 tentativas) e Devolve a posicao do investidor no vetor se acertar, ou -1 quando atingir 3 tentativas
{
    // Vetores maiores que o CPF e a senha de proposito: se alguem digitar mais digitos que o permitido,
    // o texto fica inteiro e o strcmp nao encontra ninguem, em vez de cortar o excesso e aceitar o login
    char cpf[50];
    char senha[50];

    for (int tentativa = 1; tentativa <= 3; tentativa++)
    {
        printf("CPF (somente numero): \n");
        scanf("%49s", cpf); // %49s le no maximo 49 caracteres, para nao estourar o vetor
        limpar_buffer(); // tira o Enter que ficou no teclado

        printf("Senha (6 digitos): \n");
        scanf("%49s", senha);
        limpar_buffer();

        // Um for para percorrer todos os investidores, tentando achar o CPF e senha exata
        for (int i = 0; i < total; i++)
        {
            // O compare string (strcmp) devolve 0 quando os dois campos estao iguais
            if (strcmp(lista[i].cpf, cpf) == 0 && strcmp(lista[i].senha, senha) == 0)
            {
                return i; // devolve a posicao do investidor
            }
        }
        printf("CPF ou senha incorreto. Tentativa %d de 3.\n\n", tentativa);
    }
    return -1; // feito para as 3 tentativas maximas para fazer login
}
void exibir_menu()
{
    printf("\n====== MENU ======\n");
    printf("1. Consultar Saldo\n");
    printf("2. Consultar Extrato\n");
    printf("3. Depositar\n");
    printf("4. Sacar\n");
    printf("5. Comprar criptomoedas\n");
    printf("6. Vender criptomoedas\n");
    printf("7. Atualizar Cotacao\n");
    printf("8. Sair\n");
    printf("Opcao: ");
}
int confirmar_senha(Investidor inv) // Pede senha de novo e confere se é a mesma do investidor logado, devolvendo 1 se entrou e 0 se errou
{
    char senha[50];

    printf("Senha (6 digitos): \n");
    scanf("%49s", senha);
    limpar_buffer();

    return strcmp(inv.senha, senha) == 0;
}
void consultar_saldo(Investidor inv)
{
    if (!confirmar_senha(inv))
    {
        printf("Senha Incorreta.\n");
        return;
    }

    printf("\nNome: %s\n", inv.nome);
    printf("CPF: %.3s.%.3s.%.3s-%.2s\n", inv.cpf, inv.cpf + 3, inv.cpf + 6, inv.cpf + 9); // CPF sai no formato certo no final 123.456.789-00
    printf("Reais: %.2f\n", inv.reais);
    printf("Bitcoin: %.8f\n", inv.bitcoin);
    printf("Ethereum: %.8f\n", inv.ethereum);
    printf("Ripple: %.8f\n", inv.ripple);
}

int main()
{
    Investidor investidores[NUM_MAX_INVESTIDOR];
    int total = carregar_investidores(investidores);

    // Nenhum investidor no arquivo o programa encerra
    if (total == 0)
    {
        printf("Nenhum investidor carregado. Encerrado.\n");
        return 1; // Indica que terminou com algum erro
    }

    int logado = fazer_login(investidores, total);
    if (logado == -1)
    {
        printf("Acesso Bloqueado apos 3 tentativas.\n");
        return 0;
    }

    printf("\nBem-vindo, %s!\n", investidores[logado].nome);

    int opcao = 0;

    // O do-while faz o menu aparecer pelo menos uma vez e repete ate escolher um dos 8 campos
    do {
        exibir_menu();

        // O scanf devolve 1 se leu um numero, se digitou uma letra, devolve 0
        if (scanf("%d", &opcao) != 1) 
        {
            opcao = 0;
        }
        limpar_buffer();

        switch (opcao)
        {
            case 1: consultar_saldo(investidores[logado]); break;
            case 2: printf("Consultar extrato - em construcao\n"); break;
            case 3: printf("Depositar - em construcao\n"); break;
            case 4: printf("Sacar - em construcao\n"); break;
            case 5: printf("Comprar criptomoedas - em construcao\n"); break;
            case 6: printf("Vender criptomoedas - em construcao\n"); break;
            case 7: printf("Atualizar cotacao - em construcao\n"); break;
            case 8: printf("Saindo...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 8);

    return 0;
}