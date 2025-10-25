#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura do Item
struct Item {
    char nome[30];
    char tipo[20];
    int quantidade;
};

// Estrutura do Nó para lista encadeada
struct No {
    struct Item dados;
    struct No* proximo;
};

// Variáveis globais para contagem de comparações
int comparacoes_sequencial = 0;
int comparacoes_binaria = 0;

// Protótipos das funções para VETOR
void inserirItemVetor(struct Item mochila[], int *totalItens);
void removerItemVetor(struct Item mochila[], int *totalItens);
void listarItensVetor(struct Item mochila[], int totalItens);
void buscarSequencialVetor(struct Item mochila[], int totalItens);
void ordenarVetor(struct Item mochila[], int totalItens);
void buscarBinariaVetor(struct Item mochila[], int totalItens);

// Protótipos das funções para LISTA ENCADEADA
void inserirItemLista(struct No** cabeca);
void removerItemLista(struct No** cabeca);
void listarItensLista(struct No* cabeca);
void buscarSequencialLista(struct No* cabeca);
int contarItensLista(struct No* cabeca);
void liberarLista(struct No** cabeca);

// Funções auxiliares
void exibirMenuPrincipal();
void exibirMenuEstrutura();
void limparBuffer();
void resetarContadores();

int main() {
    int opcaoPrincipal, opcaoEstrutura;
    
    // Estruturas para vetor
    struct Item mochilaVetor[10];
    int totalItensVetor = 0;
    
    // Estrutura para lista encadeada
    struct No* listaCabeca = NULL;
    
    printf("=== SISTEMA DE MOCHILA - COMPARACAO DE ESTRUTURAS ===\n\n");
    
    do {
        exibirMenuPrincipal();
        printf("\nEscolha uma opcao: ");
        scanf("%d", &opcaoPrincipal);
        limparBuffer();
        
        switch(opcaoPrincipal) {
            case 1:
                printf("\n=== TRABALHANDO COM VETOR (LISTA SEQUENCIAL) ===\n");
                do {
                    exibirMenuEstrutura();
                    printf("\nEscolha uma operacao para VETOR: ");
                    scanf("%d", &opcaoEstrutura);
                    limparBuffer();
                    
                    resetarContadores();
                    
                    switch(opcaoEstrutura) {
                        case 1:
                            inserirItemVetor(mochilaVetor, &totalItensVetor);
                            break;
                        case 2:
                            removerItemVetor(mochilaVetor, &totalItensVetor);
                            break;
                        case 3:
                            listarItensVetor(mochilaVetor, totalItensVetor);
                            break;
                        case 4:
                            buscarSequencialVetor(mochilaVetor, totalItensVetor);
                            printf("Comparacoes realizadas: %d\n", comparacoes_sequencial);
                            break;
                        case 5:
                            if (totalItensVetor > 0) {
                                ordenarVetor(mochilaVetor, totalItensVetor);
                                printf("Vetor ordenado com sucesso!\n");
                                listarItensVetor(mochilaVetor, totalItensVetor);
                            } else {
                                printf("Vetor vazio! Nada para ordenar.\n");
                            }
                            break;
                        case 6:
                            if (totalItensVetor > 0) {
                                buscarBinariaVetor(mochilaVetor, totalItensVetor);
                                printf("Comparacoes realizadas: %d\n", comparacoes_binaria);
                            } else {
                                printf("Vetor vazio! Nada para buscar.\n");
                            }
                            break;
                        case 7:
                            printf("Retornando ao menu principal...\n");
                            break;
                        default:
                            printf("Opcao invalida!\n");
                    }
                    
                    if (opcaoEstrutura != 7) {
                        printf("\nPressione Enter para continuar...");
                        getchar();
                    }
                    
                } while(opcaoEstrutura != 7);
                break;
                
            case 2:
                printf("\n=== TRABALHANDO COM LISTA ENCADEADA ===\n");
                do {
                    exibirMenuEstrutura();
                    printf("\nEscolha uma operacao para LISTA ENCADEADA: ");
                    scanf("%d", &opcaoEstrutura);
                    limparBuffer();
                    
                    resetarContadores();
                    
                    switch(opcaoEstrutura) {
                        case 1:
                            inserirItemLista(&listaCabeca);
                            break;
                        case 2:
                            removerItemLista(&listaCabeca);
                            break;
                        case 3:
                            listarItensLista(listaCabeca);
                            break;
                        case 4:
                            buscarSequencialLista(listaCabeca);
                            printf("Comparacoes realizadas: %d\n", comparacoes_sequencial);
                            break;
                        case 5:
                            printf("Listas encadeadas nao suportam ordenacao eficiente sem realocacao.\n");
                            break;
                        case 6:
                            printf("Busca binaria nao disponivel para listas encadeadas.\n");
                            break;
                        case 7:
                            printf("Retornando ao menu principal...\n");
                            break;
                        default:
                            printf("Opcao invalida!\n");
                    }
                    
                    if (opcaoEstrutura != 7) {
                        printf("\nPressione Enter para continuar...");
                        getchar();
                    }
                    
                } while(opcaoEstrutura != 7);
                break;
                
            case 3:
                printf("\n=== COMPARACAO DE DESEMPENHO ===\n");
                printf("Itens no vetor: %d\n", totalItensVetor);
                printf("Itens na lista: %d\n", contarItensLista(listaCabeca));
                printf("\nCARACTERISTICAS:\n");
                printf("VETOR - Acesso direto, busca binaria possivel apos ordenacao\n");
                printf("LISTA - Insercao/remocao eficiente, apenas busca sequencial\n");
                break;
                
            case 4:
                printf("\nSaindo do sistema...\n");
                liberarLista(&listaCabeca);
                break;
                
            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }
        
        if (opcaoPrincipal != 4) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        
    } while(opcaoPrincipal != 4);
    
    return 0;
}

// ============================================================================
// FUNÇÕES PARA VETOR (LISTA SEQUENCIAL)
// ============================================================================

/**
 * Insere um novo item no vetor
 */
void inserirItemVetor(struct Item mochila[], int *totalItens) {
    if (*totalItens >= 10) {
        printf("❌ Mochila cheia! Capacidade maxima de 10 itens atingida.\n");
        return;
    }
    
    printf("\n--- ADICIONAR ITEM NO VETOR ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", mochila[*totalItens].nome);
    limparBuffer();
    
    printf("Digite o tipo do item: ");
    scanf("%19s", mochila[*totalItens].tipo);
    limparBuffer();
    
    printf("Digite a quantidade: ");
    scanf("%d", &mochila[*totalItens].quantidade);
    limparBuffer();
    
    if (mochila[*totalItens].quantidade <= 0) {
        printf("❌ Quantidade invalida!\n");
        return;
    }
    
    (*totalItens)++;
    printf("✅ Item adicionado ao vetor!\n");
    listarItensVetor(mochila, *totalItens);
}

/**
 * Remove um item do vetor por nome
 */
void removerItemVetor(struct Item mochila[], int *totalItens) {
    if (*totalItens == 0) {
        printf("❌ Vetor vazio! Nenhum item para remover.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n--- REMOVER ITEM DO VETOR ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    for (int i = 0; i < *totalItens; i++) {
        comparacoes_sequencial++;
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            // Desloca os elementos
            for (int j = i; j < *totalItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            (*totalItens)--;
            printf("✅ Item removido do vetor!\n");
            listarItensVetor(mochila, *totalItens);
            return;
        }
    }
    
    printf("❌ Item nao encontrado no vetor!\n");
}

/**
 * Lista todos os itens do vetor
 */
void listarItensVetor(struct Item mochila[], int totalItens) {
    printf("\n--- ITENS NO VETOR (%d/10) ---\n", totalItens);
    
    if (totalItens == 0) {
        printf("Vetor vazio.\n");
        return;
    }
    
    printf("==========================================\n");
    for (int i = 0; i < totalItens; i++) {
        printf("%d. %s | %s | %d unidades\n", 
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

/**
 * Busca sequencial no vetor
 */
void buscarSequencialVetor(struct Item mochila[], int totalItens) {
    if (totalItens == 0) {
        printf("❌ Vetor vazio! Nada para buscar.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n--- BUSCA SEQUENCIAL NO VETOR ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    for (int i = 0; i < totalItens; i++) {
        comparacoes_sequencial++;
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("✅ Item encontrado na posicao %d:\n", i + 1);
            printf("   Nome: %s\n", mochila[i].nome);
            printf("   Tipo: %s\n", mochila[i].tipo);
            printf("   Quantidade: %d\n", mochila[i].quantidade);
            return;
        }
    }
    
    printf("❌ Item nao encontrado!\n");
}

/**
 * Ordena o vetor usando Bubble Sort
 */
void ordenarVetor(struct Item mochila[], int totalItens) {
    for (int i = 0; i < totalItens - 1; i++) {
        for (int j = 0; j < totalItens - i - 1; j++) {
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                // Troca os elementos
                struct Item temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
}

/**
 * Busca binária no vetor (requer vetor ordenado)
 */
void buscarBinariaVetor(struct Item mochila[], int totalItens) {
    char nomeBusca[30];
    printf("\n--- BUSCA BINARIA NO VETOR ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    int inicio = 0;
    int fim = totalItens - 1;
    
    while (inicio <= fim) {
        comparacoes_binaria++;
        int meio = (inicio + fim) / 2;
        int comparacao = strcmp(mochila[meio].nome, nomeBusca);
        
        if (comparacao == 0) {
            printf("✅ Item encontrado na posicao %d:\n", meio + 1);
            printf("   Nome: %s\n", mochila[meio].nome);
            printf("   Tipo: %s\n", mochila[meio].tipo);
            printf("   Quantidade: %d\n", mochila[meio].quantidade);
            return;
        } else if (comparacao < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    
    printf("❌ Item nao encontrado!\n");
}

// ============================================================================
// FUNÇÕES PARA LISTA ENCADEADA
// ============================================================================

/**
 * Insere um novo item no início da lista encadeada
 */
void inserirItemLista(struct No** cabeca) {
    struct No* novoNo = (struct No*)malloc(sizeof(struct No));
    
    if (novoNo == NULL) {
        printf("❌ Erro de alocacao de memoria!\n");
        return;
    }
    
    printf("\n--- ADICIONAR ITEM NA LISTA ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", novoNo->dados.nome);
    limparBuffer();
    
    printf("Digite o tipo do item: ");
    scanf("%19s", novoNo->dados.tipo);
    limparBuffer();
    
    printf("Digite a quantidade: ");
    scanf("%d", &novoNo->dados.quantidade);
    limparBuffer();
    
    if (novoNo->dados.quantidade <= 0) {
        printf("❌ Quantidade invalida!\n");
        free(novoNo);
        return;
    }
    
    // Insere no início da lista
    novoNo->proximo = *cabeca;
    *cabeca = novoNo;
    
    printf("✅ Item adicionado a lista!\n");
    listarItensLista(*cabeca);
}

/**
 * Remove um item da lista encadeada por nome
 */
void removerItemLista(struct No** cabeca) {
    if (*cabeca == NULL) {
        printf("❌ Lista vazia! Nenhum item para remover.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n--- REMOVER ITEM DA LISTA ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    struct No* atual = *cabeca;
    struct No* anterior = NULL;
    
    while (atual != NULL) {
        comparacoes_sequencial++;
        if (strcmp(atual->dados.nome, nomeBusca) == 0) {
            if (anterior == NULL) {
                // Remove o primeiro nó
                *cabeca = atual->proximo;
            } else {
                // Remove nó do meio/fim
                anterior->proximo = atual->proximo;
            }
            
            free(atual);
            printf("✅ Item removido da lista!\n");
            listarItensLista(*cabeca);
            return;
        }
        
        anterior = atual;
        atual = atual->proximo;
    }
    
    printf("❌ Item nao encontrado na lista!\n");
}

/**
 * Lista todos os itens da lista encadeada
 */
void listarItensLista(struct No* cabeca) {
    printf("\n--- ITENS NA LISTA ENCADEADA ---\n");
    
    if (cabeca == NULL) {
        printf("Lista vazia.\n");
        return;
    }
    
    printf("==========================================\n");
    struct No* atual = cabeca;
    int posicao = 1;
    
    while (atual != NULL) {
        printf("%d. %s | %s | %d unidades\n", 
               posicao, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
        posicao++;
    }
}

/**
 * Busca sequencial na lista encadeada
 */
void buscarSequencialLista(struct No* cabeca) {
    if (cabeca == NULL) {
        printf("❌ Lista vazia! Nada para buscar.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n--- BUSCA SEQUENCIAL NA LISTA ---\n");
    printf("Digite o nome do item: ");
    scanf("%29s", nomeBusca);
    limparBuffer();
    
    struct No* atual = cabeca;
    int posicao = 1;
    
    while (atual != NULL) {
        comparacoes_sequencial++;
        if (strcmp(atual->dados.nome, nomeBusca) == 0) {
            printf("✅ Item encontrado na posicao %d:\n", posicao);
            printf("   Nome: %s\n", atual->dados.nome);
            printf("   Tipo: %s\n", atual->dados.tipo);
            printf("   Quantidade: %d\n", atual->dados.quantidade);
            return;
        }
        
        atual = atual->proximo;
        posicao++;
    }
    
    printf("❌ Item nao encontrado!\n");
}

/**
 * Conta os itens na lista encadeada
 */
int contarItensLista(struct No* cabeca) {
    int count = 0;
    struct No* atual = cabeca;
    
    while (atual != NULL) {
        count++;
        atual = atual->proximo;
    }
    
    return count;
}

/**
 * Libera a memória da lista encadeada
 */
void liberarLista(struct No** cabeca) {
    struct No* atual = *cabeca;
    struct No* proximo;
    
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    
    *cabeca = NULL;
}

// ============================================================================
// FUNÇÕES AUXILIARES
// ============================================================================

void exibirMenuPrincipal() {
    printf("\n==========================================\n");
    printf("        MENU PRINCIPAL - ESTRUTURAS\n");
    printf("==========================================\n");
    printf("1. Trabalhar com VETOR\n");
    printf("2. Trabalhar com LISTA ENCADEADA\n");
    printf("3. Comparar desempenho\n");
    printf("4. Sair\n");
    printf("==========================================\n");
}

void exibirMenuEstrutura() {
    printf("\n------------------------------------------\n");
    printf("              OPERACOES\n");
    printf("------------------------------------------\n");
    printf("1. Inserir item\n");
    printf("2. Remover item\n");
    printf("3. Listar itens\n");
    printf("4. Busca sequencial\n");
    printf("5. Ordenar (apenas vetor)\n");
    printf("6. Busca binaria (apenas vetor ordenado)\n");
    printf("7. Voltar ao menu principal\n");
    printf("------------------------------------------\n");
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void resetarContadores() {
    comparacoes_sequencial = 0;
    comparacoes_binaria = 0;
}