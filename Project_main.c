#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Project_header.h"
Player players[MAX_PLAYERS];
GameMaster games[MAX_GAMES];
GameSession sessions[MAX_GAME_SESSIONS];
Guest guests[MAX_GUESTS];
int playerCount = 0;  // Actual No. of player recods in any session in data
int gameCount = 0;    // Actual No. of games in records in data
int sessionCount = 0; // No. of sessions in data racords
int guestCount = 0;
// Save data to binary files
void saveData()
{
    FILE *fp;
    // Save players
    fp = fopen("players.dat", "wb");
    if (fp != NULL)
    {
        fwrite(&playerCount, sizeof(int), 1, fp);
        fwrite(players, sizeof(Player), playerCount, fp);
        fclose(fp);
        printf("Saved %d players.\n", playerCount);
    }
    // Save games
    fp = fopen("games.dat", "wb");
    if (fp != NULL)
    {
        fwrite(&gameCount, sizeof(int), 1, fp);
        fwrite(games, sizeof(GameMaster), gameCount, fp);
        fclose(fp);
        printf("Saved %d games.\n", gameCount);
    }
    // Save sessions
    fp = fopen("sessions.dat", "wb");
    if (fp != NULL)
    {
        fwrite(&sessionCount, sizeof(int), 1, fp);
        fwrite(sessions, sizeof(GameSession), sessionCount, fp);
        fclose(fp);
        printf("Saved %d game sessions.\n", sessionCount);
    }
    // Save guests
    fp = fopen("guests.dat", "wb");
    if (fp != NULL)
    {
        fwrite(&guestCount, sizeof(int), 1, fp);
        fwrite(guests, sizeof(Guest), guestCount, fp);
        fclose(fp);
        printf("Saved %d guests.\n", guestCount);
    }
}
// Load data from binary files
void loadData()
{
    FILE *fp;
    // Load players
    fp = fopen("players.dat", "rb");
    if (fp == NULL)
    {
        printf("Error Occured While opening 'PLAYERS DATA' file ...!!!!!\n");
    }
    else
    {
        fread(&playerCount, sizeof(int), 1, fp);
        fread(players, sizeof(Player), playerCount, fp);
        fclose(fp);
    }
    // Load games
    fp = fopen("games.dat", "rb");
    if (fp != NULL)
    {
        fread(&gameCount, sizeof(int), 1, fp);
        fread(games, sizeof(GameMaster), gameCount, fp);
        fclose(fp);
    }
    else
    {
        printf("Error Occured While opening 'GAME DATA' file ...!!!!!\n");
    }
    // Load sessions
    fp = fopen("sessions.dat", "rb");
    if (fp != NULL)
    {
        fread(&sessionCount, sizeof(int), 1, fp);
        fread(sessions, sizeof(GameSession), sessionCount, fp);
        fclose(fp);
    }
    else
    {
        printf("Error Occured While opening 'SESSION DATA ' file ...!!!!!\n");
    }
    // Load guests
    fp = fopen("guests.dat", "rb");
    if (fp != NULL)
    {
        fread(&guestCount, sizeof(int), 1, fp);
        fread(guests, sizeof(Guest), guestCount, fp);
        fclose(fp);
    }
    else
    {
        printf("Error Occured While opening 'GUEST DATA' file ...!!!!!\n");
    }
}
// conversion of date in to correct format for printing
char *printDate(time_t date)
{
    char *datestr = malloc(11);
    if (!datestr)
        return NULL;

    struct tm *local_time = localtime(&date);

    if (local_time == NULL)
    {
        // Avoid segfault: fill with placeholder
        snprintf(datestr, 11, "INVALID");
        return datestr;
    }

    strftime(datestr, 11, "%Y-%m-%d", local_time);
    return datestr;
}
// Binary search for player (assumes sorted by playerId)
int binarySearchPlayer(time_t playerId)
{
    int left = 0, right = playerCount - 1, ans = -1, found = 0;
    while (left <= right && !found)
    {
        int mid = left + (right - left) / 2;
        if (players[mid].playerId == playerId)
        {
            ans = mid;
            found = 1;
        }
        if (players[mid].playerId < playerId)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return ans;
}
// Binary search for game
int binarySearchGame(int gameId)
{
    int ans = -1;
    for (int i = 0; i < gameCount; i++)
    {
        if (games[i].gameId == gameId)
        {
            ans = i;
        }
    }
    return ans;
}
int binarySearchGuest(time_t guestId)
{
    int left = 0, right = guestCount - 1, ans = -1, found = 0;
    while (left <= right && !found)
    {
        int mid = left + (right - left) / 2;
        if (guests[mid].guestId == guestId)
        {
            ans = mid;
            found = 1;
        }
        if (guests[mid].guestId < guestId)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return ans;
}
// Add new player
void addPlayer()
{
    if (playerCount >= MAX_PLAYERS)
    {
        printf("Player database is full!\n");
        return;
    }
    Player newPlayer;
    printf("\n\n============ Add New Player ===============\n\n");
    newPlayer.playerId = time(NULL);
    printf("Enter Player Name: ");
    getchar();
    fgets(newPlayer.name, MAX_NAME_LEN, stdin);
    newPlayer.name[strcspn(newPlayer.name, "\n")] = 0;

    newPlayer.registrationDate = time(NULL);

    newPlayer.gameCount = 0;
    int maxIdx = 0; // Index of the Game session with maximum playercount
    int maxPlayerCount = 0;
    for (int i = 0; i < sessionCount; i++)
    {
        if (sessions[i].playerCount > maxPlayerCount)
        {
            maxIdx = i;
            maxPlayerCount = sessions[i].playerCount;
        }
    }
    maxIdx = binarySearchGame(sessions[maxIdx].gameId);
    if (maxIdx != -1)
    {
        strcpy(newPlayer.gamePreferences, games[maxIdx].name);
    }
    else
    {
        strcpy(newPlayer.gamePreferences, "None");
    }
    // insertPlayer(newPlayer);
    players[playerCount++] = newPlayer;
    printf("Player added successfully with ID: %ld\n", newPlayer.playerId);
    printf("The game preference : %s\n\n", newPlayer.gamePreferences);
}
// function to add new guest
void addGuest(int gameId)
{
    Guest newGuest;
    newGuest.guestId = time(NULL);
    int gameIdx = binarySearchGame(gameId);
    if (gameIdx == -1)
    {
        printf("Game not found!\n");
        return;
    }
    printf("Enter Guest Name: ");
    getchar();
    fgets(newGuest.name, MAX_NAME_LEN, stdin);
    size_t len = strcspn(newGuest.name, "\n");
    newGuest.name[len] = '\0';

    newGuest.reg_date = time(NULL);

    newGuest.gameId = gameId;
    printf("Your Guest ID is %ld\n", newGuest.guestId);
    guests[guestCount++] = newGuest;
}
// Add new Game
void addGame()
{
    if (gameCount >= MAX_GAMES)
    {
        printf("Game database is full!\n");
        return;
    }

    GameMaster newGame;

    printf("\n\n=============== Add New Game ===============\n\n");
    newGame.gameId = gameCount;
    printf("Enter Game Name: ");
    getchar();
    fgets(newGame.name, MAX_NAME_LEN, stdin);
    newGame.name[strcspn(newGame.name, "\n")] = 0;

    printf("Enter Number of Players Required: ");
    scanf("%d", &newGame.playersRequired);

    games[gameCount++] = newGame;

    printf("\n✓ Game added successfully!\n");
    printf("Game ID: %d\n", newGame.gameId);
    printf("Game Name: %s\n", newGame.name);
    printf("Players Required: %d\n", newGame.playersRequired);
}
// Update game session when new user joins
void updateGameSession()
{
    int gameId, userId;
    char isRegistered;
    displayAllGames();
    printf("\n");
    printf("\n\n=============== Play Game ===============\n\n");
    printf("Enter Game ID: \n");
    scanf("%d", &gameId);
    int gameIdx = binarySearchGame(gameId);
    if (gameIdx == -1)
    {
        printf("Game not found!\n");
        return;
    }
    printf("Is user registered ? (y/n): ");
    scanf(" %c", &isRegistered);
    if (isRegistered == 'n' || isRegistered == 'N')
    {
        // Add as guest
        if (guestCount >= MAX_GUESTS)
        {
            printf("Guest database is full!\n");
        }
        else
        {
            addGuest(gameId);
            printf("Guest user added to game session.\n");
        }
    }
    // Check if player exists
    printf("Enter User/Guest ID: ");
    scanf("%d", &userId);
    int exists = 1;
    int playerIdx = binarySearchPlayer(userId);
    if (playerIdx == -1)
    {
        printf("\nPlayer not found!.\nSearching in Guest List....\n");
        exists = 0;
    }
    playerIdx = binarySearchGuest(userId);
    if (playerIdx == -1 && !exists)
    {
        printf("\nPlayer doesn't exist in the <database>..!!!\n");
    }
    else
    {
        // check if player already playing or not ?
        GameSession *session = NULL;
        int found = 0;
        for (int i = 0; i < sessionCount && !found; i++)
        {
            if (sessions[i].gameId == gameId && sessions[i].endDate == 0)
            {
                session = &sessions[i];
                for (int j = 0; (j < (session->playerCount - 1)) && !found; j++)
                {
                    if (session->playerIds[j] == userId)
                    {
                        printf("Player is Already Playing this Game...\n");
                        found = 1;
                    }
                }
            }
        }
        if (!found)
        {
            // Add to game session
            if (sessionCount >= MAX_GAME_SESSIONS)
            {
                printf("Game session database is full!\n");
            }
            else if (session == NULL)
            {
                // Create new session
                session = &sessions[sessionCount];
                session->sessionId = sessionCount;
                session->gameId = gameId;
                session->playerCount = 0;
                session->startDate = time(NULL);
                session->endDate = 0;
                sessionCount++;
            }
            else if (session->playerCount >= games[gameIdx].playersRequired)
            {
                // create new Session with the same Game Id
                printf("Game session is full!\nCreating new Session");
                session = &sessions[sessionCount];
                session->sessionId = sessionCount;
                session->gameId = gameId;
                session->playerCount = 0;
                session->startDate = time(NULL);
                session->endDate = 0;
                sessionCount++;
            }
            session->playerIds[session->playerCount] = userId;
            session->scores[session->playerCount] = 0;
            session->isActive[session->playerCount] = 1;
            session->playerCount++;
            printf("\nPlayer added to Game session successfully.\n");
        }
    }
    return;
}
void endGameSession()
{
    int sessionId;
    printf("Enter the Session Id : \n");
    scanf("%d", &sessionId);
    if (sessionId >= sessionCount)
    {
        printf("The Session doesn't Exist..!!!\n");
    }
    GameRecord record;
    for (int i = 0; i < sessions[sessionId].playerCount; i++)
    {
        printf("Enter the Score of Player(Game Id %ld) : \n", sessions[sessionId].playerIds[i]);
        scanf("%d", &(sessions[sessionId].scores[i]));
        record.gameId = sessions[sessionId].gameId;
        record.score = sessions[sessionId].scores[i];
        record.endDate = time(NULL);
        record.startDate = sessions[sessionId].startDate;
        int index = binarySearchPlayer(sessions[sessionId].playerIds[i]);
        if (index != -1 && players[index].gameCount < MAX_GAME_RECORDS)
        {
            players[index].gameRecords[players[index].gameCount++] = record;
        }
    }
    sessions[sessionId].endDate = time(NULL);
    return;
}
// Check and restrict guest users playing for more than 15 days
void checkGuestRegistration()
{
    printf("\n\n=============== Checking Guest Registration Status ===============\n\n");
    int restricted = 0;
    for (int i = 0; i < guestCount; i++)
    {
        if (time(NULL) - guests[i].reg_date > 10)
        {
            int gameId = guests[i].gameId;
            for (int k = 0; k < sessionCount; k++)
            {
                if (sessions[k].gameId == gameId)
                {
                    for (int j = 0; j < sessions[k].playerCount; j++)
                    {
                        if(sessions[k].playerIds[j] == guests[i].guestId)
                        {
                            int Idx = j+1;
                            while (Idx < sessions[k].playerCount)
                            {
                                sessions[k].playerIds[Idx - 1] = sessions[k].playerIds[Idx];
                                Idx++;
                            }
                            sessions[k].playerCount--;
                        }
                    }
                }
            }
            int index = i;
            while (index < guestCount - 1)
            {
                guests[index] = guests[index + 1];
                index++;
            }
            guestCount--;
            printf("Guest ID: %ld, Name: %s - RESTRICTED (Active for more than 2 days is removed.)\n",
                   guests[i].guestId, guests[i].name);
            printf("Registration required to continue playing!\n\n");

            restricted++;
        }
    }
    if (restricted == 0)
    {
        printf("No guests need registration restriction.\n");
    }
    else
    {
        printf("Total restricted guests: %d\n", restricted);
    }
    return;
}
// Delete any particular game
void deleteGame()
{
    int gameId;
    printf("Enter the Game ID of the game to be deleted : \n");
    scanf("%d", &gameId);
    int searchIdx = binarySearchGame(gameId);
    if (searchIdx == -1)
    {
        printf("Game Not Found !!!\n");
    }
    else
    {
        printf("Deleting '%s'\n", games[searchIdx].name);
        for (int i = searchIdx + 1; i < gameCount; i++)
        {
            games[i - 1] = games[i];
        }
        gameCount--;
        printf("The Game is removed Succesfully\n");
    }
    return;
}
// Search: Display games played by other players for game G played by player P
void searchPlayerGames()
{
    time_t playerId;
    int gameId;
    printf("\n\n================ Search Player Games ===============\n\n");
    printf("Enter Player ID (P): ");
    scanf("%ld", &playerId);
    printf("Enter Game ID (G): ");
    scanf("%d", &gameId);
    int playerIdx = binarySearchPlayer(playerId);
    if (playerIdx == -1)
    {
        printf("Player not found!\n");
    }
    else
    {
        printf("\nGames played by other players in game %d:\n", gameId);
        printf("%-10s %-30s %-15s %-10s\n", "PlayerID", "Name", "Game", "Score");
        printf("--------------------------------------------------------\n");
        for (int i = 0; i < sessionCount; i++)
        {
            if (sessions[i].gameId == gameId)
            {
                for (int j = 0; j < sessions[i].playerCount; j++)
                {
                    time_t pid = sessions[i].playerIds[j];
                    if (pid != playerId)
                    {
                        int idx = binarySearchPlayer(pid);
                        if (idx != -1)
                        {
                            int gIdx = binarySearchGame(gameId);
                            printf("%-10ld %-30s %-15s %-10d\n",
                                   players[idx].playerId,
                                   players[idx].name,
                                   games[gIdx].name,
                                   sessions[i].scores[j]);
                        }
                        else
                        {
                            int idx = binarySearchGuest(pid);
                            if (idx != -1)
                            {
                                int gIdx = binarySearchGame(gameId);
                                printf("%-10ld %-30s %-15s\n",
                                       guests[idx].guestId,
                                       guests[idx].name,
                                       games[gIdx].name);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}
// Sort games by prizes won
void sortGamesByPrizes()
{
    printf("\n\n=============== Games Sorted by Prizes Won ===============\n\n");
    int prizeCounts[MAX_GAMES] = {0};
    for (int i = 0; i < sessionCount; i++)
    {
        int gIdx = binarySearchGame(sessions[i].gameId);
        if (gIdx != -1)
        {
            for (int j = 0; j < sessions[i].playerCount; j++)
            {
                prizeCounts[gIdx] += sessions[i].scores[j];
            }
        }
    }
    // Bubble sort by prize count
    for (int i = 0; i < gameCount - 1; i++)
    {
        for (int j = 0; j < gameCount - i - 1; j++)
        {
            if (prizeCounts[j] < prizeCounts[j + 1])
            {
                int temp = prizeCounts[j];
                prizeCounts[j] = prizeCounts[j + 1];
                prizeCounts[j + 1] = temp;
                GameMaster tempGame = games[j];
                games[j] = games[j + 1];
                games[j + 1] = tempGame;
            }
        }
    }
    printf("%-10s %-30s %-15s\n", "GameID", "Name", "Total Prizes");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < gameCount; i++)
    {
        printf("%-10d %-30s %-15d\n",
               games[i].gameId,
               games[i].name,
               prizeCounts[i]);
    }
    return;
}
// Display top 5 games by active days
void displayTop5Games()
{
    printf("\n\n=============== Top 5 Games by Playing Days ===============\n\n");
    time_t totalDays[MAX_GAMES] = {0};
    for (int i = 0; i < sessionCount; i++)
    {
        int gIdx = binarySearchGame(sessions[i].gameId);
        if (gIdx != -1)
        {
            if (sessions[i].endDate == 0)
            {
                totalDays[i] = time(NULL) - sessions[i].startDate;
            }
            else
            {
                totalDays[i] = sessions[i].endDate - sessions[i].startDate;
            }
        }
    }
    // Create index array for sorting
    int indices[MAX_GAMES];
    for (int i = 0; i < gameCount; i++)
    {
        indices[i] = i;
    }
    // Sort indices by total days
    for (int i = 0; i < gameCount - 1; i++)
    {
        for (int j = 0; j < gameCount - i - 1; j++)
        {
            if (totalDays[indices[j]] < totalDays[indices[j + 1]])
            {
                int temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }
    printf("%-5s %-10s %-30s %-15s\n",
           "Rank", "GameID", "Name", "Total Days");
    printf("------------------------------------------------------------------------\n");
    int limit = gameCount < 5 ? gameCount : 5;
    for (int i = 0; i < limit; i++)
    {
        int idx = indices[i];
        printf("%-5d %-10d %-30s %-15ld\n",
               i + 1,
               games[idx].gameId,
               games[idx].name,
               (totalDays[idx] / 120));
    }
    return;
}
// Display players currently playing game G in descending order
void displayPlayersInGame()
{
    int gameId;
    printf("\n\n=============== Players in Game ===============\n\n");
    printf("Enter Game ID (G): ");
    scanf("%d", &gameId);
    int gameIdx = binarySearchGame(gameId);
    if (gameIdx == -1)
    {
        printf("Game not found!\n");
        return;
    }
    printf("\nPlayers currently playing '%s':\n", games[gameIdx].name);
    // Collect all players in this game
    time_t playerList[MAX_PLAYERS];
    int scores[MAX_PLAYERS];
    int count = 0;
    for (int i = 0; i < sessionCount; i++)
    {
        if (sessions[i].gameId == gameId && sessions[i].endDate == 0)
        {
            for (int j = 0; j < sessions[i].playerCount; j++)
            {
                playerList[count] = sessions[i].playerIds[j];
                scores[count] = sessions[i].scores[j];
                count++;
            }
        }
    }
    // Sort in descending order by score
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (scores[j] < scores[j + 1])
            {
                int temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
                int tempId = playerList[j];
                playerList[j] = playerList[j + 1];
                playerList[j + 1] = tempId;
            }
        }
    }
    printf("\n%-10s %-30s %-15s\n", "PlayerID", "Name", "Score");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        int idx = binarySearchPlayer(playerList[i]);
        if (idx != -1)
        {
            printf("%-10ld %-30s %-15d\n",
                   players[idx].playerId,
                   players[idx].name,
                   scores[i]);
        }
        else
        {
            idx = binarySearchGuest(playerList[i]);
            if (idx != -1)
            {
                printf("%-10ld %-30s %-15d\n",
                       guests[idx].guestId,
                       guests[idx].name,
                       scores[i]);
            }
        }
    }
    return;
}
// Display all players
void displayAllPlayers()
{
    printf("\n\n=============== All Players ===============\n\n\n");
    printf("--------------------------------------------------------------------------------\n");
    printf("%-10s %-30s %-15s %-30s\n",
           "PlayerID", "Name", "Reg Date", "Preferences");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < playerCount; i++)
    {
        char *reg_date = printDate(players[i].registrationDate);
        if (reg_date != NULL)
        {
            printf("%-10ld %-30s %-15s %-30s\n",
                   players[i].playerId,
                   players[i].name,
                   reg_date,
                   players[i].gamePreferences);
            free(reg_date);
        }
        else
        {
            printf("Error while allocating memory for date in displayAllPlayers() !!!\n");
        }
    }
    return;
}
// Display all Guests
void displayGuestList()
{
    printf("%-10s %-15s %-11s %-2s\n",
           "GuestID", "Name", "Reg Date", "Game");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < guestCount; i++)
    {
        char *reg_date = printDate(guests[i].reg_date);
        if (reg_date != NULL)
        {
            printf("%-10ld %-15s %-11s %-2d\n",
                   guests[i].guestId,
                   guests[i].name,
                   reg_date,
                   guests[i].gameId);
        }
        else
        {
            printf("Error while allocating memory for date in displayGuestList() !!!\n ");
        }
    }
    return;
}
// Display all games
void displayAllGames()
{
    printf("\n\n=============== All Games ===============\n\n");
    printf("%-10s %-30s %-15s\n", "GameID", "Name", "Players Req");
    printf("----------------------------------------------------------------\n");
    for (int i = 0; i < gameCount; i++)
    {
        printf("%-10d %-30s %-15d\n",
               games[i].gameId,
               games[i].name,
               games[i].playersRequired);
    }
    return;
}
// Display all sessions
void displayAllSessions()
{
    printf("\n\n=============== All Game Sessions ================\n\n");
    for (int i = 0; i < sessionCount; i++)
    {
        int gIdx = binarySearchGame(sessions[i].gameId);
        printf("\nSession ID: %d\n", sessions[i].sessionId);
        printf("Game: %s (ID: %d)\n",
               gIdx != -1 ? games[gIdx].name : "Unknown",
               sessions[i].gameId);
        char *start_date = printDate(sessions[i].startDate);
        if (start_date != NULL)
        {
            printf("Start Date: %s\n", start_date);
            free(start_date);
        }
        else
            printf("Error while allocating memory for date in displayGuestList() !!!\n ");
        if (sessions[i].endDate != 0)
        {
            char *end_date = printDate(sessions[i].endDate);
            if (end_date != NULL)
            {
                printf("End Date: %s\n", end_date);
                free(end_date);
            }
            else
                printf("Error while allocating memory for date in displayGuestList() !!!\n ");
        }
        else
        {
            printf("End Date: Ongoing \n");
        }
        printf("Players: %d\n", sessions[i].playerCount);
        for (int j = 0; j < sessions[i].playerCount; j++)
        {
            int pIdx = binarySearchPlayer(sessions[i].playerIds[j]);
            printf(" - %s (Score: %d, Days: %ld)\n",
                   pIdx != -1 ? players[pIdx].name : "Unknown",
                   sessions[i].scores[j],
                   ((sessions[i].endDate == 0 ? time(NULL) : sessions[i].endDate) - sessions[i].startDate) / 21600);
        }
        printf("-----------------------------------------------------------------\n");
    }
    return;
}
// Display active users playing more than K games
void displayActiveUsers()
{
    int K;
    printf("\n\n=============== Active Users ===============\n\n");
    printf("Enter minimum number of games (K): ");
    scanf("%d", &K);
    printf("\n%-10s %-30s %-15s\n", "PlayerID", "Name", "Active Games");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < playerCount; i++)
    {
        int activeGames = 0;
        for (int j = 0; j < sessionCount; j++)
        {
            if (sessions[j].endDate == 0)
            {
                for (int k = 0; k < sessions[j].playerCount; k++)
                {
                    if (sessions[j].playerIds[k] == players[i].playerId)
                    {
                        activeGames++;
                        break;
                    }
                }
            }
        }
        if (activeGames >= K)
        {
            printf("%-10ld %-30s %-15d\n",
                   players[i].playerId,
                   players[i].name,
                   activeGames);
        }
    }
}
// Allow a registered player to Quit game
void quitGame()
{
    time_t playerId;
    int gameId;

    printf("\n\n=============== Quit Game ===============\n\n");
    printf("Enter Player ID: ");
    scanf("%ld", &playerId);

    int playerIdx = binarySearchPlayer(playerId);
    if (playerIdx == -1)
    {
        printf("Player not found!\n");
        return;
    }

    printf("Enter Game ID to quit: ");
    scanf("%d", &gameId);

    int gameIdx = binarySearchGame(gameId);
    if (gameIdx == -1)
    {
        printf("Game not found!\n");
        return;
    }

    int found = 0;

    // Mark player as inactive in game sessions
    for (int i = 0; i < sessionCount && !found; i++)
    {
        if (sessions[i].gameId == gameId)
        {
            for (int j = 0; j < sessions[i].playerCount && !found; j++)
            {
                if (sessions[i].playerIds[j] == playerId)
                {
                    if (sessions[i].isActive[j] == 0)
                    {
                        printf("Player has already quit this game!\n");
                        return;
                    }

                    // Mark as inactive
                    sessions[i].isActive[j] = 0;

                    printf("\n✓ Player '%s' has quit game '%s'\n",
                           players[playerIdx].name,
                           games[gameIdx].name);
                    printf("Final Score: %d\n", sessions[i].scores[j]);
                    found = 1;
                }
            }
        }
    }

    if (found)
    {
        printf("\n✓ Player remains registered and can rejoin anytime!\n");
    }
    else
    {
        printf("Player is not currently playing this game!\n");
    }
    return;
}
void displayInactiveUsers()
{
    printf("\n=============== Inactive Users (Game-wise) ===============\n");
    for (int i = 0; i < gameCount; i++)
    {
        printf("\nGame: %s (ID: %d)\n", games[i].name, games[i].gameId);
        printf("%-10s %-30s %-15s\n", "PlayerID", "Name", "Status");
        printf("----------------------------------------------------\n");
        int found = 0;
        for (int j = 0; j < sessionCount; j++)
        {
            if (sessions[j].gameId == games[i].gameId &&
                sessions[j].endDate == 0)
            {
                for (int k = 0; k < sessions[j].playerCount; k++)
                {
                    int status = sessions[j].isActive[k];
                    if (!status)
                    {
                        time_t pid = sessions[j].playerIds[k];
                        int idx = binarySearchPlayer(pid);
                        if (idx != -1)
                        {
                            printf("%-10ld %-30s %-15s\n",
                                   players[idx].playerId,
                                   players[idx].name,
                                   "Incomplete");
                            found = 1;
                        }
                    }
                }
            }
        }
        if (!found)
        {
            printf("No inactive users for this game.\n");
        }
    }
}
int main()
{
    // saveData();
    loadData();
    unsigned int choice;
    do
    {
        system("clear");
        for (int i = 0; i < 117; i++)
            printf("=");
        printf("\n");
        printf("\n\t\t\t   Welcome to Satta Dekho,, Paise fooko ..! Gaming Platform\n\n ");
        printf("\b");
        for (int i = 0; i < 117; i++)
            printf("=");
        printf("\n\n");
        printf(">> Please select any one of the following options to login : \n\n");
        printf("0.Exit\n1.Player\n2.Game Master\n\n");
        printf("Enter the choice  (1 or 2):\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            userMenu();
            pauseScreen();
            break;
        case 2:
            masterMenu();
            pauseScreen();
            break;
        case 0:
            printf("┌─────────────────────────────────────────────────────────────┐\n");
            printf("│ 💾 SAVING DATA...                                           │\n");
            printf("└─────────────────────────────────────────────────────────────┘\n\n");
            saveData();
            printf("\n");
            printf("╔═══════════════════════════════════════════════════════════════╗\n");
            printf("║                                                               ║\n");
            printf("║ ✅ DATA SAVED SUCCESSFULLY!                                   ║\n");
            printf("║                                                               ║\n");
            printf("║ Thank you for using Gaming Platform! 🎮                       ║\n");
            printf("║ See you next time!                                            ║\n");
            printf("║                                                               ║\n");
            printf("╚═══════════════════════════════════════════════════════════════╝\n");
            printf("\nExiting....\n\n");
            printf("Exited Succesfully\n\n");
            break;
        default:
            printf("Invalid Input !!!!\n\n");
            printf("Please try again.....\n\n");
            printf("Press Enter to continue....\n");
            fflush(stdin);
            getchar();
            break;
        }
    } while (choice != 0);
    // saveData();
    return 1;
}
