#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define dlinna 80
#define visota 25

void create_matrix(int ***matrix_nast);
void draw(int **matrix_nast);
void input(int **matrix_nast, int *flag);
void game(int **matrix_nast, int **matrix_future);
void swap_matrix(int **matrix_change, int **matrix_stay);
void end(int **matrix_past, int **matrix_future, char *flag_death);

void free_mat(int **matrix);

int main() {
    char flag_death = '+';

    int flag = 1;

    int **matrix_nast;
    int **matrix_future;
    int **matrix_past;

    create_matrix(&matrix_nast);
    create_matrix(&matrix_future);
    create_matrix(&matrix_past);

    input(matrix_nast, &flag);

    if (!freopen("/dev/tty", "r", stdin)) {
        flag = -1;
    }
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, true);
    halfdelay(1000000);

    if (flag != 1) {
        printf("Неправильный ввод");
        free_mat(matrix_future);
        free_mat(matrix_past);
        free_mat(matrix_nast);
    } else {
        int delay = 500000;
        while (flag_death == '+') {
            game(matrix_nast, matrix_future);
            draw(matrix_nast);

            refresh();

            swap_matrix(matrix_past, matrix_nast);
            swap_matrix(matrix_nast, matrix_future);
            end(matrix_past, matrix_future, &flag_death);

            char key = getch();
            if (key == 'q') {
                break;
            } else if (key == '+' && delay > 62500) {
                delay = delay / 2;
            } else if (key == '-' && delay < 2000000) {
                delay = delay * 2;
            }

            usleep(delay);
        }

        free_mat(matrix_future);
        free_mat(matrix_past);
        free_mat(matrix_nast);
        printw("Game over!!!");
        refresh();
        usleep(40000);
    }

    endwin();
    return 0;
}

void input(int **matrix_nast, int *flag) {
    int check;

    for (int i = 0; i < visota; i++) {
        for (int j = 0; j < dlinna; j++) {
            scanf("%1d", &check);
            if (check == 1) {
                matrix_nast[i][j] = 1;
            } else if (check == 0) {
                matrix_nast[i][j] = 0;
            } else {
                *flag = -1;
                break;
            }
        }
    }
}

void draw(int **matrix_nast) {
    clear();
    for (int i = 0; i < visota; i++) {
        for (int j = 0; j < dlinna; j++) {
            if (matrix_nast[i][j] == 1) {
                printw("%c", '1');
            } else {
                printw("%c", '0');
            }
        }
        printw("%c", '\n');
    }
}

void create_matrix(int ***matrix_nast) {
    *matrix_nast = (int **)calloc(25, sizeof(int *));
    for (int i = 0; i < 25; i++) {
        (*matrix_nast)[i] = (int *)calloc(80, sizeof(int));
    }
}

void game(int **matrix_nast, int **matrix_future) {
    int count;
    for (int i = 0; i < visota; i++) {
        for (int j = 0; j < dlinna; j++) {
            count = 0;
            if (i == 0 && j == 0) {
                count = matrix_nast[visota - 1][dlinna - 1] + matrix_nast[visota - 1][j] +
                        matrix_nast[visota - 1][j + 1] + matrix_nast[i][j + 1] + matrix_nast[i + 1][j + 1] +
                        matrix_nast[i + 1][j] + matrix_nast[i + 1][dlinna - 1] + matrix_nast[i][dlinna - 1];
            } else if (i == 0 && j == dlinna - 1) {
                count = matrix_nast[visota - 1][0] + matrix_nast[0][0] + matrix_nast[i + 1][0] +
                        matrix_nast[i + 1][j] + matrix_nast[i + 1][j - 1] + matrix_nast[i][j - 1] +
                        matrix_nast[visota - 1][dlinna - 2] + matrix_nast[visota - 1][dlinna - 1];
            } else if (i == visota - 1 && j == 0) {
                count = matrix_nast[0][dlinna - 1] + matrix_nast[visota - 1][dlinna - 1] +
                        matrix_nast[i - 1][dlinna - 1] + matrix_nast[i - 1][j] + matrix_nast[i - 1][j + 1] +
                        matrix_nast[i][j + 1] + matrix_nast[0][0] + matrix_nast[0][1];
            } else if (i == visota - 1 && j == dlinna - 1) {
                count = matrix_nast[0][0] + matrix_nast[0][dlinna - 1] + matrix_nast[0][dlinna - 2] +
                        matrix_nast[i][j - 1] + matrix_nast[i - 1][j - 1] + matrix_nast[i - 1][j] +
                        matrix_nast[visota - 2][0] + matrix_nast[visota - 1][0];
            } else if (j == 0 && (i >= 1 && i <= visota - 2)) {
                count = matrix_nast[i - 1][j] + matrix_nast[i - 1][j + 1] + matrix_nast[i][j + 1] +
                        matrix_nast[i + 1][j + 1] + matrix_nast[i + 1][j] + matrix_nast[i + 1][dlinna - 1] +
                        matrix_nast[i][dlinna - 1] + matrix_nast[i - 1][dlinna - 1];
            } else if (i == 0 && (j >= 1 && j <= 78)) {
                count = matrix_nast[i][j + 1] + matrix_nast[i + 1][j + 1] + matrix_nast[i + 1][j] +
                        matrix_nast[i + 1][j - 1] + matrix_nast[i][j - 1] + matrix_nast[visota - 1][j - 1] +
                        matrix_nast[visota - 1][j] + matrix_nast[visota - 1][j + 1];
            } else if (j == dlinna - 1 && (i >= 1 && i <= visota - 2)) {
                count = matrix_nast[i + 1][j] + matrix_nast[i + 1][j - 1] + matrix_nast[i][j - 1] +
                        matrix_nast[i - 1][j - 1] + matrix_nast[i - 1][j] + matrix_nast[i - 1][0] +
                        matrix_nast[i][0] + matrix_nast[i + 1][0];
            } else if (i == visota - 1 && (j >= 1 && j <= dlinna - 2)) {
                count = matrix_nast[i][j - 1] + matrix_nast[i - 1][j - 1] + matrix_nast[i - 1][j] +
                        matrix_nast[i - 1][j + 1] + matrix_nast[i][j + 1] + matrix_nast[0][j + 1] +
                        matrix_nast[0][j] + matrix_nast[0][j - 1];
            } else {
                count = matrix_nast[i - 1][j + 1] + matrix_nast[i][j + 1] + matrix_nast[i + 1][j + 1] +
                        matrix_nast[i + 1][j] + matrix_nast[i + 1][j - 1] + matrix_nast[i][j - 1] +
                        matrix_nast[i - 1][j - 1] + matrix_nast[i - 1][j];
            }
            if (matrix_nast[i][j] == 1 && (count == 2 || count == 3)) {
                matrix_future[i][j] = 1;
            } else if (matrix_nast[i][j] == 1 && (count > 3 || count < 2)) {
                matrix_future[i][j] = 0;
            } else if (matrix_nast[i][j] == 0 && count == 3) {
                matrix_future[i][j] = 1;
            }
        }
    }
}

void swap_matrix(int **matrix_change, int **matrix_stay) {
    for (int i = 0; i < visota; i++) {
        for (int j = 0; j < dlinna; j++) {
            matrix_change[i][j] = matrix_stay[i][j];
        }
    }
}

void end(int **matrix_past, int **matrix_future, char *flag_death) {
    int count = 0;
    for (int i = 0; i < visota; i++) {
        for (int j = 0; j < dlinna; j++) {
            if (matrix_past[i][j] != matrix_future[i][j]) {
                count = count + 1;
            }
        }
    }

    if (count == 0) {
        *flag_death = '-';
    }
}

void free_mat(int **matrix) {
    for (int i = 0; i < visota; i++) {
        free(matrix[i]);
    }
    free(matrix);
}
