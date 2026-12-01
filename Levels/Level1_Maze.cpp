#include "../game.h"
#include <iostream>
#include <string>
using namespace std;

void Game::startBrowserLevel1() {
    level = 1;

    knightRow = 3;
    knightColumn = 1;

    mazeChallenge = 0;
    pendingRow = 0;
    pendingColumn = 0;
    pendingAction = 0;

    wallChallengeDone = false;
    boundaryChallengeDone = false;
    treasureChallengeDone = false;

    const char* rows[7] = {
        "#########",
        "#..$....#",
        "#.###...#",
        "#S..#...#",
        "###.#$###",
        "#...H...#",
        "#########"
    };

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 9; c++) {
            maze[r][c] = rows[r][c];
        }
    }

    maze[5][5] = 'E';

    browserStep = 1;
    browserAttempts = 0;
    browserWaiting = true;

    codeText =
        "maze[row][column]\n\n"
        "W = up\n"
        "A = left\n"
        "S = down\n"
        "D = right";

    setBrowserMessage(
        "LEVEL 1: THE OGRE'S GATE",
        "The knight must cross the maze to reach the castle.\n\n"
        "An ogre is guarding the path. Find the treasure marked '$' "
        "to encounter him.\n\n"
        "Use the movement keys to explore the maze.\n"
        "Watch out for walls and hazards.",
        "W = up   A = left   S = down   D = right",
        "movement"
    );
}

void Game::inputBrowserLevel1(const std::string& input) {

    string answer = input;

    // Convert input to lowercase and remove surrounding spaces.
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    while (!answer.empty() &&
           isspace((unsigned char)answer.front())) {
        answer.erase(0, 1);
    }

    while (!answer.empty() &&
           isspace((unsigned char)answer.back())) {
        answer.pop_back();
    }


    // CHALLENGE 1: THE OGRE'S ARRAY
    if (browserStep == 6) {

        if (answer == "princess") {

            score += 5;
            browserStep = 7;
            browserAttempts = 0;

            codeText =
                "char runes[3][4] = {\n"
                "    {'K', 'X', 'A', 'M'},\n"
                "    {'B', 'E', 'R', 'T'},\n"
                "    {'C', 'Y', 'F', 'N'}\n"
                "};\n\n"
                "void unlock(char runes[][4]) {\n"
                "    for (int row = 0; row < 3; row++) {\n"
                "        for (int col = 0; col < 4; col++) {\n"
                "            if (row == col) {\n"
                "                cout << runes[row][col];\n"
                "            }\n"
                "        }\n"
                "    }\n"
                "}";

            setBrowserMessage(
                "The ogre steps aside! +5 points",
                "The ogre studies your answer.\n\n"
                "\"You know how to trace an array and a loop. "
                "But can you solve one more?\"\n\n"
                "The ogre reveals a second challenge.\n"
                "This time, trace a two-dimensional array "
                "and nested loops.\n\n"
                "What does unlock(runes) print?",
                "Enter the output word:",
                "challenge"
            );

        } else {

            browserAttempts++;

            if (browserAttempts == 1) {
                setBrowserMessage(
                    "Not quite!",
                    "The loop begins with i = 1.\n\n"
                    "Which character is stored at index 1?",
                    "Trace the code and try again.",
                    "challenge"
                );
            }
            else if (browserAttempts == 2) {
                setBrowserMessage(
                    "Try tracing the loop",
                    "The loop increases i by 2 each time.\n\n"
                    "Follow the values of i in order.\n"
                    "Collect the characters printed at those indexes.",
                    "Enter the complete output word.",
                    "challenge"
                );
            }
            else {
                setBrowserMessage(
                    "Keep trying",
                    "Only the indexes visited by the loop are printed.\n"
                    "Keep the characters in their original order.",
                    "Try the output again.",
                    "challenge"
                );
            }
        }

        return;
    }


    // CHALLENGE 2: THE OGRE'S RUNE LOCK
    if (browserStep == 7) {

        if (answer == "key") {

            score += 5;
            treasureChallengeDone = true;
            browserStep = 8;
            browserAttempts = 0;

            codeText =
                "if (row == col) {\n"
                "    cout << runes[row][col];\n"
                "}\n\n"
                "The matching positions unlock the gate.";

            setBrowserMessage(
                "THE OGRE STEPS ASIDE! +5 points",
                "The final rune glows.\n\n"
                "\"You have solved my challenges. You may pass!\"\n\n"
                "The ogre moves away from the path.\n"
                "The exit is now accessible.\n\n"
                "The knight must still find his way out of the maze.",
                "Use W, A, S, or D to reach E.",
                "movement"
            );

        } else {

            browserAttempts++;

            if (browserAttempts == 1) {
                setBrowserMessage(
                    "Not quite!",
                    "Look at the condition inside the nested loops.\n\n"
                    "A character is printed only when row and col "
                    "have the same value.",
                    "Trace the matching positions.",
                    "challenge"
                );
            }
            else if (browserAttempts == 2) {
                setBrowserMessage(
                    "Follow the matching indexes",
                    "The outer loop controls row.\n"
                    "The inner loop controls col.\n\n"
                    "Find the positions where row == col.\n"
                    "Read the characters at those positions in order.",
                    "Enter the output word.",
                    "challenge"
                );
            }
            else {
                setBrowserMessage(
                    "Keep trying",
                    "Both loops begin at zero.\n\n"
                    "The condition determines which array positions "
                    "are printed.",
                    "Try the output again.",
                    "challenge"
                );
            }
        }

        return;
    }


    // MOVEMENT THROUGH THE MAZE
    if (browserStep == 1 || browserStep == 8) {

        if (answer.empty()) {
            return;
        }

        char direction = answer[0];

        int newRow = knightRow;
        int newColumn = knightColumn;

        if (direction == 'w') {
            newRow--;
        }
        else if (direction == 's') {
            newRow++;
        }
        else if (direction == 'a') {
            newColumn--;
        }
        else if (direction == 'd') {
            newColumn++;
        }
        else if (direction == 'q') {

            gameOver = true;

            setBrowserMessage(
                "Game ended",
                "You left the maze.",
                "Restart the game to play again.",
                "gameover"
            );

            return;
        }
        else {

            setBrowserMessage(
                "Invalid movement",
                "Use W, A, S, or D to move the knight.",
                "Enter a movement key.",
                "movement"
            );

            return;
        }


        // CHECK ARRAY BOUNDARIES
        if (newRow < 0 || newRow >= 7 ||
            newColumn < 0 || newColumn >= 9) {

            loseLife();

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "Outside the maze!",
                "The knight cannot move outside the array.\n\n"
                "The maze has 7 rows and 9 columns.\n"
                "Valid row indexes are 0 through 6.\n"
                "Valid column indexes are 0 through 8.\n\n"
                "You lost a life.",
                "Try another direction.",
                lives <= 0 ? "gameover" : "movement"
            );

            return;
        }


        // CHECK WALLS
        if (maze[newRow][newColumn] == '#') {

            loseLife();

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "Blocked by a wall!",
                "The knight cannot move through walls.\n\n"
                "The maze stores walls using '#'.\n"
                "You lost a life.",
                "Try another direction.",
                lives <= 0 ? "gameover" : "movement"
            );

            return;
        }


        // MOVE THE KNIGHT
        knightRow = newRow;
        knightColumn = newColumn;

        char destination = maze[knightRow][knightColumn];


        // FIRST $: REGULAR TREASURE
        if (destination == '$' &&
            knightRow == 1 && knightColumn == 3) {

            maze[knightRow][knightColumn] = '.';
            score += 10;

            setBrowserMessage(
                "Treasure collected! +10 points",
                "The knight found a treasure!\n\n"
                "He collected 10 bonus points.\n"
                "The treasure has been replaced with an empty path.\n\n"
                "There is still more to explore.",
                "Continue using W, A, S, or D.",
                "movement"
            );

            return;
        }


        // SECOND $: OGRE ENCOUNTER
        if (destination == '$' &&
            knightRow == 4 && knightColumn == 5) {

            maze[knightRow][knightColumn] = '.';

            browserStep = 6;
            browserAttempts = 0;

            codeText =
                "char a[16] = {\n"
                "    'X','P','A','R','Z','I','Q','N',\n"
                "    'M','C','Y','E','T','S','W','S'\n"
                "};\n\n"
                "void reveal(char a[]) {\n"
                "    for (int i = 1; i < 16; i += 2) {\n"
                "        cout << a[i];\n"
                "    }\n"
                "}";

            setBrowserMessage(
                "THE OGRE'S GATE",
                "The knight approaches the second treasure.\n\n"
                "Suddenly, an ogre appears!\n\n"
                "\"You want to pass? Figure out my code.\n"
                "Tell me what it prints, and I'll let you through.\"\n\n"
                "Trace the function reveal(a).\n"
                "What does it print?",
                "Enter the output word:",
                "challenge"
            );

            return;
        }


        // HAZARD
        if (destination == 'H') {

            loseLife();

            knightRow = 3;
            knightColumn = 1;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "BOOBYTRAP!",
                "The knight stepped into a hazard and lost a life.\n\n"
                "He has returned to the starting position.",
                "Try another path.",
                lives <= 0 ? "gameover" : "movement"
            );

            return;
        }


        // EXIT
        if (destination == 'E') {

            if (browserStep != 8) {
                setBrowserMessage(
                    "The ogre still guards the way",
                    "Find the second '$' and solve both coding "
                    "challenges before reaching the exit.",
                    "Return to the maze.",
                    "movement"
                );

                return;
            }

            setBrowserMessage(
                "LEVEL 1 COMPLETE!",
                "The knight has escaped the maze and passed the ogre.\n\n"
                "You successfully reached the exit!",
                "Continue to Level 2.",
                "continue"
            );

            completeBrowserLevel();
            return;
        }


        // NORMAL MOVEMENT
        setBrowserMessage(
            "Move successful!",
            "The knight is now at:\n\n"
            "maze[" + to_string(knightRow) + "]["
            + to_string(knightColumn) + "]\n\n"
            "The first index represents the row.\n"
            "The second index represents the column.",
            "Continue using W, A, S, or D.",
            "movement"
        );

        return;
    }
}
