#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <string>
using namespace std;

/* ---------------- CONSTANTS ---------------- */
const int ROWS = 10;
const int COLS = 20;

/* ---------------- GLOBALS ---------------- */
char mapGrid[ROWS][COLS];

int playerX, playerY;
int enemyX, enemyY;

int playerHealth;
int enemyHealth;

string playerName;
int bestHealth = 0;

/* ---------------- PROTOTYPES ---------------- */
void resetGame();
void initMap();
void drawMap();
void movePlayer(char ch);
void moveEnemy();
bool canShoot();
void loadPlayerData();
void savePlayerData(int remainingHealth);

/* ---------------- FILE HANDLING ---------------- */

// Load best health from file
void loadPlayerData() {
    ifstream file(playerName + ".txt");
    if (file.is_open()) {
        string temp;
        file >> temp >> temp;      // Player Name:
        file >> temp;              // name
        file >> temp >> temp >> bestHealth; // Best Health:
        file.close();
    }
    else {
        bestHealth = 0;
    }
}

// Save best health if better
void savePlayerData(int remainingHealth) {
    if (remainingHealth > bestHealth) {
        ofstream file(playerName + ".txt");
        file << "Player Name: " << playerName << endl;
        file << "Best Health: " << remainingHealth << endl;
        file.close();
    }
}

/* ---------------- GAME SETUP ---------------- */

void resetGame() {
    playerX = 1; playerY = 1;
    enemyX = ROWS - 2;
    enemyY = COLS - 2;

    playerHealth = 100;
    enemyHealth = 100;

    initMap();
}

void initMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1)
                mapGrid[i][j] = '#';
            else
                mapGrid[i][j] = '.';
        }
    }

    for (int i = 0; i < 20; i++) {
        int x = rand() % (ROWS - 2) + 1;
        int y = rand() % (COLS - 2) + 1;

        if ((x != playerX || y != playerY) &&
            (x != enemyX || y != enemyY))
            mapGrid[x][y] = '#';
    }

    mapGrid[playerX][playerY] = 'P';
    mapGrid[enemyX][enemyY] = 'E';
}

/* ---------------- DRAW ---------------- */

void drawMap() {
    system("cls");

    cout << "====== CONSOLE TACTICAL SHOOTER ======\n";
    cout << "Player: " << playerName << endl;
    cout << "Health: " << playerHealth << "% | Enemy: " << enemyHealth << "%\n";
    cout << "Best Record: " << bestHealth << "%\n";
    cout << "W A S D = Move | F = Fire | Q = Quit\n\n";

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++)
            cout << mapGrid[i][j];
        cout << endl;
    }

    if (canShoot())
        cout << "\nEnemy in sight! Press F to fire!";
}

/* ---------------- PLAYER ---------------- */

void movePlayer(char ch) {
    int nx = playerX, ny = playerY;

    if (ch == 'w') nx--;
    if (ch == 's') nx++;
    if (ch == 'a') ny--;
    if (ch == 'd') ny++;

    if (mapGrid[nx][ny] == '.') {
        mapGrid[playerX][playerY] = '.';
        playerX = nx; playerY = ny;
        mapGrid[playerX][playerY] = 'P';
    }
}

/* ---------------- ENEMY ---------------- */

void moveEnemy() {
    int dir = rand() % 4;
    int nx = enemyX, ny = enemyY;

    if (dir == 0) nx--;
    if (dir == 1) nx++;
    if (dir == 2) ny--;
    if (dir == 3) ny++;

    if (mapGrid[nx][ny] == '.') {
        mapGrid[enemyX][enemyY] = '.';
        enemyX = nx; enemyY = ny;
        mapGrid[enemyX][enemyY] = 'E';
    }
}

/* ---------------- SHOOTING ---------------- */

bool canShoot() {
    if (playerX == enemyX) {
        for (int y = min(playerY, enemyY) + 1; y < max(playerY, enemyY); y++)
            if (mapGrid[playerX][y] == '#') return false;
        return true;
    }

    if (playerY == enemyY) {
        for (int x = min(playerX, enemyX) + 1; x < max(playerX, enemyX); x++)
            if (mapGrid[x][playerY] == '#') return false;
        return true;
    }
    return false;
}

/* ---------------- GAME LOOP ---------------- */

int playGame() {
    char ch;
    int enemyMoveCounter = 0;

    while (true) {
        drawMap();

        if (playerHealth <= 0) return 0;
        if (enemyHealth <= 0) return 1;

        if (_kbhit()) {
            ch = _getch();

            if (ch == 'q') return -1;

            if (ch == 'f' && canShoot())
                enemyHealth -= 20;
            else
                movePlayer(ch);
        }

        enemyMoveCounter++;
        if (enemyMoveCounter >= 4) { // enemy slower
            moveEnemy();
            enemyMoveCounter = 0;
        }

        if (canShoot())
            playerHealth -= 10;

        Sleep(250);
    }
}

/* ---------------- MAIN ---------------- */

int main() {
    srand(time(0));

    cout << "Enter Player Name: ";
    cin >> playerName;

    loadPlayerData();

    char choice;

    while (true) {

        loadPlayerData();   // 👈 FIX: read latest best score
        resetGame();        // new match start

        int result = playGame();

        system("cls");

        cout << "=========== GAME RESULT ===========\n\n";

        if (result == 1)
            cout << "🎉 YOU WON THE GAME!\n";
        else if (result == 0)
            cout << "💀 ENEMY WON THE GAME!\n";
        else
            cout << "GAME EXITED.\n";

        cout << "\nRemaining Health:\n";
        cout << "Player: " << max(playerHealth, 0) << "%\n";
        cout << "Enemy : " << max(enemyHealth, 0) << "%\n";

        savePlayerData(max(playerHealth, 0));  // save if better

        cout << "\n\nPress R to Play Again";
        cout << "\nPress Q to Quit";

        while (true) {
            char choice = _getch();

            if (choice == 'r' || choice == 'R')
                break;      // restart loop
            else if (choice == 'q' || choice == 'Q')
                return 0;   // exit
        }
    }

}




