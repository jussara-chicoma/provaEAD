typedef struct Proposta {
    int   codigo_proposta;
    int   codigo_imovel;
    float valor_ofertado;
    char  nome_proponente[60];
    struct Proposta *prox;
} Proposta;

typedef struct {
    Proposta *inicio;
} ListaPropostas;

int inserirPropostaOrdenada(ListaPropostas *L, Proposta nova) {
    Proposta *novo = (Proposta *) malloc(sizeof(Proposta));
    if (novo == NULL) return -1;

    *novo = nova;
    novo->prox = NULL;

    // Lista vazia ou novo valor é o maior
    if (L->inicio == NULL || nova.valor_ofertado > L->inicio->valor_ofertado) {
        novo->prox = L->inicio;
        L->inicio = novo;
        return 1;
    }

    // Encontra a posição correta (ordem decrescente)
    Proposta *atual = L->inicio;
    while (atual->prox != NULL && atual->prox->valor_ofertado >= nova.valor_ofertado) {
        atual = atual->prox;
    }

    novo->prox = atual->prox;
    atual->prox = novo;
    return 1;
}