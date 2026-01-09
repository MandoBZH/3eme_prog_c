#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_TILES 40   
#define TOTAL_PLAYERS 4
#define MONEY_DEPART 1500

#define SPE 0
#define PRO 1

// ---- STRUCTS ----
struct Player {
    int id;
    int money;
    int position;
};

struct Tile {
    int id;
    char name[200];
    int type;          // <-- Corrigé : maintenant un int
    int street_id;
    int cost;
    int rent;
    int owner;
};

int main() {
    
    struct Tile board[TOTAL_TILES] = {
        {0, "Zone de briefing", SPE, -1, 0, -200, -1},
        {1, "Aérodome d'Yvrac", PRO, 1, 60, 6, -1},
        {2, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {3, "Aérodrome de Guéret", PRO, 1, 60, 6, -1},
        {4, "impot", SPE, -1, 0, 200, -1},

        {5, "BAN Landivisiau", PRO, 0, 200, 10, -1},
        {6, "Aérodrome de Ouessant-Kerlaouenn", PRO, 2, 100, 10, -1},
        {7, "chance", SPE, -1, 0, 0, -1},
        {8, "Aérodrome de Bordeaux Leognan Saucats", PRO, 2, 100, 0, -1},
        {9, "Altiport International Courchevel", PRO, 2, 120, 0, -1},

        {10, "Centre administratif de la DGAC", SPE, -1, 0, 0, -1},
        {11, "Aéroport Brest Bretagne", PRO, 3, 140, 14, -1},
        {12, "Service de maintenance", PRO, 9, 150, 15, -1},
        {13, "Aéroport Rennes Bretagne", PRO, 3, 140, 14, -1},
        {14, "Aéroport Nantes Atlantique", PRO, 3, 160, 16, -1},

        {15, "BA 113 Saint-Dizier", PRO, 0, 200, 10, -1},
        {16, "Aéroport de Tours Val de Loire", PRO, 4, 180, 18, -1},
        {17, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {18, "Aéroport de Strasbourg Entzheim", PRO, 4, 180, 18, -1},
        {19, "Aéroport de Lille Lesquin", PRO, 4, 200, 20, -1},

        {20, "Duty Free", SPE, -1, 0, 0, -1},
        {21, "Aéroport de Paris Beauvais Tillé", PRO, 5, 220, 22, -1},
        {22, "chance", SPE, -1, 0, 0, -1},
        {23, "Aéroport de Bâle Mulhouse", PRO, 5, 220, 22, -1},
        {24, "Aéroport d’Ajaccio – Napoléon Bonaparte", PRO, 5, 240, 24, -1},

        {25, "BA 118 Mont-de-Marsan", PRO, 0, 200, 10, -1},
        {26, "Aéroport de Bordeaux-Mérignac", PRO, 6, 260, 26, -1},
        {27, "Aéroport de Toulouse-Blagnac", PRO, 6, 260, 26, -1},
        {28, "Service Pompier", PRO, 9, 150, 15, -1},
        {29, "Aéroport de Paris-Le Bourget", PRO, 6, 280, 28, -1},

        {30, "Procédure administrative – DGAC", SPE, -1, 0, 0, -1},
        {31, "Aéroport de Marseille Provence", PRO, 7, 300, 30, -1},
        {32, "Aéroport de Lyon-Saint Exupéry", PRO, 7, 300, 30, -1},
        {33, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {34, "Aéroport de Nice Côte d'Azur", PRO, 7, 320, 32, -1},

        {35, "BA 125 Istres", PRO, 0, 200, 10, -1},
        {36, "chance", SPE, -1, 0, 0, -1},
        {37, "Aéroport de Paris-Orly", PRO, 8, 350, 35, -1},
        {38, "taxe aéroport", SPE, -1, 0, 100, -1},
        {39, "Aéroport de Paris-Charles de Gaulle", PRO, 8, 400, 40, -1},

    };

        
    
    
    // --------------------------------------------------------------------
    // ------------------------ AFFICHAGE DU PLATEAU ----------------------
    // --------------------------------------------------------------------

    printf("\n\n===== PLATEAU FINAL =====\n\n");

    printf("\n ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ___________ \n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("   Briefing  |    LFDY    | communauté |    LFCE    |    impot   |  BAN Landi |    LFEC    |    chance  |    LFCS    |    LFLJ    |     DGAC   \n");
    printf("             |            |            |            |            |            |            |            |            |            |   [VISITE] \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFPG     |                                                                                                                    |    LFRB    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("taxe aéroport|                                                                                                                    | maintenance\n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                            __  __   ___   _   _   ___   ___   ___   _    __   __                                   |            \n");
    printf("    LFPO     |                           |  \\/  | / _ \\ | \\ | | / _ \\ | _ \\ / _ \\ | |   \\ \\ / /                                   |    LFRN    \n");
    printf("             |                           | |\\/| || | | ||  \\| || | | ||  _/| | | || |    \\ V /                                    |            \n");
    printf("_____________|                           | |  | || |_| || |\\  || |_| || |  | |_| || |___  | |                                     |____________\n");
    printf("             |                           |_|  |_| \\___/ |_| \\_| \\___/ |_|   \\___/ |_____| |_|                                     |            \n");
    printf("   chance    |                                      -------------------------------------------------                             |    LFRS    \n");
    printf("             |                                                                AÉROPORT DE FRANCE                                  |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("   BA 125    |                                                                                                                    |   BA 113   \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFMN     |                                                                                                                    |    LFOT    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf(" communauté  |                                                                                                                    | communauté \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFLL     |                                                                                                                    |    LFST    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFML     |                                                                                                                    |    LFQQ    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________|____________\n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("    DGAC     |    LFPB    |   Pompier  |    LFBO    |    LFBD    |   BA 118   |    LFKJ    |    LFSB    |   chance   |    LFOB    |  Duty Free \n");
    printf("  [PRISON]   |            |            |            |            |            |            |            |            |            |            \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");

    










    

    struct Player players[TOTAL_PLAYERS];
    for(int i=0; i<TOTAL_PLAYERS; i++){
        players[i].id = i;
        players[i].money = MONEY_DEPART;
        players[i].position = 0;
    }

    printf("\n=== Plateau ===\n");
    for(int i=0; i<TOTAL_TILES; i++){
        printf("ID %d : %s | type=%s | rue=%d | prix=%d | loyer=%d | propriétaire=%d\n",
            board[i].id,
            board[i].name,
            (board[i].type == PRO ? "PRO" : "SPE"),
            board[i].street_id,
            board[i].cost,
            board[i].rent,
            board[i].owner
        );
    }

    printf("\n=== Joueurs ===\n");
    for(int i=0; i<TOTAL_PLAYERS; i++){
        printf("Player %d : Argent=%d | position=%d\n",
            players[i].id, players[i].money, players[i].position);
    }

    printf("\n---------------------------------------------------------------------------------------------------\n");






    // --- Boucle de jeu infinie ---
    
    while(1){
        for(int i=0; i<TOTAL_PLAYERS; i++){
            int done = 0;

            while(!done){
                printf("\n------------------ Tour du joueur %d ------------------\n", i+1);
                printf("Argent : %d\n", players[i].money);
                int tile_id = players[i].position;
                printf("\n");
                printf("Vous êtes sur la case : --- %s\n --- ", board[tile_id].name);
                printf("\n");
                printf("------------------------------------------------------1\n");
                if (board[tile_id].type == PRO) {
                        printf("  - Prix : %d\n", board[tile_id].cost);
                        printf("\n");
                    if (board[tile_id].owner == -1)
                        printf("  - Propriétaire : personne\n");
                        printf("\n");
                        printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                        printf("------------------------------------------------------1\n");
                    esle1
                        printf("  - Propriétaire : Joueur %d\n", board[tile_id].owner);
                        printf("\n");
                        printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                        printf("------------------------------------------------------1\n");
                    }

                printf("Actions disponibles :\n");
                printf("\n");
                printf("1 - Lancer le dée\n");
                printf("\n");
                printf("2 - info sur la case \n");
                printf("\n");
                printf("3 - Voir ses possessions\n");
                printf("\n");
                printf("4 - Passer au joueur suivant\n");

                int choice;
                printf("Votre choix : ");
                scanf("%d", &choice);

                if(choice == 1){
                    int new_pos;
                    printf("Entrez la nouvelle position (0-%d) : ", TOTAL_TILES-1);
                    scanf("%d", &new_pos);
                    if(new_pos >= 0 && new_pos < TOTAL_TILES)
                        players[i].position = new_pos;
                    else
                        printf("Position invalide, reste à %d\n", players[i].position);
                }
                else if(choice == 4){
                    done = 1;
                }
                else {
                    printf("Choix invalide\n");
                }

                getchar();
            }
        }
    }
    

}









































































































#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_TILES 40   
#define TOTAL_PLAYERS 4
#define MONEY_DEPART 1500

#define SPE 0
#define PRO 1

// ---- STRUCTS ----
struct Player {
    int id;
    int money;
    int position;
};

struct Tile {
    int id;
    char name[200];
    int type;          
    int street_id;
    int cost;
    int rent;
    int owner;
};

















// ---- PROTOTYPES ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau);
void menu_propriete(struct Tile *p);

// ---- FONCTIONS ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau) {
    printf("\n--- Propriétés du joueur %d ---\n", joueur.id);

    int liste[40];
    int count = 0;

    for (int i = 0; i < taillePlateau; i++) {
        if (plateau[i].type == PRO && plateau[i].owner == joueur.id) {
            liste[count] = i;
            printf("%d. %s (case %d)\n", count + 1, plateau[i].name, i);
            count++;
        }
    }

    if (count == 0) {
        printf("Aucune propriété.\n");
        return -1;
    }

    int choix;
    printf("\nChoisis une propriété : ");
    scanf("%d", &choix);
    choix--;

    if (choix < 0 || choix >= count) {
        printf("Choix invalide.\n");
        return -1;
    }

    return liste[choix];
}

void menu_propriete(struct Tile *p) {
    int choix;

    printf("\n=== Menu de la propriété : %s ===\n", p->name);
    printf("1. Voir détails\n");
    printf("2. Améliorer (non fonctionnel)\n");
    printf("3. Hypothéquer (non fonctionnel)\n");
    printf("4. Retour\n");

    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix == 1) {
        printf("\nNom : %s\n", p->name);
        printf("Prix : %d\n", p->cost);
        printf("Couleur : %d\n", p->street_id);
        printf("Propriétaire : %d\n", p->owner);
    }
    else {
        printf("Option non disponible pour l’instant.\n");
    }
}






















int main() {
    
    struct Tile board[TOTAL_TILES] = {
        {0, "Zone de briefing", SPE, -1, 0, -200, -1},
        {1, "Aérodome d'Yvrac", PRO, 1, 60, 6, -1},
        {2, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {3, "Aérodrome de Guéret", PRO, 1, 60, 6, -1},
        {4, "impot", SPE, -1, 0, 200, -1},

        {5, "BAN Landivisiau", PRO, 0, 200, 10, -1},
        {6, "Aérodrome de Ouessant-Kerlaouenn", PRO, 2, 100, 10, -1},
        {7, "chance", SPE, -1, 0, 0, -1},
        {8, "Aérodrome de Bordeaux Leognan Saucats", PRO, 2, 100, 0, -1},
        {9, "Altiport International Courchevel", PRO, 2, 120, 0, -1},

        {10, "Centre administratif de la DGAC", SPE, -1, 0, 0, -1},
        {11, "Aéroport Brest Bretagne", PRO, 3, 140, 14, -1},
        {12, "Service de maintenance", PRO, 9, 150, 15, -1},
        {13, "Aéroport Rennes Bretagne", PRO, 3, 140, 14, -1},
        {14, "Aéroport Nantes Atlantique", PRO, 3, 160, 16, -1},

        {15, "BA 113 Saint-Dizier", PRO, 0, 200, 10, -1},
        {16, "Aéroport de Tours Val de Loire", PRO, 4, 180, 18, -1},
        {17, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {18, "Aéroport de Strasbourg Entzheim", PRO, 4, 180, 18, -1},
        {19, "Aéroport de Lille Lesquin", PRO, 4, 200, 20, -1},

        {20, "Duty Free", SPE, -1, 0, 0, -1},
        {21, "Aéroport de Paris Beauvais Tillé", PRO, 5, 220, 22, -1},
        {22, "chance", SPE, -1, 0, 0, -1},
        {23, "Aéroport de Bâle Mulhouse", PRO, 5, 220, 22, -1},
        {24, "Aéroport d’Ajaccio – Napoléon Bonaparte", PRO, 5, 240, 24, -1},

        {25, "BA 118 Mont-de-Marsan", PRO, 0, 200, 10, -1},
        {26, "Aéroport de Bordeaux-Mérignac", PRO, 6, 260, 26, -1},
        {27, "Aéroport de Toulouse-Blagnac", PRO, 6, 260, 26, -1},
        {28, "Service Pompier", PRO, 9, 150, 15, -1},
        {29, "Aéroport de Paris-Le Bourget", PRO, 6, 280, 28, -1},

        {30, "Procédure administrative – DGAC", SPE, -1, 0, 0, -1},
        {31, "Aéroport de Marseille Provence", PRO, 7, 300, 30, -1},
        {32, "Aéroport de Lyon-Saint Exupéry", PRO, 7, 300, 30, -1},
        {33, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {34, "Aéroport de Nice Côte d'Azur", PRO, 7, 320, 32, -1},

        {35, "BA 125 Istres", PRO, 0, 200, 10, -1},
        {36, "chance", SPE, -1, 0, 0, -1},
        {37, "Aéroport de Paris-Orly", PRO, 8, 350, 35, -1},
        {38, "taxe aéroport", SPE, -1, 0, 100, -1},
        {39, "Aéroport de Paris-Charles de Gaulle", PRO, 8, 400, 40, -1},

    };

        
    
    
    // --------------------------------------------------------------------
    // ------------------------ AFFICHAGE DU PLATEAU ----------------------
    // --------------------------------------------------------------------

    printf("\n\n===== PLATEAU FINAL =====\n\n");

    printf("\n ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ___________ \n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("   Briefing  |    LFDY    | communauté |    LFCE    |    impot   |  BAN Landi |    LFEC    |    chance  |    LFCS    |    LFLJ    |     DGAC   \n");
    printf("             |            |            |            |            |            |            |            |            |            |   [VISITE] \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFPG     |                                                                                                                    |    LFRB    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("taxe aéroport|                                                                                                                    | maintenance\n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                            __  __   ___   _   _   ___   ___   ___   _    __   __                                   |            \n");
    printf("    LFPO     |                           |  \\/  | / _ \\ | \\ | | / _ \\ | _ \\ / _ \\ | |   \\ \\ / /                                   |    LFRN    \n");
    printf("             |                           | |\\/| || | | ||  \\| || | | ||  _/| | | || |    \\ V /                                    |            \n");
    printf("_____________|                           | |  | || |_| || |\\  || |_| || |  | |_| || |___  | |                                     |____________\n");
    printf("             |                           |_|  |_| \\___/ |_| \\_| \\___/ |_|   \\___/ |_____| |_|                                     |            \n");
    printf("   chance    |                                      -------------------------------------------------                             |    LFRS    \n");
    printf("             |                                                                AÉROPORT DE FRANCE                                  |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("   BA 125    |                                                                                                                    |   BA 113   \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFMN     |                                                                                                                    |    LFOT    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf(" communauté  |                                                                                                                    | communauté \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFLL     |                                                                                                                    |    LFST    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFML     |                                                                                                                    |    LFQQ    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________|____________\n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("    DGAC     |    LFPB    |   Pompier  |    LFBO    |    LFBD    |   BA 118   |    LFKJ    |    LFSB    |   chance   |    LFOB    |  Duty Free \n");
    printf("  [PRISON]   |            |            |            |            |            |            |            |            |            |            \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");

























    struct Player players[TOTAL_PLAYERS];
    for(int i=0; i<TOTAL_PLAYERS; i++){
        players[i].id = i;
        players[i].money = MONEY_DEPART;
        players[i].position = 0;
    }

    printf("\n=== Plateau ===\n");
    for(int i=0; i<TOTAL_TILES; i++){
        printf("ID %d : %s | type=%s | rue=%d | prix=%d | loyer=%d | propriétaire=%d\n",
            board[i].id,
            board[i].name,
            (board[i].type == PRO ? "PRO" : "SPE"),
            board[i].street_id,
            board[i].cost,
            board[i].rent,
            board[i].owner
        );
    }

    printf("\n=== Joueurs ===\n");
    for(int i=0; i<TOTAL_PLAYERS; i++){
        printf("Player %d : Argent=%d | position=%d\n",
            players[i].id, players[i].money, players[i].position);
    }

    printf("\n---------------------------------------------------------------------------------------------------\n");






    // --- Boucle de jeu infinie ---
    
    while(1){
        for(int i=0; i<TOTAL_PLAYERS; i++){
            int done = 0;

            while(!done){
                printf("\n------------------ Tour du joueur %d ------------------\n", i+1);
                printf("Argent : %d\n", players[i].money);
                int tile_id = players[i].position;
                printf("\n");
                printf("Vous êtes sur la case : --- %s\n --- ", board[tile_id].name);
                printf("\n\n");
                printf("\n------------------------------------------------------\n");
                if (board[tile_id].type == PRO) {
                        printf("  - Prix : %d\n", board[tile_id].cost);
                        printf("\n");
                    if (board[tile_id].owner == -1) {
                        printf("  - Propriétaire : personne\n");
                        printf("\n");
                        printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                        printf("------------------------------------------------------1\n");
                    }
                    else {
                        printf("  - Propriétaire : Joueur %d\n", board[tile_id].owner);
                        printf("\n");
                        printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                        printf("------------------------------------------------------1\n");
                    }
                }

                printf("Actions disponibles :\n");
                printf("\n");
                printf("1 - Lancer le dée\n");
                printf("\n");
                printf("2 - info sur la case \n");
                printf("\n");
                printf("3 - Voir ses possessions\n");
                printf("\n");
                printf("4 - Passer au joueur suivant\n");

                int choice;
                printf("Votre choix : ");
                scanf("%d", &choice);

                if(choice == 1){
                    int new_pos;
                    printf("Entrez la nouvelle position (0-%d) : ", TOTAL_TILES-1);
                    scanf("%d", &new_pos);
                    if(new_pos >= 0 && new_pos < TOTAL_TILES)
                        players[i].position = new_pos;
                    else
                        printf("Position invalide, reste à %d\n", players[i].position);
                }
                else if(choice == 3){
                    int pos = afficher_possessions(players[i], board, TOTAL_TILES);
                    if (pos != -1) {
                        menu_propriete(&board[pos]);
                    }
                }
                else if(choice == 4){
                    done = 1;
                }
                else {
                    printf("Choix invalide\n");
                }

                getchar();
            }
        }
    }
    

}








































































































#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_TILES 40   
#define TOTAL_PLAYERS 4
#define MONEY_DEPART 1500

#define SPE 0
#define PRO 1

// ---- STRUCTS ----
struct Player {
    int id;
    int money;
    int position;
};

struct Tile {
    int id;
    char name[200];
    int type;          
    int street_id;
    int cost;
    int rent;
    int owner;
};

















// ---- PROTOTYPES ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau);
void menu_propriete(struct Tile *p);

// ---- FONCTIONS ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau) {
    printf("\n--- Propriétés du joueur %d ---\n", joueur.id);

    int liste[40];
    int count = 0;

    for (int i = 0; i < taillePlateau; i++) {
        if (plateau[i].type == PRO && plateau[i].owner == joueur.id) {
            liste[count] = i;
            printf("%d. %s (case %d)\n", count + 1, plateau[i].name, i);
            count++;
        }
    }

    if (count == 0) {
        printf("Aucune propriété.\n");
        return -1;
    }

    int choix;
    printf("\nChoisis une propriété : ");
    scanf("%d", &choix);
    choix--;

    if (choix < 0 || choix >= count) {
        printf("Choix invalide.\n");
        return -1;
    }

    return liste[choix];
}

void menu_propriete(struct Tile *p) {
    int choix;

    printf("\n=== Menu de la propriété : %s ===\n", p->name);
    printf("1. Voir détails\n");
    printf("2. Améliorer (non fonctionnel)\n");
    printf("3. Hypothéquer (non fonctionnel)\n");
    printf("4. Retour\n");

    printf("Votre choix : ");
    scanf("%d", &choix);

    if (choix == 1) {
        printf("\nNom : %s\n", p->name);
        printf("Prix : %d\n", p->cost);
        printf("Couleur : %d\n", p->street_id);
        printf("Propriétaire : %d\n", p->owner);
    }
    else {
        printf("Option non disponible pour l’instant.\n");
    }
}






















int main() {
    
    struct Tile board[TOTAL_TILES] = {
        {0, "Zone de briefing", SPE, -1, 0, -200, -1},
        {1, "Aérodome d'Yvrac", PRO, 1, 60, 6, -1},
        {2, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {3, "Aérodrome de Guéret", PRO, 1, 60, 6, -1},
        {4, "impot", SPE, -1, 0, 200, -1},

        {5, "BAN Landivisiau", PRO, 0, 200, 10, -1},
        {6, "Aérodrome de Ouessant-Kerlaouenn", PRO, 2, 100, 10, -1},
        {7, "chance", SPE, -1, 0, 0, -1},
        {8, "Aérodrome de Bordeaux Leognan Saucats", PRO, 2, 100, 0, -1},
        {9, "Altiport International Courchevel", PRO, 2, 120, 0, -1},

        {10, "Centre administratif de la DGAC", SPE, -1, 0, 0, -1},
        {11, "Aéroport Brest Bretagne", PRO, 3, 140, 14, -1},
        {12, "Service de maintenance", PRO, 9, 150, 15, -1},
        {13, "Aéroport Rennes Bretagne", PRO, 3, 140, 14, -1},
        {14, "Aéroport Nantes Atlantique", PRO, 3, 160, 16, -1},

        {15, "BA 113 Saint-Dizier", PRO, 0, 200, 10, -1},
        {16, "Aéroport de Tours Val de Loire", PRO, 4, 180, 18, -1},
        {17, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {18, "Aéroport de Strasbourg Entzheim", PRO, 4, 180, 18, -1},
        {19, "Aéroport de Lille Lesquin", PRO, 4, 200, 20, -1},

        {20, "Duty Free", SPE, -1, 0, 0, -1},
        {21, "Aéroport de Paris Beauvais Tillé", PRO, 5, 220, 22, -1},
        {22, "chance", SPE, -1, 0, 0, -1},
        {23, "Aéroport de Bâle Mulhouse", PRO, 5, 220, 22, -1},
        {24, "Aéroport d’Ajaccio – Napoléon Bonaparte", PRO, 5, 240, 24, -1},

        {25, "BA 118 Mont-de-Marsan", PRO, 0, 200, 10, -1},
        {26, "Aéroport de Bordeaux-Mérignac", PRO, 6, 260, 26, -1},
        {27, "Aéroport de Toulouse-Blagnac", PRO, 6, 260, 26, -1},
        {28, "Service Pompier", PRO, 9, 150, 15, -1},
        {29, "Aéroport de Paris-Le Bourget", PRO, 6, 280, 28, -1},

        {30, "Procédure administrative – DGAC", SPE, -1, 0, 0, -1},
        {31, "Aéroport de Marseille Provence", PRO, 7, 300, 30, -1},
        {32, "Aéroport de Lyon-Saint Exupéry", PRO, 7, 300, 30, -1},
        {33, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {34, "Aéroport de Nice Côte d'Azur", PRO, 7, 320, 32, -1},

        {35, "BA 125 Istres", PRO, 0, 200, 10, -1},
        {36, "chance", SPE, -1, 0, 0, -1},
        {37, "Aéroport de Paris-Orly", PRO, 8, 350, 35, -1},
        {38, "taxe aéroport", SPE, -1, 0, 100, -1},
        {39, "Aéroport de Paris-Charles de Gaulle", PRO, 8, 400, 40, -1},

    };

        
    
    
    // --------------------------------------------------------------------
    // ------------------------ AFFICHAGE DU PLATEAU ----------------------
    // --------------------------------------------------------------------

    printf("\n\n===== PLATEAU FINAL =====\n\n");

    printf("\n ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ___________ \n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("   Briefing  |    LFDY    | communauté |    LFCE    |    impot   |  BAN Landi |    LFEC    |    chance  |    LFCS    |    LFLJ    |     DGAC   \n");
    printf("             |            |            |            |            |            |            |            |            |            |   [VISITE] \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFPG     |                                                                                                                    |    LFRB    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("taxe aéroport|                                                                                                                    | maintenance\n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                            __  __   ___   _   _   ___   ___   ___   _    __   __                                   |            \n");
    printf("    LFPO     |                           |  \\/  | / _ \\ | \\ | | / _ \\ | _ \\ / _ \\ | |   \\ \\ / /                                   |    LFRN    \n");
    printf("             |                           | |\\/| || | | ||  \\| || | | ||  _/| | | || |    \\ V /                                    |            \n");
    printf("_____________|                           | |  | || |_| || |\\  || |_| || |  | |_| || |___  | |                                     |____________\n");
    printf("             |                           |_|  |_| \\___/ |_| \\_| \\___/ |_|   \\___/ |_____| |_|                                     |            \n");
    printf("   chance    |                                      -------------------------------------------------                             |    LFRS    \n");
    printf("             |                                                                AÉROPORT DE FRANCE                                  |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("   BA 125    |                                                                                                                    |   BA 113   \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFMN     |                                                                                                                    |    LFOT    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf(" communauté  |                                                                                                                    | communauté \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFLL     |                                                                                                                    |    LFST    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFML     |                                                                                                                    |    LFQQ    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________|____________\n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("    DGAC     |    LFPB    |   Pompier  |    LFBO    |    LFBD    |   BA 118   |    LFKJ    |    LFSB    |   chance   |    LFOB    |  Duty Free \n");
    printf("  [PRISON]   |            |            |            |            |            |            |            |            |            |            \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");

























    struct Player players[TOTAL_PLAYERS];
    for(int i=0; i<TOTAL_PLAYERS; i++){
        players[i].id = i;
        players[i].money = MONEY_DEPART;
        players[i].position = 0;
    }

    printf("\n=== Plateau ===\n");
    for(int i=0; i<TOTAL_TILES; i++){
        printf("ID %d : %s | type=%s | rue=%d | prix=%d | loyer=%d | propriétaire=%d\n",
            board[i].id,
            board[i].name,
            (board[i].type == PRO ? "PRO" : "SPE"),
            board[i].street_id,
            board[i].cost,
            board[i].rent,
            board[i].owner
        );
    }

    printf("\n=== Joueurs ===\n");
    for(int i=0; i<TOTAL_PLAYERS; i++){
        printf("Player %d : Argent=%d | position=%d\n",
            players[i].id, players[i].money, players[i].position);
    }

    printf("\n---------------------------------------------------------------------------------------------------\n");






    // --- Boucle de jeu infinie ---
    
    while(1){
        for(int i=0; i<TOTAL_PLAYERS; i++){
            int done = 0;

                while(!done){
                    int a_lance_de = 0;   // <-- OBLIGATOIRE pour forcer le lancer de dé

                    printf("\n--------------------------------- Tour du joueur %d ---------------------------------\n", i+1);
                    printf("Argent : %d\n", players[i].money);
                    int tile_id = players[i].position;

                    printf("\nVous êtes sur la case : --- %s ---\n", board[tile_id].name);
                    printf("------------------------------------------------------\n");

                if (board[tile_id].type == PRO) {
                        printf("  - Prix : %d\n", board[tile_id].cost);

                    if (board[tile_id].owner == -1)
                        printf("  - Propriétaire : personne\n");
                    else
                        printf("  - Propriétaire : Joueur %d\n", board[tile_id].owner);

                    printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                    printf("------------------------------------------------------\n");
                }

                printf("\nActions disponibles :\n");
                printf("\n");
                printf("--- 1 - Lancer le dé ---   --- une seul utilisation possible\n");
                printf("\n");
                printf("2 - Intéragire avec la case\n");
                printf("\n");
                printf("3 - Voir ses possessions\n");
                printf("\n");
                printf("4 - Passer au joueur suivant\n");

                int choice;
                printf("Votre choix : ");
                scanf("%d", &choice);

                //  BLOQUAGE des autres actions si le dé n'est pas lancé
                if(choice != 1 && a_lance_de == 0){
                    printf("Tu dois d'abord lancer le dé !\n");
                    continue;
                }

                if(choice == 1){
                    int new_pos;
                    printf("Entrez la nouvelle position (0-%d) : ", TOTAL_TILES-1);
                    scanf("%d", &new_pos);

                    if(new_pos >= 0 && new_pos < TOTAL_TILES){
                        players[i].position = new_pos;
                        a_lance_de = 1;   //  Le joueur a bien lancé le dé
                    }
                    else{
                        printf("Position invalide, reste à %d\n", players[i].position);
                    }
                }
                else if(choice == 3){
                    int pos = afficher_possessions(players[i], board, TOTAL_TILES);
                    if (pos != -1) {
                        menu_propriete(&board[pos]);
                    }
                }
                else if(choice == 4){
                    if(a_lance_de == 0){
                        printf("Tu ne peux pas finir ton tour sans lancer le dé !\n");
                    } else {
                        done = 1;
                    }
                }
                else {
                    printf("Choix invalide\n");
                }

                getchar();
            }
        }
    }
    

}








































































































#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define TOTAL_TILES 40   
#define TOTAL_PLAYERS 4
#define MONEY_DEPART 1500

#define SPE 0
#define PRO 1

// ---- STRUCTS ----
struct Player {
    int id;
    int money;
    int position;
};

struct Tile {
    int id;
    char name[200];
    int type;          
    int street_id;
    int cost;
    int rent;
    int owner;
};

















// ---- PROTOTYPES ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau);
void menu_propriete(struct Tile *p, struct Player *joueur);






// ---- FONCTIONS ----
int afficher_possessions(struct Player joueur, struct Tile plateau[], int taillePlateau) {
    printf("\n--- Propriétés du joueur %d ---\n", joueur.id);

    int liste[40];
    int count = 0;

    for (int i = 0; i < taillePlateau; i++) {
        if (plateau[i].type == PRO && plateau[i].owner == joueur.id) {
            liste[count] = i;
            printf("%d. %s (case %d)\n", count + 1, plateau[i].name, i);
            count++;
        }
    }

    if (count == 0) {
        printf("Aucune propriété.\n");
        return -1;
    }

    int choix;
    printf("\nChoisis une propriété : ");
    scanf("%d", &choix);
    choix--;

    if (choix < 0 || choix >= count) {
        printf("Choix invalide.\n");
        return -1;
    }

    return liste[choix];
}





void menu_propriete(struct Tile *p, struct Player *joueur) {
    int choix;

    while (1) {
        printf("\n=== Propriété : %s ===\n", p->name);
        printf("Prix : %d\n", p->cost);
        printf("Loyer : %d\n", p->rent);

        if (p->owner == -1)
            printf("Propriétaire : Aucun\n");
        else
            printf("Propriétaire : Joueur %d\n", p->owner);

        printf("\nActions :\n");
        printf("1 - Voir détails\n");

        if (p->owner == -1)
            printf("2 - Acheter\n");

        printf("0 - Retour\n");
        printf("Choix : ");
        scanf("%d", &choix);

        if (choix == 1) {
            printf("\n--- Détails ---\n");
            printf("Nom : %s\n", p->name);
            printf("Couleur : %d\n", p->street_id);
            printf("Prix : %d\n", p->cost);
            printf("Loyer : %d\n", p->rent);
        }

        else if (choix == 2 && p->owner == -1) {
            if (joueur->money >= p->cost) {
                joueur->money -= p->cost;
                p->owner = joueur->id;
                printf("✅ Propriété achetée !\n");
            } else {
                printf("❌ Argent insuffisant.\n");
            }
        }

        else if (choix == 0) {
            break;
        }

        else {
            printf("Choix invalide.\n");
        }
    }
}























int main() {
    
    struct Tile board[TOTAL_TILES] = {
        {0, "Zone de briefing", SPE, -1, 0, -200, -1},
        {1, "Aérodome d'Yvrac", PRO, 1, 60, 6, -1},
        {2, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {3, "Aérodrome de Guéret", PRO, 1, 60, 6, -1},
        {4, "impot", SPE, -1, 0, 200, -1},

        {5, "BAN Landivisiau", PRO, 0, 200, 10, -1},
        {6, "Aérodrome de Ouessant-Kerlaouenn", PRO, 2, 100, 10, -1},
        {7, "chance", SPE, -1, 0, 0, -1},
        {8, "Aérodrome de Bordeaux Leognan Saucats", PRO, 2, 100, 0, -1},
        {9, "Altiport International Courchevel", PRO, 2, 120, 0, -1},

        {10, "Centre administratif de la DGAC", SPE, -1, 0, 0, -1},
        {11, "Aéroport Brest Bretagne", PRO, 3, 140, 14, -1},
        {12, "Service de maintenance", PRO, 9, 150, 15, -1},
        {13, "Aéroport Rennes Bretagne", PRO, 3, 140, 14, -1},
        {14, "Aéroport Nantes Atlantique", PRO, 3, 160, 16, -1},

        {15, "BA 113 Saint-Dizier", PRO, 0, 200, 10, -1},
        {16, "Aéroport de Tours Val de Loire", PRO, 4, 180, 18, -1},
        {17, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {18, "Aéroport de Strasbourg Entzheim", PRO, 4, 180, 18, -1},
        {19, "Aéroport de Lille Lesquin", PRO, 4, 200, 20, -1},

        {20, "Duty Free", SPE, -1, 0, 0, -1},
        {21, "Aéroport de Paris Beauvais Tillé", PRO, 5, 220, 22, -1},
        {22, "chance", SPE, -1, 0, 0, -1},
        {23, "Aéroport de Bâle Mulhouse", PRO, 5, 220, 22, -1},
        {24, "Aéroport d’Ajaccio – Napoléon Bonaparte", PRO, 5, 240, 24, -1},

        {25, "BA 118 Mont-de-Marsan", PRO, 0, 200, 10, -1},
        {26, "Aéroport de Bordeaux-Mérignac", PRO, 6, 260, 26, -1},
        {27, "Aéroport de Toulouse-Blagnac", PRO, 6, 260, 26, -1},
        {28, "Service Pompier", PRO, 9, 150, 15, -1},
        {29, "Aéroport de Paris-Le Bourget", PRO, 6, 280, 28, -1},

        {30, "Procédure administrative – DGAC", SPE, -1, 0, 0, -1},
        {31, "Aéroport de Marseille Provence", PRO, 7, 300, 30, -1},
        {32, "Aéroport de Lyon-Saint Exupéry", PRO, 7, 300, 30, -1},
        {33, "Caisse de communauté", SPE, -1, 0, 0, -1},
        {34, "Aéroport de Nice Côte d'Azur", PRO, 7, 320, 32, -1},

        {35, "BA 125 Istres", PRO, 0, 200, 10, -1},
        {36, "chance", SPE, -1, 0, 0, -1},
        {37, "Aéroport de Paris-Orly", PRO, 8, 350, 35, -1},
        {38, "taxe aéroport", SPE, -1, 0, 100, -1},
        {39, "Aéroport de Paris-Charles de Gaulle", PRO, 8, 400, 40, -1},

    };

        
    
    
    // --------------------------------------------------------------------
    // ------------------------ AFFICHAGE DU PLATEAU ----------------------
    // --------------------------------------------------------------------

    printf("\n\n===== PLATEAU FINAL =====\n\n");

    printf("\n ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ___________ \n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("   Briefing  |    LFDY    | communauté |    LFCE    |    impot   |  BAN Landi |    LFEC    |    chance  |    LFCS    |    LFLJ    |     DGAC   \n");
    printf("             |            |            |            |            |            |            |            |            |            |   [VISITE] \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFPG     |                                                                                                                    |    LFRB    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("taxe aéroport|                                                                                                                    | maintenance\n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                            __  __   ___   _   _   ___   ___   ___   _    __   __                                   |            \n");
    printf("    LFPO     |                           |  \\/  | / _ \\ | \\ | | / _ \\ | _ \\ / _ \\ | |   \\ \\ / /                                   |    LFRN    \n");
    printf("             |                           | |\\/| || | | ||  \\| || | | ||  _/| | | || |    \\ V /                                    |            \n");
    printf("_____________|                           | |  | || |_| || |\\  || |_| || |  | |_| || |___  | |                                     |____________\n");
    printf("             |                           |_|  |_| \\___/ |_| \\_| \\___/ |_|   \\___/ |_____| |_|                                     |            \n");
    printf("   chance    |                                      -------------------------------------------------                             |    LFRS    \n");
    printf("             |                                                                AÉROPORT DE FRANCE                                  |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("   BA 125    |                                                                                                                    |   BA 113   \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFMN     |                                                                                                                    |    LFOT    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf(" communauté  |                                                                                                                    | communauté \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFLL     |                                                                                                                    |    LFST    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|                                                                                                                    |____________\n");
    printf("             |                                                                                                                    |            \n");
    printf("    LFML     |                                                                                                                    |    LFQQ    \n");
    printf("             |                                                                                                                    |            \n");
    printf("_____________|____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________ ____________|____________\n");
    printf("             |            |            |            |            |            |            |            |            |            |            \n");
    printf("    DGAC     |    LFPB    |   Pompier  |    LFBO    |    LFBD    |   BA 118   |    LFKJ    |    LFSB    |   chance   |    LFOB    |  Duty Free \n");
    printf("  [PRISON]   |            |            |            |            |            |            |            |            |            |            \n");
    printf("_____________|____________|____________|____________|____________|____________|____________|____________|____________|____________|____________\n");






















    srand(time(NULL));



    struct Player players[TOTAL_PLAYERS];
    for(int i=0; i<TOTAL_PLAYERS; i++){
        players[i].id = i;
        players[i].money = MONEY_DEPART;
        players[i].position = 0;
    }

    printf("\n=== Plateau ===\n");
    for(int i=0; i<TOTAL_TILES; i++){
        printf("ID %d : %s | type=%s | rue=%d | prix=%d | loyer=%d | propriétaire=%d\n",
            board[i].id,
            board[i].name,
            (board[i].type == PRO ? "PRO" : "SPE"),
            board[i].street_id,
            board[i].cost,
            board[i].rent,
            board[i].owner
        );
    }

    printf("\n=== Joueurs ===\n");
    for(int i=0; i<TOTAL_PLAYERS; i++){
        printf("Player %d : Argent=%d | position=%d\n",
            players[i].id, players[i].money, players[i].position);
    }

    printf("\n---------------------------------------------------------------------------------------------------\n");






    // --- Boucle de jeu infinie ---
    
    while(1){
        for(int i=0; i<TOTAL_PLAYERS; i++){
            int done = 0;
            int a_lance_de = 0;   // <-- OBLIGATOIRE pour forcer le lancer de dé
            int choice;

                while(!done){

                    
                    printf("\n--------------------------------- Tour du joueur %d ---------------------------------\n", i+1);
                    printf("Argent : %d\n", players[i].money);
                    int tile_id = players[i].position;

                    printf("\nVous êtes sur la case : --- %s ---\n", board[tile_id].name);
                    printf("------------------------------------------------------\n");

                if (board[tile_id].type == PRO) {
                        printf("  - Prix : %d\n", board[tile_id].cost);

                    if (board[tile_id].owner == -1)
                        printf("  - Propriétaire : personne\n");
                    else
                        printf("  - Propriétaire : Joueur %d\n", board[tile_id].owner);

                    printf("  - Couleur / Num de rue : %d\n", board[tile_id].street_id);
                    printf("------------------------------------------------------\n");
                }


                printf("\nActions disponibles :\n");
                printf("\n");
                printf("--- 1 - Lancer le dé ---   --- une seul utilisation possible\n");
                printf("\n");
                printf("2 - Intéragire avec la case\n");
                printf("\n");
                printf("3 - Voir ses possessions\n");
                printf("\n");
                printf("4 - Passer au joueur suivant\n");


                
                printf("Votre choix : ");
                scanf("%d", &choice);

                //  BLOQUAGE des autres actions si le dé n'est pas lancé
                if(choice != 1 && a_lance_de == 0){
                    printf("Tu dois d'abord lancer le dé !\n");
                    continue;
                }

                if (choice == 1 && a_lance_de == 1){
                    printf("Tu as déja lancer le dé !\n");
                    continue;
                }

                if(choice == 1){
                    int de = (rand() % 11) + 2;   // 2 à 12
                    printf(" Dé : %d\n", de);
                    players[i].position = (players[i].position + de) % TOTAL_TILES;
                    a_lance_de = 1;   //  Le joueur a bien lancé le dé
                    
                }
                
                if (choice == 2) {
                    int tile_id = players[i].position;

                    if (board[tile_id].type == PRO) {
                        menu_propriete(&board[tile_id], &players[i]);
                    } else {
                    printf("Cette case n'est pas une propriété.\n");
                    }
                }

                else if(choice == 3){
                    int pos = afficher_possessions(players[i], board, TOTAL_TILES);
                    if(pos != -1){
                        menu_propriete(&board[pos], &players[i]);
                    }
                }
                else if(choice == 4){
                    if(a_lance_de == 0){
                        printf("Tu ne peux pas finir ton tour sans lancer le dé !\n");
                    } else {
                        done = 1;
                    }
                }
                else {
                    printf("Choix invalide\n");
                }

                getchar();
            }
        }
    }
}