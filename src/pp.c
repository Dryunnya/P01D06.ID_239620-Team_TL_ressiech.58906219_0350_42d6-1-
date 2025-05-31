#include <stdio.h>

void draw_field(int width, int height);

int main() {
    int width = 80;
    int height = 25;
    draw_field(width, height);
    return 0; 
}

void draw_field(int width, int height) {
    int padding_x = 15; 

    for (int row = 0; row < height; row++) {
        for (int j = 0; j < padding_x; j++) {
            printf(" ");
        }

        if (row == 0 || row == height - 1) {
            for (int k = 0; k < width; k++) {
                printf("-");
            }
        } else {
            printf("|");
            for (int k = 0; k < width - 2; k++) {
                printf(" ");
            }
            printf("|");
        }
        printf("\n");
    }
}