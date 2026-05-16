/* --------------------------------------- WAR simplificado em C ---------------------------------------
    - Sistema simples simulando o jogo War
    - Exercício do uso de ponteiros, structs e funções
    - Não possui sistema de missões - ainda -, deixando na mão do jogador quando o jogo termina
    - Principais temas praticados: criação de struct, calloc e malloc (alocação dinâmica), bubble sort e documentação do programa
   -----------------------------------------------------------------------------------------------------
*/ 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define NUMERO_TERRITORIOS 5

// Definição da estrutura Territorio
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

// Limpar buffer
void limparBuffer(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Mostrar territorio na tela
void mostrarTerritorio(int num, Territorio* t){
    printf("Territorio %d: Nome - %s | Cor - %s | No de tropas - %d\n", num+1, t[num].nome, t[num].cor, t[num].tropas);
}

void mostrarTodosTerritorios(Territorio* t){
    system("cls");
    for (int i = 0; i < NUMERO_TERRITORIOS; i++){
        printf("-------------------------------------------------------------\n");
        mostrarTerritorio(i, t);
    }
    printf("-------------------------------------------------------------\n");
}

// Ordena os valores dos dados dentro dos vetores de forma decrescente
int ordenarValores(int tropas, int* dados){
    for (int i = 0; i < tropas - 1; i++) {
        for (int j = 0; j < tropas - 1 - i; j++) {
            if (dados[j] < dados[j+1]) {
                int temp = dados[j];
                dados[j] = dados[j+1];
                dados[j+1] = temp;
            }
        }
    }
    return 0;
}

// Atualiza a quantidade de tropas em um territorio
void atualizarTropas(Territorio* tAtacante, Territorio* tDefensor) {
    tAtacante->tropas--;
    tDefensor->tropas++;
    strcpy(tDefensor->cor, tAtacante->cor);
}

// Função de ataque
int atacarTerritorio(Territorio* tAtacante, Territorio* tDefensor){
    if (tAtacante == NULL || tDefensor == NULL) {
        printf("Territorio nao encontrado.\n");
        return 1;
    }

    // Verifica se território atacante pode atacar (deve possuir mais de uma tropa)
    if (tAtacante->tropas <= 1) {
        printf("Territorio atacante nao possui tropas o suficiente para atacar.");
        return 1;
    }
    // Verifica se existem tropas a serem atacadas
    if (tDefensor->tropas <= 0) {
        printf("Nao existem tropas para serem atacadas...");
        return 1;
    }

    // Verificar quantidade de "dados" a serem jogados por cada território
    int tropasAtaque, tropasDefesa; // tropasAtaque e tropasDefesa são a quantidade de "dados" que cada um vai jogar
    
    if (tAtacante->tropas > 3) { tropasAtaque = 3; } else { tropasAtaque = tAtacante->tropas - 1; }
    if (tDefensor->tropas > 3) { tropasDefesa = 3; } else { tropasDefesa = tDefensor->tropas; }

    system("cls");
    printf("Rolando os dados...\n"); // Feedback ao jogador do que está acontecendo
    sleep(2);

    // Gerar os valores dos "dados" (números aleatórios de 1 a 6)
    int *dadosAtaque = (int*) calloc(tropasAtaque, sizeof(int)), *dadosDefesa = (int*) calloc(tropasDefesa, sizeof(int));

    for (int i = 0; i < tropasAtaque; i++) {
        dadosAtaque[i] = (rand() % 6) + 1;
    }

    for (int i = 0; i < tropasDefesa; i++) {
        dadosDefesa[i] = (rand() % 6) + 1;
    }

    // Ordenar os valores dos "dados" de forma decrescente
    ordenarValores(tropasAtaque, dadosAtaque);
    ordenarValores(tropasDefesa, dadosDefesa);

    // Comparar os maiores valores de "dados" do ataque e da defesa numa disputa
    if (dadosAtaque[0] <= dadosDefesa[0]) {
        printf("O territorio %s que foi atacado conseguiu se defender, eliminando uma tropa de %s.", tDefensor->nome, tAtacante->nome);
        tAtacante->tropas--;
    } else if (dadosAtaque[0] > dadosDefesa[0] && tDefensor->tropas - 1 > 0) {
        printf("O territorio %s teve sucesso em seu ataque, eliminando uma tropa de %s.", tAtacante->nome, tDefensor->nome);
        tDefensor->tropas--;
    } else {
        printf("O territorio %s teve sucesso em seu ataque, eliminando completamente as tropas de %s e invadindo seu territorio.", tAtacante->nome, tDefensor->nome);
        atualizarTropas(tAtacante, tDefensor);
    }
    
    free(dadosAtaque);
    free(dadosDefesa);

    return 0;
}

// Função para chamar o ataque, deixando o jogador escolher os territórios envolvidos
int chamarAtaque(Territorio* t){
    char nomeAtacante[30], nomeDefensor[30];
    Territorio* tAtacante = NULL;
    Territorio* tDefensor = NULL;

    // Perguntar territórios envolvidos em ataque e defesa
    printf("Digite o territorio que ira atacar: ");
    scanf("%29s", nomeAtacante);

    printf("Digite o territorio que sera atacado: ");
    scanf("%29s", nomeDefensor);

    for (int i = 0; i < NUMERO_TERRITORIOS; i++) {
        if (strcmp(nomeAtacante, t[i].nome) == 0) {
            tAtacante = &t[i];
        }
        if (strcmp(nomeDefensor, t[i].nome) == 0) {
            tDefensor = &t[i];
        }
    }

    // Chamar a função de ataque
    atacarTerritorio(tAtacante, tDefensor);

    return 0;
}

int main()
{
    // O cast de (Territorio*) antes do calloc é desnecessário em C, pois o (void*) se altera para o tipo de ponteiro necessário
    Territorio *territorio = (Territorio*) calloc(NUMERO_TERRITORIOS, sizeof(Territorio));

    // Verifica se alocação funcionou
    if (territorio == NULL){
        printf("ERRO: a alocação de memoria com calloc nao foi possivel\n");
        return 1;
    }

    for (int i = 0; i < NUMERO_TERRITORIOS; i++) {
        system("cls");

        printf("Digite o nome do %do territorio (pais): ", i+1);
        scanf("%29s", territorio[i].nome);
        
        printf("Digite a cor do %do territorio: ", i+1);
        scanf("%9s", territorio[i].cor);
        
        printf("Digite a quantidade de tropas no %do territorio: ", i+1);
        scanf("%d", &territorio[i].tropas);
    }
    
    int resposta;

    do {
        mostrarTodosTerritorios(territorio);
        chamarAtaque(territorio);

        printf("\nContinuar fazendo ataques? [digite 1 para sim / digite 0 para nao]: ");
        scanf("%d", &resposta);
        limparBuffer();

        printf("%d", resposta);

    } while (resposta == 1);

    free(territorio);

    return 0;
}