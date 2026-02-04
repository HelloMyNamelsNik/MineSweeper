#include <stdio.h>     // для printf(), scanf()
#include <stdlib.h>    // для srand(), rand()
#include <time.h>      // для time(NULL)
#include <windows.h>   // для SetConsoleOutputCP() - поддержка UTF-8

#define SIZE 8 // размер поля 8x8
#define MINES_COUNT 10 // количество мин

int main() {
    SetConsoleOutputCP(CP_UTF8);
    // генератор случайных чисел 
    char real_board[SIZE][SIZE]; // реальное поле (мины + числа)
    char player_board[SIZE][SIZE]; // поле игрока (видимое)
    srand(time(NULL));

    // 1. Заполни player_board '*' (закрытые клетки)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            player_board[i][j] = '*'; // все клетки закрыты
            real_board[i][j] = '0';  // пустые клетки
        }
    }

    // 2. Случайно расставь MINES_COUNT мин '#' на real_board
    int mines_placed = 0;
    while (mines_placed < MINES_COUNT) {
        int r = rand() % SIZE; // случайная строка 0-7
        int c = rand() % SIZE; // случайный столбец 0-7
        if (real_board[r][c] != '#') { // если там нет мины
            real_board[r][c] = '#'; // ставим мину
            mines_placed++;
        }
    }

    // 3. Для каждой клетки real_board посчитай мины вокруг
    for (int i = 0; i < SIZE; i++) { 
        for (int j = 0; j < SIZE; j++) { 
            if (real_board[i][j] == '#') continue;

            int count = 0;
            for (int dr = -1; dr <= 1; dr++) { // смещение строки: -1,0,+1
                for (int dc = -1; dc <= 1; dc++) { // смещение столбца: -1,0,+1
                    int nr = i + dr; // соседняя строка
                    int nc = j + dc; // соседний столбец
                    if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE) {
                        if (real_board[nr][nc] == '#') {
                            count++;
                        }
                    }
                }
            }
            real_board[i][j] = '0' + count;  // '0'=48, '1'=49... преобразуем число в символ
        }
    }

    int game_over = 0;
    int opened_cells = 0;
    int safe_cells_to_open = SIZE * SIZE - MINES_COUNT;

    while (!game_over) {
        // 4. Вывод доски player_board на экран
        printf("\n  ");
        for (int idx = 0; idx < SIZE; idx++) printf("%d ", idx);
        printf("\n");
        for (int i = 0; i < SIZE; i++) {
            printf("%d ", i);
            for (int j = 0; j < SIZE; j++) {
                printf("%c ", player_board[i][j]);
            }
            printf("\n");
        }

        int row, col;
        printf("Ваш ход (строка столбец): ");
        if (scanf("%d %d", &row, &col) != 2 || row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            printf("Некорректный ввод. Попробуйте снова.\n");
            while(getchar() != '\n'); 
            continue;
        }

        
        if (player_board[row][col] != '*') {
            printf("Эта клетка уже открыта. Выберите другую.\n");
            continue;
        }

        if (real_board[row][col] == '#') {
            printf("Вы попали на мину! Игра окончена.\n");
            game_over = 1;
        } else {
            player_board[row][col] = real_board[row][col]; // открываем клетку
            opened_cells++;

            if (opened_cells == safe_cells_to_open) {
                printf("Поздравляем! Вы победили!\n");
                game_over = 1; // победа
            }
        }
    }

    printf("\nРеальное поле:\n  ");
    for (int idx = 0; idx < SIZE; idx++) printf("%d ", idx);
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", real_board[i][j]);
        }
        printf("\n");
    }

    return 0;
}
