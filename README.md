# Exchange de Criptomoedas

Projeto da disciplina CCP230 (Desenvolvimento de Algoritmos) do Centro Universitário FEI.
Simulador de uma exchange de criptomoedas (Bitcoin, Ethereum e Ripple) em linguagem C, executado pelo console, com todos os dados salvos em arquivos de texto.

**Autor:** Nicolas Chagas Pereira

## Como compilar e executar

```
gcc main.c -o exchange
./exchange
```

No Windows, execute com `exchange.exe`. Os arquivos `.txt` precisam estar na mesma pasta de onde o programa é executado.

## Arquivos

| Arquivo | Conteúdo | Formato |
|---|---|---|
| `main.c` | Código-fonte do programa | |
| `investidores.txt` | Dados e saldos dos investidores | `cpf;nome;email;senha;reais;bitcoin;ethereum;ripple` |
| `cotacoes.txt` | Cotação atual de cada moeda, em reais | `btc;eth;xrp` |
| `extrato.txt` | Histórico de operações (gerado pelo programa) | `cpf;data;hora;sinal;valor;moeda;cotacao;taxa;reais;btc;eth;xrp` |

## Funcionalidades

(a completar)

## Investidores de teste

(a completar)
