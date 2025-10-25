#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura do Componente para a torre de resgate
struct Componente {
    char nome[30];
    char tipo[20];
    int prioridade;
};

// Variáveis globais para medição de desempenho
int comparacoes_ordenacao = 0;
int trocas_ordenacao = 0;

// Protótipos das funções
void cadastrarComponentes(struct Componente componentes[], int *total);
void mostrarComponentes(struct Componente componentes[], int total);
void bubbleSortNome(struct Componente componentes[], int total);
void insertionSortTipo(struct Componente componentes[], int total);
void selectionSortPrioridade(struct Componente componentes[], int total);
int buscaBinariaPorNome(struct Componente componentes[], int total, char nomeBusca[]);
void medirDesempenho(void (*algoritmo)(struct Componente[], int), struct Componente componentes[], int total, char* nomeAlgoritmo);
void limparBuffer();
void exibirMenu();

int main() {
    struct Componente componentes[20];
    int totalComponentes = 0;
    int opcao;
    char nomeBusca[30];
    int componenteEncontrado;
    
    // Componente-chave necessário para ativar a torre
    char componenteChave[30] = "chip central";
    
    printf("=== SISTEMA DE MONTAGEM DA TORRE DE RESGATE ===\n");
    printf("⏰ ULTIMA SAFE ZONE - FASE DECISIVA!\n\n");
    
    // Cadastro inicial dos componentes
    cadastrarComponentes(componentes, &totalComponentes);
    
    do {
        exibirMenu();
        printf("\nEscolha uma estrategia de organizacao: ");
        scanf("%d", &opcao);
        limparBuffer();
        
        switch(opcao) {
            case 1:
                printf("\n🎯 ESTRATEGIA 1: ORDENAR POR NOME (BUBBLE SORT)\n");
                printf("   Ideal quando precisa encontrar componentes rapidamente por nome\n");
                medirDesempenho(bubbleSortNome, componentes, totalComponentes, "Bubble Sort por Nome");
                break;
                
            case 2:
                printf("\n🎯 ESTRATEGIA 2: ORDENAR POR TIPO (INSERTION SORT)\n");
                printf("   Ideal para montagem sequencial por categoria\n");
                medirDesempenho(insertionSortTipo, componentes, totalComponentes, "Insertion Sort por Tipo");
                break;
                
            case 3:
                printf("\n🎯 ESTRATEGIA 3: ORDENAR POR PRIORIDADE (SELECTION SORT)\n");
                printf("   Ideal para situacoes criticas - montar o essencial primeiro\n");
                medirDesempenho(selectionSortPrioridade, componentes, totalComponentes, "Selection Sort por Prioridade");
                break;
                
            case 4:
                if (totalComponentes == 0) {
                    printf("\n❌ Nenhum componente cadastrado!\n");
                    break;
                }
                
                printf("\n🔍 BUSCA DO COMPONENTE-CHAVE: %s\n", componenteChave);
                printf("Este componente e essencial para ativar a torre!\n");
                
                // Primeiro ordena por nome para permitir busca binária
                bubbleSortNome(componentes, totalComponentes);
                componenteEncontrado = buscaBinariaPorNome(componentes, totalComponentes, componenteChave);
                
                if (componenteEncontrado != -1) {
                    printf("\n🎉 COMPONENTE-CHAVE ENCONTRADO!\n");
                    printf(">>> TORRE DE RESGATE ATIVADA! <<<\n");
                    printf("Componente: %s | Tipo: %s | Prioridade: %d\n", 
                           componentes[componenteEncontrado].nome,
                           componentes[componenteEncontrado].tipo,
                           componentes[componenteEncontrado].prioridade);
                } else {
                    printf("\n❌ COMPONENTE-CHAVE NAO ENCONTRADO!\n");
                    printf(">>> TORRE INOPERANTE - BUSQUE O COMPONENTE! <<<\n");
                }
                break;
                
            case 5:
                printf("\n📊 RELATORIO DE COMPONENTES DISPONIVEIS\n");
                mostrarComponentes(componentes, totalComponentes);
                break;
                
            case 6:
                printf("\n🚀 INICIANDO SEQUENCIA DE MONTAGEM DA TORRE...\n");
                if (totalComponentes > 0) {
                    // Ordena por prioridade para montagem otimizada
                    selectionSortPrioridade(componentes, totalComponentes);
                    printf("Ordem de montagem (por prioridade):\n");
                    mostrarComponentes(componentes, totalComponentes);
                    
                    // Verifica se o componente-chave está presente
                    int chaveEncontrado = 0;
                    for (int i = 0; i < totalComponentes; i++) {
                        if (strcmp(componentes[i].nome, componenteChave) == 0) {
                            chaveEncontrado = 1;
                            break;
                        }
                    }
                    
                    if (chaveEncontrado) {
                        printf("\n✅ TODOS OS COMPONENTES NECESSARIOS ESTAO PRESENTES!\n");
                        printf(">>> FUGA GARANTIDA! <<<\n");
                    } else {
                        printf("\n⚠️  ATENCAO: Componente-chave '%s' nao encontrado!\n", componenteChave);
                        printf(">>> RISCO DE FALHA NA FUGA! <<<\n");
                    }
                }
                break;
                
            case 7:
                printf("\nSaindo do sistema de montagem...\n");
                printf("Boa sorte na fuga!\n");
                break;
                
            default:
                printf("\n❌ Opcao invalida! Tente novamente.\n");
        }
        
        if (opcao != 7) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
        
    } while(opcao != 7);
    
    return 0;
}

/**
 * Função para cadastrar os componentes da torre
 */
void cadastrarComponentes(struct Componente componentes[], int *total) {
    int quantidade;
    
    printf("Quantos componentes voce coletou para a torre? (max 20): ");
    scanf("%d", &quantidade);
    limparBuffer();
    
    if (quantidade <= 0 || quantidade > 20) {
        printf("Quantidade invalida! Usando valor padrao de 5 componentes.\n");
        quantidade = 5;
    }
    
    printf("\n--- CADASTRO DE %d COMPONENTES ---\n", quantidade);
    
    for (int i = 0; i < quantidade; i++) {
        printf("\nComponente %d:\n", i + 1);
        
        printf("Nome: ");
        fgets(componentes[i].nome, 30, stdin);
        componentes[i].nome[strcspn(componentes[i].nome, "\n")] = 0; // Remove \n
        
        printf("Tipo (controle/suporte/propulsao/energia): ");
        fgets(componentes[i].tipo, 20, stdin);
        componentes[i].tipo[strcspn(componentes[i].tipo, "\n")] = 0;
        
        printf("Prioridade (1-10, onde 10 é mais critico): ");
        scanf("%d", &componentes[i].prioridade);
        limparBuffer();
        
        // Validação da prioridade
        if (componentes[i].prioridade < 1) componentes[i].prioridade = 1;
        if (componentes[i].prioridade > 10) componentes[i].prioridade = 10;
    }
    
    *total = quantidade;
    printf("\n✅ %d componentes cadastrados com sucesso!\n", quantidade);
}

/**
 * Função para exibir todos os componentes
 */
void mostrarComponentes(struct Componente componentes[], int total) {
    if (total == 0) {
        printf("Nenhum componente disponivel.\n");
        return;
    }
    
    printf("\n--- COMPONENTES DA TORRE (%d) ---\n", total);
    printf("==================================================\n");
    printf("#   Nome                     Tipo           Prior.\n");
    printf("--------------------------------------------------\n");
    
    for (int i = 0; i < total; i++) {
        printf("%-3d %-25s %-14s %-2d\n", 
               i + 1, 
               componentes[i].nome, 
               componentes[i].tipo, 
               componentes[i].prioridade);
    }
    printf("==================================================\n");
}

/**
 * Bubble Sort para ordenar por nome
 */
void bubbleSortNome(struct Componente componentes[], int total) {
    comparacoes_ordenacao = 0;
    trocas_ordenacao = 0;
    
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            comparacoes_ordenacao++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                // Troca os componentes
                struct Componente temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
                trocas_ordenacao++;
            }
        }
    }
}

/**
 * Insertion Sort para ordenar por tipo
 */
void insertionSortTipo(struct Componente componentes[], int total) {
    comparacoes_ordenacao = 0;
    trocas_ordenacao = 0;
    
    for (int i = 1; i < total; i++) {
        struct Componente chave = componentes[i];
        int j = i - 1;
        
        while (j >= 0) {
            comparacoes_ordenacao++;
            if (strcmp(componentes[j].tipo, chave.tipo) > 0) {
                componentes[j + 1] = componentes[j];
                trocas_ordenacao++;
                j--;
            } else {
                break;
            }
        }
        componentes[j + 1] = chave;
        if (j + 1 != i) trocas_ordenacao++;
    }
}

/**
 * Selection Sort para ordenar por prioridade (decrescente)
 */
void selectionSortPrioridade(struct Componente componentes[], int total) {
    comparacoes_ordenacao = 0;
    trocas_ordenacao = 0;
    
    for (int i = 0; i < total - 1; i++) {
        int max_idx = i;
        
        for (int j = i + 1; j < total; j++) {
            comparacoes_ordenacao++;
            if (componentes[j].prioridade > componentes[max_idx].prioridade) {
                max_idx = j;
            }
        }
        
        if (max_idx != i) {
            // Troca os componentes
            struct Componente temp = componentes[i];
            componentes[i] = componentes[max_idx];
            componentes[max_idx] = temp;
            trocas_ordenacao++;
        }
    }
}

/**
 * Busca binária por nome (requer vetor ordenado por nome)
 */
int buscaBinariaPorNome(struct Componente componentes[], int total, char nomeBusca[]) {
    int comparacoes_busca = 0;
    int inicio = 0;
    int fim = total - 1;
    
    while (inicio <= fim) {
        comparacoes_busca++;
        int meio = (inicio + fim) / 2;
        int resultado = strcmp(componentes[meio].nome, nomeBusca);
        
        if (resultado == 0) {
            printf("🔍 Busca binária realizada: %d comparações\n", comparacoes_busca);
            return meio; // Componente encontrado
        } else if (resultado < 0) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }
    
    printf("🔍 Busca binária realizada: %d comparações\n", comparacoes_busca);
    return -1; // Componente não encontrado
}

/**
 * Função para medir o desempenho dos algoritmos de ordenação
 */
void medirDesempenho(void (*algoritmo)(struct Componente[], int), struct Componente componentes[], int total, char* nomeAlgoritmo) {
    if (total == 0) {
        printf("❌ Nenhum componente para ordenar!\n");
        return;
    }
    
    // Cria uma cópia do array para não modificar o original
    struct Componente copia[20];
    memcpy(copia, componentes, total * sizeof(struct Componente));
    
    printf("\n⏱️  Executando %s...\n", nomeAlgoritmo);
    
    // Mede o tempo de execução
    clock_t inicio = clock();
    algoritmo(copia, total);
    clock_t fim = clock();
    
    double tempo_execucao = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000.0;
    
    // Exibe resultados
    printf("✅ Ordenacao concluida!\n");
    printf("📊 Metricas de desempenho:\n");
    printf("   - Comparacoes: %d\n", comparacoes_ordenacao);
    printf("   - Trocas: %d\n", trocas_ordenacao);
    printf("   - Tempo: %.3f ms\n", tempo_execucao);
    
    // Exibe os componentes ordenados
    printf("\n📋 Componentes ordenados:\n");
    mostrarComponentes(copia, total);
}

/**
 * Função para limpar o buffer de entrada
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Função para exibir o menu principal
 */
void exibirMenu() {
    printf("\n==================================================\n");
    printf("          ESTRATEGIAS DE MONTAGEM\n");
    printf("==================================================\n");
    printf("1. Ordenar por Nome (Bubble Sort)\n");
    printf("2. Ordenar por Tipo (Insertion Sort)\n");
    printf("3. Ordenar por Prioridade (Selection Sort)\n");
    printf("4. Buscar Componente-Chave (Busca Binária)\n");
    printf("5. Listar Todos os Componentes\n");
    printf("6. Iniciar Montagem da Torre\n");
    printf("7. Sair do Sistema\n");
    printf("==================================================\n");
}