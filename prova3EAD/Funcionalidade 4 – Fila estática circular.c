#define MAX_CLIENTES 50

typedef struct {
    int   codigo_cliente;
    int   codigo_imovel;
    float valor_ofertado;
    char  tipo_negociacao[20];
} Cliente;

typedef struct {
    Cliente elementos[MAX_CLIENTES];
    int     inicio;
    int     fim;
    int     tamanho;
} FilaClientes;

int desenfileirar(FilaClientes *F, Cliente *removido) {
    if (F->tamanho == 0) return -1; // fila vazia

    *removido = F->elementos[F->inicio];
    F->inicio = (F->inicio + 1) % MAX_CLIENTES;
    F->tamanho--;

    printf("Código do cliente: %d\n", removido->codigo_cliente);
    printf("Código do imóvel:  %d\n", removido->codigo_imovel);
    printf("Valor ofertado:    R$ %.2f\n", removido->valor_ofertado);
    printf("Tipo de negociação: %s\n", removido->tipo_negociacao);
    return 1;
}