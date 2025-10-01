#include <stdio.h>
#include <stdlib.h>

#include <string.h>
#include <time.h>

typedef struct{
  int gameGenerated;
  int value;
} Cell;
//struct para representar uma celula
//util para ter uma representaçao colorida


//Funcoes para printar em vermelho, verde e amarelo
//Coloca o efeito de cor para as proximas mensagens do terminal
//quando termina de printar a mensagem, tiramos
//possibilitando esse efeito individual para cada string
void printRed(char* s) {
    printf("\033[0;31m%s\033[0m", s);
}
void printGreen(char* s){
  printf("\033[0;32m%s\033[0m", s);
}
void printOrange(char* s) {
    printf("\033[0;33m%s\033[0m", s);
}
void printPurple(char* s) {
    printf("\033[0;35m%s\033[0m", s);
}


void doLineBreak(int length){
  //Efeito de uma quebra de linha com uma linha de traços
  //Um for loop que imprime a quantidade de length em traços
  printf("\n");
  for(int x = 0; x < length; x++){
    printOrange("-");
  }
  printf("\n");
}

//printar a board de sudoku
void printBoard(Cell board[9][9], int win){
  //Padronizando a board sendo printada
  doLineBreak(34);
  printf("\n");
  printf("\t1 2 3 4 5 6 7 8 9\n\n");
  for(int x = 0; x < 9; x++){
    //identaçao, adicionamos um tab em cada linha
    printf("%d\t", x + 1);
    for(int y = 0; y < 9; y++){
      Cell currentCell = board[x][y];
      int currentValue = currentCell.value; 

      //convertemos o valor da celula para um char
      //depois fazemos uma string so para poder passar
      //em alguma das funçoes que imprimem strings em outra cor
      char c = currentValue + '0';
      char text[] = {c, ' ', '\0'};

      if(!currentValue){
        //ao inves de imprimir um 0, colocamos um X vermelho para ficar mais legal
        printRed("X ");
        continue;
      }
      if(currentCell.gameGenerated){
        printPurple(text);
        continue;
      }

      if(win){
        //tudo fica roxo numa vitoria!
        printPurple(text);
        continue;
      }

      //as coisas que o usuario faz ficam sem cor
      printf("%s", text);
    }
    printf("\n");
  }
  doLineBreak(34);
}

int isSudokuFull(Cell board[9][9]){
  //verificamos se tem um valor para cada celula
  for(int x = 0; x < 9; x++){
    for(int y = 0; y < 9; y++){
      //Se alguma das celulas nao estiver preenchida, ainda nao esta cheio
      if(!board[x][y].value){
        return 0;
      }
    }
  }

  //todas as celulas preenchidas!
  return 1;
}

int sudokuFromFile(char* filename, Cell m[9][9]){
  FILE* file = fopen(filename, "r");

  //se file == NULL, basicamente !file
  //entao retornamos 0 ja que nao conseguimos ler
  if(!file){
    return 0;
  }

  for(int x = 0; x < 9; x++){
    for(int y = 0; y < 9; y++){
      int value = fscanf(file, "%d", &m[x][y].value);

      //if verifica se ele conseguiu ler o inteiro
      //vai detectar caso uma matrix incompleta seja passada no arquivo
      if(value != 1){
        return 0;
      }

      //todo valor que nao é zero e aparece no arquivo é dito uma celula ja preenchida pelo jogo
      //logo nao pode ser modificada
      m[x][y].gameGenerated = m[x][y].value > 0 ? 1 : 0;
    }
  }

  return 1;
}

void intro(Cell board[9][9], time_t* startTime) {
  //Escolha entre jogo aleatorio
  //Dito pelo choice
	int choice = 0;
  int game = 0;

  //todos os arquivos seguem um padrao de jogo_x.txt
  //entao so precisamos mudar a sexta caracter,
  //ou quinto elemento no array
  char chosenGame[] = "jogo_1.txt";
  printRed("\nBEM VINDO AO SUDOKU!!!!\n");

  //printamos uma board que vem vazia dita no main
  printBoard(board, 0);
  printf("\n");
		
	printf("Escolher jogo (0) ou jogar um aleatorio (1): ");
	scanf("%d", &choice);

  //caso o jogador insira uma escolha fora das opçoes
  while(choice != 0 && choice != 1){
    printf("\nEscolha inválida! Tente novamente\n");
	  printf("Escolher jogo (0) ou jogar um aleatorio (1): ");
    scanf("%d", &choice);
  }
	printf("\n");

  if(choice == 1){
    game = rand() % 3 + 1;
  }

  if(choice == 0){
    printf("\nEscolha seu jogo de 1 a 3: \n");
    scanf("%d", &game);
  }

  //so mudando o numero da string
  chosenGame[5] = game + '0';
 
  //enquanto nao conseguimos ler um arquivo valido
  //continuamos pedindo ao usuario um numero valido
  while(!sudokuFromFile(chosenGame, board)){
    printf("\nJogo inválido! Selecione outro!\n");
    scanf("%d", &game);
    chosenGame[5] = game + '0';
  }

  printf("\nJogo selecionado: %s\nTimer iniciado!\n", chosenGame);

  //salvamos o horario em que ele começou a jogar
  //para termos o tempo no final
  time(startTime);
}

void play(Cell board[9][9]){
  //choice dita se é uma açao de remover ou adicionar
  //i e j sao a linha e a coluna, e value o valor que vamos colocar quando é uma açao de adicionar
	int choice;
  int i, j, value;

	printf("\nDeseja remover (0) ou adicionar (1) jogada?: ");
	scanf("%d", &choice);

  printf("Escolha sua linha e coluna: ");
	scanf("%d %d", &i, &j);

  //evitando o usuario de tentar ir para fora da matriz do sudoku
  if(i > 9 || j > 9 || j < 1 || i < 1){
    printf("\nEssa célula não existe!\n");
    return;
  }

  //para realmente modificar a board, fazemos um pointer para o elemento a ser modificado
  //o usuario insere com base de 1-9 mas um array começa em 0
  Cell* chosenCell = &board[i - 1][j - 1];

  //trapaceando tentando mudar uma celula carregada anteriormente
  if(chosenCell->gameGenerated){
    printf("\nVocê não pode mudar uma célula do próprio jogo!\n");
    return;
  }

  //zeramos a celula
  if(choice == 0){
    chosenCell->value = 0;
    printf("\n Linha: %d, coluna: %d ZERADA!\n", i - 1, j - 1);
    return;
  }

  //pegamos o novo valor para o elemento
  //se ele tenta passar um invalido
  //demos um return e ele tera que escolher outra ou corrigir sua jogada
	if (choice == 1) {
		printf("\nQual o novo valor dessa célula entre 1-9?\n");
    scanf("%d", &value);

    if(value < 1 || value > 9){
      printf("\nValor inválido! Escolha de 1-9\n");
      return;
    }

    chosenCell->value = value;
    return;
	}

  //caso ele decida que tem uma opcao alem de remover e modificar
	printf("\nJogada inválida!\n");
}

int isRowValid(int row, Cell board[9][9]){
  int checked[9] = {0};

  //loopamos por board[linha a ser checada][x]
  for(int x = 0; x < 9; x++){
    //como no sudoku so temos elementos de 1 ate 9
    //podemos fazer um array para checar se numeros se repetem
    //em que cada valor tambem é seu indice
    //por exemplo 4 vai ter indice 3, porque 4 - 1 = 3
    //assim, verificamos se temos valores repetidos

    int value = board[row][x].value;
    if(checked[value - 1]){
      return 0;
    }

    checked[value - 1] = value;
  }

  return 1;
}
int isColumnValid(int col, Cell board[9][9]){
  int checked[9] = {0};

  //usamos a mesma logica das linhas
  //no entanto, loopamos por board[x][coluna a ser checada]
  for(int x = 0; x < 9; x++){
    int value = board[x][col].value;
    if(checked[value - 1]){
      return 0;
    }
    checked[value - 1] = value;
  }

  return 1;
}
int isGridBlockValid(int blockX, int blockY, Cell board[9][9]){
  //um bloco é uma 1/9 de nossa board
  //a funcao recebe atraves do blockX e blockY a posicao do bloco de grid que vamos checar
  //o blockX e o blockY sao feitos como se fosse um array, entao 0 é o valor inicial para eles 
  int checked[9] = {0};
  for(int x = 0; x < 3; x++){
    for(int y = 0; y < 3; y++){
      //basicamente
      //blockX * 3 e blockY * 3 vao servir como um tipo de offset
      //ex: o segundo bloco teria coordenadas 0, 1
      //entao precisamos dos valores board
      //board[0 + 0][3 + 0] board[0 + 0][3 + 1] board[0 + 0][3 + 2]
      //board[0 + 1][3 + 0] board[0 + 1][3 + 1] board[0 + 1][3 + 2]
      //... e assim por diante
      int value = board[blockX * 3 + x][blockY * 3 + y].value;

      if(checked[value - 1]){
        return 0;
      }
      checked[value - 1] = value;
    }
  }
  return 1;
}

int checkWin(Cell board[9][9]){
  for(int x = 0; x < 9; x++){
    //como temos uma matriz quadrada
    //podemos simplesmente fazer apenas um for loop e ir verificando cada linha e coluna
    if(!isRowValid(x, board) || !isColumnValid(x, board)){
      return 0;
    }
  }

  //podemos imaginar os blocos de grid como um array 3 vezes menor da board
  for(int blockX = 0; blockX < 3; blockX++) {
      for(int blockY = 0; blockY < 3; blockY++) {
          if (!isGridBlockValid(blockX, blockY, board)) {
              return 0;
          }
      }
  }
  return 1;
}

int readRank(double rank[3], char rankNames[3][4]){
  FILE* fileRanking = fopen("ranking.txt", "r");

  if(fileRanking == NULL){
    return 0;
  }

  int index = 0;
  //lendo no formato de ranking (nome tempo\n)
  while(fscanf(fileRanking, "%3s %lf\n", rankNames[index], &rank[index]) == 2){
    index++;
  };
  fclose(fileRanking);

  return 1;
}
int writeRank(double rank[3], char rankNames[3][4]){
  FILE* fileRanking = fopen("ranking.txt", "w");

  if(fileRanking == NULL){
    return 0;
  }

  for(int x = 0; x < 3; x++){
    //se o valor que estamos olhando é menor ou igual a 0 nao tem valor e nao precisa escrever
    if(rank[x] <= 0){
      continue;
    }
    fprintf(fileRanking, "%s %f\n", rankNames[x], rank[x]);
  }

  fclose(fileRanking);

  return 1;
}

void insertNewTime(double rank[3], char rankNames[3][4], double newTime, char newName[4]){
  //desse jeito todo numero que é inserido é colocado de maneira que o ranking sempre esta ordenado
  for(int x = 0; x < 3; x++){
    //se nao tem nenhum valor nessa posiçao do ranking, entao setamos como o atual
    if(rank[x] <= 0){
      rank[x] = newTime;
      strcpy(rankNames[x], newName);
      return;
    }

    //se o rank atual é menor que o newTime
    //entao ele pode continuar na sua posiçao
    if(rank[x] < newTime){
      continue;
    }

    //para ajustar o rank
    //precisamos puxar todos os ranks que sao maiores que o newTime para a direita
    for(int y = 2; y > x; y--){
      //começamos no final do ranking
      //o por ultimo recebe o valor do proximo
      rank[y] = rank[y - 1];
      strcpy(rankNames[y], rankNames[y - 1]);
    }

    //inserimos o newTime onde ele fica corretamente ordenado
    rank[x] = newTime;
    strcpy(rankNames[x], newName);
    return;
  }
}

int win(Cell board[9][9], double timeDiff){
  //um rank incompleto, ou seja, nao setado ainda
  //é um array de -1
 //user[4] para poder salvar o \0
  double rank[3] = {-1};
  char rankNames[3][4];
  char user[4];

  readRank(rank, rankNames);

  doLineBreak(34);
  printGreen("\nParabéns! Você ganhou!\n");
  printGreen("\nVocê demorou aproximadamente: ");
  printf("%.2lf minutos\n", timeDiff);
  printBoard(board, 1);

  //so aceitamos 3 letras
  printf("Por favor! Insira as 3 iniciais de seu nome!\n");

  //limpando \n do buffer
  //ja que o fgets puxa ele
 while (getchar() != '\n');

  fgets(user, sizeof(user), stdin);
  printf("\nOK! %s\n", user);

  //inserimos no rank
  insertNewTime(rank, rankNames, timeDiff, user);

  doLineBreak(34);
  printGreen("\nRANK ATUAL (TOP 3):\n\n");
  for(int x = 0; x < 3; x++){
    //Se nao temos um rank para esse valor nao mostramos
    if(rank[x] <= 0 ){
      continue;
    }
    printf("%s %lf\n", rankNames[x], rank[x]);
  }
  doLineBreak(34);

  writeRank(rank, rankNames);
}

int main() {
  //game = 1 significa que ainda estamos jogando
  //board inicializada com celulas vazias 
  //time_t variavel em segundos para comparar com o tempo final do jogador
  int game = 1;
	Cell board[9][9] = {};
  time_t seconds; 

  //seed so para escolher aleatoriamente o jogo
  srand(time(0));


  intro(board, &seconds);
  printBoard(board, 0);

  //enquanto o jogo acontece
	while (game) {
//caso a board esteja cheia, oferecemos a opcao de parar de jogar e verificar
    int chosen = -1;
    if(isSudokuFull(board)){
      while(chosen != 0 && chosen != 1){
        printf("\nParece que você preencheu o Sudoku, gostaria de verificar e finalizar seu jogo? 0 para finalizar, 1 para mudar suas jogadas:  ");
        scanf("%d", &chosen);
      }

      if(chosen == 0){
        game = 0;

        //se ganhou anunciamos com a funçao
        if(checkWin(board)){
          win(board, difftime(time(NULL), seconds)/60);
          return 0;
        }

        printRed("\nQue pena! Você perdeu! Existem problemas em sua resolução!\n");
        return 0;
      }
    }

    //a cada jogada printamos a board na tela para o jogador saber o estadoa atual
    play(board);
    printBoard(board, 0);
	}

	return 0;
}

