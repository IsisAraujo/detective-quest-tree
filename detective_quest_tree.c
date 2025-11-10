#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa cada sala (nó da árvore binária)
typedef struct Sala
{
  char nome[50];
  struct Sala *esquerda;
  struct Sala *direita;
} Sala;

/**
 * Função: criarSala
 * -----------------
 * Cria dinamicamente uma nova sala com nome e retorna o ponteiro para ela.
 */
Sala *criarSala(const char *nome)
{
  Sala *nova = (Sala *)malloc(sizeof(Sala));
  strcpy(nova->nome, nome);
  nova->esquerda = NULL;
  nova->direita = NULL;
  return nova;
}

/**
 * Função: explorarSalas
 * ---------------------
 * Permite ao jogador explorar a mansão interativamente.
 * A cada sala, o jogador escolhe ir para a esquerda (e), direita (d) ou sair (s).
 */
void explorarSalas(Sala *atual)
{
  char escolha;

  while (atual != NULL)
  {
    printf("\nVocê está em: %s\n", atual->nome);

    if (atual->esquerda == NULL && atual->direita == NULL)
    {
      printf("Fim do caminho! Esta é uma sala sem saídas.\n");
      break;
    }

    printf("Escolha seu caminho: (e) esquerda / (d) direita / (s) sair: ");
    scanf(" %c", &escolha);

    if (escolha == 's' || escolha == 'S')
    {
      printf("\nVocê decidiu encerrar a exploração. Até logo, detetive!\n");
      break;
    }
    else if (escolha == 'e' || escolha == 'E')
    {
      if (atual->esquerda != NULL)
        atual = atual->esquerda;
      else
        printf("Não há caminho à esquerda!\n");
    }
    else if (escolha == 'd' || escolha == 'D')
    {
      if (atual->direita != NULL)
        atual = atual->direita;
      else
        printf("Não há caminho à direita!\n");
    }
    else
    {
      printf("Opção inválida! Tente novamente.\n");
    }
  }
}

/**
 * Função: liberarMemoria
 * ----------------------
 * Libera recursivamente a memória alocada para as salas.
 */
void liberarMemoria(Sala *raiz)
{
  if (raiz == NULL)
    return;
  liberarMemoria(raiz->esquerda);
  liberarMemoria(raiz->direita);
  free(raiz);
}

/**
 * Função principal (main)
 * -----------------------
 * Monta a estrutura da mansão e inicia a exploração.
 */
int main()
{
  // Construção manual da mansão
  Sala *hall = criarSala("Hall de Entrada");
  hall->esquerda = criarSala("Sala de Estar");
  hall->direita = criarSala("Biblioteca");

  hall->esquerda->esquerda = criarSala("Cozinha");
  hall->esquerda->direita = criarSala("Jardim");

  hall->direita->esquerda = criarSala("Escritório");
  hall->direita->direita = criarSala("Porão");

  printf("=== 🕵️ Detective Quest: Mapa da Mansão ===\n");
  printf("Você começa no Hall de Entrada. Explore com cuidado!\n");

  explorarSalas(hall);

  liberarMemoria(hall);
  return 0;
}
