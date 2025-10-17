/*
 * =================================================================================
 * Desafio Nível 1: Novato - Mochila com Vetor
 * =================================================================================
 * Este código implementa os requisitos do Nível 1:
 * - Uso de struct 'Item' [cite: 521]
 * - Vetor (lista estática) com capacidade para 10 itens [cite: 522, 536]
 * - Funções de cadastro, remoção, listagem e busca sequencial [cite: 537]
 * - Documentação e manutenibilidade [cite: 530, 531]
 */

#include <stdio.h>  // Para printf, scanf, fgets, getchar
#include <string.h> // Para strcmp, strcpy
#include <stdlib.h> // Para system("cls") ou system("clear") (opcional)

// Define uma capacidade máxima para a mochila (lista estática) [cite: 46]
#define CAPACIDADE_MOCHILA 10

/*
 * 1. Criação da struct [cite: 521]
 * Define uma struct chamada Item com os campos solicitados.
 */
struct Item {
    char nome[30];
    char tipo[20];
    int quantidade;
};

// --- Protótipos das Funções ---
void exibirMenu();
void inserirItem(struct Item mochila[], int *numItens);
void removerItem(struct Item mochila[], int *numItens);
void listarItens(const struct Item mochila[], int numItens);
void buscarItem(const struct Item mochila[], int numItens);
void limparBuffer();

// --- Função Principal ---
int main() {
    // 3. Vetor de structs: Cria um vetor para armazenar os itens [cite: 536]
    struct Item mochila[CAPACIDADE_MOCHILA];
    
    // Variável para controlar o número real de itens na mochila
    int numItens = 0;
    int opcao;

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparBuffer(); // Limpa o buffer de entrada (o '\n' deixado pelo scanf)

        switch (opcao) {
            case 1:
                inserirItem(mochila, &numItens);
                break;
            case 2:
                removerItem(mochila, &numItens);
                break;
            case 3:
                listarItens(mochila, numItens);
                break;
            case 4:
                buscarItem(mochila, numItens);
                break;
            case 5:
                printf("\nSaindo do gerenciador da mochila...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

        if (opcao != 5) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }

    } while (opcao != 5);

    return 0;
}

// --- Implementação das Funções ---

// Usabilidade: Mostra um menu claro para o jogador [cite: 528]
void exibirMenu() {
    // system("cls"); // Descomente no Windows
    // system("clear"); // Descomente no Linux/Mac
    printf("\n--- Mochila de Sobrevivencia (Vetor) ---\n");
    printf("Itens na mochila: %d/%d\n", 0, CAPACIDADE_MOCHILA); // (Placeholder, numItens é local no main)
    printf("---------------------------------------\n");
    printf("1. Adicionar item\n");
    printf("2. Remover item\n");
    printf("3. Listar itens\n");
    printf("4. Buscar item\n");
    printf("5. Sair\n");
    printf("Escolha uma opcao: ");
}

/*
 * 2. Cadastro de itens [cite: 522]
 * Função para inserir um novo item no vetor (lista estática).
 */
void inserirItem(struct Item mochila[], int *numItens) {
    // Verifica se a lista estática (vetor) está cheia [cite: 59, 63]
    if (*numItens >= CAPACIDADE_MOCHILA) {
        printf("\nErro: Mochila cheia! Nao e possivel adicionar mais itens.\n");
        return;
    }

    // Se há espaço, solicita os dados do novo item
    printf("\n--- Adicionando Novo Item ---\n");
    struct Item novoItem;

    printf("Digite o nome do item: ");
    fgets(novoItem.nome, 30, stdin);
    novoItem.nome[strcspn(novoItem.nome, "\n")] = 0; // Remove o '\n' do fgets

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
    
    printf("\nItem '%s' adicionado com sucesso!\n", novoItem.nome);
}

/*
 * 3. Remoção de itens [cite: 523]
 * Remove um item com base no nome.
 * Em vetores, a remoção exige deslocar elementos[cite: 336].
 */
void removerItem(struct Item mochila[], int *numItens) {
    if (*numItens == 0) {
        printf("\nMochila vazia. Nao ha itens para remover.\n");
        return;
    }

    char nomeBusca[30];
    printf("\n--- Removendo Item ---\n");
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

        // Desloca todos os elementos seguintes uma posição para trás [cite: 336]
        for (int i = indiceEncontrado; i < (*numItens - 1); i++) {
            mochila[i] = mochila[i + 1];
        }

        // Decrementa o número total de itens
        (*numItens)--;
        printf("Item removido com sucesso!\n");
    } else {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

/*
 * 4. Listagem dos itens registrados [cite: 524]
 * Percorre o vetor e exibe os dados de cada item.
 * Baseado na lógica de "Navegação"[cite: 364].
 */
void listarItens(const struct Item mochila[], int numItens) {
    printf("\n\n=======================================");
    printf("\n|       Itens na Mochila       |");
    printf("\n=======================================\n");

    if (numItens == 0) {
        printf("\nMochila vazia.\n");
    } else {
        // Usa um laço 'for' para percorrer o vetor [cite: 539]
        for (int i = 0; i < numItens; i++) {
            printf("\n>> Item %d:\n", i + 1);
            printf("   - Nome: %s\n", mochila[i].nome);
            printf("   - Tipo: %s\n", mochila[i].tipo);
            printf("   - Qtd.: %d\n", mochila[i].quantidade);
        }
    }
}

/*
 * 5. Busca sequencial [cite: 525]
 * Implementa a busca linear [cite: 398] para encontrar um item pelo nome.
 * O código é baseado no exemplo 'buscaLinear' do PDF[cite: 419, 474].
 */
void buscarItem(const struct Item mochila[], int numItens) {
    char nomeBusca[30];
    printf("\n--- Buscando Item ---\n");
    printf("Digite o nome do item a buscar: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0; // Remove o '\n'

    int indiceEncontrado = -1;
    
    // Lógica da busca sequencial: percorre o vetor comparando item por item [cite: 399, 414]
    for (int i = 0; i < numItens; i++) {
        // Compara cada elemento com o valor buscado [cite: 414]
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            indiceEncontrado = i;
            break; // Retorna a posição (índice) [cite: 415]
        }
    }

    if (indiceEncontrado != -1) {
        // Encontrando, retorna à posição [cite: 415]
        printf("\n--- Item Encontrado! ---\n");
        printf("   - Nome: %s\n", mochila[indiceEncontrado].nome);
        printf("   - Tipo: %s\n", mochila[indiceEncontrado].tipo);
        printf("   - Qtd.: %d\n", mochila[indiceEncontrado].quantidade);
    } else {
        // Não encontrando, retornar -1 (ou indicar falha) [cite: 416]
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

// Função utilitária para limpar o buffer de entrada (stdin)
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}