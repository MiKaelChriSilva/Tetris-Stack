#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constantes do programa
#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3
#define NUM_TIPOS_PECAS 4

// Estrutura para representar uma peça
typedef struct {
    char nome;
    int id;
} Peca;

// Estrutura para representar a fila circular
typedef struct {
    Peca pecas[TAMANHO_FILA];
    int frente;
    int tras;
    int tamanho;
} FilaPecas;

// Estrutura para representar a pilha de reserva
typedef struct {
    Peca pecas[TAMANHO_PILHA];
    int topo;
    int tamanho;
} PilhaReserva;

// Protótipos das funções
void inicializarFila(FilaPecas *fila);
void inicializarPilha(PilhaReserva *pilha);
int filaVazia(FilaPecas *fila);
int filaCheia(FilaPecas *fila);
int pilhaVazia(PilhaReserva *pilha);
int pilhaCheia(PilhaReserva *pilha);
Peca gerarPeca(int id);
void enqueue(FilaPecas *fila, Peca peca);
Peca dequeue(FilaPecas *fila);
void push(PilhaReserva *pilha, Peca peca);
Peca pop(PilhaReserva *pilha);
void exibirEstado(FilaPecas *fila, PilhaReserva *pilha);
void trocarPecaAtual(FilaPecas *fila, PilhaReserva *pilha);
void trocaMultipla(FilaPecas *fila, PilhaReserva *pilha);
void mostrarMenu();

// Variável global para controle de IDs
int proximoId = 1;

int main() {
    FilaPecas fila;
    PilhaReserva pilha;
    int opcao;
    
    // Inicializar random seed
    srand(time(NULL));
    
    // Inicializar estruturas
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    
    printf("=== Tetris Stack - Gerenciador Avancado de Pecas ===\n");
    printf("Fila: %d posicoes | Pilha de reserva: %d posicoes\n\n", TAMANHO_FILA, TAMANHO_PILHA);
    
    // Preencher a fila inicial com peças
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enqueue(&fila, gerarPeca(proximoId++));
    }
    
    do {
        mostrarMenu();
        printf("\nEscolha uma opcao: ");
        
        // Verificar se a entrada é válida
        if (scanf("%d", &opcao) != 1) {
            printf("\n>>> ERRO: Entrada invalida! Digite um numero.\n");
            while (getchar() != '\n'); // Limpar buffer de entrada
            continue;
        }
        
        switch (opcao) {
            case 1: // Jogar peça (remover da frente da fila)
                if (!filaVazia(&fila)) {
                    Peca pecaRemovida = dequeue(&fila);
                    printf("\n>>> PECA JOGADA: [%c] (ID: %d)\n", pecaRemovida.nome, pecaRemovida.id);
                    
                    // Adicionar nova peça automaticamente para manter fila cheia
                    Peca novaPeca = gerarPeca(proximoId++);
                    enqueue(&fila, novaPeca);
                    printf(">>> Nova peca adicionada a fila: [%c] (ID: %d)\n", novaPeca.nome, novaPeca.id);
                } else {
                    printf("\n>>> ERRO: Fila vazia! Nenhuma peca para jogar.\n");
                }
                break;
                
            case 2: // Reservar peça (mover da fila para pilha)
                if (!filaVazia(&fila)) {
                    if (!pilhaCheia(&pilha)) {
                        Peca pecaReservada = dequeue(&fila);
                        push(&pilha, pecaReservada);
                        printf("\n>>> PECA RESERVADA: [%c] (ID: %d)\n", pecaReservada.nome, pecaReservada.id);
                        
                        // Adicionar nova peça automaticamente para manter fila cheia
                        Peca novaPeca = gerarPeca(proximoId++);
                        enqueue(&fila, novaPeca);
                        printf(">>> Nova peca adicionada a fila: [%c] (ID: %d)\n", novaPeca.nome, novaPeca.id);
                    } else {
                        printf("\n>>> ERRO: Pilha de reserva cheia! Nao e possivel reservar mais pecas.\n");
                    }
                } else {
                    printf("\n>>> ERRO: Fila vazia! Nenhuma peca para reservar.\n");
                }
                break;
                
            case 3: // Usar peça reservada (remover do topo da pilha)
                if (!pilhaVazia(&pilha)) {
                    Peca pecaUsada = pop(&pilha);
                    printf("\n>>> PECA DA RESERVA USADA: [%c] (ID: %d)\n", pecaUsada.nome, pecaUsada.id);
                } else {
                    printf("\n>>> ERRO: Pilha de reserva vazia! Nenhuma peca para usar.\n");
                }
                break;
                
            case 4: // Trocar peça atual (frente da fila com topo da pilha)
                trocarPecaAtual(&fila, &pilha);
                break;
                
            case 5: // Troca múltipla (3 primeiras da fila com 3 da pilha)
                trocaMultipla(&fila, &pilha);
                break;
                
            case 6: // Exibir estado atual
                printf("\n");
                exibirEstado(&fila, &pilha);
                break;
                
            case 7: // Sair
                printf("\n>>> Obrigado por jogar Tetris Stack!\n");
                break;
                
            default:
                printf("\n>>> ERRO: Opcao invalida! Digite um numero entre 1 e 7.\n");
        }
        
        if (opcao != 6 && opcao != 7) {
            printf("\n");
            exibirEstado(&fila, &pilha);
        }
        
    } while (opcao != 7);
    
    return 0;
}

// Inicializa a fila vazia
void inicializarFila(FilaPecas *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

// Inicializa a pilha vazia
void inicializarPilha(PilhaReserva *pilha) {
    pilha->topo = -1;
    pilha->tamanho = 0;
}

// Verifica se a fila está vazia
int filaVazia(FilaPecas *fila) {
    return fila->tamanho == 0;
}

// Verifica se a fila está cheia
int filaCheia(FilaPecas *fila) {
    return fila->tamanho == TAMANHO_FILA;
}

// Verifica se a pilha está vazia
int pilhaVazia(PilhaReserva *pilha) {
    return pilha->tamanho == 0;
}

// Verifica se a pilha está cheia
int pilhaCheia(PilhaReserva *pilha) {
    return pilha->tamanho == TAMANHO_PILHA;
}

// Gera uma peça aleatória com ID único
Peca gerarPeca(int id) {
    Peca peca;
    // CORREÇÃO: Usando os tipos corretos conforme especificado {'!', 'O', 'T', 'L'}
    char tipos[] = {'!', 'O', 'T', 'L'};
    
    peca.nome = tipos[rand() % NUM_TIPOS_PECAS];
    peca.id = id;
    
    return peca;
}

// Adiciona uma peça ao final da fila
void enqueue(FilaPecas *fila, Peca peca) {
    if (!filaCheia(fila)) {
        fila->tras = (fila->tras + 1) % TAMANHO_FILA;
        fila->pecas[fila->tras] = peca;
        fila->tamanho++;
    }
}

// Remove e retorna a peça da frente da fila
Peca dequeue(FilaPecas *fila) {
    Peca pecaVazia = {' ', -1}; // Peça vazia para retorno em caso de erro
    
    if (!filaVazia(fila)) {
        Peca pecaRemovida = fila->pecas[fila->frente];
        fila->frente = (fila->frente + 1) % TAMANHO_FILA;
        fila->tamanho--;
        return pecaRemovida;
    }
    
    return pecaVazia;
}

// Adiciona uma peça ao topo da pilha
void push(PilhaReserva *pilha, Peca peca) {
    if (!pilhaCheia(pilha)) {
        pilha->topo++;
        pilha->pecas[pilha->topo] = peca;
        pilha->tamanho++;
    }
}

// Remove e retorna a peça do topo da pilha
Peca pop(PilhaReserva *pilha) {
    Peca pecaVazia = {' ', -1}; // Peça vazia para retorno em caso de erro
    
    if (!pilhaVazia(pilha)) {
        Peca pecaRemovida = pilha->pecas[pilha->topo];
        pilha->topo--;
        pilha->tamanho--;
        return pecaRemovida;
    }
    
    return pecaVazia;
}

// Troca a peça da frente da fila com a peça do topo da pilha
void trocarPecaAtual(FilaPecas *fila, PilhaReserva *pilha) {
    if (filaVazia(fila)) {
        printf("\n>>> ERRO: Fila vazia! Nao e possivel trocar.\n");
        return;
    }
    
    if (pilhaVazia(pilha)) {
        printf("\n>>> ERRO: Pilha vazia! Nao e possivel trocar.\n");
        return;
    }
    
    // Remover peça da frente da fila
    Peca pecaFila = dequeue(fila);
    
    // Remover peça do topo da pilha
    Peca pecaPilha = pop(pilha);
    
    // Colocar a peça da pilha na fila
    enqueue(fila, pecaPilha);
    
    // Colocar a peça da fila na pilha
    push(pilha, pecaFila);
    
    printf("\n>>> TROCA INDIVIDUAL REALIZADA:\n");
    printf("    Fila [%c] (ID: %d) <-> Pilha [%c] (ID: %d)\n", 
           pecaFila.nome, pecaFila.id, pecaPilha.nome, pecaPilha.id);
}

// Realiza troca múltipla entre as 3 primeiras peças da fila e as 3 da pilha
void trocaMultipla(FilaPecas *fila, PilhaReserva *pilha) {
    if (fila->tamanho < 3) {
        printf("\n>>> ERRO: Fila precisa ter pelo menos 3 pecas para troca multipla.\n");
        printf("    Pecas na fila: %d/3\n", fila->tamanho);
        return;
    }
    
    if (pilha->tamanho < 3) {
        printf("\n>>> ERRO: Pilha precisa ter pelo menos 3 pecas para troca multipla.\n");
        printf("    Pecas na pilha: %d/3\n", pilha->tamanho);
        return;
    }
    
    printf("\n>>> INICIANDO TROCA MULTIPLA (3 PECAS)...\n");
    
    // Arrays temporários para armazenar as peças
    Peca tempFila[3], tempPilha[3];
    
    // Remover 3 peças da frente da fila
    for (int i = 0; i < 3; i++) {
        tempFila[i] = dequeue(fila);
        printf("    Removido da fila: [%c] (ID: %d)\n", tempFila[i].nome, tempFila[i].id);
    }
    
    // Remover 3 peças da pilha
    for (int i = 0; i < 3; i++) {
        tempPilha[i] = pop(pilha);
        printf("    Removido da pilha: [%c] (ID: %d)\n", tempPilha[i].nome, tempPilha[i].id);
    }
    
    // Colocar as peças da pilha na fila
    for (int i = 0; i < 3; i++) {
        enqueue(fila, tempPilha[i]);
        printf("    Adicionado a fila: [%c] (ID: %d)\n", tempPilha[i].nome, tempPilha[i].id);
    }
    
    // Colocar as peças da fila na pilha (na ordem inversa para manter a ordem original)
    for (int i = 2; i >= 0; i--) {
        push(pilha, tempFila[i]);
        printf("    Adicionado a pilha: [%c] (ID: %d)\n", tempFila[i].nome, tempFila[i].id);
    }
    
    printf(">>> TROCA MULTIPLA CONCLUIDA!\n");
}

// Exibe o estado atual da fila e da pilha
void exibirEstado(FilaPecas *fila, PilhaReserva *pilha) {
    printf("=== ESTADO ATUAL DO JOGO ===\n\n");
    
    // Exibir fila de peças futuras
    printf("--- FILA DE PECAS FUTURAS (%d/%d) ---\n", fila->tamanho, TAMANHO_FILA);
    
    if (filaVazia(fila)) {
        printf("Fila vazia!\n");
    } else {
        printf("Posicao | Tipo | ID\n");
        printf("--------+------+----\n");
        
        int posicao = 1;
        int indice = fila->frente;
        
        for (int i = 0; i < fila->tamanho; i++) {
            printf("   %d    |  %c   | %d\n", 
                   posicao++, 
                   fila->pecas[indice].nome, 
                   fila->pecas[indice].id);
            indice = (indice + 1) % TAMANHO_FILA;
        }
    }
    
    printf("\n");
    
    // Exibir pilha de reserva
    printf("--- PILHA DE RESERVA (%d/%d) ---\n", pilha->tamanho, TAMANHO_PILHA);
    
    if (pilhaVazia(pilha)) {
        printf("Pilha vazia!\n");
    } else {
        printf("Posicao | Tipo | ID\n");
        printf("--------+------+----\n");
        
        for (int i = pilha->topo; i >= 0; i--) {
            printf("   %d    |  %c   | %d\n", 
                   pilha->topo - i + 1, 
                   pilha->pecas[i].nome, 
                   pilha->pecas[i].id);
        }
    }
    
    printf("\n");
}

// Mostra o menu de opções
void mostrarMenu() {
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("1. Jogar peca (remover da frente da fila)\n");
    printf("2. Reservar peca (mover da fila para pilha)\n");
    printf("3. Usar peca da reserva (remover do topo da pilha)\n");
    printf("4. Trocar peca atual (frente da fila <-> topo da pilha)\n");
    printf("5. Troca multipla (3 primeiras da fila <-> 3 da pilha)\n");
    printf("6. Exibir estado atual\n");
    printf("7. Sair\n");
}