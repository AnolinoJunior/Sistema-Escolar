#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TURMAS 10
#define MAX_ALUNOS 30

struct Aluno {
    char nome[40];
    int idade;
    float media;
};

struct Turma {
    char sala[3];
    struct Aluno alunos[MAX_ALUNOS]; // Você está compondo dados: dentro de Turma existe um vetor de Aluno.
    //Cada Turma tem até 30 Alunos e alunos[i] é um Aluno completo(nome, idade, média).
    int qtdAlunos;
};

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    struct Turma salas[MAX_TURMAS] = { 0 }; // reseta o lixo da memória e qtdAlunos começa em 0 corretamente.
    int qtdSalas = 0;
    int opcao;
    struct Turma* t = NULL; // Você só declarou o ponteiro — ainda não aponta para nenhuma Turma real.

    do {
        printf("\n--- Sistema Escolar com Turmas ---\n");
        printf("1 - Criar nova turma\n");
        printf("2 - Adicionar aluno em turma\n");
        printf("3 - Exibir todas as turmas e alunos\n");
        printf("4 - Total de alunos por turma\n");
        printf("0 - Sair\n");
        printf("Escolha: ");

        scanf_s("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            // ---------------- CRIAR TURMA ----------------
        case 1:
            if (qtdSalas < MAX_TURMAS) {
                printf("Digite o Nome da Turma (EX: A, B, C, D): ");
                fgets(salas[qtdSalas].sala, 3, stdin);
                salas[qtdSalas].sala[strcspn(salas[qtdSalas].sala, "\n")] = '\0';

                salas[qtdSalas].qtdAlunos = 0; // Simplesmente zera o contador de alunos dessa turma recém-criada.

                qtdSalas++;
                printf("Turma criada com sucesso!\n");
            }
            else {
                printf("Quantidade máxima de salas atingida!\n");
            }
            break;

            // ---------------- ADICIONAR ALUNO ----------------
        case 2:
            if (qtdSalas == 0) {
                printf("Nenhuma turma registrada.\n");
                break;
            }
            // salas[i] acessa a turma na posição i; o laço lista todas as turmas cadastradas
            printf("Escolha a turma: \n");
            for (int i = 0; i < qtdSalas; i++) {
                printf("%d - Turma %s \n", i + 1, salas[i].sala);
            }

            int escolha;
            printf("Número da turma: ");
            scanf_s("%d", &escolha);
            limparBufferEntrada();

            escolha--; // ajusta para índice real do array, subtraindo 1

            if (escolha < 0 || escolha >= qtdSalas) {
                printf("Turma inválida!\n");
                break;
            }

            t = &salas[escolha];  // ponteiro t passa a apontar para salas[escolha]

            if (t->qtdAlunos >= MAX_ALUNOS) { // verifica se a turma apontada por t atingiu o limite de alunos
                printf("Limite de alunos atingido nessa turma!\n");
                break;
            }

            printf("Nome do aluno: ");
            fgets(t->alunos[t->qtdAlunos].nome, 50, stdin);
            t->alunos[t->qtdAlunos].nome[strcspn(t->alunos[t->qtdAlunos].nome, "\n")] = '\0';

            printf("Idade: ");
            scanf_s("%d", &t->alunos[t->qtdAlunos].idade);
            limparBufferEntrada();

            printf("Média: ");
            scanf_s("%f", &t->alunos[t->qtdAlunos].media);
            limparBufferEntrada();

            t->qtdAlunos++;
            printf("Aluno cadastrado com sucesso!\n");
            break;

            // ---------------- EXIBIR TUDO ----------------
        case 3:
            if (qtdSalas == 0) {
                printf("Nenhuma turma cadastrada.\n");
                break;
            }

            for (int i = 0; i < qtdSalas; i++) {
                printf("\n--- Turma %s ---\n", salas[i].sala);

                if (salas[i].qtdAlunos == 0) {
                    printf("Nenhum aluno cadastrado.\n");
                }
                else {
                    for (int j = 0; j < salas[i].qtdAlunos; j++) {
                        printf("Aluno %d: %s | Idade: %d | Média: %.2f\n",
                            j + 1,
                            salas[i].alunos[j].nome,
                            salas[i].alunos[j].idade,
                            salas[i].alunos[j].media
                        );
                    }
                }
            }
            break;

            // ---------------- TOTAL DE ALUNOS ----------------
        case 4:
            if (qtdSalas == 0) {
                printf("Nenhuma turma cadastrada.\n");
                break;
            }

            for (int i = 0; i < qtdSalas; i++) {
                printf("Turma %s → %d alunos\n",
                    salas[i].sala,
                    salas[i].qtdAlunos);
            }
            break;

        case 0:
            printf("Encerrando...\n");
            break;

        default:
            printf("Opção inválida!\n");
            break;
        }

    } while (opcao != 0);

    return 0;
}