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
    // No final o == 8 resolve o problema de ter os sete campos tudo certos para poder imprimir, se tiver menos devolve menos de 8 e o loop acaba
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

int main()
{
    Investidor investidores[NUM_MAX_INVESTIDOR];
    int total = carregar_investidores(investidores);

    printf("Investidores carregados: %d\n", total);
    for (int i = 0; i < total; i++){
        printf("%s | %s\nR$: %.2f\nBTC: %.8f\nETH: %.8f\nXRP: %.8f\n",
                investidores[i].cpf, investidores[i].nome,
                investidores[i].reais, investidores[i].bitcoin,
                investidores[i].ethereum, investidores[i].ripple);
    }

    salvar_investidores(investidores, total);
    return 0;
}