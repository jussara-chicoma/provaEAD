
#include <stdio.h>
#include <stdlib.h>

//complexidade Big O(1) 
//A operação empilhar_alteracao() possui complexidade constante, 
//pois não percorre a pilha. Ela apenas cria uma caixa e atualiza os ponteiros.

typedef struct {
    int tipoPrecoAlterado;
    int codigoImovel;
    char dataAlteracao[11];
    double novoValor;
    double valorAnterior;
} ALTERACAO;

typedef struct cx {
    ALTERACAO elem;
    struct cx *prox;
} CAIXA;

typedef CAIXA *Ponteiro;

typedef struct {
    Ponteiro topo;
    int tamanho;
} PILHAD;

void criar_pilha_vazia(PILHAD *P);
int verifica_pilha_vazia(PILHAD P);
void ler_alteracao(ALTERACAO *X);
int empilhar_alteracao(PILHAD *P, ALTERACAO X);
void exibir_alteracao(ALTERACAO X);
void exibir_pilha(PILHAD P);
void liberar_pilha(PILHAD *P);
void funcionalidade3();

void criar_pilha_vazia(PILHAD *P) {

    P->topo = (Ponteiro) malloc(sizeof(CAIXA));

    if (P->topo == NULL) {
        printf("ERRO AO ALOCAR MEMORIA!\n");
        exit(1);
    }

    P->topo->prox = NULL;
    P->tamanho = 0;
}

int verifica_pilha_vazia(PILHAD P) {

    return (P.topo->prox == NULL);
}

void ler_alteracao(ALTERACAO *X) {

    printf("\n===== NOVA ALTERACAO DE PRECO =====\n");

    printf("Codigo do imovel: ");
    scanf("%d", &X->codigoImovel);

    do {
        printf("\nTipo de preco alterado:\n");
        printf("1 - Venda\n");
        printf("2 - Locacao\n");
        printf("Opcao: ");
        scanf("%d", &X->tipoPrecoAlterado);

        if (X->tipoPrecoAlterado != 1 &&
            X->tipoPrecoAlterado != 2) {

            printf("Tipo invalido! Digite 1 ou 2.\n");
        }

    } while (X->tipoPrecoAlterado != 1 &&
             X->tipoPrecoAlterado != 2);

    printf("Valor anterior: ");
    scanf("%lf", &X->valorAnterior);

    printf("Novo valor: ");
    scanf("%lf", &X->novoValor);

    printf("Data da alteracao (dd/mm/aaaa): ");
    scanf("%10s", X->dataAlteracao);
}

int empilhar_alteracao(PILHAD *P, ALTERACAO X) {

    Ponteiro pa;

    pa = (Ponteiro) malloc(sizeof(CAIXA));

    if (pa == NULL) {
        printf("ERRO AO ALOCAR MEMORIA!\n");
        return 0;
    }

    pa->elem = X;
    pa->prox = P->topo->prox;
    P->topo->prox = pa;

    P->tamanho++;

    printf("\nALTERACAO EMPILHADA COM SUCESSO!\n");

    return 1;
}

void exibir_alteracao(ALTERACAO X) {

    printf("\n===== ALTERACAO DE PRECO =====\n");

    printf("Codigo do imovel: %d\n", X.codigoImovel);

    if (X.tipoPrecoAlterado == 1) {
        printf("Tipo de preco: Venda\n");
    } else {
        printf("Tipo de preco: Locacao\n");
    }

    printf("Valor anterior: R$ %.2lf\n", X.valorAnterior);
    printf("Novo valor: R$ %.2lf\n", X.novoValor);
    printf("Data da alteracao: %s\n", X.dataAlteracao);

    printf("===============================\n");
}

void exibir_pilha(PILHAD P) {

    Ponteiro pa;

    if (verifica_pilha_vazia(P)) {
        printf("\nA PILHA ESTA VAZIA!\n");
    } else {

        printf("\n===== HISTORICO DE ALTERACOES =====\n");

        pa = P.topo->prox;

        while (pa != NULL) {

            exibir_alteracao(pa->elem);

            pa = pa->prox;
        }
    }
}

void liberar_pilha(PILHAD *P) {

    Ponteiro pa;

    while (!verifica_pilha_vazia(*P)) {

        pa = P->topo->prox;
        P->topo->prox = pa->prox;

        free(pa);

        P->tamanho--;
    }

    free(P->topo);

    P->topo = NULL;
}

void funcionalidade3() {

    PILHAD P;
    ALTERACAO X;
    int op;

    criar_pilha_vazia(&P);

    do {

        printf("\n===== HISTORICO DE PRECOS =====\n");
        printf("1 - Empilhar nova alteracao\n");
        printf("2 - Exibir historico de alteracoes\n");
        printf("0 - Encerrar\n");
        printf("Escolha uma opcao: ");

        scanf("%d", &op);

        switch (op) {

            case 1:

                ler_alteracao(&X);

                empilhar_alteracao(&P, X);

                printf("\nTotal de alteracoes: %d\n", P.tamanho);

                break;

            case 2:

                exibir_pilha(P);

                break;

            case 0:

                printf("\nEncerrando funcionalidade...\n");

                break;

            default:

                printf("\nOpcao invalida!\n");

                break;
        }

    } while (op != 0);

    liberar_pilha(&P);
}

int main() {

    funcionalidade3();

    return 0;
}
