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
    int hit; // Flag to indicate if the ship is hit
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
    return distance <= 50; // Assuming the attack range radius is 50 units
}

void saveInitialConditions(struct Battleship battleship, struct EscortShip escort_ships[], int num_escort_ships) {
    FILE *fp = fopen(FILENAME, "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    fprintf(fp, "Initial conditions of the battlefield:\n");
    // Battleship details
    fprintf(fp, "\nBattleship:\n");
    fprintf(fp, "Position: (%d, %d)\n", battleship.x, battleship.y);
    fprintf(fp, "Type: %d\n", battleship.type);
    fprintf(fp, "Max Velocity: %d\n", battleship.max_velocity);
    // Escort ships details
    fprintf(fp, "\nEscort Ships:\n");
    for (int i = 0; i < num_escort_ships; i++) {
        fprintf(fp, "Escort Ship %d:\n", escort_ships[i].index);
        fprintf(fp, "Position: (%d, %d)\n", escort_ships[i].x, escort_ships[i].y);
        fprintf(fp, "Type: %d\n", escort_ships[i].type);
        fprintf(fp, "Max Velocity: %d\n", escort_ships[i].max_velocity);
        fprintf(fp, "Min Velocity: %d\n", escort_ships[i].min_velocity);
        fprintf(fp, "Max Angle: %d\n", escort_ships[i].max_angle);
        fprintf(fp, "Min Angle: %d\n", escort_ships[i].min_angle);
    }
    fclose(fp);
}

void initializeBattlefield(struct Battleship *battleship, struct EscortShip **escort_ships, int *num_escort_ships, int canvas_size) {
    srand(time(NULL));
    do {
        printf("Enter the number of escort ships: ");
        if (scanf("%d", num_escort_ships) != 1 || *num_escort_ships <= 0 || *num_escort_ships > MAX_ESCORT_SHIPS) {
            printf("Invalid input! Please enter a numerical value between 1 and %d.\n", MAX_ESCORT_SHIPS);
            while (getchar() != '\n'); // Clear input buffer
        }
    } while (*num_escort_ships <= 0 || *num_escort_ships > MAX_ESCORT_SHIPS);
    *escort_ships = (struct EscortShip*)malloc(*num_escort_ships * sizeof(struct EscortShip));
    if (*escort_ships == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    for (int i = 0; i < *num_escort_ships; i++) {
        (*escort_ships)[i].x = rand() % canvas_size;
        (*escort_ships)[i].y = rand() % canvas_size;
        (*escort_ships)[i].type = rand() % MAX_ESCORT_SHIP_TYPES;
        (*escort_ships)[i].max_velocity = rand() % 51 + 50; // Random value between 50 and 100
        (*escort_ships)[i].min_velocity = 0;
        (*escort_ships)[i].max_angle = rand() % 51 + 20; // Random value between 20 and 70
        (*escort_ships)[i].min_angle = 0;
        (*escort_ships)[i].index = i + 1;
        (*escort_ships)[i].hit = 0; // Initialize hit flag to 0
    }
    battleship->x = rand() % canvas_size;
    battleship->y = rand() % canvas_size;
    battleship->type = rand() % MAX_BATTLESHIP_TYPES;
    battleship->max_velocity = rand() % 101 + 100; // Random value between 100 and 200
}

void generateBattleshipPath(int path[], int k, int canvas_size) {
    srand(time(NULL));
    for (int i = 0; i < k; i++) {
        path[i] = rand() % canvas_size;
    }
}

void simulateBattleshipPath(struct Battleship battleship, struct EscortShip escort_ships[], int num_escort_ships, int path[], int k) {
    double impact_powers[MAX_ESCORT_SHIP_TYPES] = {0.08, 0.06, 0.07, 0.05, 0.04}; // Impact powers for each escort ship type
    for (int i = 0; i < 9 && i < k; i++) {
        battleship.x = path[i];
        // Simulate battle as in Part 1-A
        int sinking_ship_index = -1;
        int hits = 0;
        double time_to_hit[MAX_ESCORT_SHIPS] = {0};
        for (int j = 0; j < num_escort_ships; j++) {
            if (isWithinAttackRange(battleship, escort_ships[j])) {
                double impact = impact_powers[escort_ships[j].type]; // Impact power of the current escort ship
                double impact_percentage = impact * 100; // Converting impact power to percentage
                if (rand() % 100 < impact_percentage) { // Check if the attack hits based on the impact percentage
                    escort_ships[j].hit = 1;
                    sinking_ship_index = j;
                    hits++;
                    // Calculate time to hit
                    double distance = calculateDistance(battleship.x, battleship.y, escort_ships[j].x, escort_ships[j].y);
                    time_to_hit[j] = distance / 50.0; // Assuming the speed of the battleship's shell is 50 units per time step
}
}
}

    // Create a filename for the simulation result
    char filename[50];
    sprintf(filename, "simulation_results_%d.txt", i);
    
    // Open the file for writing
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    // Write initial conditions to the file
    fprintf(fp, "Initial conditions of the battlefield:\n");
    fprintf(fp, "\nBattleship:\n");
    fprintf(fp, "Position: (%d, %d)\n", battleship.x, battleship.y);
    fprintf(fp, "Type: %d\n", battleship.type);
    fprintf(fp, "Max Velocity: %d\n", battleship.max_velocity);
    fprintf(fp, "\nEscort Ships:\n");
    for (int j = 0; j < num_escort_ships; j++) {
        fprintf(fp, "Escort Ship %d:\n", escort_ships[j].index);
        fprintf(fp, "Position: (%d, %d)\n", escort_ships[j].x, escort_ships[j].y);
        fprintf(fp, "Type: %d\n", escort_ships[j].type);
        fprintf(fp, "Max Velocity: %d\n", escort_ships[j].max_velocity);
        fprintf(fp, "Min Velocity: %d\n", escort_ships[j].min_velocity);
        fprintf(fp, "Max Angle: %d\n", escort_ships[j].max_angle);
        fprintf(fp, "Min Angle: %d\n", escort_ships[j].min_angle);
        fprintf(fp, "Hit: %s\n", escort_ships[j].hit ? "Yes" : "No");
    }

    // Save sinking details to a separate file
    FILE *fs = fopen(FILENAME_SINK, "a");
    if (fs == NULL) {
        printf("Error opening sinking details file.\n");
        exit(1);
    }
    if (sinking_ship_index != -1) {
        fprintf(fs, "Battleship B is going to sink. Escort ship index responsible: %d\n", sinking_ship_index + 1);
    }
    fclose(fs);

    // Calculate time to end and cumulative impact
    double time_to_end = 0;
    double cumulative_impact = 0;
    for (int j = 0; j < num_escort_ships; j++) {
        if (escort_ships[j].hit == 1 && time_to_hit[j] > time_to_end) {
            time_to_end = time_to_hit[j];
        }
        if (escort_ships[j].hit == 1) {
            cumulative_impact += impact_powers[escort_ships[j].type];
        }
    }

    // Write simulation results to the file
    fprintf(fp, "Number of escort ships hit by battleship B: %d\n", hits);
    fprintf(fp, "Time to end the battle: %lf\n", time_to_end);
    fprintf(fp, "Cumulative impact on the battleship: %lf\n", cumulative_impact);
    fprintf(fp, "Details of escort ships hit by battleship B:\n");
    fprintf(fp, "Index\tTime to Hit\n");
    for (int j = 0; j < num_escort_ships; j++) {
        if (escort_ships[j].hit == 1) {
            fprintf(fp, "%d\t%lf\n", escort_ships[j].index, time_to_hit[j]);
        }
    }

    // Close the file
    fclose(fp);
}
}

int main() {
struct Battleship battleship;
struct EscortShip *escort_ships;
int num_escort_ships, canvas_size, k;
// Get user input for canvas size
printf("Enter the size of the naval battlefield (canvas): ");
do {
    if (scanf("%d", &canvas_size) != 1 || canvas_size <= 0) {
        printf("Invalid input! Please enter a positive numerical value.\n");
        while (getchar() != '\n'); // Clear input buffer
    }
} while (canvas_size <= 0);

// Get user input for the number of points in battleship's path
printf("Enter the number of points in battleship's path: ");
do {
    if (scanf("%d", &k) != 1 || k <= 0) {
        printf("Invalid input! Please enter a positive numerical value.\n");
        while (getchar() != '\n'); // Clear input buffer
    }
} while (k <= 0);

// Allocate memory for escort_ships array
escort_ships = (struct EscortShip*)malloc(MAX_ESCORT_SHIPS * sizeof(struct EscortShip));
if (escort_ships == NULL) {
    printf("Memory allocation failed.\n");
    exit(1);
}

// Generate battleship's path
int path[k];
generateBattleshipPath(path, k, canvas_size);

// Initialize battlefield and save initial conditions
initializeBattlefield(&battleship, &escort_ships, &num_escort_ships, canvas_size);
saveInitialConditions(battleship, escort_ships, num_escort_ships);

// Simulate battleship's path and save results
simulateBattleshipPath(battleship, escort_ships, num_escort_ships, path, k);

// Free dynamically allocated memory
free(escort_ships);

return 0;
}



