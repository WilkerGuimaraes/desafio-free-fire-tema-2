#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Definição da estrutura do item
struct Item {
    char nome[30];      // Nome do item
    char tipo[20];      // Tipo: arma, municao, cura, ferramenta
    int quantidade;     // Quantidade disponível
};

// Protótipos das funções
void inserirItem(struct Item mochila[], int *totalItens);
void removerItem(struct Item mochila[], int *totalItens);
void listarItens(struct Item mochila[], int totalItens);
void buscarItem(struct Item mochila[], int totalItens);
void exibirMenu();
void limparBuffer();

int main() {
    struct Item mochila[10];        // Vetor para armazenar até 10 itens
    int totalItens = 0;             // Contador de itens na mochila
    int opcao;
    
    printf("=== SISTEMA DE INVENTARIO - SOBREVIVENCIA NA ILHA ===\n\n");
    
    do {
        exibirMenu();
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        switch(opcao) {
            case 1:
                inserirItem(mochila, &totalItens);
                break;
            case 2:
                removerItem(mochila, &totalItens);
                break;
            case 3:
                listarItens(mochila, totalItens);
                break;
            case 4:
                buscarItem(mochila, totalItens);
                break;
            case 5:
                printf("\nSaindo do sistema de inventario...\n");
                break;
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        
        printf("\nPressione Enter para continuar...");
        getchar();
        
    } while(opcao != 5);
    
    return 0;
}

/**
 * Função para exibir o menu principal
 */
void exibirMenu() {
    printf("\n==========================================\n");
    printf("           MENU DO INVENTARIO\n");
    printf("==========================================\n");
    printf("1. Adicionar item a mochila\n");
    printf("2. Remover item da mochila\n");
    printf("3. Listar todos os itens\n");
    printf("4. Buscar item por nome\n");
    printf("5. Sair do sistema\n");
    printf("==========================================\n");
}

/**
 * Função para limpar o buffer do teclado
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Função para inserir um novo item na mochila
 * @param mochila: vetor de itens
 * @param totalItens: ponteiro para o contador de itens
 */
void inserirItem(struct Item mochila[], int *totalItens) {
    // Verifica se a mochila está cheia
    if (*totalItens >= 10) {
        printf("\n❌ Mochila cheia! Capacidade maxima de 10 itens atingida.\n");
        return;
    }
    
    printf("\n--- ADICIONAR NOVO ITEM ---\n");
    
    // Entrada do nome do item
    printf("Digite o nome do item: ");
    scanf("%29s", mochila[*totalItens].nome);
    limparBuffer();
    
    // Entrada do tipo do item
    printf("Digite o tipo do item (arma/municao/cura/ferramenta): ");
    scanf("%19s", mochila[*totalItens].tipo);
    limparBuffer();
    
    // Entrada da quantidade
    printf("Digite a quantidade: ");
    scanf("%d", &mochila[*totalItens].quantidade);
    limparBuffer();
    
    // Validação da quantidade
    if (mochila[*totalItens].quantidade <= 0) {
        printf("❌ Quantidade invalida! Item nao adicionado.\n");
        return;
    }
    
    (*totalItens)++;
    printf("\n✅ Item adicionado com sucesso!\n");
    
    // Exibe a lista atualizada
    listarItens(mochila, *totalItens);
}

/**
 * Função para remover um item da mochila
 * @param mochila: vetor de itens
 * @param totalItens: ponteiro para o contador de itens
 */
void removerItem(struct Item mochila[], int *totalItens) {
    // Verifica se a mochila está vazia
    if (*totalItens == 0) {
        printf("\n❌ Mochila vazia! Nenhum item para remover.\n");
        return;
    }
    
    char nomeBusca[30];
    int encontrado = 0;
    
    printf("\n--- REMOVER ITEM ---\n");
    printf("Digite o nome do item a ser removido: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    // Busca sequencial pelo item
    for (int i = 0; i < *totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            encontrado = 1;
            
            // Exibe informações do item que será removido
            printf("\nItem encontrado:\n");
            printf("  Nome: %s\n", mochila[i].nome);
            printf("  Tipo: %s\n", mochila[i].tipo);
            printf("  Quantidade: %d\n", mochila[i].quantidade);
            
            // Confirmação da remoção
            char confirmacao;
            printf("\nTem certeza que deseja remover este item? (s/n): ");
            scanf("%c", &confirmacao);
            limparBuffer();
            
            if (confirmacao == 's' || confirmacao == 'S') {
                // Remove o item deslocando os elementos
                for (int j = i; j < *totalItens - 1; j++) {
                    mochila[j] = mochila[j + 1];
                }
                (*totalItens)--;
                printf("✅ Item removido com sucesso!\n");
            } else {
                printf("Operacao cancelada.\n");
            }
            break;
        }
    }
    
    if (!encontrado) {
        printf("❌ Item '%s' nao encontrado na mochila.\n", nomeBusca);
        return;
    }
    
    // Exibe a lista atualizada
    listarItens(mochila, *totalItens);
}

/**
 * Função para listar todos os itens da mochila
 * @param mochila: vetor de itens
 * @param totalItens: número total de itens
 */
void listarItens(struct Item mochila[], int totalItens) {
    printf("\n--- ITENS NA MOCHILA (%d/10) ---\n", totalItens);
    
    if (totalItens == 0) {
        printf("Mochila vazia. Nenhum item cadastrado.\n");
        return;
    }
    
    printf("==========================================\n");
    printf("#  Nome                Tipo          Qtd\n");
    printf("------------------------------------------\n");
    
    for (int i = 0; i < totalItens; i++) {
        printf("%-2d %-19s %-12s %-4d\n", 
               i + 1, 
               mochila[i].nome, 
               mochila[i].tipo, 
               mochila[i].quantidade);
    }
    
    // Calcula estatísticas
    int totalItensCount = 0;
    for (int i = 0; i < totalItens; i++) {
        totalItensCount += mochila[i].quantidade;
    }
    
    printf("------------------------------------------\n");
    printf("Total de tipos: %d | Total de unidades: %d\n", totalItens, totalItensCount);
}

/**
 * Função para buscar um item por nome na mochila
 * @param mochila: vetor de itens
 * @param totalItens: número total de itens
 */
void buscarItem(struct Item mochila[], int totalItens) {
    // Verifica se a mochila está vazia
    if (totalItens == 0) {
        printf("\n❌ Mochila vazia! Nenhum item para buscar.\n");
        return;
    }
    
    char nomeBusca[30];
    int encontrado = 0;
    
    printf("\n--- BUSCAR ITEM ---\n");
    printf("Digite o nome do item a ser buscado: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    // Busca sequencial pelo item
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("\n✅ Item encontrado!\n");
            printf("==========================================\n");
            printf("Nome: %s\n", mochila[i].nome);
            printf("Tipo: %s\n", mochila[i].tipo);
            printf("Quantidade: %d\n", mochila[i].quantidade);
            printf("Posicao no inventario: %d\n", i + 1);
            printf("==========================================\n");
            encontrado = 1;
            break;
        }
    }
    
    if (!encontrado) {
        printf("❌ Item '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}