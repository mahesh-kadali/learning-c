#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_dice() {
    return (rand() % 6) + 1;
}

int check_board(int pos) {
    // Ladders (Jump forward)
    if (pos == 3)  return 22;
    if (pos == 5)  return 8;
    if (pos == 11) return 26;
    if (pos == 20) return 29;
    
    // Snakes (Slide backward)
    if (pos == 17) return 4;
    if (pos == 19) return 7;
    if (pos == 21) return 9;
    if (pos == 27) return 1;
    
    return pos;
}

int main(void) {
    srand(time(NULL));
    int p1 = 0, p2 = 0;
    int turn = 1;

    printf("=== SNAKES & LADDERS ===\n\n");

    while (p1 < 30 && p2 < 30) {
        printf("Player %d's turn. Press Enter to roll...", turn);
        getchar();

        int roll = roll_dice();
        printf("Rolled a %d!\n", roll);

        if (turn == 1) {
            if (p1 + roll <= 30) p1 += roll;
            p1 = check_board(p1);
            printf("Mahesh is now at position %d\n\n", p1);
            if (p1 == 30) { printf("Mahesh WINS!\n"); break; }
            turn = 2;
        } else {
            if (p2 + roll <= 30) p2 += roll;
            p2 = check_board(p2);
            printf("Neeraj is now at position %d\n\n", p2);
            if (p2 == 30) { printf("Neeraj WINS!\n"); break; }
            turn = 1;
        }
    }
    return 0;
}
