#include <stdio.h>

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

void showBoard() {
    printf("\n %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c \n\n", board[2][0], board[2][1], board[2][2]);
}

void resetBoard() {
    char count = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = count++;
        }
    }
}

int checkWin(char mark) {
    return (
        (board[0][0]==mark && board[0][1]==mark && board[0][2]==mark) ||
        (board[1][0]==mark && board[1][1]==mark && board[1][2]==mark) ||
        (board[2][0]==mark && board[2][1]==mark && board[2][2]==mark) ||
        (board[0][0]==mark && board[1][0]==mark && board[2][0]==mark) ||
        (board[0][1]==mark && board[1][1]==mark && board[2][1]==mark) ||
        (board[0][2]==mark && board[1][2]==mark && board[2][2]==mark) ||
        (board[0][0]==mark && board[1][1]==mark && board[2][2]==mark) ||
        (board[0][2]==mark && board[1][1]==mark && board[2][0]==mark)
    );
}

int checkDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] >= '1' && board[i][j] <= '9')
                return 0;
    return 1;
}

int main() {
    int player = 1, choice;
    char mark, again;

    while (1) {
        showBoard();

        mark = (player == 1) ? 'X' : 'O';
        printf("Player %d (%c), enter a number (1-9): ", player, mark);

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter numbers only.\n");
            while (getchar() != '\n');
            continue;
        }

        if (choice < 1 || choice > 9) {
            printf("Invalid range! Try again.\n");
            continue;
        }

        int r = (choice - 1) / 3;
        int c = (choice - 1) % 3;

        if (board[r][c] == 'X' || board[r][c] == 'O') {
            printf("Position already taken! Try again.\n");
            continue;
        }

        board[r][c] = mark;

        if (checkWin(mark)) {
            showBoard();
            printf("Player %d WINS!\n", player);

            printf("Do you want to play again? (y/n): ");
            scanf(" %c", &again);

            if (again == 'y' || again == 'Y') {
                resetBoard();
                player = 1;
                continue;
            } else {
                break;
            }
        }

        if (checkDraw()) {
            showBoard();
            printf("It's a DRAW!\n");

            printf("Do you want to play again? (y/n): ");
            scanf(" %c", &again);

            if (again == 'y' || again == 'Y') {
                resetBoard();
                player = 1;
                continue;
            } else {
                break;
            }
        }

        player = (player == 1) ? 2 : 1;
    }

    return 0;
}

