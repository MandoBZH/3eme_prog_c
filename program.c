#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_TILES 33
#define TOTAL_STREETS 8
#define TOTAL_PLAYERS 3




struct Player {
    int id;            
    int money;         
    int position;      
};

struct Tile {
    int id;            
    char name[200];     
    char type[15];     
    int street_id;     
    int cost;          
    int rent;          
    int owner;         
};


struct Street {
    int id;            
    char name[20];     
    int cost;          
    int rent;          
};













// ---- Initialization Functions ----

// Init colors / street sets
void init_streets(struct Street streets[]) {
    for(int i = 0; i < TOTAL_STREETS; i++) {
        streets[i].id = i;
        sprintf(streets[i].name, "Street %d", i);
        streets[i].cost = 50 + i * 50;  // ex : 50,100,150...
        streets[i].rent = 5 + i * 5;    // ex : 5,10,15...
    }
}

// Init board (simple pattern for now)
void init_board(struct Tile board[], struct Street streets[]) {
    for(int i = 0; i < TOTAL_TILES; i++) {
        board[i].id = i;

        if(i % 3 == 0) {
            strcpy(board[i].type, "special");
            sprintf(board[i].name, "Special %d", i);
            board[i].street_id = -1;
            board[i].cost = 0;
            board[i].rent = 0;
            board[i].owner = -1;
        }
        else {
            strcpy(board[i].type, "property");
            board[i].street_id = (i / 3) % TOTAL_STREETS;
            sprintf(board[i].name, "Property %d", i);
            board[i].cost = streets[board[i].street_id].cost;
            board[i].rent = streets[board[i].street_id].rent;
            board[i].owner = -1;
        }
    }
}

// Init players
void init_players(struct Player players[]) {
    for(int i = 0; i < TOTAL_PLAYERS; i++) {
        players[i].id = i;
        players[i].money = 1500;
        players[i].position = 0; // start tile
    }
}


















// ---- Debug : Print/Check Game Data ----
void debug_show_tiles(struct Tile board[]) {
    printf("\n=== Board Debug ===\n");
    for(int i = 0; i < TOTAL_TILES; i++) {
        printf("ID %d - %s | type=%s | street=%d | cost=%d | rent=%d | owner=%d\n",
            board[i].id, board[i].name, board[i].type, 
            board[i].street_id, board[i].cost, board[i].rent,
            board[i].owner);
    }
}

void debug_show_players(struct Player players[]) {
    printf("\n=== Players Debug ===\n");
    for(int i = 0; i < TOTAL_PLAYERS; i++) {
        printf("Player %d : money=%d | position=%d\n",
            players[i].id, players[i].money, players[i].position);
    }
}






















// ---- MAIN ----
int main() {
    struct Tile board[TOTAL_TILES];
    struct Player players[TOTAL_PLAYERS];
    struct Street streets[TOTAL_STREETS];

    init_streets(streets);
    init_board(board, streets);
    init_players(players);

    // On peut déjà parcourir et vérifier toutes les données en mémoire !
    debug_show_tiles(board);
    debug_show_players(players);

    return 0;
}