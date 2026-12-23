#include <stdio.h>

void initializeBoard(char board[3][3]);
void printBoard(char board[3][3]);
int Win(char board[3][3], char symbol);

int main(){
    char board[3][3];
    initializeBoard(board);
    printBoard(board);
    int currentPlayer = 1;
    int row, col;
    for (int i = 1; i <= 9; i++) {
        printf("Player %d enter row and column (0-2): ", currentPlayer);
        scanf("%d %d", &row, &col);
        if (row < 0 || row > 2 || col < 0 || col > 2 || board[row][col] != ' ') {
            printf("Wrong move. Try again\n");
            i--;
            continue;
        }
        if (currentPlayer==1){
            board[row][col] = 'X';
        }
        else{
            board[row][col] = 'O';
        }
        printBoard(board);
        char sym = (currentPlayer == 1) ? 'X' : 'O';
        if (Win(board, sym)) {
            printf("Player %d wins!\n", currentPlayer);
            return 0;
        }
        if (currentPlayer ==1) {
            currentPlayer = 2;
        } else {
           currentPlayer = 1;
        }
    }
    printf("It's a Draw!\n");
    return 0;
}

void initializeBoard(char board[3][3]){
    for (int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            board[i][j]=' ';
        }
    }
}

void printBoard(char board[3][3]){
    printf("   0   1   2\n");
    for (int i=0;i<3;i++){
        printf("%d ",i);
        for(int j=0;j<3;j++){
            printf(" %c ",board[i][j]);
            if (j<2){
                printf("|");
            }
        }
        printf("\n");
        if (i<2){
            printf("  ---|---|---\n");
        }
    }
}

int Win(char board[3][3], char symbol) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return 1;
        }
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
            return 1;
        }
    }
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return 1;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return 1;
    }
    return 0;
}