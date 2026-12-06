#include <conio.h>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

char getKey() {
    int key = _getch();

    if (key == 'q') {
        return 'q';
    }

    if (key == 0 || key == 224) {
        int arrow = _getch();

        switch (arrow) {
            case 77: return 'r';
            case 75: return 'l';
            case 80: return 'd';
            case 72: return 'u';
        }
    }

    return '\0';
}

int main() {
    
    std::ifstream levelFile("level.txt");
    
    if (!levelFile){
        std::cerr << "File not found!\n";
        return 1;
        }
    std::vector<std::string> room;
    std::string line;

    while (std::getline(levelFile, line))
    {
        room.push_back(line);
    }
    
    if (room.empty() || room.front().empty()) {
    std::cerr << "The level is empty.\n";
    return 1;
    }

    const std::size_t expectedWidth = room.front().size();

    for (const std::string& row : room) {
        if (row.size() != expectedWidth){
            std::cerr << "Map incorrect! \n";
            return 1;
        }
    }

    for (const std::string& row : room){
        if (row[0] != '#' || row[row.size() - 1] != '#'){
            std::cerr << "All rows must be begin and end with walls.\n";
            return 1;
        }
    }
    for (char tile : room.front()) {
        if (tile != '#') {
            std::cerr << "The top row must be all walls.\n";
            return 1;
        }
    }

    for (char tile : room.back()) {
        if (tile != '#') {
            std::cerr << "The last row must be all walls.\n";
            return 1;
        }
    }

    int playerHealth = 100;
    int playerRow = -1;
    int playerCol = -1;
    bool hasKey = false;
    int guardRow = -1;
    int guardCol = -1;

    
    for(std::size_t row = 0; row < room.size(); ++row){
        for (std::size_t col = 0; col < room[row].size(); ++col){
            if(room[row][col] == '@'){
                playerCol = col;
                playerRow = row;
            } if(room[row][col] == 'G'){
                guardCol = col;
                guardRow = row;
                room[row][col] = '.';
            }
        }
    }

    if (playerRow == -1){
            std::cerr << "the level needs a player! \n";
            return 1;
        } else if (guardRow == -1){
            std::cerr << "the level needs a guard! \n";
            return 1;
        }
    
    const int guardStartCol = guardCol;
    const int guardEndCol = guardStartCol + 1;

    if (static_cast<std::size_t>(guardEndCol) >= room[guardRow].size() ||
    (room[guardRow][guardEndCol] != '.' &&
     room[guardRow][guardEndCol] != 'e')) {
    std::cerr << "The guard needs a floor or exit tile to its right.\n";
    return 1;
    }


    

    while (true) {
        std::cout << '\n';

        for (std::size_t row = 0; row < room.size(); ++row) {
            std::string displayRow = room[row];

            if (row == static_cast<std::size_t>(guardRow)) {
                displayRow[guardCol] = 'G';
            }

            std::cout << displayRow << '\n';
        }

        std::cout << "Player Health: " << playerHealth << '\n';
        std::cout << "Use the arrow keys to move or q to quit.\n";

        char command = getKey();

        if (command == 'q') {
            std::cout << "You quit!\n";
            break;
        }

        int nextRow = playerRow;
        int nextCol = playerCol;

        switch (command) {
            case 'r': ++nextCol; break;
            case 'l': --nextCol; break;
            case 'd': ++nextRow; break;
            case 'u': --nextRow; break;
            default: continue;
        }

        char destination = room[nextRow][nextCol];

        if (destination == '#') {
            playerHealth -= 10;

            if (playerHealth <= 0) {
                std::cout << "Player Health: " << playerHealth << '\n';
                std::cout << "You are dead.\n";
                break;
            }

            continue;
        }

        if (destination == 'e' && !hasKey) {
            std::cout << "The exit is locked. Find the key first.\n";
            continue;
        }

        room[playerRow][playerCol] = '.';
        playerRow = nextRow;
        playerCol = nextCol;
        room[playerRow][playerCol] = '@';

        if (destination == 'k') {
            hasKey = true;
            std::cout << "You picked up the key!\n";
        }

        if (destination == 'e') {
            std::cout << "You win!\n";
            break;
        }

        // Check whether the player stepped onto the guard's tile.
        if (playerRow == guardRow && playerCol == guardCol) {
            std::cout << "The guard caught you!\n";
            break;
        }

        if (guardCol == guardStartCol) {
            guardCol = guardEndCol;
        } else {
            guardCol = guardStartCol;
        }

        // Check whether the guard stepped onto the player's tile.
        if (playerRow == guardRow && playerCol == guardCol) {
            std::cout << "The guard caught you!\n";
            break;
        }
    }

    return 0;
}