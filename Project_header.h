#ifndef PROJECT_HEADER_H
#define PROJECT_HEADER_H
#define MAX_NAME_LEN 25
#define MAX_PLAYERS 200
#define MAX_GAMES 50
#define MAX_GUESTS 300
#define MAX_GAME_SESSIONS 50
#define MAX_GAME_RECORDS 50  //FOR PLAYER RECORDS
#define MAX_PLAYERS_PER_GAME 10

 //record of Games   
typedef struct {
    int gameId;
    int score;
    time_t startDate;
    time_t endDate;
} GameRecord;

 //record of players
typedef struct {
    time_t playerId; //player id
    char name[MAX_NAME_LEN];
    time_t registrationDate;
    GameRecord gameRecords[MAX_GAME_RECORDS];
    int gameCount;
    char gamePreferences[MAX_NAME_LEN];
} Player;

typedef struct {
    int gameId;
    char name[MAX_NAME_LEN];
    char type[20];
    int playersRequired;
} GameMaster;

typedef struct {
    int sessionId;
    int gameId;
    int playerCount;
    time_t endDate;
    time_t startDate;
    time_t playerIds[MAX_PLAYERS_PER_GAME];
    int scores[MAX_PLAYERS_PER_GAME];
    int isActive[MAX_PLAYERS_PER_GAME];
} GameSession; //Records of game  played

typedef struct {
    time_t guestId;
    char name[MAX_NAME_LEN];
    time_t reg_date;
    int gameId;
} Guest;


    

    
//Functions
void loadData();
void saveData();
void userMenu();
void masterMenu();
void pauseScreen();
char* printDate(time_t);

void addPlayer();              
void addGuest(int);            
void addGame();
void updateGameSession();      
void endGameSession();
void checkGuestRegistration();
void removeInactiveGuests();
void quitGame();
void deleteGame();

void sortGamesByPrizes();      
void displayTop5Games();       
void displayPlayersInGame();   
void displayAllPlayers();      
void displayAllGames();        
void displayAllSessions();     
void displayGuestList();
void displayActiveUsers();
void displayInactiveUsers();

int binarySearchPlayer(time_t playerId); 
int binarySearchGame(int gameId);        
int binarySearchGuest(time_t);
void searchPlayerGames();     

//Global arrays 

extern Player players[MAX_PLAYERS];
extern GameMaster games[MAX_GAMES];
extern GameSession sessions[MAX_GAME_SESSIONS];
extern Guest guests[MAX_GUESTS];
#endif