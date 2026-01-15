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
    int vertical_angle; // Vertical angle of the gun
    int gamma; // Gamma value for battleship
};

double calculateDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int isWithinAttackRange(struct Battleship battleship, struct EscortShip escort_ship) {
    double distance = calculateDistance(battleship.x, battleship.y, escort_ship.x, escort_ship.y);
    return distance <= 50; // Assuming the attack range radius is 50 units
}

void saveInitialConditions(struct Battleship battleship, struct EscortShip escort_ships[], int num_escort_ships) {
     FILE *fp = fopen("battlefield_conditions.txt", "w");

    if (fp == NULL) {

        printf("Error opening file.\n");

        exit(1);

    }

    fprintf(fp, "Initial conditions of the battlefield:\n");

    fprintf(fp, "\nBattleship:\n");

    fprintf(fp, "Position: (%d, %d)\n", battleship.x, battleship.y);

    fprintf(fp, "Type: %d\n", battleship.type);

    fprintf(fp, "Max Velocity: %d\n", battleship.max_velocity);

    fprintf(fp, "Vertical Angle: %d\n", battleship.vertical_angle);

    fprintf(fp, "Gamma: %d\n", battleship.gamma);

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


int initializeBattlefield(struct Battleship *battleship, struct EscortShip escort_ships[], int *num_escort_ships, int canvas_size) {
    srand(time(NULL));

    char input[10];

    printf("Enter the number of escort ships: ");

    fgets(input, 10, stdin);

    if (!isdigit(input[0])) {

        return 0; // Return 0 to indicate invalid input

    }

    *num_escort_ships = atoi(input);

    for (int i = 0; i < *num_escort_ships; i++) {

        escort_ships[i].x = rand() % canvas_size;

        escort_ships[i].y = rand() % canvas_size;

        escort_ships[i].type = rand() % MAX_ESCORT_SHIP_TYPES;

        escort_ships[i].max_velocity = rand() % 51 + 50; // Random value between 50 and 100

        escort_ships[i].min_velocity = 0;

        escort_ships[i].max_angle = rand() % 51 + 20; // Random value between 20 and 70

        escort_ships[i].min_angle = 0;

        escort_ships[i].index = i + 1;

        escort_ships[i].hit = 0; // Initialize hit flag to 0

    }

    battleship->x = rand() % canvas_size;

    battleship->y = rand() % canvas_size;

    battleship->type = rand() % MAX_BATTLESHIP_TYPES;

    battleship->max_velocity = rand() % 101 + 100; // Random value between 100 and 200

    battleship->vertical_angle = rand() % 31; // Random value between 0 and 30

    return 1; // Return 1 to indicate successful initialization

}


void generateBattleshipPath(int path[], int k, int canvas_size) {
        srand(time(NULL));

    for (int i = 0; i < k; i++) {

        path[i] = rand() % canvas_size;

    }

}



void simulateBattleshipPath(struct Battleship battleship, struct EscortShip escort_ships[], int num_escort_ships, int path[], int k, int jammed_iteration) {
    int sinking_ship_index = -1;

    int hits = 0;

    double time_to_hit[MAX_ESCORT_SHIPS] = {0};

    for (int i = 0; i < 9 && i < k; i++) {

        if (i == jammed_iteration) {

            battleship.vertical_angle = rand() % 31 - 90; // Restricting to a specific vertical angle range

        }

        battleship.x = path[i];

        for (int j = 0; j < num_escort_ships; j++) {

            if (isWithinAttackRange(battleship, escort_ships[j])) {

                escort_ships[j].hit = 1;

                sinking_ship_index = j;

                hits++;

                double distance = calculateDistance(battleship.x, battleship.y, escort_ships[j].x, escort_ships[j].y);

                time_to_hit[j] = distance / 50.0; // Assuming the speed of the battleship's shell is 50 units per time step

            }

        }

        char filename[50];

        sprintf(filename, "simulation_results_%d.txt", i);

        FILE *fp = fopen(filename, "w");

        if (fp == NULL) {

            printf("Error opening file.\n");

            exit(1);

        }

        fprintf(fp, "Initial conditions of the battlefield:\n");

        fprintf(fp, "\nBattleship:\n");

        fprintf(fp, "Position: (%d, %d)\n", battleship.x, battleship.y);

        fprintf(fp, "Type: %d\n", battleship.type);

        fprintf(fp, "Max Velocity: %d\n", battleship.max_velocity);

        fprintf(fp, "Vertical Angle : %d\n", battleship.vertical_angle);

        fprintf(fp, "Gamma: %d\n", battleship.gamma);

        fprintf(fp, "\nEscort Ships:\n");

        for (int j = 0; j < num_escort_ships; j++) {

            fprintf(fp, "Escort Ship %d:\n", escort_ships[j].index);

            fprintf(fp, "Position: (%d, %d)\n", escort_ships[j].x, escort_ships[j].y);

            fprintf(fp, "Type: %d\n", escort_ships[j].type);

            fprintf(fp, "Max Velocity: %d\n", escort_ships[j].max_velocity);

            fprintf(fp, "Min Velocity: %d\n", escort_ships[j].min_velocity);

            fprintf(fp, "Max Angle: %d\n", escort_ships[j].max_angle);

            fprintf(fp, "Min Angle: %d\n", escort_ships[j].min_angle);

            fprintf(fp, "Hit: %d\n", escort_ships[j].hit);

            fprintf(fp, "Time to Hit: %.2f\n", time_to_hit[j]);

        }

        fclose(fp);



        // Save details of sinking ships

        if (sinking_ship_index != -1) {

            FILE *sink_fp = fopen(FILENAME_SINK, "a");

            if (sink_fp == NULL) {

                printf("Error opening sinking details file.\n");

                exit(1);

            }

            fprintf(sink_fp, "Iteration %d: Escort Ship %d sunk.\n", i, escort_ships[sinking_ship_index].index);

            fclose(sink_fp);

        }



        // Save details of hits

        if (hits > 0) {

            FILE *hit_fp = fopen(FILENAME_HIT, "a");

            if (hit_fp == NULL) {

                printf("Error opening hit details file.\n");

                exit(1);

            }

            for (int j = 0; j < num_escort_ships; j++) {

                if (escort_ships[j].hit) {

                    fprintf(hit_fp, "Iteration %d: Battleship hit Escort Ship %d.\n", i, escort_ships[j].index);

                }

            }

            fclose(hit_fp);

        }

    }



    printf("\nSimulation complete.\n");

}


void showSimulationStatistics() {
    FILE *fp;

    char ch;



    // Open and display contents of FILENAME

    printf("\nContents of %s:\n", FILENAME);

    fp = fopen(FILENAME, "r");

    if (fp == NULL) {

        printf("Error opening file %s.\n", FILENAME);

        return;

    }

    while ((ch = fgetc(fp)) != EOF) {

        putchar(ch);

    }

    fclose(fp);



    // Open and display contents of FILENAME_SINK

    printf("\nContents of %s:\n", FILENAME_SINK);

    fp = fopen(FILENAME_SINK, "r");

    if (fp == NULL) {

        printf("Error opening file %s.\n", FILENAME_SINK);

        return;

    }

    while ((ch = fgetc(fp)) != EOF) {

        putchar(ch);

    }

    fclose(fp);



    // Open and display contents of FILENAME_HIT

    printf("\nContents of %s:\n", FILENAME_HIT);

    fp = fopen(FILENAME_HIT, "r");

    if (fp == NULL) {

        printf("Error opening file %s.\n", FILENAME_HIT);

        return;

    }

    while ((ch = fgetc(fp)) != EOF) {

        putchar(ch);

    }

    fclose(fp);

}


void viewInstructions() {
    printf("\nSimulation Instructions:\n");

    printf("---------------------------------------------------\n");

    printf("Welcome to the simulation!\n");

    printf("This simulation allows you to control a battleship and engage with escort ships.\n");

    printf("Instructions:\n");

    printf("1. Start Simulation: Begin the simulation and follow the prompts.\n");

    printf("2. View Instructions: Display these instructions.\n");

    printf("3. Simulation Statistics: View statistics from past simulations.\n");

    printf("4. Exit: Quit the simulator.\n");

    printf("\nControls:\n");

    printf("Use the menu options to navigate and control the simulation.\n");

    printf("Enter numerical choices to make selections.\n");

    printf("\nObjectives:\n");

    printf("Your objective is to engage and sink escort ships while avoiding damage to your battleship.\n");

    printf("Manage your resources effectively to achieve victory!\n");

    printf("---------------------------------------------------\n");

}


void setupBattleshipProperties(struct Battleship *battleship) {
        printf("Enter the notation used for the battleship type (U, M, R, S): ");

    char type;

    scanf(" %c", &type); // Note the space before %c to consume the newline character

    switch (type) {

        case 'U':

            battleship->type = U;

            break;

        case 'M':

            battleship->type = M;

            break;

        case 'R':

            battleship->type = R;

            break;

        case 'S':

            battleship->type = S;

            break;

        default:

            printf("Invalid battleship type.\n");

            // You can choose to handle the invalid input in any way you prefer,

            // such as prompting the user again or using a default value.

            break;

    }

    printf("Enter the gamma value for the battleship: ");

    scanf("%d", &battleship->gamma); // Assuming gamma is an integer value in the Battleship struct

}


void setupEscortShipSettings(struct EscortShip *escort_ship) {
    printf("Enter the notation used for the escort ship (EA, EB, EC, ED, EE): ");
    char type;
    scanf(" %c", &type); // Note the space before %c to consume the newline character
    switch (type) {
        case 'A':
            escort_ship->type = EA;
            break;
        case 'B':
            escort_ship->type = EB;
            break;
        case 'C':
            escort_ship->type = EC;
            break;
        case 'D':
            escort_ship->type = ED;
            break;
        case 'E':
            escort_ship->type = EE;
            break;
        default:
            printf("Invalid escort ship type.\n");
            // You can choose to handle the invalid input in any way you prefer,
            // such as prompting the user again or using a default value.
            break;
    }
    // You can prompt for and set other escort ship settings here as needed
}

void setupRandomSeed() {
    // Implementation remains unchanged
}

// Function to clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    struct Battleship battleship;
    struct EscortShip escort_ships[MAX_ESCORT_SHIPS];
    int num_escort_ships;
    int canvas_size = 1000; // Adjust canvas size as needed
    int path[9]; // Assuming the battleship moves for 9 iterations
    int option;
    int submenu_option;
    while (1) {
        printf("\nMain Menu Options\n");
        printf("1. Start Simulation\n");
        printf("2. View Instructions\n");
        printf("3. Simulation Statistics\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &option);
        clearInputBuffer(); // Clear input buffer after reading integer
        switch (option) {
            case 1:
                printf("\nStart Simulation Submenu\n");
                printf("1. Setup\n");
                printf("2. Show simulation\n");
                printf("3. Return to Main Menu\n");
                printf("Enter your choice: ");
                scanf("%d", &submenu_option);
                clearInputBuffer(); // Clear input buffer after reading integer
                switch (submenu_option) {
                    case 1:
                        if (initializeBattlefield(&battleship, escort_ships, &num_escort_ships, canvas_size)) {
                            setupBattleshipProperties(&battleship);
                            for (int i = 0; i < num_escort_ships; i++) {
                                setupEscortShipSettings(&escort_ships[i]);
                            }
                            setupRandomSeed();
                            generateBattleshipPath(path, 9, canvas_size);
                            saveInitialConditions(battleship, escort_ships, num_escort_ships);
                            simulateBattleshipPath(battleship, escort_ships, num_escort_ships, path, 9, 5);
                        } else {
                            printf("Invalid input for the number of escort ships.\n");
                        }
                        break;
                    case 2:
                        // Show simulation
                        break;
                    case 3:
                        // Return to Main Menu
                        break;
                    default:
                        printf("Invalid option.\n");
                }
                break;
            case 2:
                viewInstructions();
                break;
            case 3:
                showSimulationStatistics();
                break;
            case 4:
                printf("Exiting the simulator.\n");
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }
    return 0;
}




