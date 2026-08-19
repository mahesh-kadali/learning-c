#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4

const char *PLAYER_NAMES[NUM_PLAYERS] = {
    "Mahesh",
    "Neeraj",
    "Manish",
    "Prasad"
};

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
    
    int positions[NUM_PLAYERS] = {0};
    int turn = 0;
    int game_over = 0;

    printf("=== SNAKE & LADDER ===\n\n");

    while (!game_over) {
        printf("%s's turn. Press Enter to roll...", PLAYER_NAMES[turn]);
        getchar();

        int roll = roll_dice();
        printf("Rolled a %d!\n", roll);

        if (positions[turn] + roll <= 30) {
            positions[turn] += roll;
        }
        
        positions[turn] = check_board(positions[turn]);
        printf("%s is now at position %d\n\n", PLAYER_NAMES[turn], positions[turn]);

        if (positions[turn] == 30) {
            printf("🎉 %s WINS THE GAME! 🎉\n", PLAYER_NAMES[turn]);
            game_over = 1;
            break;
        }

        turn = (turn + 1) % NUM_PLAYERS;
    }

    return 0;
}
