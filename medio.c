/*
 * =================================================================================
 * Desafio Nível 2: Aventureiro - Vetor vs. Lista Encadeada (CORRIGIDO)
 * =================================================================================
 * Este código implementa os requisitos do Nível 2:
 * - Implementação paralela da mochila com vetor e lista encadeada
 * - Structs 'Item' e 'No'
 * - Funções de inserir, remover, listar e buscar (sequencial) em ambas
 * - Ordenação no vetor (Bubble Sort) por nome
 * - Busca Binária no vetor ordenado
 * - Contador de comparações nas buscas
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAPACIDADE_VETOR 10

// --- Estruturas de Dados ---

// 1. Criação de struct 'Item'
struct Item {
    char nome[30];
    char tipo[20];
    int quantidade;
};

/*
 * 1. Criação de struct 'No'
 * Baseado no exemplo de 'struct No' do PDF
 * Contém o 'dado' (que é um 'Item') e um ponteiro 'proximo'.
 */
struct No {
    struct Item dados;
    struct No* proximo;
};

// --- Protótipos - Funções Utilitárias ---
void limparBuffer();
void exibirMenuPrincipal();
void gerenciarMochilaVetor();
void gerenciarMochilaLista();
long g_comparacoes = 0; // Contador global de comparações

// --- Protótipos - Mochila (Vetor) ---
void inserirItemVetor(struct Item mochila[], int *numItens, int *ordenado);
void removerItemVetor(struct Item mochila[], int *numItens);
void listarItensVetor(const struct Item mochila[], int numItens);
void buscarSequencialVetor(const struct Item mochila[], int numItens);
void trocarItens(struct Item *a, struct Item *b);
void ordenarVetorNomes(struct Item mochila[], int numItens);
void buscarBinariaVetor(const struct Item mochila[], int numItens);

// --- Protótipos - Mochila (Lista Encadeada) ---
void inserirItemLista(struct No** inicio);
void removerItemLista(struct No** inicio);
void listarItensLista(const struct No* inicio);
void buscarSequencialLista(const struct No* inicio);

/*
 * =================================================================================
 * FUNÇÃO PRINCIPAL
 * =================================================================================
 */
int main() {
    int opcao;
    do {
        exibirMenuPrincipal();
        scanf("%d", &opcao);
        limparBuffer();

        switch (opcao) {
            case 1:
                gerenciarMochilaVetor();
                break;
            case 2:
                gerenciarMochilaLista();
                break;
            case 3:
                printf("\nSaindo do simulador...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 3);
    return 0;
}

// Menu para escolher a implementação (Vetor ou Lista)
void exibirMenuPrincipal() {
    // system("cls"); // Descomente no Windows
    // system("clear"); // Descomente no Linux/Mac
    printf("\n\n--- Comparacao: Vetor vs. Lista Encadeada ---\n");
    printf("Escolha a implementacao da mochila:\n");
    printf("1. Mochila com Vetor (Lista Sequencial)\n");
    printf("2. Mochila com Lista Encadeada (Dinamica)\n");
    printf("3. Sair\n");
    printf("Escolha uma opcao: ");
}

/*
 * =================================================================================
 * SEÇÃO: MOCHILA COM VETOR (LISTA SEQUENCIAL)
 * =================================================================================
 */
void gerenciarMochilaVetor() {
    struct Item mochila[CAPACIDADE_VETOR];
    int numItens = 0;
    int ordenado = 1; // Flag para controlar se a busca binária é válida
    int opcao;

    do {
        // system("cls");
        printf("\n--- Mochila (VETOR) | Itens: %d/%d | Ordenado: %s ---\n", numItens, CAPACIDADE_VETOR, ordenado ? "Sim" : "Nao");
        printf("1. Inserir item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Ordenar por Nome (Bubble Sort)\n");
        printf("5. Buscar (Sequencial)\n");
        printf("6. Buscar (Binaria) - (Requer ordenacao!)\n");
        printf("7. Voltar ao menu principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        g_comparacoes = 0; // Reseta o contador global

        switch (opcao) {
            case 1: inserirItemVetor(mochila, &numItens, &ordenado); break;
            case 2: removerItemVetor(mochila, &numItens); break; // Passa 'ordenado' se quiser atualizar
            case 3: listarItensVetor(mochila, numItens); break;
            case 4:
                ordenarVetorNomes(mochila, numItens);
                ordenado = 1;
                printf("\nVetor ordenado por nome! %ld comparacoes realizadas.\n", g_comparacoes);
                break;
            case 5: buscarSequencialVetor(mochila, numItens); break;
            case 6:
                if (!ordenado) {
                    printf("\nERRO: O vetor nao esta ordenado. Use a Opcao 4 primeiro.\n");
                    printf("A busca binaria so funciona em dados ordenados.\n");
                } else {
                    buscarBinariaVetor(mochila, numItens);
                }
                break;
            case 7: printf("\nVoltando...\n"); break;
            default: printf("\nOpcao invalida!\n");
        }
        if (opcao != 7) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 7);
}

// ****** INÍCIO DAS FUNÇÕES CORRIGIDAS ******

void inserirItemVetor(struct Item mochila[], int *numItens, int *ordenado) {
    if (*numItens >= CAPACIDADE_VETOR) {
        printf("\nErro: Mochila (Vetor) cheia!\n");
        return;
    }

    printf("\n--- Adicionando Novo Item (Vetor) ---\n");
    struct Item novoItem;

    printf("Digite o nome do item: ");
    fgets(novoItem.nome, 30, stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = 0; // Remove o '\n'

    printf("Digite o tipo (arma, municao, cura): ");
    fgets(novoItem.tipo, 20, stdin);
    novoItem.tipo[strcspn(novoItem.tipo, "\n")] = 0;

    printf("Digite a quantidade: ");
    scanf("%d", &novoItem.quantidade);
    limparBuffer();

    // Adiciona o novo item ao final do vetor
    mochila[*numItens] = novoItem;
    
    // Incrementa o contador de itens
    (*numItens)++;
    
    // A inserção (sem ser ordenada) desordena o vetor
    *ordenado = 0; 
    
    printf("\nItem '%s' adicionado ao vetor!\n", novoItem.nome);
}

void removerItemVetor(struct Item mochila[], int *numItens) {
    if (*numItens == 0) {
        printf("\nMochila (Vetor) vazia. Nao ha itens para remover.\n");
        return;
    }

    char nomeBusca[30];
    printf("\n--- Removendo Item (Vetor) ---\n");
    printf("Digite o nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0; // Remove o '\n'

    int indiceEncontrado = -1;

    // 1. Encontrar o item (busca sequencial)
    for (int i = 0; i < *numItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            indiceEncontrado = i;
            break;
        }
    }

    // 2. Se encontrou, remover (deslocando os elementos)
    if (indiceEncontrado != -1) {
        printf("\nItem '%s' encontrado. Removendo...\n", mochila[indiceEncontrado].nome);

        for (int i = indiceEncontrado; i < (*numItens - 1); i++) {
            mochila[i] = mochila[i + 1];
        }

        (*numItens)--;
        printf("Item removido com sucesso!\n");
        // Nota: A remoção pode manter a ordem, então não mudamos a flag 'ordenado'
    } else {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

void listarItensVetor(const struct Item mochila[], int numItens) {
    printf("\n\n=======================================");
    printf("\n|     Itens na Mochila (Vetor)    |");
    printf("\n=======================================\n");

    if (numItens == 0) {
        printf("\nMochila vazia.\n");
    } else {
        // Usa um laço 'for' para percorrer o vetor
        for (int i = 0; i < numItens; i++) {
            printf("\n>> Item %d:\n", i + 1);
            printf("   - Nome: %s\n", mochila[i].nome);
            printf("   - Tipo: %s\n", mochila[i].tipo);
            printf("   - Qtd.: %d\n", mochila[i].quantidade);
        }
    }
}

// ****** FIM DAS FUNÇÕES CORRIGIDAS ******


/*
 * Função auxiliar 'trocar' para os algoritmos de ordenação.
 */
void trocarItens(struct Item *a, struct Item *b) {
    struct Item temp = *a;
    *a = *b;
    *b = temp;
}

/*
 * 4. Ordenação no vetor
 * Implementa o Bubble Sort
 */
void ordenarVetorNomes(struct Item mochila[], int numItens) {
    g_comparacoes = 0;
    if (numItens < 2) {
        printf("\nNao ha itens suficientes para ordenar.\n");
        return;
    }

    // Lógica do Bubble Sort
    for (int i = 0; i < numItens - 1; i++) {
        for (int j = 0; j < numItens - 1 - i; j++) {
            g_comparacoes++; // Conta a comparação
            // Compara os nomes
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                // Troca os itens de lugar
                trocarItens(&mochila[j], &mochila[j + 1]);
            }
        }
    }
}

/*
 * Busca Sequencial (Vetor)
 */
void buscarSequencialVetor(const struct Item mochila[], int numItens) {
    char nomeBusca[30];
    printf("\n--- Buscando (Sequencial) no Vetor ---\n");
    printf("Digite o nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    int indiceEncontrado = -1;
    g_comparacoes = 0;

    for (int i = 0; i < numItens; i++) {
        g_comparacoes++; // Conta a comparação
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            indiceEncontrado = i;
            break;
        }
    }

    printf("\nBusca Sequencial finalizada. Total de comparacoes: %ld\n", g_comparacoes);
    if (indiceEncontrado != -1) {
        printf("Item Encontrado na posicao %d!\n", indiceEncontrado);
        // (Exibe os dados do item)
    } else {
        printf("Item nao encontrado.\n");
    }
}

/*
 * 5. Busca binária (apenas no vetor)
 */
void buscarBinariaVetor(const struct Item mochila[], int numItens) {
    char nomeBusca[30];
    printf("\n--- Buscando (Binaria) no Vetor ---\n");
    printf("Digite o nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    int indiceEncontrado = -1;
    g_comparacoes = 0;

    // Lógica da Busca Binária
    int inicio = 0;
    int fim = numItens - 1;

    while (inicio <= fim) {
        g_comparacoes++; // Conta a comparação
        int meio = (inicio + fim) / 2;
        
        int comparacao = strcmp(mochila[meio].nome, nomeBusca);

        if (comparacao == 0) { // vetor[meio] == valor
            indiceEncontrado = meio;
            break;
        } else if (comparacao < 0) { // vetor[meio] < valor
            inicio = meio + 1;
        } else { // vetor[meio] > valor
            fim = meio - 1;
        }
    }

    printf("\nBusca Binaria finalizada. Total de comparacoes: %ld\n", g_comparacoes);
    if (indiceEncontrado != -1) {
        printf("Item Encontrado na posicao %d!\n", indiceEncontrado);
        // (Exibe os dados do item)
    } else {
        printf("Item nao encontrado.\n");
    }
}


/*
 * =================================================================================
 * SEÇÃO: MOCHILA COM LISTA ENCADEADA
 * =================================================================================
 */
void gerenciarMochilaLista() {
    // A 'cabeça' da lista. 'inicio' aponta para o primeiro nó, ou NULL se a lista estiver vazia.
    struct No* inicio = NULL;
    int opcao;

    do {
        // system("cls");
        printf("\n--- Mochila (LISTA ENCADEADA) ---\n");
        printf("1. Inserir item (no inicio)\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar (Sequencial)\n");
        printf("5. Voltar ao menu principal\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();

        g_comparacoes = 0; // Reseta o contador

        switch (opcao) {
            case 1: inserirItemLista(&inicio); break;
            case 2: removerItemLista(&inicio); break;
            case 3: listarItensLista(inicio); break;
            case 4: buscarSequencialLista(inicio); break;
            case 5: printf("\nVoltando...\n"); break;
            default: printf("\nOpcao invalida!\n");
        }

        if (opcao != 5) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 5);

    // ******* INÍCIO DO CÓDIGO ADICIONADO *******

    // Libera a memória de toda a lista ao sair
    struct No* atual = inicio;
    struct No* proximo;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
}

/*
 * Inserção na Lista Encadeada
 */
void inserirItemLista(struct No** inicio) {
    // 1. Alocar memória para um novo nó
    struct No* novo = (struct No*) malloc(sizeof(struct No));
    if (novo == NULL) {
        printf("\nErro de alocacao de memoria! (malloc retornou NULL)\n");
        return;
    }

    // Solicita os dados (igual ao vetor)
    printf("\n--- Adicionando Item (Lista) ---\n");
    printf("Digite o nome do item: ");
    fgets(novo->dados.nome, 30, stdin);
    novo->dados.nome[strcspn(novo->dados.nome, "\n")] = 0;
    
    printf("Digite o tipo: ");
    fgets(novo->dados.tipo, 20, stdin);
    novo->dados.tipo[strcspn(novo->dados.tipo, "\n")] = 0;
    
    printf("Digite a quantidade: ");
    scanf("%d", &novo->dados.quantidade);
    limparBuffer();

    // 3. Fazer o novo nó apontar para o antigo início
    novo->proximo = *inicio;
    
    // 4. Atualizar o ponteiro de início para o novo nó
    *inicio = novo;
    
    printf("\nItem '%s' adicionado a lista!\n", novo->dados.nome);
}

/*
 * Listagem na Lista Encadeada
 */
void listarItensLista(const struct No* inicio) {
    printf("\n\n=======================================");
    printf("\n|     Itens na Mochila (Lista)    |");
    printf("\n=======================================\n");

    if (inicio == NULL) {
        printf("\nMochila vazia.\n");
        return;
    }

    struct No* atual = (struct No*) inicio; // Ponteiro 'atual' para percorrer
    int i = 1;

    // while (atual != NULL) indica o fim da lista
    while (atual != NULL) {
        printf("\n>> Item %d:\n", i++);
        printf("   - Nome: %s\n", atual->dados.nome);
        printf("   - Tipo: %s\n", atual->dados.tipo);
        printf("   - Qtd.: %d\n", atual->dados.quantidade);
        
        // Avança para o próximo nó
        atual = atual->proximo;
    }
}

/*
 * Remoção na Lista Encadeada
 */
void removerItemLista(struct No** inicio) {
    if (*inicio == NULL) {
        printf("\nMochila vazia. Nao ha itens para remover.\n");
        return;
    }

    char nomeBusca[30];
    printf("\n--- Removendo Item (Lista) ---\n");
    printf("Digite o nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    struct No* atual = *inicio;
    struct No* anterior = NULL;

    // 1. Busca sequencial pelo nó
    while (atual != NULL && strcmp(atual->dados.nome, nomeBusca) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }

    // 2. Se não encontrou (chegou ao fim)
    if (atual == NULL) {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
        return;
    }

    // 3. Se encontrou, reajusta os ponteiros
    
    // Caso 1: O item a remover é o primeiro da lista
    if (anterior == NULL) {
        *inicio = atual->proximo; // O início agora é o segundo item
    } 
    // Caso 2: O item está no meio ou fim
    else {
        anterior->proximo = atual->proximo; // O 'anterior' pula o 'atual' e aponta para o próximo
    }

    printf("\nItem '%s' removido da lista.\n", atual->dados.nome);
    
    // 4. Libera a memória do nó removido
    free(atual);
}

/*
 * Busca Sequencial (Lista)
 */
void buscarSequencialLista(const struct No* inicio) {
    char nomeBusca[30];
    printf("\n--- Buscando (Sequencial) na Lista ---\n");
    printf("Digite o nome do item: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0;

    struct No* atual = (struct No*) inicio;
    int pos = 0;
    g_comparacoes = 0;

    while (atual != NULL) {
        g_comparacoes++; // Conta a comparação
        if (strcmp(atual->dados.nome, nomeBusca) == 0) { 
            printf("\nBusca Sequencial finalizada. Total de comparacoes: %ld\n", g_comparacoes);
            printf("--- Item Encontrado! ---\n");
            printf("   - Nome: %s\n", atual->dados.nome);
            printf("   - Tipo: %s\n", atual->dados.tipo);
            printf("   - Qtd.: %d\n", atual->dados.quantidade);
            return; // Encontrou
        }
        atual = atual->proximo;
        pos++;
    }

    printf("\nBusca Sequencial finalizada. Total de comparacoes: %ld\n", g_comparacoes);
    printf("Item nao encontrado.\n");
}

// Função utilitária para limpar o buffer de entrada (stdin)
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
    // ******* FIM DO CÓDIGO ADICIONADO *******
