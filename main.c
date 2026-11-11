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
typedef struct{
    double bitcoin, ethereum, ripple;
}Cotacoes;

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
    int i;
    if (f == NULL){
        printf("Erro: nao foi possivel abrir o investidores.txt\n");
        return;
    }
    for (i = 0; i < total; i++){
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
    int tentativa, i;

    for (tentativa = 1; tentativa <= 3; tentativa++)
    {
        printf("CPF (somente numero): \n");
        scanf("%49s", cpf); // %49s le no maximo 49 caracteres, para nao estourar o vetor
        limpar_buffer(); // tira o Enter que ficou no teclado

        printf("Senha (6 digitos): \n");
        scanf("%49s", senha);
        limpar_buffer();

        // Um for para percorrer todos os investidores, tentando achar o CPF e senha exata
        for (i = 0; i < total; i++)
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
void mostrar_saldo(Investidor inv) // Mostra o saldo das quatro moedas
{
    printf("Reais: %.2f\n", inv.reais);
    printf("Bitcoin: %.8f\n", inv.bitcoin);
    printf("Ethereum: %.8f\n", inv.ethereum);
    printf("Ripple: %.8f\n", inv.ripple);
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
    mostrar_saldo(inv);
}
int ler_valor(double *valor) // Ler o valor numerico e guarda no ponteiro *valor, e devolve 1 se digitou certo e 0 se digitou outra coisa
{
    int ok = scanf("%lf", valor);
    limpar_buffer();
    return ok == 1;
}
void registrar_extrato(Investidor inv, char sinal, double valor, char moeda[], double cotacao, double taxa) // Acrescenta uma linha no fim do extrato.txt com a operacao e os saldos DEPOIS dela
{
    FILE *f = fopen("extrato.txt", "a"); // append, escreve no fim sem apagar o que ja existe
    if (f == NULL)
    {
        printf("Erro: nao foi possivel gravar extrato.txt\n");
        return;
    }

    time_t agora = time(NULL); // segundos desde 1970
    struct tm *t = localtime(&agora); // quebra o tempo em dia, mes, ano, hora, minutos

    fprintf(f, "%s;%02d-%02d-%04d;%02d:%02d;%c;%.2f;%s;%.2f;%.2f;%.2f;%.8f;%.8f;%.8f\n",
            inv.cpf, t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, t->tm_hour, t->tm_min,
            sinal, valor, moeda, cotacao, taxa,
            inv.reais, inv.bitcoin, inv.ethereum, inv.ripple);

    fclose(f);
}
void depositar(Investidor lista[], int total, int logado) // soma um valor em reais ao saldo do investidor logado
{
    double valor;

    printf("Valor do deposito: R$ ");
    if (!ler_valor(&valor) || valor <= 0)
    {
        printf("Valor Invalido.\n");
        return;
    }

    lista[logado].reais += valor;
    salvar_investidores(lista, total); // grava o novo saldo no arquivo
    registrar_extrato(lista[logado], '+', valor, "REAL", 0.0, 0.0);

    printf("\nDeposito realizado!\n");
    mostrar_saldo(lista[logado]);
}
void sacar(Investidor lista[], int total, int logado) // Tira o valor em reais do saldo, nao podendo ficar negativo
{
    double valor;

    printf("Valor do saque: R$ ");
    if (!ler_valor(&valor) || valor <= 0)
    {
        printf("Valor Invalido.\n");
        return;
    }
    
    if (valor > lista[logado].reais)
    {
        printf("Saldo insuficiente.\n");
        return;
    }

    lista[logado].reais -= valor;
    salvar_investidores(lista, total);
    registrar_extrato(lista[logado], '-', valor, "REAL", 0.0, 0.0);

    printf("\nSaque realizado!\n");
    mostrar_saldo(lista[logado]);
}
void consultar_extrato(Investidor inv) // Pede a senha e mostra so as operacoes do investidor logado, lendo o extrato.txt por linha
{
    if (!confirmar_senha(inv))
    {
        printf("Senha Incorreta.\n");
        return;
    }

    FILE *f = fopen("extrato.txt", "r");
    if (f == NULL) // arquivo so existe depois da primeira operacao
    {
        printf("Nenhuma operacao registrada ainda.\n");
        return;
    }

    printf("\nNome: %s\n", inv.nome);
    printf("CPF: %.3s.%.3s.%.3s-%.2s\n", inv.cpf, inv.cpf + 3, inv.cpf + 6, inv.cpf + 9);

    char linha[300];
    int encontrou = 0; // vira 1 se achar pelo menos uma operacao do investidor

    while (fgets(linha, sizeof(linha), f) != NULL) // fgets le uma linha inteira por vez e devolve NULL quando o arquivo acaba
    {
        char cpf[12], data[11], hora[6], sinal, moeda[10];
        double valor, cotacao, taxa, reais, bitcoin, ethereum, ripple;

        // sscanf funciona como o fscanf, mas le de um texto (a linha) em vez de um arquivo
        int lidos = sscanf(linha, "%11[^;];%10[^;];%5[^;];%c;%lf;%9[^;];%lf;%lf;%lf;%lf;%lf;%lf",
                            cpf, data, hora, &sinal, &valor, moeda, &cotacao, &taxa,
                            &reais, &bitcoin, &ethereum, &ripple);
        
        if (lidos == 12 && strcmp(cpf, inv.cpf) == 0)
        {
            printf("%s %s %c %.2f %s CT: %.2f TX: %.2f\nREAL: %.2f\nBITCOIN: %.8f\nETHEREUM: %.8f\nRIPPLE: %.8f\n",
                    data, hora, sinal, valor, moeda, cotacao, taxa, reais, bitcoin, ethereum, ripple);
            encontrou = 1;
        }
    }

    if (!encontrou)
    {
        printf("Nenhuma operacao registrada.\n");
    }

    fclose(f);
}
int carregar_cotacoes(Cotacoes *c) // Le a linha do cotacoes.txt e guarda em *c, devolve 1 se leu os tres valores e 0 se deu erro
{
    FILE *f = fopen("cotacoes.txt", "r");
    if (f == NULL)
    {
        printf("Erro: nao foi possivel abrir cotacoes.txt\n");
        return 0;
    }
    
    int lidos = fscanf(f, "%lf;%lf;%lf", &c->bitcoin, &c->ethereum, &c->ripple);
    fclose(f);

    return lidos == 3;
}
void salvar_cotacoes(Cotacoes c) // Reescreve o cotacoes.txt com os valores atuais
{
    FILE *f = fopen("cotacoes.txt", "w");
    if (f == NULL)
    {
        printf("Erro: nao foi possivel gravar as cotacoes.txt\n");
        return;
    }

    fprintf(f, "%.2f;%.2f;%.2f\n", c.bitcoin, c.ethereum, c.ripple);
    fclose(f);
}
void mostrar_cotacoes(Cotacoes c)
{
    printf("Bitcoin: R$ %.2f\n", c.bitcoin);
    printf("Ethereum: R$ %.2f\n", c.ethereum);
    printf("Ripple: R$ %.2f\n", c.ripple);
}
double variar(double valor)
{
    double fator = 0.95 + (rand() % 1001) / 10000.0;
    return valor * fator;
}
void atualizar_cotacao(Cotacoes *c)
{
    c->bitcoin = variar(c->bitcoin);
    c->ethereum = variar(c->ethereum);
    c->ripple = variar(c->ripple);

    salvar_cotacoes(*c);

    printf("\nCotacoes atualizadas:\n");
    mostrar_cotacoes(*c);
}
void comprar(Investidor lista[], int total, int logado, Cotacoes c) // Compra de uma criptomoeda com reais, e a taxa eh cobrada por cima do valor investido
{
    if (!confirmar_senha(lista[logado]))
    {
        printf("Senha Incorreta.\n");
        return;
    }

    printf("\nCotacoes atuais:\n");
    mostrar_cotacoes(c);

    printf("\n1. Bitcoin\n2. Ethereum\n3. Ripple\nMoeda: ");
    int escolha;
    if (scanf("%d", &escolha) != 1)
    {
        escolha = 0;
    }
    limpar_buffer();

    double taxa, cotacao;
    double *saldo_moeda; // aponta para o saldo da moeda escolhida dentro do investidor logado
    char sigla[10];

    switch (escolha) // define a taxa, cotacao, saldo e sigl de acordo com a moeda escolhida
    {
        case 1: taxa = COMPRA_BITCOIN; cotacao = c.bitcoin; saldo_moeda = &lista[logado].bitcoin; strcpy(sigla, "BITCOIN"); break;
        case 2: taxa = COMPRA_ETHEREUM; cotacao = c.ethereum; saldo_moeda = &lista[logado].ethereum; strcpy(sigla, "ETHEREUM"); break;
        case 3: taxa = COMPRA_RIPPLE; cotacao = c.ripple; saldo_moeda = &lista[logado].ripple; strcpy(sigla, "RIPPLE"); break;
        default:
            printf("Moeda invalida.\n");
            return;
    }

    double valor;
    printf("Valor a investir: R$ ");
    if (!ler_valor(&valor) || valor <= 0)
    {
        printf("Valor Invalido.\n");
        return;
    }

    double custo_total = valor * (1 + taxa); // valor investido + taxa

    if (custo_total > lista[logado].reais)
    {
        printf("Saldo insuficiente. Voce precisa de R$ %.2f (valor + taxa).\n", custo_total);
        return;
    }

    lista[logado].reais -= custo_total;
    *saldo_moeda += valor / cotacao;

    salvar_investidores(lista, total);
    registrar_extrato(lista[logado], '+', valor, sigla, cotacao, taxa);

    printf("\nCompra realizada!\n");
    printf("Taxa cobrada: R$ %.2f\n", valor * taxa);
    mostrar_saldo(lista[logado]);
}
void vender(Investidor lista[], int total, int logado, Cotacoes c) // Vende uma quantidade de criptomoeda e a taxa eh descontada do valor que o investidor recebe em reais
{
    if(!confirmar_senha(lista[logado]))
    {
        printf("Senha Incorreta.\n");
        return;
    }

    printf("\nCotacoes atuais:\n");
    mostrar_cotacoes(c);

    printf("\n1. Bitcoin\n2. Ethereum\n3. Ripple\nMoeda: ");
    int escolha;
    if (scanf("%d", &escolha) != 1)
    {
        escolha = 0;
    }
    limpar_buffer();

    double taxa, cotacao;
    double *saldo_moeda; // aponta para o saldo da moeda escolhida dentro do investidor logado
    char sigla[10];

    switch (escolha)
    {
        case 1: taxa = VENDA_BITCOIN; cotacao = c.bitcoin; saldo_moeda = &lista[logado].bitcoin; strcpy(sigla, "BITCOIN"); break;
        case 2: taxa = VENDA_ETHEREUM; cotacao = c.ethereum; saldo_moeda = &lista[logado].ethereum; strcpy(sigla, "ETHEREUM"); break;
        case 3: taxa = VENDA_RIPPLE; cotacao = c.ripple; saldo_moeda = &lista[logado].ripple; strcpy(sigla, "RIPPLE"); break;
        default:
            printf("Moeda invalida.\n");
            return;
    }

    double quantidade;
    printf("Quantidade a vender (voce tem %.8f): ", *saldo_moeda);
    if (!ler_valor(&quantidade) || quantidade <= 0)
    {
        printf("Valor Invalido.\n");
        return;
    }

    if (quantidade > *saldo_moeda)
    {
        printf("Saldo insuficiente.\n");
        return;
    }

    double valor_bruto = quantidade * cotacao;
    double desconto = valor_bruto * taxa;

    *saldo_moeda -= quantidade;
    lista[logado].reais += valor_bruto - desconto;

    salvar_investidores(lista, total);
    registrar_extrato(lista[logado], '-', valor_bruto, sigla, cotacao, taxa);

    printf("\nVenda realizada!\n");
    printf("Taxa cobrada: R$ %.2f\n", desconto);
    printf("Voce recebeu: R$ %.2f\n", valor_bruto - desconto);
    mostrar_saldo(lista[logado]);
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

    srand(time(NULL)); // alimenta o gerador aleatorio com a hora atual

    Cotacoes cotacoes;
    if (!carregar_cotacoes(&cotacoes))
    {
        printf("Nao foi possivel carregar as cotacoes. Encerrado.\n");
        return 1;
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
            case 2: consultar_extrato(investidores[logado]); break;
            case 3: depositar(investidores, total, logado); break;
            case 4: sacar(investidores, total, logado); break;
            case 5: comprar(investidores, total, logado, cotacoes); break;
            case 6: vender(investidores, total, logado, cotacoes); break;
            case 7: atualizar_cotacao(&cotacoes); break;
            case 8: printf("Saindo...\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 8);

    return 0;
}