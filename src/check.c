#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_SIZE 4

int winner(int left, int right);

// Позиции ракеток и мяча
int left_paddle_y, right_paddle_y;
int ball_x, ball_y;
int ball_dx = 1; // направление мяча по X
int ball_dy = 1; // направление мяча по Y

int left_score = 0;
int right_score = 0;

int winCheck = 0;  // Флаг для конца игры

void init_game() {
    left_paddle_y = HEIGHT / 2 - PADDLE_SIZE / 2;
    right_paddle_y = HEIGHT / 2 - PADDLE_SIZE / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
}

// Отрисовка поля
void draw() {
    printf("\033[H\033[J"); // Очистка экрана
    printf("                              |Левый: %d||Правый: %d|\n", left_score, right_score);
     if (winCheck == 1) {  // Проверочка на отрисовку победы
        printf("Левый победил!");
        exit(0);
    }
    if (winCheck == 2) {  // Проверочка на отрисовку победы
        printf("Правый победил!");
        exit(0);
    }
    for (int row = 0; row < HEIGHT; row++) {
        if (row == 0 || row == HEIGHT - 1) {
            // Верхняя и нижняя граница
            for (int i = 0; i < WIDTH; i++) printf("-");
            printf("\n");
        } else {
            printf("|");
            for (int col = 1; col < WIDTH - 1; col++) {
                int x = col;
                int y = row;
                // Мяч
                if (x == ball_x && y == ball_y) {
                    printf("o");
                }
                // Левая ракетка
                else if (x == 2 && y >= left_paddle_y && y < left_paddle_y + PADDLE_SIZE) {
                    printf("|");
                }
                // Правая ракетка
                else if (x == WIDTH - 3 && y >= right_paddle_y && y < right_paddle_y + PADDLE_SIZE) {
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
void input() {
    printf("Введите команду (a/z для левой, k/m для правой, q для выхода): ");
    char c = getchar();

    if (c == 'a' && left_paddle_y > 1) left_paddle_y--;
    if (c == 'z' && left_paddle_y < HEIGHT - PADDLE_SIZE - 1) left_paddle_y++;
    if (c == 'k' && right_paddle_y > 1) right_paddle_y--;
    if (c == 'm' && right_paddle_y < HEIGHT - PADDLE_SIZE - 1) right_paddle_y++;
    if (c == 'q') exit(0);

    // Очистка буфера ввода
    while (getchar() != '\n');
}

// Обновление позиции мяча
void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Столкновение со стенами по вертикали
    if (ball_y <= 1 || ball_y >= HEIGHT - 2) {
        ball_dy = -ball_dy;
    }

 // Столкновение с ракетками
    if (ball_x == 3) { // около левой ракетки
        if (ball_y >= left_paddle_y && ball_y < left_paddle_y + PADDLE_SIZE) {
            ball_dx = 1;
        } else {
            // Правый игрок набирает очко
            right_score++;
            init_game(); // сброс
            winner(left_score, right_score);
        }
    }
    if (ball_x == WIDTH - 4) { // около правой ракетки
        if (ball_y >= right_paddle_y && ball_y < right_paddle_y + PADDLE_SIZE) {
            ball_dx = -1;
        } else {
            // Левый игрок набирает очко
            left_score++;
            init_game(); // сброс
            winner(left_score, right_score);
        }
    }

    // Мяч вышел за границы (можно сбросить)
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        init_game(); // сброс
    }
}
int winner(int left, int right) {  // Проверочка на победу
    if (left == 2) {
        winCheck = 1;
    }
    if (right ==2) {
        winCheck = 2;
    }
    return 0;
} 

int main() {
    init_game();

    while (1) {
        draw();
        input();
        update_ball();
    }
    return 0;
}