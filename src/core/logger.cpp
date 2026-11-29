#include "logger.h"
#include "util.h"
#include <fstream>
#include<iomanip>
//we use this because we cannot using fstream withfile namespace
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables

void startSessionAudit(const char* filename){
    if(filename==nullptr){
        return;
    }
    ofstream file(filename);
    if(!file.is_open()){
        return;
    }
    file<<"===== SESSION AUDIT =====" << endl;
    file<<"Action | Floor | Room | Energy | Time | Score" << endl;
    file.close();
}
void logSessionAudit(const char* filename,
                     const char* action,
                     int playerFloor, int playerRoom,
                     int energy, int time, int score){
    if(filename==nullptr || action==nullptr ||playerFloor < 1 || playerFloor > NUM_FLOORS ||playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||energy < 0 || energy > MAX_ENERGY ||
       time < 0 || time > MAX_TIME ||score < 0 || score > MAX_SCORE){
        return;
    }
    ofstream file(filename, ios::app);
    if(!file.is_open()){
        return;
    }
    file << action << " | "<< playerFloor << " | "<< playerRoom << " | "<< energy << " | "<< time << " | "<< score << endl;
    file.close();
}

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
//as per always validation comes first
if(filename==nullptr || playerFloor<1 || playerFloor>NUM_FLOORS ||playerRoom<1 || playerRoom>ROOMS_PER_FLOOR || energy<0 || energy>MAX_ENERGY ||time<0 || time>MAX_TIME ||score<0 || score>MAX_SCORE ||inventory==nullptr ||inventoryCount<0 ||inventoryCount>MAX_INVENTORY_CAPACITY ||objectives==nullptr ||emergencyTripsLeft<0 || emergencyTripsLeft>MAX_EMERGENCY_TRIPS ||roomEntities==nullptr || entityCounts==nullptr){
    return false;
}
//validating the no of entities in the entity room
for(int i=0;i<NUM_FLOORS;i++){
    for(int j=0;j<ROOMS_PER_FLOOR;j++){
        if(entityCounts[i][j]>MAX_ENTITIES_PER_ROOM || entityCounts[i][j]<0){
            return false;
        }
    }
}
//now opening file 
ofstream file(filename);
//checking if file is not openening
if(!file.is_open()){
    return false;
}
// now we are going to write title to our file
file<<setfill('=')<<setw(40)<<""<<endl;
file<<setfill(' ')<<setw(10)<<" LAST TRAIN : RECOVERY LOG "<<setfill(' ')<<setw(10)<<""<<endl;
file<<setfill('=')<<setw(40)<<""<<endl;
//writing information abfile player 
file<<"---Operator Location---"<<endl;
file<<"Floor: "<<playerFloor<<endl;
file<<"Room: "<<playerRoom<<endl;
//writing abfile survival metrices 
file<<"\n---Survival Metrices---"<<endl;
file<<"Energy: "<<energy<<endl;
file<<"Time: "<<time<<endl;
file<<"Score: "<<score<<endl;
//writing already equipped items 
file<<"\n---Equipment Manifest---"<<endl;
file<<"Inventory:";
for(int i=0;i<inventoryCount;i++){
    file<<" "<<inventory[i];
}
//now writing mission checklist that player has completed or not completed what objectives 
file<<"\n---Mission CheckPoint---"<<endl;
file<<"Objectives";
for(int i=0;i<NUM_OBJECTIVES;i++){
    file<<" "<<objectives[i];
}
//now storing faculty status
file<<"\n---Faculty Status---"<<endl;
file<<"EmergencyTrips: "<<emergencyTripsLeft<<endl;
//now storing entity counts in building state
file<<"---Building State---"<<endl;
file<<"Entity Counts:"<<endl;
for(int i=0;i<NUM_FLOORS;i++){
    for(int j=0;j<ROOMS_PER_FLOOR;j++){
        file<<entityCounts[i][j]<<" ";
    }
    //new line
    file<<"\n";
}
//saving all rooms entities 
file<<"Room Entities:"<<endl;
for(int i=0;i<NUM_FLOORS;i++){
    for(int j=0;j<ROOMS_PER_FLOOR;j++){
        for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++){
            file<<" "<<roomEntities[i][j][k];
        }
        file<<"\n";
    }
}
//now displaying the end of recovery log
file<<"\n";
file<<setfill('=')<<setw(40)<<""<<endl;
file<<setfill(' ')<<setw(10)<<" End Of Recovery Log "<<setfill(' ')<<setw(10)<<""<<endl;
file<<setfill('=')<<setw(40)<<""<<endl;
//now closing file 
file.close();
//checking weather saving failed or not 
return !file.fail();
}
bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
// Validation weather given address of arrays are valid or not 
    if (filename==nullptr || inventory==nullptr ||objectives==nullptr ||roomEntities==nullptr || entityCounts==nullptr){
        return false;
    }
    // Opening file for leading values
    ifstream file(filename);
    if (!file.is_open()){
        return false;
    }
    //temprorary arrays exactly for same purpose of safetythat we will pass to main function after full validationprocess
    char tempInventory[MAX_INVENTORY_CAPACITY]={};
    bool tempObjectives[NUM_OBJECTIVES]={};
    char tempEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM]={};
    int tempCounts[NUM_FLOORS][ROOMS_PER_FLOOR]={};
    // Temporary variables we created for seftey that we will pass tu main function parameter after full validating process
    int instantFloor = 0, instantRoom =0 ,instantEnergy = 0, instantTime = 0, instantScore = 0, instantEmergencyTrips = 0, tempInventoryCount = 0;
    //line must have max line lenght not more than that if line is more than that we will ignore next part 
    char line[MAX_LINE_LEN];
    //declaring variables that helped later in function 
    int location;
    int number;
    //we make these to make sure save file contain every important section 
    bool locationFound=false;
    bool survivalFound=false;
    bool inventoryFound=false;
    bool objectivesFound=false;
    bool facultyFound=false;
    bool buildingFound=false;
    // now we are reading file line by line till the file is not finished 
    while (file.getline(line, MAX_LINE_LEN)){
    int lineLength=0;
    while(line[lineLength]!='\0'){
        lineLength++;
    }
    if(lineLength>0 && line[lineLength-1]=='\r'){
        line[lineLength-1]='\0';
    }
    // finding heading of operator location 
    if (stringEquals(line,"---Operator Location---")){
        //checking if reading line got not successfull
        if (!file.getline(line, MAX_LINE_LEN)){
            return false;
        }
        int locationLength=0;
        while(line[locationLength]!='\0'){
           locationLength++;
        }
        if(locationLength>0 && line[locationLength-1]=='\r'){
           line[locationLength-1]='\0';
        }
        location=0;
        while(line[location]!=':' && line[location]!='\0'){
            location++;
        }
         //checking if we donot find : in line
        if (line[location]!=':'){
            return false;
        }
        //b/c floor number is later than this location so we do one plus
        location++;
        while(line[location]==' '){
            location++;
        }
        number=0;
        if(line[location]<'0' || line[location]>'9'){
            return false;
        }
        while(line[location]>='0' && line[location]<='9'){
            number=number*10+(line[location]-'0');
            location++;
        }
        instantFloor=number;
        //now we are reading room here
        if (!file.getline(line,MAX_LINE_LEN)){
            return false;
        }
        int j=0;
        while(line[j]!='\0'){
           j++;
        }
        if(j>0 && line[j-1]=='\r'){
            line[j-1]='\0';
        }
        location=0;
        while(line[location]!=':' && line[location]!='\0'){
            location++;
        }
        if (line[location]!=':'){
            return false;
        }
        location++;
        while(line[location]==' '){
            location++;
        }
        number=0;
        if(line[location]<'0' || line[location]>'9'){
            return false;
        }
        while(line[location]>='0' && line[location]<='9'){
            number=number*10+(line[location]-'0');
            location++;
        }
        instantRoom=number;
        locationFound=true;
    }
    //now moving t find survival metrices headings
    else if(stringEquals(line,"---Survival Metrices---")){
        //now writing code to read score,energy and time
        for (int i=0;i<3;i++){
            if(!file.getline(line,MAX_LINE_LEN)){
                return false;
            }
            int j=0;
            while(line[j]!='\0'){
                j++;
            }
            if(j>0 && line[j-1]=='\r'){
               line[j-1]='\0';
            }
            location=0;
            while(line[location]!=':' && line[location]!='\0'){
                location++;}
            if(line[location]!=':'){
                return false;
            }
            location++;
            while(line[location]==' '){
                location++;}
            number=0;
            if (line[location]<'0' || line[location]>'9'){
                return false;}
            while (line[location]>='0' && line[location]<='9'){
                number=number*10+(line[location]-'0');
                location++;
            }
            if(i==0){
                instantEnergy=number;
            }
            else if (i==1){
                instantTime=number;
            }
            else{
                instantScore=number;
            }
            }
            survivalFound=true;
    }
    //again finding heading of Equipment Manifest
    else if(stringEquals(line,"---Equipment Manifest---")){
         if(!file.getline(line,MAX_LINE_LEN)){
            return false;}
        int m=0;
        while(line[m]!='\0'){
           m++;
        }
        if(m>0 && line[m-1]=='\r'){
            line[m-1]='\0';
        }
        // Inventory label has 10 characters
        location=10;
        if(line[0]!='I' || line[1]!='n' || line[2]!='v' || line[3]!='e' || line[4]!='n' || line[5]!='t' ||line[6]!='o' || line[7]!='r' || line[8]!='y' ||line[9]!=':'){
            return false;
        }
        while(line[location]!='\0'){
            if(line[location]!=' '){
                if (tempInventoryCount>=MAX_INVENTORY_CAPACITY){
                    return false;}
                tempInventory[tempInventoryCount]=line[location];
                tempInventoryCount++;
                }
            location++;
            }
            inventoryFound=true;
        }
    //again finding heading of mission checkpoint
    else if(stringEquals(line,"---Mission CheckPoint---")){
        if(!file.getline(line,MAX_LINE_LEN)){
            return false;
        }
        int j=0;
        while(line[j]!='\0'){
           j++;
        }
        if(j>0 && line[j-1]=='\r'){
            line[j-1]='\0';
        }
        //this will help that correct objective line is being read
        if(line[0]!='O' || line[1]!='b' || line[2]!='j' ||line[3]!='e' || line[4]!='c' || line[5]!='t' ||line[6]!='i' || line[7]!='v' || line[8]!='e' ||line[9]!='s'){
            return false;
        }
        // Objectives label has 10 characters.
        location=10;
        int objectiveIndex=0;
        while(line[location]!='\0' &&
            objectiveIndex < NUM_OBJECTIVES){
            if (line[location]=='0' || line[location]=='1'){
                tempObjectives[objectiveIndex]=(line[location]=='1');
                objectiveIndex++;
            }
            else if (line[location] != ' '){
                return false;
            }
            location++;
        }
        if(objectiveIndex!=NUM_OBJECTIVES){
            return false;
        }
        objectivesFound=true;
        }
    //now again checking for faculty status
    else if(stringEquals(line,"---Faculty Status---")){
        if(!file.getline(line, MAX_LINE_LEN)){
            return false;
        }
        int t=0;
        while(line[t]!='\0'){
           t++;
        }
        if(t>0 && line[t-1]=='\r'){
            line[t-1]='\0';
        }
        if(line[0]!='E' || line[1]!='m' || line[2]!='e' ||line[3]!='r' || line[4]!='g' || line[5]!='e' ||line[6]!='n' || line[7]!='c' || line[8]!='y' ||line[9]!='T' || line[10]!='r' || line[11]!='i' || line[12]!='p' || line[13]!='s' || line[14]!=':'){
            return false;
        }
        location=0;
        while(line[location]!=':' && line[location]!='\0'){
            location++;
        }
        if(line[location]!=':'){
            return false;
        }
        location++;
        while(line[location]==' '){
            location++;
        }
        number=0;
        if(line[location]<'0' || line[location]>'9'){
            return false;
        }
        while(line[location]>='0' && line[location]<='9'){
            number=number*10+(line[location]-'0');
            location++;
        }
        instantEmergencyTrips=number;
        facultyFound=true;
    }
    //now again finding for building state
    else if (stringEquals(line, "---Building State---")){
        // Read Entity Counts header
        if(!file.getline(line,MAX_LINE_LEN)){
            return false;
        }
        int n=0;
        while(line[n]!='\0'){
           n++;
        }
        if(n>0 && line[n-1]=='\r'){
            line[n-1]='\0';
        }
        if(!stringEquals(line,"Entity Counts:")){
            return false;
        }
        //reads ythe counts from each room 
        for(int i=0; i<NUM_FLOORS;i++){
            if(!file.getline(line,MAX_LINE_LEN)){
                 return false;
            }
            int r=0;
            while(line[r]!='\0'){
               r++;
            }
            if(r>0 && line[r-1]=='\r'){
               line[r-1]='\0';
            } 
            location=0;
            for(int j=0;j<ROOMS_PER_FLOOR;j++){
                while(line[location]==' '){
                    location++;
                }
                if(line[location]<'0' || line[location]>'9'){
                    return false;
                }
                number=0;
                while(line[location]>='0'&&line[location]<='9'){
                    number=number*10+(line[location]-'0');
                    location++;
                } 
                if(number>MAX_ENTITIES_PER_ROOM|| number<0){
                    return false;
                }
                tempCounts[i][j]=number;
            }
        }
        
        //now moving forward to read room entites header
        if(!file.getline(line,MAX_LINE_LEN)){
            return false;
        }
        int p=0;
        while(line[p]!='\0'){
           p++;
        }
        if(p>0 && line[p-1]=='\r'){
            line[p-1]='\0';
        }
        if(!stringEquals(line,"Room Entities:"))
            return false;
        //now reading entities of every room
        for(int i=0;i<NUM_FLOORS;i++){
            for (int j=0;j<ROOMS_PER_FLOOR;j++){
                if (!file.getline(line,MAX_LINE_LEN)){
                    return false;
                }
                int q=0;
                while(line[q] != '\0'){ 
                    q++;
                }
                if(q>0 && line[q-1]=='\r'){
                    line[q-1]='\0';
                }
                location=0;
                for (int k=0;k<MAX_ENTITIES_PER_ROOM;k++){
                    if (line[location]!= ' '){
                        return false;
                    }
                    location++;
                    if(line[location]=='\0'){
                        return false;
                    }
                    tempEntities[i][j][k]=line[location];
                    location++;
                }
            }
        }
        buildingFound=true;
    }
}
if(!locationFound || !survivalFound || !inventoryFound || !objectivesFound ||!facultyFound || !buildingFound){
    return false;
}
// Check loaded values.
if (instantFloor<1 || instantFloor>NUM_FLOORS || instantRoom<1 || instantRoom> ROOMS_PER_FLOOR || instantEnergy<0 || instantEnergy>MAX_ENERGY ||instantTime<0 || instantTime>MAX_TIME || instantScore<0 || instantScore>MAX_SCORE ||instantEmergencyTrips <0 || instantEmergencyTrips>MAX_EMERGENCY_TRIPS){
    return false;
}
   //now validating entity counts
    for (int i=0;i<NUM_FLOORS;i++){
        for (int j=0;j<ROOMS_PER_FLOOR;j++){
            int actualCount=0;
            for (int k=0;k<MAX_ENTITIES_PER_ROOM;k++){
                if(tempEntities[i][j][k]!=' '){
                actualCount++;
                }
        }
        if (actualCount != tempCounts[i][j]){
            return false;
        }
        }
    }
    //now after all validation copying temporary to actual ones
    energy=instantEnergy;
    time=instantTime;
    score=instantScore;
    playerFloor=instantFloor;
    playerRoom=instantRoom;
    emergencyTripsLeft=instantEmergencyTrips;
    inventoryCount=tempInventoryCount;
    for(int i=0;i<inventoryCount;i++){
        inventory[i]=tempInventory[i];
    }
    for(int i=0; i<NUM_OBJECTIVES;i++){
        objectives[i]=tempObjectives[i];
    }
    for(int i=0; i<NUM_FLOORS;i++){
        for (int j=0; j<ROOMS_PER_FLOOR;j++){
            entityCounts[i][j]=tempCounts[i][j];
            for (int k=0;k<MAX_ENTITIES_PER_ROOM;k++){
                roomEntities[i][j][k]=tempEntities[i][j][k];
            }
        }
    }
    //closing file 
    file.close();
    //everything fine so return true then
    return true;
}
//function for writing game summary
void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
if(filename==nullptr || score<0 || score>MAX_SCORE || remainingEnergy<0 || remainingEnergy>MAX_ENERGY || remainingTime<0 || remainingTime>MAX_TIME || objectives==nullptr){
    return;
}
//making array of objective names exactly on same order as original objectives[] also the actual array doest store their name it just store status like true or false
const char* objectiveNames[NUM_OBJECTIVES]={
        "Master Key","Clue 4","Clue 2","Clue 7","Cabinet Unlocked","Train Key","Fuse Collected","Fuse Installed","Lift Pass","Lift 2 Activated","Passenger Rescued",
        "Cat Carrier","Cat Secured","Train Prepared","Mission Won","Mission Failed"
    };
ofstream file(filename);
if(!file.is_open()){
    return;
}

//counting objectives that are completed 
int completedObjectives=0;
int remainingObjectives=0;
int objectiveCounter=0;
while(objectiveCounter<NUM_OBJECTIVES-2){
    if(objectives[objectiveCounter]==true){
        completedObjectives+=1;
    }
    objectiveCounter++;
}
//finding remaining objectives 
remainingObjectives=(NUM_OBJECTIVES-2)-completedObjectives;
//now writing the diplay header
file<<setfill('=')<<setw(40)<<""<<endl;
file<<setfill(' ')<<setw(10)<<" LAST TRAIN : GAME SUMMARY REPORT "<<endl;
file<<setfill('=')<<setw(40)<<""<<endl;

//now writing game result to file
    file<<"--- Mission Result ---"<<endl;
    if (victory==true){
        file<<"Result: VICTORY"<<endl;
    }
    else{
        file<<"Result: DEFEAT"<<endl;
    }
    // Writing final report
    file<<"\n";
    file<<"--- Final Statistics ---"<<endl;
    file<<"Final Score: " << score<<endl;
    file<<"Remaining Energy: "<<remainingEnergy<<endl;
    file<<"Remaining Time: "<<remainingTime<<endl;
    // Writing the brief summary of objectives 
    file<<"\n--- Objective Summary ---"<<endl;
    file << "Completed Objectives: "<<completedObjectives<< endl;
    file << "Pending Objectives: "<<remainingObjectives<<endl;
    // now displaying player the objectives that are complete
    file<<"\n--- Completed Objectives ---"<<endl;
    bool foundCompleted=false;
    for (int i=0;i<NUM_OBJECTIVES-2;i++){
        if (objectives[i] == true){
            file<<"[COMPLETED] "<<objectiveNames[i]<<endl;
            foundCompleted=true;
        }
    }
    if(foundCompleted==false){
        file<<"No objectives completed."<<endl;
    }
    // Displaying player pending objectives 
    file<<"\n--- Pending Objectives ---"<<endl;
    bool foundPending=false;
    for(int i=0;i<NUM_OBJECTIVES-2;i++){
        if (objectives[i]==false){
            file<<"[PENDING] "<< objectiveNames[i] << endl;
            foundPending = true;
        }
    }
    if(foundPending==false){
        file<<"No pending objectives found."<<endl;
    }
    file<<"\n";
    file<<setfill('=')<<setw(45)<<""<<endl;
    file<<setfill(' ')<<setw(10)<<" END OF GAME SUMMARY REPORT " << endl;
    file<<setfill('=')<<setw(45)<<""<<endl;
    // Closing file after committing all changes 
    file << "\n--- Session Audit ---\n";
    ifstream audit("out/session_audit.txt");
    if(audit.is_open()){
        file << audit.rdbuf();
        audit.close(); 
    }
    else{
        file << "No session audit available.\n";
    }
    file.close();
    if(file.fail()){
        return;
    }
}
