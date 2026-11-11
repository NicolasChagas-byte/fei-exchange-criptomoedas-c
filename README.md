# Exchange de Criptomoedas

Projeto da disciplina CCP230 (Desenvolvimento de Algoritmos) do Centro Universitário FEI.
Simulador de uma exchange de criptomoedas (Bitcoin, Ethereum e Ripple) em linguagem C, executado pelo console, com todos os dados salvos em arquivos de texto.

**Autor:** Nicolas Chagas Pereira

## Como compilar e executar

### Dev-C++ (ambiente da disciplina)

1. Abra o `main.c` (File > Open).
2. Compile com **F9**. O Compile Log deve mostrar 0 erros.
3. Execute com **F10**.

O Dev-C++ gera o `main.exe` na mesma pasta do `main.c`. Os arquivos `investidores.txt` e `cotacoes.txt` precisam estar nessa pasta, e o `extrato.txt` é criado pelo programa na primeira operação. Para ver os arquivos pelo Dev-C++, use File > Open e mude o filtro de tipo para All files.

Testado no Dev-C++ 5.11 (TDM-GCC 4.9.2).

### Terminal (GCC)

```
gcc main.c -o exchange
./exchange
```

No Windows, execute com `exchange.exe`.

## Arquivos

| Arquivo | Conteúdo | Formato |
|---|---|---|
| `main.c` | Código-fonte do programa | |
| `investidores.txt` | Dados e saldos dos investidores | `cpf;nome;email;senha;reais;bitcoin;ethereum;ripple` |
| `cotacoes.txt` | Cotação atual de cada moeda, em reais | `btc;eth;xrp` |
| `extrato.txt` | Histórico de operações (gerado pelo programa) | `cpf;data;hora;sinal;valor;moeda;cotacao;taxa;reais;btc;eth;xrp` |

## Funcionalidades

Após o login com CPF e senha de 6 dígitos (3 tentativas), o investidor acessa o menu:

1. **Consultar saldo**: mostra nome, CPF e os saldos em reais, Bitcoin, Ethereum e Ripple (pede a senha novamente)
2. **Consultar extrato**: lista as operações do investidor, com data, hora, cotação, taxa e saldos após cada operação (pede a senha novamente)
3. **Depositar**: soma um valor em reais ao saldo
4. **Sacar**: retira um valor em reais, sem deixar o saldo negativo
5. **Comprar criptomoedas**: investe um valor em reais em Bitcoin, Ethereum ou Ripple (pede a senha novamente); a taxa é cobrada por cima do valor investido
6. **Vender criptomoedas**: vende uma quantidade de Bitcoin, Ethereum ou Ripple (pede a senha novamente); a taxa é descontada do valor recebido
7. **Atualizar cotação**: varia aleatoriamente a cotação de cada moeda entre -5% e +5%
8. **Sair**

### Taxas

| Moeda | Compra | Venda |
|---|---|---|
| Bitcoin | 2% | 3% |
| Ethereum | 1% | 2% |
| Ripple | 1% | 1% |

Todos os dados (saldos, cotações e extrato) são gravados nos arquivos de texto a cada operação, então nada se perde ao fechar o programa.

## Investidores de teste

Os dados abaixo são fictícios, criados apenas para testar o programa.

| Nome | CPF | Senha |
|---|---|---|
| Nicolas | 12345678900 | 123456 |
| Maria | 98765432100 | 654321 |
| Lucas | 14725836910 | 159753 |
