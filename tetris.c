#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3

// Estrutura da Peça
typedef struct {
    char nome;   // tipo ('I', 'O', 'T', 'L')
    int id;      // identificador único
} Peca;

// Estrutura da Fila Circular
typedef struct {
    Peca itens[TAMANHO_FILA];
    int inicio;
    int fim;
    int qtd;
} Fila;

// Estrutura da Pilha
typedef struct {
    Peca itens[TAMANHO_PILHA];
    int topo;
} Pilha;

// Funções da Fila
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->qtd = 0;
}

int filaVazia(Fila *f) { return f->qtd == 0; }
int filaCheia(Fila *f) { return f->qtd == TAMANHO_FILA; }

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) return;
    f->itens[f->fim] = p;
    f->fim = (f->fim + 1) % TAMANHO_FILA;
    f->qtd++;
}

Peca desenfileirar(Fila *f) {
    Peca removida = {'-', -1};
    if (filaVazia(f)) return removida;
    removida = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAMANHO_FILA;
    f->qtd--;
    return removida;
}

Peca* frenteFila(Fila *f) {
    if (filaVazia(f)) return NULL;
    return &f->itens[f->inicio];
}

// Funções da Pilha
void inicializarPilha(Pilha *p) { p->topo = -1; }
int pilhaVazia(Pilha *p) { return p->topo == -1; }
int pilhaCheia(Pilha *p) { return p->topo == TAMANHO_PILHA - 1; }

void empilhar(Pilha *p, Peca x) {
    if (pilhaCheia(p)) {
        printf("⚠️ Pilha cheia!\n");
        return;
    }
    p->itens[++p->topo] = x;
}

Peca desempilhar(Pilha *p) {
    Peca removida = {'-', -1};
    if (pilhaVazia(p)) {
        printf("⚠️ Pilha vazia!\n");
        return removida;
    }
    return p->itens[p->topo--];
}

Peca* topoPilha(Pilha *p) {
    if (pilhaVazia(p)) return NULL;
    return &p->itens[p->topo];
}

// Gerar Peça
Peca gerarPeca(int id) {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = id;
    return nova;
}

void mostrarEstado(Fila *f, Pilha *p) {
    printf("\n=== Estado Atual ===\n");

    // Mostrar fila
    printf("Fila de peças: ");
    if (filaVazia(f)) {
        printf("(vazia)\n");
    } else {
        int i, pos = f->inicio;
        for (i = 0; i < f->qtd; i++) {
            printf("[%c %d] ", f->itens[pos].nome, f->itens[pos].id);
            pos = (pos + 1) % TAMANHO_FILA;
        }
        printf("\n");
    }

    // Mostrar pilha
    printf("Pilha de reserva (Topo -> Base): ");
    if (pilhaVazia(p)) {
        printf("(vazia)\n");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->itens[i].nome, p->itens[i].id);
        }
        printf("\n");
    }
    printf("====================\n");
}

// Trocas
void trocarAtual(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("⚠️ Não é possível trocar (fila ou pilha vazia).\n");
        return;
    }
    Peca *primeira = frenteFila(f);
    Peca *topo = topoPilha(p);

    // troca direta
    Peca temp = *primeira;
    *primeira = *topo;
    *topo = temp;

    printf("🔄 Troca realizada entre frente da fila e topo da pilha.\n");
}

void trocarMultiplas(Fila *f, Pilha *p) {
    if (f->qtd < 3 || p->topo < 2) {
        printf("⚠️ Não é possível trocar 3 peças (quantidade insuficiente).\n");
        return;
    }

    int pos = f->inicio;
    for (int i = 0; i < 3; i++) {
        Peca temp = f->itens[pos];
        f->itens[pos] = p->itens[p->topo - i];
        p->itens[p->topo - i] = temp;
        pos = (pos + 1) % TAMANHO_FILA;
    }

    printf("🔄 Troca múltipla (3x3) realizada com sucesso.\n");
}

int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    srand(time(NULL));
    int opcao, contadorId = 0;

    // Preencher fila inicialmente
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enfileirar(&fila, gerarPeca(contadorId++));
    }

    do {
        mostrarEstado(&fila, &pilha);

        printf("\nOpções:\n");
        printf("1 - Jogar peça da frente da fila\n");
        printf("2 - Reservar peça (fila -> pilha)\n");
        printf("3 - Usar peça reservada (pilha)\n");
        printf("4 - Trocar frente da fila com topo da pilha\n");
        printf("5 - Trocar as 3 primeiras da fila com as 3 da pilha\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: { // jogar peça
                Peca jogada = desenfileirar(&fila);
                if (jogada.id != -1) {
                    printf("👉 Peça jogada: [%c %d]\n", jogada.nome, jogada.id);
                    enfileirar(&fila, gerarPeca(contadorId++)); // mantém cheia
                }
                break;
            }
            case 2: { // reservar
                if (!filaVazia(&fila) && !pilhaCheia(&pilha)) {
                    Peca reservada = desenfileirar(&fila);
                    printf("📥 Peça reservada: [%c %d]\n", reservada.nome, reservada.id);
                    empilhar(&pilha, reservada);
                    enfileirar(&fila, gerarPeca(contadorId++));
                } else {
                    printf("⚠️ Não foi possível reservar.\n");
                }
                break;
            }
            case 3: { // usar da pilha
                if (!pilhaVazia(&pilha)) {
                    Peca usada = desempilhar(&pilha);
                    printf("✅ Peça usada da reserva: [%c %d]\n", usada.nome, usada.id);
                }
                break;
            }
            case 4: // troca simples
                trocarAtual(&fila, &pilha);
                break;
            case 5: // troca múltipla
                trocarMultiplas(&fila, &pilha);
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("⚠️ Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
