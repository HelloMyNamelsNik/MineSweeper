#include <stdio.h>     // для printf(), scanf()
#include <stdlib.h>    // для srand(), rand()
#include <time.h>      // для time(NULL)
#include <windows.h>   // для SetConsoleOutputCP()
#include <conio.h>     // для _kbhit() и _getch()

// Константы для размеров поля в зависимости от сложности
#define EASY_SIZE 8
#define MEDIUM_SIZE 10
#define HARD_SIZE 12

// Количество мин в зависимости от сложности
#define EASY_MINES 10
#define MEDIUM_MINES 15
#define HARD_MINES 20

// Структура для настроек игры
typedef struct {
    int size;
    int mines_count;
    char name[20];
} GameSettings;

// Глобальные переменные для таймера
volatile int seconds_passed = 0;
volatile int timer_running = 1;
volatile int game_paused = 0;
HANDLE timer_thread;

// Переменные для меню
int current_menu_item = 0;
int menu_item_count = 5;
int difficulty_level = 0; // 0 - легкий, 1 - средний, 2 - сложный

// Прототипы функций
void display_menu();
void game_loop(GameSettings settings);
DWORD WINAPI timer_function(LPVOID lpParam);
void display_about();
void display_leaders();
GameSettings get_settings_for_difficulty(int level);
void clear_screen();

// Функция для очистки экрана
void clear_screen() {
    system("cls");
}

// Функция для отображения меню
void display_menu() {
    clear_screen();
    printf("=== МИНОИСКАТЕЛЬ ===\n\n");
    
    char *menu_items[] = {"Начать игру", "Уровень сложности", "Таблица лидеров", "Об игре", "Выход"};
    char *difficulties[] = {"Легкий (8x8, 10 мин)", "Средний (10x10, 15 мин)", "Сложный (12x12, 20 мин)"};
    
    for (int i = 0; i < menu_item_count; i++) {
        if (i == current_menu_item) {
            printf("  -> ");
        } else {
            printf("     ");
        }
        
        printf("%s", menu_items[i]);
        
        if (i == 1) {
            printf(" [%s]", difficulties[difficulty_level]);
        }
        
        printf("\n");
    }
    
    printf("\nУправление: Стрелки ↑↓ - выбор, Enter - подтвердить, Esc - выход\n");
}

// Функция для отображения информации об игре
void display_about() {
    clear_screen();
    printf("=== ОБ ИГРЕ ===\n\n");
    printf("МиноИскатель - классическая игра-головоломка.\n\n");
    printf("Правила:\n");
    printf("1. Откройте все клетки, не содержащие мины\n");
    printf("2. Число в клетке показывает количество мин вокруг нее\n");
    printf("3. Если вы откроете клетку с миной - игра проиграна\n");
    printf("4. Используйте логику, чтобы определить расположение мин\n\n");
    
    printf("Управление в игре:\n");
    printf("- Стрелки или WASD - перемещение по полю\n");
    printf("- Enter или Пробел - открыть клетку\n");
    printf("- P - пауза\n");
    printf("- Esc - выход в меню\n\n");
    
    printf("Нажмите любую клавишу для возврата в меню...");
    _getch();
}

// Функция для отображения таблицы лидеров (заглушка)
void display_leaders() {
    clear_screen();
    printf("=== ТАБЛИЦА ЛИДЕРОВ ===\n\n");
    printf("(Функционал в разработке)\n\n");
    
    printf("Топ-5 результатов:\n");
    printf("1. Игрок1 - 00:45 - Легкий\n");
    printf("2. Игрок2 - 01:20 - Легкий\n");
    printf("3. Игрок3 - 02:15 - Средний\n");
    printf("4. Игрок4 - 03:30 - Сложный\n");
    printf("5. Игрок5 - 04:10 - Средний\n\n");
    
    printf("Нажмите любую клавишу для возврата в меню...");
    _getch();
}

// Функция для получения настроек игры в зависимости от уровня сложности
GameSettings get_settings_for_difficulty(int level) {
    GameSettings settings;
    
    switch(level) {
        case 0: // Легкий
            settings.size = EASY_SIZE;
            settings.mines_count = EASY_MINES;
            strcpy(settings.name, "Легкий");
            break;
        case 1: // Средний
            settings.size = MEDIUM_SIZE;
            settings.mines_count = MEDIUM_MINES;
            strcpy(settings.name, "Средний");
            break;
        case 2: // Сложный
            settings.size = HARD_SIZE;
            settings.mines_count = HARD_MINES;
            strcpy(settings.name, "Сложный");
            break;
        default:
            settings.size = EASY_SIZE;
            settings.mines_count = EASY_MINES;
            strcpy(settings.name, "Легкий");
    }
    
    return settings;
}

// Функция потока для таймера
DWORD WINAPI timer_function(LPVOID lpParam) {
    while (timer_running) {
        Sleep(1000); // Ждем 1 секунду
        if (timer_running && !game_paused) {
            seconds_passed++;
        }
    }
    return 0;
}

// Главный игровой цикл
void game_loop(GameSettings settings) {
    int size = settings.size;
    int mines_count = settings.mines_count;
    
    // Инициализация игровых полей
    char **real_board = (char**)malloc(size * sizeof(char*));
    char **player_board = (char**)malloc(size * sizeof(char*));
    
    for (int i = 0; i < size; i++) {
        real_board[i] = (char*)malloc(size * sizeof(char));
        player_board[i] = (char*)malloc(size * sizeof(char));
    }
    
    srand(time(NULL));
    
    // 1. Заполняем player_board '*' (закрытые клетки)
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            player_board[i][j] = '*'; // все клетки закрыты
            real_board[i][j] = '0';  // пустые клетки
        }
    }
    
    // 2. Случайно расставляем мины на real_board
    int mines_placed = 0;
    while (mines_placed < mines_count) {
        int r = rand() % size;
        int c = rand() % size;
        if (real_board[r][c] != '#') {
            real_board[r][c] = '#';
            mines_placed++;
        }
    }
    
    // 3. Для каждой клетки real_board считаем мины вокруг
    for (int i = 0; i < size; i++) { 
        for (int j = 0; j < size; j++) { 
            if (real_board[i][j] == '#') continue;
            
            int count = 0;
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    int nr = i + dr;
                    int nc = j + dc;
                    if (nr >= 0 && nr < size && nc >= 0 && nc < size) {
                        if (real_board[nr][nc] == '#') {
                            count++;
                        }
                    }
                }
            }
            real_board[i][j] = '0' + count;
        }
    }
    
    int game_over = 0;
    int opened_cells = 0;
    int safe_cells_to_open = size * size - mines_count;
    int cursor_row = size / 2;
    int cursor_col = size / 2;
    
    // Сбрасываем и запускаем таймер
    seconds_passed = 0;
    timer_running = 1;
    game_paused = 0;
    timer_thread = CreateThread(NULL, 0, timer_function, NULL, 0, NULL);
    
    // Основной игровой цикл
    while (!game_over) {
        clear_screen();
        
        // Отображаем информацию
        printf("=== МИНОИСКАТЕЛЬ ===  Уровень: %s  Время: %02d:%02d\n\n", 
               settings.name, seconds_passed / 60, seconds_passed % 60);
        
        if (game_paused) {
            printf("=== ИГРА НА ПАУЗЕ ===\n\n");
        }
        
        // Отображаем игровое поле с курсором
        printf("  ");
        for (int idx = 0; idx < size; idx++) printf("%2d ", idx);
        printf("\n");
        
        for (int i = 0; i < size; i++) {
            printf("%2d ", i);
            for (int j = 0; j < size; j++) {
                if (i == cursor_row && j == cursor_col) {
                    printf("[%c]", player_board[i][j]);
                } else {
                    printf(" %c ", player_board[i][j]);
                }
            }
            printf("\n");
        }
        
        printf("\nОткрыто клеток: %d/%d  Мин: %d\n", opened_cells, safe_cells_to_open, mines_count);
        printf("\nУправление: Стрелки/WASD - перемещение, Enter/Пробел - открыть, P - пауза, Esc - меню\n");
        
        if (!game_paused) {
            // Обработка ввода только если не на паузе
            if (_kbhit()) {
                int key = _getch();
                
                // Если это стрелка, нужно считать второй код
                if (key == 0 || key == 224) {
                    key = _getch();
                }
                
                switch(key) {
                    case 72: // Стрелка вверх
                    case 'w':
                    case 'W':
                        if (cursor_row > 0) cursor_row--;
                        break;
                        
                    case 80: // Стрелка вниз
                    case 's':
                    case 'S':
                        if (cursor_row < size - 1) cursor_row++;
                        break;
                        
                    case 75: // Стрелка влево
                    case 'a':
                    case 'A':
                        if (cursor_col > 0) cursor_col--;
                        break;
                        
                    case 77: // Стрелка вправо
                    case 'd':
                    case 'D':
                        if (cursor_col < size - 1) cursor_col++;
                        break;
                        
                    case 13: // Enter
                    case 32: // Пробел
                        if (player_board[cursor_row][cursor_col] == '*') {
                            if (real_board[cursor_row][cursor_col] == '#') {
                                game_over = 1;
                                player_board[cursor_row][cursor_col] = 'X';
                            } else {
                                player_board[cursor_row][cursor_col] = real_board[cursor_row][cursor_col];
                                opened_cells++;
                                
                                if (opened_cells == safe_cells_to_open) {
                                    game_over = 1;
                                }
                            }
                        }
                        break;

                    case 'p':
                        game_paused = !game_paused;
                        break;
                        
                    case 27: // Esc
                        game_over = 1;
                        break;
                }
            }
        } else {
            // Обработка ввода на паузе
            if (_kbhit()) {
                int key = _getch();
                if (key == 'p' || key == 'P' || key == 27) {
                    game_paused = 0;
                }
            }
        }
        
        Sleep(200); // Небольшая задержка для плавности
    }
    
    // Останавливаем таймер
    timer_running = 0;
    WaitForSingleObject(timer_thread, INFINITE);
    CloseHandle(timer_thread);
    
    // Отображаем конечный экран
    clear_screen();
    
    if (opened_cells == safe_cells_to_open) {
        printf("=== ПОБЕДА! ===\n\n");
        printf("Вы открыли все безопасные клетки!\n");
    } else {
        printf("=== ПРОИГРЫШ ===\n\n");
        printf("Вы наткнулись на мину!\n");
    }
    
    printf("\nУровень: %s\n", settings.name);
    printf("Время: %02d:%02d\n", seconds_passed / 60, seconds_passed % 60);
    printf("Открыто клеток: %d/%d\n\n", opened_cells, safe_cells_to_open);
    
    // Показываем реальное поле
    printf("Реальное поле:\n  ");
    for (int idx = 0; idx < size; idx++) printf("%2d ", idx);
    printf("\n");
    
    for (int i = 0; i < size; i++) {
        printf("%2d ", i);
        for (int j = 0; j < size; j++) {
            if (real_board[i][j] == '#') {
                printf(" # ");
            } else {
                printf(" %c ", real_board[i][j]);
            }
        }
        printf("\n");
    }
    
    printf("\nНажмите любую клавишу для возврата в меню...");
    _getch();
    
    // Освобождаем память
    for (int i = 0; i < size; i++) {
        free(real_board[i]);
        free(player_board[i]);
    }
    free(real_board);
    free(player_board);
}

// Главная функция
int main() {
    SetConsoleOutputCP(CP_UTF8);
    
    int running = 1;
    
    while (running) {
        display_menu();
        
        int key = _getch();
        
        // Если это стрелка, нужно считать второй код
        if (key == 0 || key == 224) {
            key = _getch();
            
            switch(key) {
                case 72: // Стрелка вверх
                    current_menu_item--;
                    if (current_menu_item < 0) current_menu_item = menu_item_count - 1;
                    break;
                    
                case 80: // Стрелка вниз
                    current_menu_item++;
                    if (current_menu_item >= menu_item_count) current_menu_item = 0;
                    break;
            }
        } else {
            switch(key) {
                case 13: // Enter
                    switch(current_menu_item) {
                        case 0: // Начать игру
                            game_loop(get_settings_for_difficulty(difficulty_level));
                            break;
                            
                        case 1: // Уровень сложности
                            difficulty_level = (difficulty_level + 1) % 3;
                            break;
                            
                        case 2: // Таблица лидеров
                            display_leaders();
                            break;
                            
                        case 3: // Об игре
                            display_about();
                            break;
                            
                        case 4: // Выход
                            running = 0;
                            break;
                    }
                    break;
                    
                case '1': // Быстрые клавиши 1-5
                    current_menu_item = 0;
                    game_loop(get_settings_for_difficulty(difficulty_level));
                    break;
                    
                case '2':
                    current_menu_item = 1;
                    difficulty_level = (difficulty_level + 1) % 3;
                    break;
                    
                case '3':
                    current_menu_item = 2;
                    display_leaders();
                    break;
                    
                case '4':
                    current_menu_item = 3;
                    display_about();
                    break;
                    
                case '5':
                    current_menu_item = 4;
                    running = 0;
                    break;
                    
                case 27: // Esc
                    if (current_menu_item == 4) {
                        running = 0;
                    } else {
                        current_menu_item = 4;
                    }
                    break;
            }
        }
    }
    
    clear_screen();
    printf("Спасибо за игру! До свидания!\n");
    Sleep(1000);
    
    return 0;
}
