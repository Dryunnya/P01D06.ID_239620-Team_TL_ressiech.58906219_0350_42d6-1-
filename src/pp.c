#include <stdio.h>

int draw_field(int width, int height, int padding_x, int ball_x, int ball_y, int racket1_pos, int racket2_pos);

int main() {
    int width = 80;
    int height = 25;
    int padding_x = 15; 

    int ball_x = padding_x + width / 2.0;
    int ball_y = height / 2.0;

    int racket1_pos = height / 2.0 - 2; // позиция ракетки 1 (слева)
    int racket2_pos = height / 2.0 - 2; // позиция ракетки 2 (справа)

    draw_field(width, height, padding_x, ball_x, ball_y, racket1_pos, racket2_pos);

    return 0;
}

int draw_field(int width, int height, int padding_x, int ball_x, int ball_y, int racket1_pos, int racket2_pos) {
    for (int row = 0; row < height; row++) {
        // Отступ слева
        for (int j = 0; j < padding_x; j++) {
            printf(" ");
        }

        // Верхняя и нижняя граница
        if (row == 0 || row == height - 1) {
            for (int k = 0; k < width; k++) {
                printf("-");
            }
        } else {
            printf("|");
            for (int k = 0; k < width - 2; k++) {
                int current_x = k + padding_x;

                // отрисовка мяча
                if (current_x == ball_x && row == ball_y) {
                    printf("o");
                }
                // отрисовка ракеток
                else if (current_x == padding_x + 3 && row >= racket1_pos && row < racket1_pos + 4) {
                    printf("|");
                }
                else if (current_x == padding_x + width - 5 && row >= racket2_pos && row < racket2_pos + 4) {
                    printf("|");
                }
                else {
                    printf(" ");
                }
            }
            printf("|");
        }
        printf("\n");
    }
    return 0;
}

int zone(int width, int height, int step)
{

    return 0;

}


int draw_racket(int width, int height, int padding_x, int racket_pos) {
    int racket_x = 1; // Racket's x position (fixed on the left)
    int racket_length = 4;

    // Calculate racket position within the field boundaries


    return 0;
}

