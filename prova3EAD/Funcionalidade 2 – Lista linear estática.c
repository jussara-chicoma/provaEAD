#define MAX_IMOVEIS 100

typedef struct {
    int   codigo;
    char  endereco[80];
    float valor_venda;
    float valor_locacao;
} Imovel;

typedef struct {
    Imovel A[MAX_IMOVEIS];
    int    n;
} ListaImoveis;

int atualizarValorImovel(ListaImoveis *L, int codigo, char tipo, float novo_valor) {
    int i;
    for (i = 0; i < L->n; i++) {
        if (L->A[i].codigo == codigo) {
            float valor_anterior;

            if (tipo == 'V' || tipo == 'v') {
                valor_anterior = L->A[i].valor_venda;
                L->A[i].valor_venda = novo_valor;
            } else if (tipo == 'L' || tipo == 'l') {
                valor_anterior = L->A[i].valor_locacao;
                L->A[i].valor_locacao = novo_valor;
            } else {
                return -1; // tipo inválido
            }

            float percentual = 0.0f;
            if (valor_anterior != 0.0f)
                percentual = ((novo_valor - valor_anterior) / valor_anterior) * 100.0f;

            printf("Imóvel: %d\n", codigo);
            printf("Valor anterior: R$ %.2f\n", valor_anterior);
            printf("Novo valor:     R$ %.2f\n", novo_valor);
            printf("Reajuste:       %.2f%%\n", percentual);
            return 1;
        }
    }
    return -1; // imóvel não encontrado
}