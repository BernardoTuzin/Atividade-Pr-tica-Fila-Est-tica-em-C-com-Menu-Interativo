#include <stdio.h>
#include <stdlib.h> 
#define MAX_SIZE 11

typedef struct fila
{
    int inicio;
    int fim;
    int vetor[MAX_SIZE];
} Fila;


Fila inicializarFila()
{
    Fila q;
    q.inicio = 0;
    q.fim = 0;
    return q;
}

int tamanhoFila(Fila q)
{
    if (q.fim >= q.inicio)
    {
        return q.fim - q.inicio;
    }
    else
    {
        return (MAX_SIZE - q.inicio) + q.fim;
    }
}

int estahVazia(Fila q)
{
    return q.inicio == q.fim;
}

int estahCheia(Fila q)
{
    return ((q.fim + 1) % MAX_SIZE) == q.inicio;
}

void enfileirar(Fila *q, int valor, int *erro)
{
    if (estahCheia(*q))
    {
        *erro = 1; 
    }
    else
    {
        q->vetor[q->fim] = valor;
        q->fim = (q->fim + 1) % MAX_SIZE;
        *erro = 0; 
    }
}

int desenfileirar(Fila *q, int *erro)
{
    if (estahVazia(*q))
    {
        *erro = 1; 
        return -1; 
    }
    else
    {
        int valor = q->vetor[q->inicio];
        q->inicio = (q->inicio + 1) % MAX_SIZE;
        *erro = 0; 
        return valor;
    }
}


void mostraFila(Fila q)
{
    int i = q.inicio;
    printf("\n[ Conteudo da Fila (Total: %d) ]\n", tamanhoFila(q));
    printf("Fila: ");

    if (estahVazia(q))
    {
        printf("<Fila Vazia>");
    }
    else
    {
       
        while (i != q.fim)
        {
            printf("%d ", q.vetor[i]);
            i = (i + 1) % MAX_SIZE;
        }
    }
    printf("\n");
}


void encontrarElemento(Fila q, int elemento)
{
    int count = 0;
    int i = q.inicio;
    int tam = tamanhoFila(q);

    if (tam == 0)
    {
         printf("A fila esta vazia. Nao ha elementos para procurar.\n");
         return;
    }
    
    
    while (i != q.fim)
    {
        if (elemento == q.vetor[i])
        {
            count++;
        }
        i = (i + 1) % MAX_SIZE;
    }
    
    printf("\nO elemento %d aparece %d vez(es) na Fila.\n", elemento, count);
}

int main()
{
    Fila q = inicializarFila();
    int opcao, valor, erro, elemento_desenfileirado;

    do
    {
        printf("\n=========================\n");
        printf(" ===== MENU DA FILA =====\n");
        printf("1. Enfileirar elemento\n");
        printf("2. Desenfileirar elemento\n");
        printf("3. Mostrar conteudo da fila\n");
        printf("4. Encontrar elemento na fila\n");
        printf("0. Sair\n");
        printf("=========================\n");
        printf("Escolha uma opcao: ");

      
        if (scanf("%d", &opcao) != 1) {
           
            while (getchar() != '\n'); 
            opcao = -1; 
        }

        switch (opcao)
        {
        case 1:
            printf("Digite o valor para enfileirar: ");
            if (scanf("%d", &valor) == 1)
            {
                enfileirar(&q, valor, &erro);
                if (!erro)
                {
                    printf(" Elemento %d adicionado com sucesso!\n", valor);
                    printf("Elementos atuais na fila: %d\n", tamanhoFila(q));
                }
                else
                {
                    printf(" Erro: Fila Cheia! Nao foi possivel enfileirar %d.\n", valor);
                }
            } else {
                printf("Entrada invalida. Tente novamente.\n");
                while (getchar() != '\n'); 
            }
            break;

        case 2:
            elemento_desenfileirado = desenfileirar(&q, &erro);
            if (!erro)
            {
                printf(" Desenfileirado: %d\n", elemento_desenfileirado);
                printf("Elementos atuais na fila: %d\n", tamanhoFila(q));
            }
            else
            {
                printf(" Erro: Fila Vazia! Nao ha elementos para desenfileirar.\n");
            }
            break;

        case 3:
            mostraFila(q);
            printf("Elementos atuais na fila: %d\n", tamanhoFila(q));
            break;

        case 4:
            printf("Digite o valor a procurar: ");
            if (scanf("%d", &valor) == 1)
            {
                encontrarElemento(q, valor);
            } else {
                printf("Entrada invalida. Tente novamente.\n");
                while (getchar() != '\n'); 
            }
            break;

        case 0:
            printf("\n Encerrando o programa...\n");
            break;

        default:
            printf("\nOpcao invalida. Por favor, escolha uma opcao entre 0 e 4.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}