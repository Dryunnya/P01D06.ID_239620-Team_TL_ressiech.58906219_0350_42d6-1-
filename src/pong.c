#include <stdio.h>
#include <stdlib.h>

void init_game();
void draw();
char input();
int winner(int left, int right);
void update_ball();

// Параметры игры
int width = 80;
int height = 25;
int paddle_size = 3;

int left_paddle_y, right_paddle_y;
int ball_x, ball_y;
int ball_dx = 1;  // направление мяча по X
int ball_dy = 1;  // направление мяча по Y

int left_score = 0;
int right_score = 0;
int win_score = 21;  // число очков для победы

int main() {
    init_game();
    draw();  // первая отрисовка поля при запуске

    while (1) {
        int valid_input = input();

        if (valid_input) {
            draw();

            int game_winner = winner(left_score, right_score);
            if (game_winner != 0) {
                if (game_winner == 1)
                    printf("Левый победил!\n");
                else
                    printf("Правый победил!\n");
                break;
            }

            update_ball();
        }
    }
    return 0;
}

// Инициализация игры
void init_game() {
    left_paddle_y = height / 2 - paddle_size / 2;
    right_paddle_y = height / 2 - paddle_size / 2;
    ball_x = width / 2;
    ball_y = height / 2;
}

// Отрисовка поля
void draw() {
    printf("\033[H\033[J");  // Очистка экрана
    // int c = getchar();
    // printf((c = getchar()) != EOF);
    printf("                              |Левый: %d||Правый: %d|\n", left_score, right_score);
    int winner_player = winner(left_score, right_score);
    if (winner_player != 0) {
        if (winner_player == 1)
            printf("                                  Левый победил!\n");
        else
            printf("                                  Правый победил!\n");
        exit(0);
    }
    for (int row = 0; row < height; row++) {
        if (row == 0 || row == height - 1) {
            for (int i = 0; i < width; i++) printf("-");
            printf("\n");
        } else {
            printf("|");
            for (int col = 1; col < width - 1; col++) {
                int x = col;
                int y = row;
                if (x == ball_x && y == ball_y) {
                    printf("o");
                } else if (x == 2 && y >= left_paddle_y && y < left_paddle_y + paddle_size) {
                    printf("|");
                } else if (x == width - 3 && y >= right_paddle_y && y < right_paddle_y + paddle_size) {
                    printf("|");
                } else {
                    printf(" ");
                }
            }
            printf("|\n");
        }
    }
}

// Обработка ввода
char input() {
    printf("Введите команду (a/z для левой, k/m для правой, q для выхода): ");
    char c = getchar();

    while (getchar() != '\n');

    switch (c) {
        case 'a':
        case 'A':
            if (left_paddle_y > 1) {
                left_paddle_y--;
            }
            return 1;  // корректный ввод
        case 'z':
        case 'Z':
            if (left_paddle_y < height - paddle_size - 1) {
                left_paddle_y++;
            }
            return 1;
        case 'k':
        case 'K':
            if (right_paddle_y > 1) {
                right_paddle_y--;
            }
            return 1;
        case 'm':
        case 'M':
            if (right_paddle_y < height - paddle_size - 1) {
                right_paddle_y++;
            }
            return 1;
        case 'q':
        case 'Q':
            exit(0);
        case ' ':
            return 1;  // пробел — корректный, просто ничего не делаем
        default:
            // Неправильный ввод
            return 0;
    }
}

// Проверка победителя (возвращает 0 — нет победителя, 1 — левый, 2 — правый)
int winner(int left, int right) {
    if (left >= win_score) return 1;
    if (right >= win_score) return 2;
    return 0;
}

// Обновление позиции мяча
void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Столкновение со стенами по вертикали
    if (ball_y <= 1 || ball_y >= height - 2) {
        ball_dy = -ball_dy;
    }

    // Столкновение с левой ракеткой
    if (ball_x == 3) {
        if (ball_y >= left_paddle_y && ball_y < left_paddle_y + paddle_size) {
            ball_dx = 1;
        } else {
            // Правый игрок набирает очко
            right_score++;
            init_game();
        }
    }
    // Столкновение с правой ракеткой
    if (ball_x == width - 4) {
        if (ball_y >= right_paddle_y && ball_y < right_paddle_y + paddle_size) {
            ball_dx = -1;
        } else {
            // Левый игрок набирает очко
            left_score++;
            init_game();
        }
    }

    // Мяч вышел за границы
    if (ball_x <= 0 || ball_x >= width - 1) {
        init_game();
    }
}
