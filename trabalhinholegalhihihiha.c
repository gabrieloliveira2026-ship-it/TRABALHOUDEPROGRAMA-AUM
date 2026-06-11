/* ============================================== */
/* Calculadora Matemática Modular */
/* Aluno: [Nome] | Matrícula: [Número] */
/* Uso de Inteligência Artificial: */
/* O ChatGPT foi utilizado para gerar partes */
/* da implementação de funções matemáticas */
/* (variância, mediana, matrizes) e para */
/* organizar a estrutura do código. Após */
/* revisão, o código foi integrado ao programa */
/* e adaptado às especificações do projeto. */
/* ============================================== */

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX 20
#define DIM 10
#define MAX_TENTATIVAS 8
#define MIN_TAMANHO 2
#define MAX_TAMANHO 5
#define MIN_VALOR 1
#define MAX_VALOR 9

/* ========== PROTÓTIPOS ========== */
void menuPrincipal(void);

// Módulo 1
void lerVector(float v[], int n);
void exibirVector(float v[], int n);
float somaVector(float v[], int n);
float produtoVector(float v[], int n);
float mediaVector(float v[], int n);
float varianciaVector(float v[], int n);
float desvioVector(float v[], int n);
float medianaVector(float v[], int n);
void minMaxVector(float v[], int n, float *min, float *max, int *posMin, int *posMax);

// Módulo 2
int isPrimo(int n);
void classificarVector(int v[], int n, int k);

// Módulo 3
void gerarFibonacci(int v[], int n);
void gerarPotencias2(long long v[], int n);
void gerarTriangulares(int v[], int n);
float somaVectorInt(int v[], int n); // Para Fibonacci e Triangulares
float somaVectorLongLong(long long v[], int n); // Para Potências de 2

// Módulo 4
void lerMatriz(float m[][DIM], int lin, int col);
void exibirMatriz(float m[][DIM], int lin, int col);
void transporMatriz(float m[][DIM], float t[][DIM], int lin, int col);
void somarMatrizes(float a[][DIM], float b[][DIM], float c[][DIM], int lin, int col);
void multiplicarMatrizes(float a[][DIM], float b[][DIM], float c[][DIM], int lA, int cA, int cB);
float tracoMatriz(float m[][DIM], int n);
int isSimetrica(float m[][DIM], int n);

// Módulo 5
void jogoAdivinharVetor(void);
void compararVetores(int secreto[], int palpite[], int tamanho, int *exatos, int *parciais);

/* ========== MAIN ========== */
int main(void) {
    int opcao;
    srand(time(NULL));
    do {
        menuPrincipal();
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: {
                int n;
                float v[MAX];
                printf("Tamanho do vetor (2 a 20): ");
                scanf("%d", &n);
                if (n < 2 || n > 20) {
                    printf("Tamanho inválido!\n");
                    break;
                }
                lerVector(v, n);
                exibirVector(v, n);
                printf("Soma: %.2f\n", somaVector(v, n));
                printf("Produto: %.2f\n", produtoVector(v, n));
                float min, max;
                int posMin, posMax;
                minMaxVector(v, n, &min, &max, &posMin, &posMax);
                printf("Menor: %.2f (posição %d)\n", min, posMin);
                printf("Maior: %.2f (posição %d)\n", max, posMax);
                printf("Média: %.2f\n", mediaVector(v, n));
                printf("Variância: %.2f\n", varianciaVector(v, n));
                printf("Desvio padrão: %.2f\n", desvioVector(v, n));
                printf("Mediana: %.2f\n", medianaVector(v, n));
                break;
            }
            case 2: {
                int n, k;
                int v[MAX];
                printf("Tamanho do vetor (1 a 20): ");
                scanf("%d", &n);
                printf("Digite os valores inteiros:\n");
                for (int i = 0; i < n; i++)
                    scanf("%d", &v[i]);
                printf("Digite o divisor K: ");
                scanf("%d", &k);
                classificarVector(v, n, k);
                break;
            }
            case 3: {
                int op, n;
                printf("Sequências:\n1 - Fibonacci\n2 - Potências de 2\n3 - Triangulares\nEscolha: ");
                scanf("%d", &op);
                printf("Número de termos (1 a 30): ");
                scanf("%d", &n);
                if (n < 1 || n > 30) {
                    printf("N inválido.\n");
                    break;
                }
                if (op == 1) {
                    int fib[MAX];
                    gerarFibonacci(fib, n);
                    printf("Fibonacci: ");
                    for (int i = 0; i < n; i++) printf("%d ", fib[i]);
                    printf("\nSoma: %.2f\n", somaVectorInt(fib, n));
                } else if (op == 2) {
                    long long pot[MAX];
                    gerarPotencias2(pot, n);
                    printf("Potências de 2: ");
                    for (int i = 0; i < n; i++) printf("%lld ", pot[i]);
                    printf("\nSoma: %.2f\n", somaVectorLongLong(pot, n));
                } else if (op == 3) {
                    int tri[MAX];
                    gerarTriangulares(tri, n);
                    printf("Triangulares: ");
                    for (int i = 0; i < n; i++) printf("%d ", tri[i]);
                    printf("\nSoma: %.2f\n", somaVectorInt(tri, n));
                } else printf("Opção inválida.\n");
                break;
            }
            case 4: {
                int op, lin, col, lin2, col2;
                float A[DIM][DIM], B[DIM][DIM], C[DIM][DIM], T[DIM][DIM];
                printf("Operações com matrizes:\n1 - Exibir\n2 - Transposta\n3 - Somar\n4 - Multiplicar\n5 - Traço\n6 - Simétrica\nEscolha: ");
                scanf("%d", &op);
                if (op == 1 || op == 2 || op == 5 || op == 6) {
                    printf("Linhas e colunas: ");
                    scanf("%d %d", &lin, &col);
                    lerMatriz(A, lin, col);
                    if (op == 1) exibirMatriz(A, lin, col);
                    else if (op == 2) {
                        transporMatriz(A, T, lin, col);
                        exibirMatriz(T, col, lin);
                    } else if (op == 5) {
                        if (lin == col)
                            printf("Traço: %.2f\n", tracoMatriz(A, lin));
                        else
                            printf("Matriz não é quadrada!\n");
                    } else if (op == 6) {
                        if (lin == col)
                            printf("Simétrica: %s\n", isSimetrica(A, lin) ? "Sim" : "Não");
                        else
                            printf("Matriz não é quadrada!\n");
                    }
                } else if (op == 3 || op == 4) {
                    printf("Matriz A:\n");
                    printf("Linhas e colunas: ");
                    scanf("%d %d", &lin, &col);
                    lerMatriz(A, lin, col);
                    printf("Matriz B:\n");
                    printf("Linhas e colunas: ");
                    scanf("%d %d", &lin2, &col2);
                    lerMatriz(B, lin2, col2);
                    if (op == 3 && lin == lin2 && col == col2) {
                        somarMatrizes(A, B, C, lin, col);
                        exibirMatriz(C, lin, col);
                    } else if (op == 4 && col == lin2) {
                        multiplicarMatrizes(A, B, C, lin, col, col2);
                        exibirMatriz(C, lin, col2);
                    } else printf("Dimensões incompatíveis.\n");
                } else printf("Opção inválida.\n");
                break;
            }
            case 5:
                jogoAdivinharVetor();
    if (n >= 1) v[0] = 1;
    if (n >= 2) v[1] = 1;
    for (int i = 2; i < n; i++) v[i] = v[i-1] + v[i-2];
}

void gerarPotencias2(long long v[], int n) {
    v[0] = 1;
    for (int i = 1; i < n; i++) v[i] = v[i-1] * 2;
}

void gerarTriangulares(int v[], int n) {
    for (int i = 0; i < n; i++) v[i] = (i+1) * (i+2) / 2;
}

/* ========== MÓDULO 5 ========== */
void jogoAdivinharVetor(void) {
    int tamanho;
    int vetorSecreto[MAX_TAMANHO];
    int palpite[MAX_TAMANHO];
    int tentativas = 0;
    int acertou = 0;
    
    tamanho = (rand() % (MAX_TAMANHO - MIN_TAMANHO + 1)) + MIN_TAMANHO;
    
    printf("\n========================================\n");
    printf(" JOGO: ADIVINHE O VETOR \n");
    printf("========================================\n");
    printf("Um vetor secreto foi gerado! (tamanho %d)\n", tamanho);
    printf("Os valores estão entre %d e %d.\n", MIN_VALOR, MAX_VALOR);
    printf("Você tem %d tentativas para adivinhar.\n\n", MAX_TENTATIVAS);
    
    for (int i = 0; i < tamanho; i++) {
        vetorSecreto[i] = (rand() % (MAX_VALOR - MIN_VALOR + 1)) + MIN_VALOR;
    }
    
    while (tentativas < MAX_TENTATIVAS && !acertou) {
        int exatos = 0, parciais = 0;
        
        printf("\n--- Tentativa %d de %d ---\n", tentativas + 1, MAX_TENTATIVAS);
        printf("Digite %d números (1 a 9): ", tamanho);
        
        for (int i = 0; i < tamanho; i++) {
            scanf("%d", &palpite[i]);
            while (palpite[i] < MIN_VALOR || palpite[i] > MAX_VALOR) {
                printf("Valor inválido! Digite entre %d e %d: ", MIN_VALOR, MAX_VALOR);
                scanf("%d", &palpite[i]);
            }
        }
        
        compararVetores(vetorSecreto, palpite, tamanho, &exatos, &parciais);
        
        printf("\n📊 Resultado: %d acerto(s) exato(s) | %d acerto(s) parcial(is)\n", exatos, parciais);
        
        if (exatos == tamanho) {
            acertou = 1;
            printf("\n🎉 PARABÉNS! Você acertou em %d tentativa(s)! 🎉\n", tentativas + 1);
            break;
        }
        
        tentativas++;
        
        if (tentativas < MAX_TENTATIVAS) {
            printf("💡 Tentativas restantes: %d\n", MAX_TENTATIVAS - tentativas);
        }
    }
    
    if (!acertou) {
        printf("\n😔 Fim das tentativas! O vetor secreto era: ");
        for (int i = 0; i < tamanho; i++) {
            printf("%d ", vetorSecreto[i]);
        }
        printf("\n");
    }
}

void compararVetores(int secreto[], int palpite[], int tamanho, int *exatos, int *parciais) {
    int usadoSecreto[MAX_TAMANHO] = {0};
    int usadoPalpite[MAX_TAMANHO] = {0};
    
    *exatos = 0;
    *parciais = 0;
    
    for (int i = 0; i < tamanho; i++) {
        if (secreto[i] == palpite[i]) {
            (*exatos)++;
            usadoSecreto[i] = 1;
            usadoPalpite[i] = 1;
        }
    }
    
    for (int i = 0; i < tamanho; i++) {
        if (usadoPalpite[i]) continue;
        
        for (int j = 0; j < tamanho; j++) {
            if (!usadoSecreto[j] && palpite[i] == secreto[j]) {
                (*parciais)++;
                usadoSecreto[j] = 1;
                break;
            }
        }
    }
}

/* ========== MENU ========== */
void menuPrincipal(void) {
    printf("\n========================================\n");
    printf(" CALCULADORA MATEMÁTICA MODULAR \n");
    printf("========================================\n");
    printf("1 - Estatísticas de um Vetor\n");
    printf("2 - Verificações e Classificações\n");
    printf("3 - Sequências Matemáticas\n");
    printf("4 - Operações com Matrizes\n");
    printf("5 - Jogo: Adivinhe o Vetor Secreto\n");
    printf("0 - Sair\n");
    printf("----------------------------------------\n");
    printf("Escolha: ");
}
