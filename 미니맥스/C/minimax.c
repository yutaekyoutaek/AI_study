#include <stdio.h>

#define SIZE 9
char game_board[SIZE] = { ' ',' ',' ',' ',' ',' ',' ',' ',' ' };

int empty_cells(char board[], int cells[]) {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        if (board[i] == ' ') {
            cells[count++] = i;
        }
    }
    return count;
}

int valid_move(int x) {
    int cells[SIZE];
    int n = empty_cells(game_board, cells);
    for (int i = 0; i < n; i++) {
        if (cells[i] == x)
            return 1;
    }
    return 0;
}

int move(int x, char player) {
    if (valid_move(x)) {
        game_board[x] = player;
        return 1;
    }
    return 0;
}


void draw(char board[]) {
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0)
            printf("\n--------------\n");
        printf("| %c ", board[i]);
    }
    printf("|\n--------------\n");
}

int check_win(char board[], char player) {
    int win_conf[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (int i = 0; i < 8; i++) {
        if (board[win_conf[i][0]] == player &&
            board[win_conf[i][1]] == player &&
            board[win_conf[i][2]] == player)
            return 1;
    }
    return 0;
}


int evaluate(char board[]) {
    if (check_win(board, 'X'))
        return 1;
    else if (check_win(board, '0'))
        return -1;
    else
        return 0;
}

int game_over(char board[]) {
    return check_win(board, 'X') || check_win(board, '0');
}


void minimax(char board[], int depth, int maxPlayer, int* best_pos, int* best_score) {
    int cells[SIZE];
    int n = empty_cells(board, cells);

    if (depth == 0 || n == 0 || game_over(board)) {
        *best_pos = -1;
        *best_score = evaluate(board);
        return;
    }

    if (maxPlayer) {   
        int value = -10000;
        int pos = -1;

        for (int i = 0; i < n; i++) {
            int p = cells[i];
            board[p] = 'X';

            int tmp_pos, score;
            minimax(board, depth - 1, 0, &tmp_pos, &score);

            board[p] = ' ';

            if (score > value) {
                value = score;
                pos = p;
            }
        }
        *best_pos = pos;
        *best_score = value;
    }
    else {            
        int value = 10000;
        int pos = -1;

        for (int i = 0; i < n; i++) {
            int p = cells[i];
            board[p] = '0';

            int tmp_pos, score;
            minimax(board, depth - 1, 1, &tmp_pos, &score);

            board[p] = ' ';

            if (score < value) {
                value = score;
                pos = p;
            }
        }
        *best_pos = pos;
        *best_score = value;
    }
}

int main() {
    char player = 'X';

    while (1) {
        draw(game_board);

        int cells[SIZE];
        if (empty_cells(game_board, cells) == 0 || game_over(game_board))
            break;

        int best_pos, best_score;
        minimax(game_board, 9, player == 'X', &best_pos, &best_score);
        move(best_pos, player);

        if (player == 'X')
            player = '0';
        else
            player = 'X';
    }

    draw(game_board);

    if (check_win(game_board, 'X'))
        printf("X ½Â¸®!\n");
    else if (check_win(game_board, '0'))
        printf("0 ½Â¸®!\n");
    else
        printf("ºñ°å½À´Ï´Ù\n");

    return 0;
}
