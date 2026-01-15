#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <ctype.h>

#define MAX_ESCORT_SHIPS 100
#define MAX_BATTLESHIP_TYPES 4
#define MAX_ESCORT_SHIP_TYPES 5
#define FILENAME "battlefield_conditions.txt"
#define FILENAME_SINK "sinking_details.txt"
#define FILENAME_HIT "hit_escort_ships.txt"

enum EscortShipType { EA, EB, EC, ED, EE };
enum BattleshipType { U, M, R, S };

struct EscortShip {
    int x;
    int y;
    enum EscortShipType type;
    int index;
    int min_velocity;
    int max_velocity;
    int min_angle;
    int max_angle;
    int hit;
};

struct Battleship {
    int x;
    int y;
    enum BattleshipType type;
    int max_velocity;
};

double calculateDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int isWithinAttackRange(struct Battleship battleship, struct EscortShip escort_ship) {
    double distance = calculateDistance(battleship.x, battleship.y, escort_ship.x, escort_ship.y);
    return distance <= 50;
}

void saveInitialConditions(struct Battleship battleship, struct EscortShip *escort_ships, int num_escort_ships) {
    FILE *fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    fprintf(fp, "Initial conditions of the battlefield:\n");
    fprintf(fp, "\nBattleship:\n");
    fprintf(fp, "Position: (%d, %d)\n", battleship.x, battleship.y);
    fprintf(fp, "Type: %d\n", battleship.type);
    fprintf(fp, "Max Velocity: %d\n", battleship.max_velocity);
    fprintf(fp, "\nEscort Ships:\n");
    for (int i = 0; i < num_escort_ships; i++) {
        fprintf(fp, "Escort Ship %d:\n", escort_ships[i].index);
        fprintf(fp, "Position: (%d, %d)\n", escort_ships[i].x, escort_ships[i].y);
        fprintf(fp, "Type: %d\n", escort_ships[i].type);
        fprintf(fp, "Max Velocity: %d\n", escort_ships[i].max_velocity);
        fprintf(fp, "Min Velocity: %d\n", escort_ships[i].min_velocity);
        fprintf(fp, "Max Angle: %d\n", escort_ships[i].max_angle);
        fprintf(fp, "Min Angle: %d\n", escort_ships[i].min_angle);
        fprintf(fp, "Impact Power: ");
        switch (escort_ships[i].type) {
            case EA:
                fprintf(fp, "%.2f\n", 0.08);
                break;
            case EB:
                fprintf(fp, "%.2f\n", 0.06);
                break;
            case EC:
                fprintf(fp, "%.2f\n", 0.07);
                break;
            case ED:
                fprintf(fp, "%.2f\n", 0.05);
                break;
            case EE:
                fprintf(fp, "%.2f\n", 0.04);
                break;
        }
    }
    fclose(fp);
}

void initializeBattlefield(struct Battleship *battleship, struct EscortShip **escort_ships, int *num_escort_ships, int *canvas_size) {
    srand(time(NULL));
    char input[20];
    do {
        printf("Enter the size of the naval battlefield (canvas): ");
        scanf("%19s", input);
        if (!isdigit(input[0])) {
            printf("Invalid input! Please enter a numerical value.\n");
        } else {
            *canvas_size = atoi(input);
            break;
        }
    } while (1);

    *escort_ships = (struct EscortShip *)malloc(*num_escort_ships * sizeof(struct EscortShip));
    if (*escort_ships == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    battleship->x = rand() % *canvas_size;
    battleship->y = rand() % *canvas_size;
    battleship->type = rand() % MAX_BATTLESHIP_TYPES;
    battleship->max_velocity = rand() % 101 + 100;

    do {
        printf("Enter the number of escort ships: ");
        scanf("%19s", input);
        if (!isdigit(input[0])) {
            printf("Invalid input! Please enter a numerical value.\n");
        } else {
            *num_escort_ships = atoi(input);
            break;
        }
    } while (1);

    for (int i = 0; i < *num_escort_ships; i++) {
        (*escort_ships)[i].x = rand() % *canvas_size;
        (*escort_ships)[i].y = rand() % *canvas_size;
        (*escort_ships)[i].type = rand() % MAX_ESCORT_SHIP_TYPES;
        (*escort_ships)[i].max_velocity = rand() % 51 + 50;
        (*escort_ships)[i].min_velocity = 0;
        (*escort_ships)[i].max_angle = rand() % 51 + 20;
        (*escort_ships)[i].min_angle = 0;
        (*escort_ships)[i].index = i + 1;
        (*escort_ships)[i].hit = 0;
    }
}

int main() {
    struct Battleship battleship;
    struct EscortShip *escort_ships;
    int num_escort_ships, canvas_size;

    initializeBattlefield(&battleship, &escort_ships, &num_escort_ships, &canvas_size);
    saveInitialConditions(battleship, escort_ships, num_escort_ships);

  int sinking_ship_index = -1;
    int hits = 0;
    double time_to_hit[MAX_ESCORT_SHIPS] = {0};
    double cumulative_impact = 0; // Track cumulative impact on the battleship

    for (int i = 0; i < num_escort_ships; i++) {
        if (isWithinAttackRange(battleship, escort_ships[i])) {
            escort_ships[i].hit = 1;
            sinking_ship_index = i;
            hits++;

            // Calculate time to hit
            double distance = calculateDistance(battleship.x, battleship.y, escort_ships[i].x, escort_ships[i].y
                    );
            time_to_hit[i] = distance / 50.0; // Assuming the speed of the battleship's shell is 50 units per time step

            // Update cumulative impact
            switch (escort_ships[i].type) {
                case EA:
                    cumulative_impact += 0.08; // Impact power for EA
                    break;
                case EB:
                    cumulative_impact += 0.06; // Impact power for EB
                    break;
                case EC:
                    cumulative_impact += 0.07; // Impact power for EC
                    break;
                case ED:
                    cumulative_impact += 0.05; // Impact power for ED
                    break;
                case EE:
                    cumulative_impact += 0.04; // Impact power for EE
                    break;
            }
        }
    }

    FILE *fp_sink = fopen(FILENAME_SINK, "w");
    if (fp_sink == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    if (sinking_ship_index != -1) {
        printf("Battleship B is going to sink. Escort ship index responsible: %d\n", sinking_ship_index + 1);
        fprintf(fp_sink, "Index of the escort ship that sank battleship B: %d\n", sinking_ship_index + 1);
        fprintf(fp_sink, "Cumulative Impact on Battleship B: %lf\n", cumulative_impact); // Adding cumulative impact to the sinking details
    } else {
        printf("Battleship B is not going to sink in this scenario.\n");
        fprintf(fp_sink, "Battleship B is not going to sink in this scenario.\n");
        fprintf(fp_sink, "Cumulative Impact on Battleship B: %lf\n", cumulative_impact); // Adding cumulative impact when battleship does not sink
    }
    fclose(fp_sink);

    double time_to_end = 0;
    for (int i = 0; i < num_escort_ships; i++) {
        if (escort_ships[i].hit == 1 && time_to_hit[i] > time_to_end) {
            time_to_end = time_to_hit[i];
        }
    }

    printf("Number of escort ships hit by battleship B: %d\n", hits);
    printf("Time to end the battle: %lf\n", time_to_end);

    FILE *fp_hit = fopen(FILENAME_HIT, "w");
    if (fp_hit == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fprintf(fp_hit, "Details of escort ships hit by battleship B:\n");
    fprintf(fp_hit, "Index\tTime to Hit\n");
    for (int i = 0; i < num_escort_ships; i++) {
        if (escort_ships[i].hit == 1) {
            fprintf(fp_hit, "%d\t%lf\n", escort_ships[i].index, time_to_hit[i]);
        }
    }
    fclose(fp_hit);

    FILE *fp_final = fopen(FILENAME, "a");
    if (fp_final == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    fprintf(fp_final, "\nFinal conditions of the battlefield:\n");
    fprintf(fp_final, "Number of escort ships hit by battleship B: %d\n", hits);
    fprintf(fp_final, "Time to end the battle: %lf\n", time_to_end);
    fprintf(fp_final, "Cumulative Impact on Battleship B: %lf\n", cumulative_impact); // Adding cumulative impact to final conditions

    fclose(fp_final);

    return 0;
}

   


