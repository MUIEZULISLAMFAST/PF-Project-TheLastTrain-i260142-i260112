#include "simulator.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "config.h"
#include "util.h"
#include <iostream>
using namespace std;
int main() {
    // Player State Primitives
    int playerFloor;
    int playerRoom;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;

    char* inventory = new char[MAX_INVENTORY_CAPACITY]{};
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char (*horizontalConn)[ROOMS_PER_FLOOR-1]= new char[NUM_FLOORS][ROOMS_PER_FLOOR-1]{};
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = { 0 };

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";

    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)){
    std::cerr<<"Error: Could not load "<<mapFile<<"\n";
    delete[] inventory;
    delete[] horizontalConn;
    return 1;
    }
    int gameChoice;
    bool validChoice = false;
    while(!validChoice){
        cout<<"\n========== GAME MENU =========="<<endl;
        cout<<"1. New Game"<<endl;
        cout<<"2. Continue Saved Game"<<endl;
        int status = validateInput("Enter your choice: ", 1,2,gameChoice);
        if(status==-1){
            delete[] inventory;
            delete[] horizontalConn;
           return 0;
        }
        if(status==0){ 
            continue;
        }
        if(gameChoice==1 || gameChoice==2){
            validChoice=true;
        }
        else{
            cout<<"Choose 1 or 2."<<endl;
        }
    }
    if(gameChoice==1){
    bool validStartingRoom = false;
    while(!validStartingRoom){
    int status=validateInput("Enter starting floor: ", 1, NUM_FLOORS, playerFloor);
    if(status==-1){
        delete[] inventory;
        delete[] horizontalConn;
        return 0; 
    }
    if(status==0){
        continue;
    }
    status=validateInput("Enter starting room: ", 1, ROOMS_PER_FLOOR, playerRoom);
    if(status==-1){
    delete[] inventory;
    delete[] horizontalConn;

    return 0;
    }
    if(status==0){
    continue;
    }
    if(playerFloor<1 || playerFloor>NUM_FLOORS ||
       playerRoom<1 || playerRoom>ROOMS_PER_FLOOR){
        cout<<"Invalid floor or room. Try again."<<endl;
    }
    else if(!validateStartingRoom(playerFloor,playerRoom,horizontalConn)){
        cout<<"You would be trapped there. Choose another room."<<endl;
    }
    else{
        validStartingRoom=true;
    }
    }
    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        std::cerr << "Error: Could not load " << initStateFile << "\n";
        delete[] inventory;
        delete[] horizontalConn;
        return 1;
    }}
    else if(gameChoice==2){
    if(!loadGameStateFromFile("out/savegame.txt",playerFloor, playerRoom,energy, time, score,inventory, inventoryCount,objectives, emergencyTripsLeft,roomEntities, entityCounts)){
        cout<<"No valid save found."<<endl;
        delete[] inventory;
        delete[] horizontalConn;
        return 1;
    }}
    std::cout << "===========================================\n";
    std::cout << " THE LAST TRAIN - SIMULATION INITIALIZED   \n";
    std::cout << "===========================================\n";

    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);
    delete[] inventory;
    delete[] horizontalConn;
    return 0;
}
