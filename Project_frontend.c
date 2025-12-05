#include <stdio.h>
#include <stdlib.h>
#include<time.h>
#include "Project_header.h"
// Function to pause and wait for user input
void pauseScreen()
{
    printf("\n\nPress Enter to continue...");
    getchar();
    getchar();
    system("clear");
}
void userMenu()
{
    int choice;
    do
    {
        printf("\n");
        printf("┌─────────────────────────────────────────────────────────────┐\n");
        printf("│ MAIN MENU                                                   │\n");
        printf("├─────────────────────────────────────────────────────────────┤\n");
        printf("│                                                             │\n");
        printf("│ 👤 REGISTRATION                                             │\n");
        printf("│                                                             │\n");
        printf("│   1. Register as New Player                                 │\n");
        printf("│                                                             │\n");
        printf("│ 🎮 GAMES                                                    │\n");
        printf("│                                                             │\n");
        printf("│   2. List of Available Games                                │\n");
        printf("│   3. Quit Game (Mark as Inactive)                           │\n");
        printf("│   4. Play Game                                              │\n");
        printf("│                                                             │\n");
        printf("│ 🔍 SEARCH & VIEW                                            │\n");
        printf("│                                                             │\n");
        printf("│   5. Display Players playing Game G played by Player P      │\n");
        printf("│   6. Show Players in a Game                                 │\n");
        printf("│                                                             │\n");
        printf("│ 🏆 RANKINGS & STATS                                         │\n");
        printf("│   7. Show Top 5 Games                                       │\n");
        printf("│   8. Show Games and Prizes                                  │\n");
        printf("│                                                             │\n");
        printf("│ 📊 LIST                                                     │\n");
        printf("│                                                             │\n");
        printf("│   9. Display All Players                                    │\n");
        printf("│                                                             │\n");
        printf("│ 💾 SYSTEM                                                   │\n");
        printf("│                                                             │\n");
        printf("│   0. Exit and Save                                          │\n");
        printf("│                                                             │\n");
        printf("└─────────────────────────────────────────────────────────────┘\n");
        printf("\n Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addPlayer();
            pauseScreen();
            break;
        case 2:
            displayAllGames();
            pauseScreen();
            break;
        case 3:
            quitGame();
            pauseScreen();
            break;
        case 4:
            updateGameSession();
            pauseScreen();
            break;
        case 5:
            searchPlayerGames();
            pauseScreen();
            break;
        case 6:
            displayPlayersInGame();
            pauseScreen();
            break;
        case 7:
            displayTop5Games();
            pauseScreen();
            break;
        case 8:
            sortGamesByPrizes();
            pauseScreen();
            break;
        case 9:
            displayAllPlayers();
            pauseScreen();
            break;
        case 0:
            printf("\n");
            printf("║                  Thank you for using Gaming Platform! 🎮                       ║\n");
            printf("║                            See you next time!                                  ║\n");
            printf("\n");
            break;
        default:
            printf("\n!!!!! Invalid choice! Please try again.\n");
            pauseScreen();
        }
    } while (choice != 0);
    return;
}
void masterMenu()
{
    int choice;
    do
    {
        printf("\n");
        printf("┌─────────────────────────────────────────────────────────────┐\n");
        printf("│ MASTER MENU                                                 │\n");
        printf("├─────────────────────────────────────────────────────────────┤\n");
        printf("│                                                             │\n");
        printf("│ 🎮 GAMES                                                    │\n");
        printf("│   1. Add Game                                               │\n");
        printf("│   2. Delete Game                                            │\n");
        printf("│   3. End Game Session                                       │\n");
        printf("│                                                             │\n");
        printf("│ 🔍 SEARCH & VIEW & VERIFY                                   │\n");
        printf("│                                                             │\n");
        printf("│   4. Display Active Users                                   │\n");
        printf("│   5. Display Inactive Users                                 │\n");
        printf("│   6. Check Guest Registration && Remove Restricted Guest    │\n");
        printf("│   7. Display All Sessions                                   │\n");
        printf("│   8. Search Player                                          │\n");
        printf("│   9. Search Game                                            │\n");
        printf("│   10. Show Guest List                                       │\n");
        printf("│                                                             │\n");
        printf("│ 💾 SYSTEM                                                   │\n");
        printf("│                                                             │\n");
        printf("│   0. Exit and Save                                          │\n");
        printf("│                                                             │\n");
        printf("└─────────────────────────────────────────────────────────────┘\n");
        printf("\n Enter your choice: \n\n");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            addGame();
            pauseScreen();
            break;
        case 2:
            deleteGame();
            pauseScreen();
            break;
        case 3:
            endGameSession();
            pauseScreen();
            break;
        case 4:
            displayActiveUsers();
            pauseScreen();
            break;
        case 5:
            displayInactiveUsers();
            pauseScreen();
            break;
        case 6:
            checkGuestRegistration();
            pauseScreen();
            break;
        case 7:
            displayAllSessions();
            pauseScreen();
            break;
        case 8:
            time_t playerId;
            int found;
            printf("Enter the Player ID : \n");
            scanf("%ld", &playerId);
            found = binarySearchPlayer(playerId);
            if (found == -1)
            {
                printf("Player Not Found !!!\n");
            }
            else
            {
                printf(">> Player Id : %ld\n>> Player Name : %s\n>> Registration Date : %s\n>> Game Preference : %s",
                    players[found].playerId,
                    players[found].name,
                    printDate(players[found].registrationDate),
                    players[found].gamePreferences);
                    for(int i = 0; i<players[found].gameCount ; i++)
                    {
                        printf("\n Game Id : %d \n",players[found].gameRecords[i].gameId);
                        printf("Score : %d\n",players[found].gameRecords[i].score);
                        char* start_date = printDate(players[found].gameRecords[i].startDate);
                        printf("Start date : %s",start_date);
                        char* end_date = printDate(players[found].gameRecords[i].endDate);
                        printf("End Date : %s",end_date);
                        free(start_date);
                        free(end_date);
                    }
            }
            pauseScreen();
            break;
        case 9:
            int gameId;
            printf("Enter the Game ID : \n");
            scanf("%d", &gameId);
            found = binarySearchGame(gameId);
            if (found == -1)
            {
                printf("Game Not Found !!!\n");
            }
            else
            {
                printf(">>Game Id : %d\n>>Game Name : %s\n>>Players Required : %d", games[found].gameId, games[found].name, games[found].playersRequired);
            }
            pauseScreen();
            break;
        case 10:
            displayGuestList();
            pauseScreen();
            break;
        case 0:
            printf("║                  Thank you for using Gaming Platform! 🎮                       ║\n");
            printf("║                            See you next time!                                  ║\n");
            break;
        default:
            printf("\n!!!!! Invalid choice! Please try again.\n");
            pauseScreen();
            break;
        }
    } while (choice != 0);
    return;
}