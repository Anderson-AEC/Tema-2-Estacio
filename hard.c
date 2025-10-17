/*
 * =================================================================================
 * Desafio Nível 3: Mestre - Torre de Fuga e Análise de Ordenação
 * =================================================================================
 * Este código implementa os requisitos do Nível 3:
 * - Struct 'Componente' [cite: 1221]
 * - Cadastro de até 20 componentes [cite: 1223]
 * - Funções de ordenação:
 * - Bubble Sort por Nome [cite: 1226]
 * - Insertion Sort por Tipo [cite: 1227]
 * - Selection Sort por Prioridade [cite: 1228]
 * - Medição de desempenho (comparações e tempo) 
 * - Busca Binária por Nome (após ordenar por nome) [cite: 1230]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Para medir o tempo de execução (clock()) [cite: 1234, 1246]

#define MAX_COMPONENTES 20

/*
 * 1. Criação da struct 'Componente' [cite: 1221]
 */
struct Componente {
    char nome[30];
    char tipo[20];
    int prioridade; // Prioridade de 1 a 10
};

// --- Protótipos das Funções ---
void limparBuffer();
void cadastrarComponente(struct Componente torre[], int *numComponentes);
void mostrarComponentes(const struct Componente torre[], int numComponentes);
void copiarVetor(const struct Componente original[], struct Componente copia[], int tamanho);

// Protótipos - Ordenação [cite: 1247-1250]
long bubbleSortNome(struct Componente torre[], int tamanho);
long insertionSortTipo(struct Componente torre[], int tamanho);
long selectionSortPrioridade(struct Componente torre[], int tamanho);
void trocarComponentes(struct Componente *a, struct Componente *b);

// Protótipo - Busca [cite: 1251]
void buscaBinariaPorNome(const struct Componente torre[], int tamanho);


// --- Função Principal ---
int main() {
    struct Componente torreOriginal[MAX_COMPONENTES];
    struct Componente torreCopia[MAX_COMPONENTES]; // Vetor auxiliar para testes
    int numComponentes = 0;
    int opcao;
    int ordenadoPorNome = 0; // Flag para busca binária

    do {
        // system("cls");
        printf("\n\n--- Montagem da Torre de Fuga (Nivel Mestre) ---\n");
        printf("Componentes cadastrados: %d/%d\n", numComponentes, MAX_COMPONENTES);
        printf("--------------------------------------------------\n");
        printf("1. Cadastrar componente\n");
        printf("2. Listar componentes (Estado Atual)\n");
        printf("--- Estrategias de Ordenacao ---\n");
        printf("3. Ordenar por NOME (Bubble Sort) [cite: 1226]\n");
        printf("4. Ordenar por TIPO (Insertion Sort) [cite: 1227]\n");
        printf("5. Ordenar por PRIORIDADE (Selection Sort) [cite: 1228]\n");
        printf("--- Missao Final ---\n");
        printf("6. Buscar Componente-Chave por NOME (Busca Binaria) [cite: 1230]\n");
        printf("7. Sair\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        long comparacoes = 0;
        clock_t inicio, fim;
        double tempoGasto;

        ordenadoPorNome = (opcao == 3) ? 1 : (opcao != 6 && opcao != 2) ? 0 : ordenadoPorNome;

        switch (opcao) {
            case 1:
                cadastrarComponente(torreOriginal, &numComponentes);
                break;
            case 2:
                mostrarComponentes(torreOriginal, numComponentes);
                break;
            
            // --- Bloco de Ordenação e Análise de Desempenho ---
            case 3: // Bubble Sort
                copiarVetor(torreOriginal, torreCopia, numComponentes);
                inicio = clock(); // Medir tempo [cite: 1234]
                comparacoes = bubbleSortNome(torreCopia, numComponentes);
                fim = clock();
                tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
                
                printf("\n--- Ordenado por Nome (Bubble Sort) --- [cite: 1236]\n");
                mostrarComponentes(torreCopia, numComponentes);
                printf("Desempenho: %ld comparacoes | Tempo: %f segundos \n", comparacoes, tempoGasto);
                break;
            case 4: // Insertion Sort
                copiarVetor(torreOriginal, torreCopia, numComponentes);
                inicio = clock();
                comparacoes = insertionSortTipo(torreCopia, numComponentes);
                fim = clock();
                tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

                printf("\n--- Ordenado por Tipo (Insertion Sort) --- [cite: 1236]\n");
                mostrarComponentes(torreCopia, numComponentes);
                printf("Desempenho: %ld comparacoes | Tempo: %f segundos \n", comparacoes, tempoGasto);
                break;
            case 5: // Selection Sort
                copiarVetor(torreOriginal, torreCopia, numComponentes);
                inicio = clock();
                comparacoes = selectionSortPrioridade(torreCopia, numComponentes);
                fim = clock();
                tempoGasto = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

                printf("\n--- Ordenado por Prioridade (Selection Sort) --- [cite: 1236]\n");
                mostrarComponentes(torreCopia, numComponentes);
                printf("Desempenho: %ld comparacoes | Tempo: %f segundos \n", comparacoes, tempoGasto);
                break;
            
            // --- Bloco de Busca ---
            case 6:
                if (!ordenadoPorNome) {
                    printf("\nERRO: A busca binaria so funciona com o vetor ordenado por NOME[cite: 1230].\n");
                    printf("Use a Opcao 3 primeiro.\n");
                } else {
                    // A busca binária deve ser feita na 'torreCopia' que foi ordenada por nome.
                    // (Em um sistema real, você buscaria na cópia ou re-ordenaria a original)
                    // Para este desafio, vamos assumir que a última ação foi a Opção 3.
                    printf("\nATENCAO: A busca sera realizada na ultima lista ordenada por NOME.\n");
                    buscaBinariaPorNome(torreCopia, numComponentes);
                }
                break;

            case 7:
                printf("\nMissao (por enquanto) abortada. Voltando...\n");
                break;
            default:
                printf("\nComando invalido!\n");
        }
        
        if (opcao != 7) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }

    } while (opcao != 7);

    return 0;
}

// --- Funções Auxiliares ---

// 2. Entrada dos dados [cite: 1223]
void cadastrarComponente(struct Componente torre[], int *numComponentes) {
    if (*numComponentes >= MAX_COMPONENTES) {
        printf("\nErro: Limite de componentes atingido.\n");
        return;
    }
    printf("\n--- Cadastrar Componente (Ex: 'Chip Central', 'Propulsor', 5) ---\n");
    printf("Nome: ");
    fgets(torre[*numComponentes].nome, 30, stdin);
    torre[*numComponentes].nome[strcspn(torre[*numComponentes].nome, "\n")] = 0;

    printf("Tipo (Controle, Suporte, Propulsao): ");
    fgets(torre[*numComponentes].tipo, 20, stdin);
    torre[*numComponentes].tipo[strcspn(torre[*numComponentes].tipo, "\n")] = 0;
    
    printf("Prioridade (1-10): ");
    scanf("%d", &torre[*numComponentes].prioridade);
    limparBuffer();
    
    (*numComponentes)++;
    printf("Componente cadastrado!\n");
}

// 6. Montagem final (Listagem) [cite: 1236, 1252]
void mostrarComponentes(const struct Componente torre[], int numComponentes) {
    if (numComponentes == 0) {
        printf("\nNenhum componente cadastrado.\n");
        return;
    }
    printf("\n-------------------------------------------------------------");
    printf("\n%-20s | %-15s | %-10s", "NOME", "TIPO", "PRIORIDADE");
    printf("\n-------------------------------------------------------------\n");
    for (int i = 0; i < numComponentes; i++) {
        printf("%-20s | %-15s | %-10d\n", torre[i].nome, torre[i].tipo, torre[i].prioridade);
    }
    printf("-------------------------------------------------------------\n");
}

// Cria uma cópia do vetor original para não perder a ordem de cadastro
void copiarVetor(const struct Componente original[], struct Componente copia[], int tamanho) {
    for (int i = 0; i < tamanho; i++) {
        copia[i] = original[i];
    }
}

// Função de troca[cite: 992], adaptada para 'Componente'
void trocarComponentes(struct Componente *a, struct Componente *b) {
    struct Componente temp = *a;
    *a = *b;
    *b = temp;
}

// --- Funções de Ordenação ---

/* * 3. Bubble Sort por Nome [cite: 1226]
 * Baseado no exemplo do PDF [cite: 1062-1069].
 */
long bubbleSortNome(struct Componente torre[], int tamanho) {
    long comparacoes = 0;
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - 1 - i; j++) {
            comparacoes++; // [cite: 1233]
            if (strcmp(torre[j].nome, torre[j + 1].nome) > 0) {
                trocarComponentes(&torre[j], &torre[j + 1]);
            }
        }
    }
    return comparacoes;
}

/*
 * 3. Insertion Sort por Tipo [cite: 1227]
 * Baseado no exemplo do PDF [cite: 1116-1127].
 */
long insertionSortTipo(struct Componente torre[], int tamanho) {
    long comparacoes = 0;
    for (int i = 1; i < tamanho; i++) {
        struct Componente chave = torre[i]; // [cite: 1118]
        int j = i - 1;

        // Move os elementos maiores que a chave [cite: 1120]
        // (Adaptado com 'comparacoes++' e 'strcmp')
        while (j >= 0) {
            comparacoes++; // [cite: 1233]
            if (strcmp(torre[j].tipo, chave.tipo) > 0) {
                torre[j + 1] = torre[j]; // [cite: 1122]
                j--;
            } else {
                break; // Encontrou a posição
            }
        }
        torre[j + 1] = chave; // [cite: 1125]
    }
    return comparacoes;
}

/*
 * 3. Selection Sort por Prioridade [cite: 1228]
 * Baseado no exemplo do PDF [cite: 1170-1182].
 */
long selectionSortPrioridade(struct Componente torre[], int tamanho) {
    long comparacoes = 0;
    for (int i = 0; i < tamanho - 1; i++) {
        int indiceMenor = i; // [cite: 1184]
        
        // Encontra o menor valor entre os restantes [cite: 1146, 1185]
        for (int j = i + 1; j < tamanho; j++) {
            comparacoes++; // [cite: 1233]
            // Compara pela prioridade (int)
            if (torre[j].prioridade < torre[indiceMenor].prioridade) {
                indiceMenor = j;
            }
        }
        
        // Troca o menor encontrado com a posição atual (apenas uma troca) [cite: 1186]
        if (i != indiceMenor) {
            trocarComponentes(&torre[i], &torre[indiceMenor]);
        }
    }
    return comparacoes;
}


/*
 * 4. Busca Binária por Nome [cite: 1230]
 * Baseado no exemplo do PDF [cite: 820-835].
 */
void buscaBinariaPorNome(const struct Componente torre[], int tamanho) {
    char nomeBusca[30];
    printf("\n--- Buscar Componente-Chave (Binaria) ---\n");
    printf("Digite o nome do componente-chave: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0; 

    int indiceEncontrado = -1;
    long comparacoes = 0;
    int inicio = 0;
    int fim = tamanho - 1; /* cite: 821 */

    while (inicio <= fim) {
        comparacoes++;
        int meio = (inicio + fim) / 2;
        int comp = strcmp(torre[meio].nome, nomeBusca);

        if (comp == 0) {
            indiceEncontrado = meio;
            break;
        } else if (comp < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    printf("\nBusca Binaria finalizada. %ld comparacoes.\n", comparacoes);
    if (indiceEncontrado != -1) {
        printf("\n*** COMPONENTE-CHAVE ENCONTRADO! *** [cite: 1237]\n");
        printf("   - Nome: %s\n", torre[indiceEncontrado].nome);
        printf("   - Tipo: %s\n", torre[indiceEncontrado].tipo);
        printf("   - Prioridade: %d\n", torre[indiceEncontrado].prioridade);
        printf("Torre de Fuga pronta para ativacao!\n");
    } else {
        printf("\nFALHA NA MISSAO: Componente-chave '%s' nao localizado.\n", nomeBusca);
    }
}


// Função utilitária para limpar o buffer de entrada (stdin)
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}