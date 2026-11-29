#include "logger.h"
#include "util.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){

    ofstream file(filename); //opens file for writing in it
    if (!file.is_open()) { //if file doesnt open
        return false;   
    }

    file << "FLOOR: " << playerFloor << "\n"; //this writes in the file
    file << "ROOM: " << playerRoom << "\n"; // << is for writing
    file << "ENERGY: " << energy << "\n"; //title + value
    file << "TIME: " << time << "\n";
    file << "SCORE: " << score << "\n";
    file << "EMERGENCY_TRIPS: " << emergencyTripsLeft << "\n";

    file << "INVENTORY_COUNT: " << inventoryCount << "\n";
    file << "INVENTORY:";
    for (int i = 0; i < inventoryCount; i++) {
        file << " " << inventory[i]; //writes all inventory item symbols
    }
    file << "\n";

    file << "OBJECTIVES:";
    for (int i = 0; i < NUM_OBJECTIVES; i++) { //writes the status of all tasks
        file << " " << objectives[i]; //1 if task done, 0 if not
    }
    file << "\n";

    for (int f = 0; f < NUM_FLOORS; f++) {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++) { //helps visit all rooms on each floor
            file << "ROOM_ITEMS: " << f + 1 << " " << r + 1 << " " << entityCounts[f][r];
            for (int e = 0; e < entityCounts[f][r]; e++) {
                file << " " << roomEntities[f][r][e]; //writes each items in the file
            }
            file << "\n";
        }
    }

    file.close();
    return true;
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    ifstream file(filename); //ifstream is for reading
    if (!file.is_open()) {
        return false;
    }

    char label[MAX_NAME_LEN]; //max length of 32 char for label names

    file >> setw(MAX_NAME_LEN) >> label >> playerFloor; //reads label and then the floor. eg FLOOR (label) 3 (playerFloor)
    file >> setw(MAX_NAME_LEN) >> label >> playerRoom; //reads all these
    file >> setw(MAX_NAME_LEN) >> label >> energy;
    file >> setw(MAX_NAME_LEN) >> label >> time;
    file >> setw(MAX_NAME_LEN) >> label >> score;
    file >> setw(MAX_NAME_LEN) >> label >> emergencyTripsLeft;
    file >> setw(MAX_NAME_LEN) >> label >> inventoryCount;
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY) {
        return false;   //validity check for inven count
    }
    file >> setw(MAX_NAME_LEN) >> label;
    for (int i = 0; i < inventoryCount; i++) {
        file >> inventory[i]; // >> is for reading
    }

    file >> setw(MAX_NAME_LEN) >> label;
    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        int flag;
        file >> flag; //reads the objective status
        objectives[i] = (flag == 1); //this is true for ticked checkboxes and flase for unticked ones
    }

    for (int n = 0; n < TOTAL_ROOMS; n++) {
        int f, r, count;
        file >> setw(MAX_NAME_LEN) >> label >> f >> r >> count; //Reads the label, then the floor, the room and the item count 
        if (f < 1 || f > NUM_FLOORS || r < 1 || r > ROOMS_PER_FLOOR ||
            count < 0 || count > MAX_ENTITIES_PER_ROOM) {
            return false; //validity check
        }
        for (int e = 0; e < MAX_ENTITIES_PER_ROOM; e++) {
            roomEntities[f - 1][r - 1][e] = ENT_NONE; //removes items from rooms for nothing old is left
        }
        entityCounts[f - 1][r - 1] = count;
        for (int e = 0; e < count; e++) {
            file >> roomEntities[f - 1][r - 1][e]; //this stores each item symbol into roomentities for each floor and room
        }
    }

    if (file.fail() || playerFloor < 1 || playerFloor > NUM_FLOORS ||
        playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||
        energy < 0 || energy > MAX_ENERGY || time < 0 || time > MAX_TIME) {
        return false; //validity and range checks
    }

    file.close();
    return true;
}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Could not write the summary report.\n";
        return;
    }

    const char* names[NUM_OBJECTIVES] = {
        "Master Key collected", "Clue digit 4 found", "Clue digit 2 found",
        "Clue digit 7 found", "Cabinet unlocked", "Train Key acquired",
        "Fuse collected", "Fuse installed", "Lift Pass collected", "Lift 2 active",
        "Passenger rescued", "Cat Carrier collected", "Cat secured",
        "Train prepared", "Mission won", "Mission failed"
    }; //text labels for each checkbox (1 if done, 0 if not )

    file << "----- THE LAST TRAIN: GAME SUMMARY -----\n";
    if (victory) {
        file << "RESULT: VICTORY\n";
    } else {
        file << "RESULT: DEFEAT\n";
    }
    file << "Final score : " << score << "\n"; 
    file << "Remaining Energy: " << remainingEnergy << "\n";
    file << "Remaining Time: " << remainingTime << "\n\n"; //writes each value with a label

    file << "OBJECTIVE CHECKLIST\n";
    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        file << (objectives[i] ? "[X] " : "[ ] ") << names[i] << "\n"; //question ? value written if yes : value written if no
    }  

    file.close(); //example output: ----- THE LAST TRAIN: GAME SUMMARY -----
                  //RESULT: DEFEAT
                  //Final score: 40
                  //Remaining Energy: 0
                  //Remaining Time: 12
                  //OBJECTIVE CHECKLIST
                  //[X] Master Key collected
                  //[X] Clue digit 4 found
                  //[ ] Clue digit 2 found and so on
    
}
