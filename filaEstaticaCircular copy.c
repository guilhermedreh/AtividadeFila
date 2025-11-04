#include <stdio.h>
#define MAX 10

typedef struct fila
{
    int inicio;
    int fim;
    int vetor[MAX];
} Fila;

// Inicializa    a fila
Fila inicializarFila()
{
    Fila q;
    q.inicio = 0;
    q.fim = 0;
    return q;
}

// Verifica se a fila esta vazia
int estaVazia(Fila q)
{
    return q.inicio == q.fim;
}

// Verifica se a fila esta cheia
int estaCheia(Fila q)
{
    return ((q.fim + 1) % MAX) == q.inicio;
}

// Enfileira um elemento na fila
void enfileirar(Fila *q, int valor, int *erro)
{
    if (estaCheia(*q))
    {
        *erro = 1; // Fila cheia
    }
    else
    {
        q->vetor[q->fim] = valor;
        q->fim = (q->fim + 1) % MAX;
        *erro = 0; // Sucesso
    }
}

// Desenfileira um elemento da fila
int desenfileirar(Fila *q, int *erro)
{
    if (estaVazia(*q))
    {
        *erro = 1; // Fila vazia
        return -1;
    }
    else
    {
        int valor = q->vetor[q->inicio];
        q->inicio = (q->inicio + 1) % MAX;
        *erro = 0; // Sucesso
        return valor;
    }
}

// Mostra o conteudo da fila
void mostraFila(Fila q)
{
    if (estaVazia(q))
    {
        printf("\nFila vazia!\n");
        return;
    }

    int i = q.inicio;
    printf("\nFila: ");
    while (i != q.fim)
    {
        printf("%d ", q.vetor[i]);
        i = (i + 1) % MAX;
    }
    printf("\n");
}

// Conta quantas vezes um elemento aparece na fila
int encontrarElemento(Fila q, int valor)
{
    int i = q.inicio;
    int contador = 0;

    while (i != q.fim)
    {
        if (q.vetor[i] == valor)
            contador++;
        i = (i + 1) % MAX;
    }

    return contador;
}

// Conta quantos elementos ha na fila
int contarElementos(Fila q)
{
    if (q.fim >= q.inicio)
        return q.fim - q.inicio;
    else
        return MAX - q.inicio + q.fim;
}

int main()
{
    Fila q = inicializarFila();
    int erro, comando, valor;

    do
    {
        printf("\n===== MENU DA FILA =====\n");
        printf("1. Enfileirar elemento\n");
        printf("2. Desenfileirar elemento\n");
        printf("3. Mostrar conteudo da fila\n");
       printf("4. Encontrar elemento na fila\n");
        printf("0. Sair\n");
        printf("=========================\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &comando);

        switch (comando)
        {
        case 1:
          printf("Digite o valor para enfileirar: ");
            scanf("%d", &valor);
        enfileirar(&q, valor, &erro);
            if (erro)
              printf("Fila cheia! Nao foi possivel enfileirar.\n");
            else
                printf("Elemento %d adicionado com sucesso!\n", valor);
            printf("Total de elementos: %d\n", contarElementos(q));
            break;

      case 2:
            valor = desenfileirar(&q, &erro);
            if (erro)
                printf("Fila vazia! Nao foi possivel desenfileirar.\n");
          else
                printf("Desenfileirado: %d\n", valor);
        printf("Total de elementos: %d\n", contarElementos(q));
            break;

     case 3:
            mostraFila(q);
            printf("Total de elementos: %d\n", contarElementos(q));
            break;

        case 4:
            printf("Digite o valor a procurar: ");
            scanf("%d", &valor);
            int qtd;
            qtd = encontrarElemento(q, valor);
            if (qtd == 0)
                printf("O elemento %d nao esta na fila.\n", valor);
            else
                printf("O elemento %d aparece %d vezes na fila.\n", valor, qtd);
            break;

    case 0:
            printf("Encerrando o programa...\n");
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
            break;
    }
    } while (comando != 0);

    return 0;
}
