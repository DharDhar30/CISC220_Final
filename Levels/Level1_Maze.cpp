#include "../game.h"
#include <iostream>
#include <string>
using namespace std;

// LEVEL 1- TWO-DIMENSIONAL ARRAY
bool Game::playMaze() {
    cout << "       LEVEL 1: THE BROKEN MAZE\n";

    cout << "The knight is trapped inside an ancient maze.\n";
    cout << "The map is stored inside a two-dimensional array.\n";
    cout << "Learn how the array works to find your way out!\n";

    cout << "QUICK LESSON: THE ARRAY";
    cout << "A 2D array stores information in rows and columns.\n";
    cout << "Our maze is stored in maze[7][9].\n";
    cout << "That means 7 rows and 9 columns.\n\n";

    cout << "Each cell has two indexes:\n";
    cout << "maze[row][column]\n\n";

    cout << "The FIRST index selects the row.\n";
    cout << "The SECOND index selects the column.\n\n";

    cout << "For example:\n";
    cout << "maze[1][3]\n";
    cout << "means row 1, column 3.\n";
    cout << "Remember: array indexes start at 0!\n\n";

    cout << "\nYOUR FIRST CODING CHALLENGE\n";
    cout << "The knight starts at row 3, column 1.\n";
    cout << "His position is stored in two variables:\n\n";

    cout << "knightRow = 3\n";
    cout << "knightColumn = 1\n\n";

    cout << "Complete this expression to access the knight's cell:\n\n";
    cout << "maze[________][________];\n\n";

    string rowAnswer;
    string columnAnswer;
    int attempts = 0;
    bool indexCorrect = false;

    while (!indexCorrect && attempts < 3 && !gameOver) {
        cout << "Enter the first index: ";
        cin >> rowAnswer;

        if (rowAnswer == "H" || rowAnswer == "h") {
            cout << "Hint: The first index represents the row.\n";
            continue;
        }
        cout << "Enter the second index: ";
        cin >> columnAnswer;

        if (columnAnswer == "H" || columnAnswer == "h") {
            cout << "Hint: The second index represents the column.\n";
            continue;
        }
        if (rowAnswer == "knightRow" &&
            columnAnswer == "knightColumn") {
            indexCorrect = true;
            cout << "\nCorrect! Your completed code is:\n";
            cout << "maze[knightRow][knightColumn];\n";
            cout << "This accesses the cell where the knight is standing.\n";
            score += 5;
            cout << "You earned 5 points!\n";
            } else {
                attempts++;
                cout << "\nNot quite. Remember:\n";
                cout << "First index = row.\n";
                cout << "Second index = column.\n";
            }
    }

    if (gameOver) {
        return false;
    }

    if (!indexCorrect) {
        cout << "\nThe correct expression is:\n";
        cout << "maze[knightRow][knightColumn];\n\n";

        cout << "Why?\n";
        cout << "knightRow tells us which row the knight is in.\n";
        cout << "knightColumn tells us which column he is in.\n";
        cout << "We need BOTH to locate his position.\n";
    }
    cout << "\nMINI LESSON\n";

    cout << "The knight moves through the array one cell at a time.\n\n";

    cout << "Moving UP    decreases the row.\n";
    cout << "Moving DOWN  increases the row.\n";
    cout << "Moving LEFT  decreases the column.\n";
    cout << "Moving RIGHT increases the column.\n\n";

    cout << "For example, moving right changes the column:\n\n";
    cout << "newColumn = knightColumn + 1;\n\n";

    cout << "The row stays the same because we are not moving vertically.\n";

    cout << "\nHOW TO PLAY\n";
    cout << "W = Move up\n";
    cout << "A = Move left\n";
    cout << "S = Move down\n";
    cout << "D = Move right\n";
    cout << "H = Hint\n";
    cout << "Q = Quit\n";

    cout << "GOALS:\n";
    cout << "  Reach E to escape.\n";
    cout << "  Collect $ for bonus points.\n";
    cout << "  Avoid H hazards.\n";
    cout << "  Complete coding challenges to earn points.\n\n";

    bool wallChallengeDone = false;
    bool boundaryChallengeDone = false;
    bool treasureChallengeDone = false;

    while (!gameOver) {
        cout << "\n========================================\n";
        cout << "                MAZE MAP\n";
        cout << "========================================\n";

        cout << "      COLUMNS\n";
        cout << "      0 1 2 3 4 5 6 7 8\n";
        for (int r = 0; r < 7; r++) {
            cout << "ROW " << r << "  ";

            for (int c = 0; c < 9; c++) {
                if (r == knightRow && c == knightColumn) {
                    cout << "K ";
                } else {
                    cout << maze[r][c] << " ";
                }
            }

            cout << "\n";
        }

        cout << "\nYour current position:\n";
        cout << "Row = " << knightRow << "\n";
        cout << "Column = " << knightColumn << "\n";
        cout << "Current cell: maze[" << knightRow;
        cout << "][" << knightColumn << "]\n";
        cout << "\nMove (W/A/S/D), H for hint, Q to quit: ";

        char move;
        cin >> move;

        if (askForHelp(move)) {
            if (gameOver) {
                return false;
            }
            continue;
        }

        int newRow = knightRow;
        int newColumn = knightColumn;

        if (move == 'W' || move == 'w') {
            newRow--;
        } else if (move == 'S' || move == 's') {
            newRow++;
        } else if (move == 'A' || move == 'a') {
            newColumn--;
        } else if (move == 'D' || move == 'd') {
            newColumn++;
        } else {
            cout << "Invalid input. Use W, A, S, D, H, or Q.\n";
            continue;
        }

        cout << "\nThe game needs to check maze["
             << newRow << "][" << newColumn << "].\n";

        //Here are some challenges that will teach about arrays
        //array boundaries
        if (newRow < 0 || newRow >= 7 ||
            newColumn < 0 || newColumn >= 9) {
            cout << "\n========================================\n";
            cout << "           ARRAY BOUNDARY!\n";
            cout << "========================================\n";

            cout << "The knight is trying to leave the array!\n";
            cout << "The maze has 7 rows and 9 columns.\n\n";

            if (!boundaryChallengeDone) {
                cout << "Complete the missing number:\n";
                cout << "if (knightRow >= _____)\n";
                cout << "What number prevents the knight from\n";
                cout << "accessing a row beyond the array?\n";
                cout << "Enter the missing number: ";
                string answer;
                cin >> answer;

                if (answer == "7") {
                    cout << "There are 7 rows, but the indexes\n";
                    cout << "are 0, 1, 2, 3, 4, 5, and 6.\n\n";

                    cout << "Therefore, newRow >= 7 means the\n";
                    cout << "knight is outside the valid array.\n";
                    score += 5;
                } else {
                    cout << "\nNot quite!\n";
                    cout << "Remember, array indexes start at 0.\n";
                    cout << "If an array has 7 rows, its indexes are 0 through 6.\n\n";

                    cout << "The condition must detect when the knight tries to\n";
                    cout << "access a row beyond the last valid index.\n";

                    cout << "Think about which number would be the first invalid row.\n";
                }
                boundaryChallengeDone = true;
            }

            cout << "\nThis position is outside the array.\n";
            loseLife();
            continue;
            }

        //Challenge: Those pesky walls! >:(
        if (maze[newRow][newColumn] == '#') {
            cout << "\nWALL DETECTED!\n";
            cout << "The array contains '#' at this position.\n";
            cout << "The knight cannot walk through walls.\n";

            if (!wallChallengeDone) {
                cout << "\nCODING CHALLENGE\n";
                cout << "Complete the condition that checks for a wall:\n\n";
                cout << "if (maze[newRow][newColumn] == _____)\n";
                cout << "Enter the missing character, including quotes: ";
                string answer;
                cin >> answer;
                if (answer == "'#'") {
                    cout << "\nCorrect!\n";
                    cout << "The expression checks whether the cell contains a wall.\n";
                    cout << "The == operator compares two values.\n";
                    score += 5;
                } else {
                    cout << "\nThe correct expression is:\n";
                    cout << "maze[newRow][newColumn] == '#'\n";
                    cout << "This checks whether the next cell is a wall.\n";
                }

                wallChallengeDone = true;
            }
            loseLife();
            continue;
        }
        //MOving the knight
        knightRow = newRow;
        knightColumn = newColumn;

        cout << "\nMove successful!\n";
        cout << "The knight is now at maze["
             << knightRow << "][" << knightColumn << "].\n";

        //getting the treasure
        // TREASURE CHALLENGE!!!!1
        if (maze[knightRow][knightColumn] == '$') {
            cout << "\n========================================\n";
            cout << "              TREASURE FOUND!\n";
            cout << "========================================\n";

            cout << "This cell currently stores '$'.\n";
            cout << "After collecting the treasure,\n";
            cout << "we need to change the cell's value.\n\n";


            if (!treasureChallengeDone) {
                cout << "CODING CHALLENGE\n";

                cout << "Complete the assignment that empties the cell:\n\n";

                cout << "maze[knightRow][knightColumn] = _____;\n\n";

                cout << "Enter the replacement character, including quotes: ";

                string answer;
                cin >> answer;

                if (answer == "'.'") {
                    cout << "The assignment operator (=) changes a value.\n";
                    cout << "We replace '$' with '.' to make an empty path.\n";

                    score += 5;
                } else {
                    cout << "\nThe correct assignment is:\n";
                    cout << "maze[knightRow][knightColumn] = '.';\n";
                    cout << "This changes the cell into an empty path.\n";
                }
                treasureChallengeDone = true;
            }
            maze[knightRow][knightColumn] = '.';
            score += 10;

            cout << "\nThe treasure has been collected!\n";
            cout << "The array cell now contains '.'.\n";
            cout << "You earned 10 treasure points!\n";
        }
        //Boobytrap oh noooooo
        if (maze[knightRow][knightColumn] == 'H') {
            cout << "\nYou stepped into a boobytrap!\n";
            loseLife();
            knightRow = 3;
            knightColumn = 1;

            cout << "The knight respawned at the starting position.\n";
            continue;
        }
        //the exit
        if (maze[knightRow][knightColumn] == 'E') {
            cout << "\n========================================\n";
            cout << "              MAZE ESCAPED!\n";
            cout << "========================================\n";

            cout << "You successfully reached the exit!\n";
            cout << "You have mastered the basics of 2D arrays!\n";
            return true;
        }
    }
    return false;
}


//BROSER GAME
// BROWSER GAME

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
        "#S..#.$.#",
        "###.#.###",
        "#...H...#",
        "#########"
    };

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 9; c++) {
            maze[r][c] = rows[r][c];
        }
    }

    maze[5][7] = 'E';

    browserStep = 0;
    browserAttempts = 0;
    browserWaiting = true;

    codeText =
        "int knightRow = 3;\n"
        "int knightColumn = 1;\n\n"
        "maze[________][________];";

    setBrowserMessage(
        "LEVEL 1: THE BROKEN MAZE",
        "The knight is trapped inside an ancient maze!\n\n"

        "THE ARRAY\n"
        "The map is stored in a two-dimensional array.\n"
        "A 2D array stores information in rows and columns.\n\n"

        "Our maze is stored in maze[7][9].\n"
        "That means 7 rows and 9 columns.\n\n"

        "Each cell has two indexes:\n"
        "maze[row][column]\n\n"

        "The FIRST index selects the row.\n"
        "The SECOND index selects the column.\n\n"

        "For example:\n"
        "maze[1][3] means row 1, column 3.\n\n"

        "Remember: array indexes start at 0!\n\n"

        "THE KNIGHT'S POSITION\n"
        "The knight starts at row 3, column 1.\n"
        "His position is stored in two variables:\n\n"

        "knightRow = 3\n"
        "knightColumn = 1\n\n"

        "YOUR FIRST CODING CHALLENGE\n"
        "Complete the expression to access the knight's cell.",
        "Enter the first index: knightRow",
        "challenge"
    );
}


void Game::inputBrowserLevel1(const std::string& input) {

    string answer = input;

    // Remove spaces and convert the answer to lowercase.
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // FIRST CODING CHALLENGE
    // The player enters the row and column separately.
    if (browserStep == 0) {

        if (answer == "knightrow") {

            browserStep = 5;

            setBrowserMessage(
                "Correct!",
                "knightRow stores the row where the knight is standing.\n\n"
                "Now identify the variable that stores his column.",
                "Enter the second index: knightColumn",
                "challenge"
            );

        } else {

            browserAttempts++;

            if (browserAttempts >= 3) {

                browserStep = 5;

                setBrowserMessage(
                    "Challenge explanation",
                    "The first index represents the row.\n\n"
                    "The knight's row is stored in:\n"
                    "knightRow = 3\n\n"
                    "Now identify the variable that stores his column.",
                    "Enter the second index: knightColumn",
                    "challenge"
                );

            } else {

                setBrowserMessage(
                    "Not quite!",
                    "The first index represents the row.\n\n"
                    "Look at the variable that stores the knight's row.",
                    "Try again. Attempts remaining: " +
                    to_string(3 - browserAttempts),
                    "challenge"
                );
            }
        }

        return;
    }


    // SECOND PART OF FIRST CODING CHALLENGE
    if (browserStep == 5) {

        if (answer == "knightcolumn") {

            score += 5;
            browserStep = 1;
            browserAttempts = 0;

            codeText =
                "maze[knightRow][knightColumn];\n\n"
                "newColumn = knightColumn + 1;";

            setBrowserMessage(
                "Correct! +5 points",
                "Your completed expression is:\n\n"
                "maze[knightRow][knightColumn];\n\n"

                "knightRow identifies the row.\n"
                "knightColumn identifies the column.\n\n"

                "We need BOTH indexes to locate the knight's position.\n\n"

                "MINI LESSON: MOVING THROUGH THE ARRAY\n"
                "The knight moves one cell at a time.\n\n"

                "Moving UP decreases the row.\n"
                "Moving DOWN increases the row.\n"
                "Moving LEFT decreases the column.\n"
                "Moving RIGHT increases the column.\n\n"

                "For example, moving right changes the column:\n"
                "newColumn = knightColumn + 1;\n\n"

                "The row stays the same because the knight is not moving vertically.",
                "HOW TO PLAY:\n"
                "W = Move up\n"
                "A = Move left\n"
                "S = Move down\n"
                "D = Move right\n"
                "H = Hint\n\n"

                "GOALS:\n"
                "Reach E to escape.\n"
                "Collect $ for bonus points.\n"
                "Avoid H hazards.\n"
                "Complete coding challenges to earn points.",
                "movement"
            );

        } else {

            browserAttempts++;

            if (browserAttempts >= 3) {

                browserStep = 1;
                browserAttempts = 0;

                codeText =
                    "maze[knightRow][knightColumn];\n\n"
                    "newColumn = knightColumn + 1;";

                setBrowserMessage(
                    "Challenge explanation",
                    "The second index represents the column.\n\n"
                    "The knight's column is stored in:\n"
                    "knightColumn = 1\n\n"

                    "The completed expression is:\n"
                    "maze[knightRow][knightColumn];\n\n"

                    "MINI LESSON: MOVING THROUGH THE ARRAY\n"
                    "Moving UP decreases the row.\n"
                    "Moving DOWN increases the row.\n"
                    "Moving LEFT decreases the column.\n"
                    "Moving RIGHT increases the column.\n\n"

                    "For example:\n"
                    "newColumn = knightColumn + 1;\n\n"
                    "Moving right increases the column by one.",
                    "HOW TO PLAY:\n"
                    "W = Move up\n"
                    "A = Move left\n"
                    "S = Move down\n"
                    "D = Move right\n"
                    "H = Hint\n\n"

                    "Reach E to escape, collect $ for bonus points, "
                    "and avoid H hazards.",
                    "movement"
                );

            } else {

                setBrowserMessage(
                    "Not quite!",
                    "The second index represents the column.\n\n"
                    "Look at the variable that stores the knight's column.",
                    "Try again. Attempts remaining: " +
                    to_string(3 - browserAttempts),
                    "challenge"
                );
            }
        }

        return;
    }


    // MOVEMENT INPUT
    if (browserStep == 1) {

        if (answer.length() == 0) {
            return;
        }

        char direction = answer[0];

        int newRow = knightRow;
        int newColumn = knightColumn;

        if (direction == 'w') {
            newRow--;
        } else if (direction == 's') {
            newRow++;
        } else if (direction == 'a') {
            newColumn--;
        } else if (direction == 'd') {
            newColumn++;
        } else if (direction == 'q') {

            gameOver = true;

            setBrowserMessage(
                "Game ended",
                "You left the maze.",
                "Restart the game to play again.",
                "gameover"
            );

            return;

        } else {

            setBrowserMessage(
                "Invalid movement",
                "Use W, A, S, or D to move the knight.",
                "Enter a movement key.",
                "movement"
            );

            return;
        }

        pendingRow = newRow;
        pendingColumn = newColumn;


        // ARRAY BOUNDARY CHALLENGE
        if (newRow < 0 || newRow >= 7 ||
            newColumn < 0 || newColumn >= 9) {

            if (!boundaryChallengeDone) {

                browserStep = 2;
                browserAttempts = 0;

                codeText =
                    "if (knightRow >= _____)";

                setBrowserMessage(
                    "ARRAY BOUNDARY!",
                    "The knight is trying to leave the array!\n\n"
                    "The maze has 7 rows and 9 columns.\n"
                    "Because indexes start at 0, the valid row indexes "
                    "are 0 through 6.\n\n"
                    "Complete the missing number in the condition.",
                    "What number is the first invalid row index?",
                    "challenge"
                );

            } else {

                loseLife();

                if (lives <= 0) {
                    gameOver = true;
                }

                setBrowserMessage(
                    "Outside the maze!",
                    "The knight cannot move outside the array.\n"
                    "You lost a life.",
                    "Try another direction.",
                    "movement"
                );
            }

            return;
        }


        // WALL CHALLENGE
        if (maze[newRow][newColumn] == '#') {

            if (!wallChallengeDone) {

                browserStep = 3;
                browserAttempts = 0;

                codeText =
                    "if (maze[newRow][newColumn] == _____)";

                setBrowserMessage(
                    "WALL DETECTED!",
                    "The knight is facing a wall.\n\n"
                    "The maze stores walls using a special character.\n"
                    "The program checks the next cell before allowing movement.\n\n"
                    "Complete the condition that checks for a wall.",
                    "Enter the missing character.",
                    "challenge"
                );

            } else {

                loseLife();

                if (lives <= 0) {
                    gameOver = true;
                }

                setBrowserMessage(
                    "Blocked!",
                    "The knight cannot walk through walls.\n"
                    "You lost a life.",
                    "Try another direction.",
                    "movement"
                );
            }

            return;
        }


        // TREASURE CHALLENGE
        if (maze[newRow][newColumn] == '$' &&
            !treasureChallengeDone) {

            browserStep = 4;
            browserAttempts = 0;

            codeText =
                "maze[knightRow][knightColumn] = _____;";

            setBrowserMessage(
                "TREASURE FOUND!",
                "The knight found a treasure!\n\n"
                "This cell currently stores '$'.\n"
                "After collecting the treasure, we need to change "
                "the value stored in that array cell.\n\n"
                "Complete the assignment that replaces the treasure "
                "with an empty path.",
                "Enter the replacement character.",
                "challenge"
            );

            return;
        }


        // COMPLETE THE MOVE
        knightRow = newRow;
        knightColumn = newColumn;

        char destination = maze[knightRow][knightColumn];


        // TREASURE
        if (destination == '$') {

            maze[knightRow][knightColumn] = '.';
            score += 10;

            setBrowserMessage(
                "Treasure collected!",
                "The knight collected the treasure!\n\n"
                "The array cell now contains '.'.\n"
                "The knight earned 10 treasure points.",
                "Continue exploring the maze.",
                "movement"
            );

        }


        // HAZARD
        else if (destination == 'H') {

            loseLife();

            knightRow = 3;
            knightColumn = 1;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "BOOBYTRAP!",
                "The knight stepped into a hazard and lost a life.\n\n"
                "The knight respawned at the starting position.",
                "Try another path through the maze.",
                "movement"
            );

        }


        // EXIT
        else if (destination == 'E') {

            setBrowserMessage(
                "MAZE ESCAPED!",
                "The knight successfully reached the exit!\n\n"
                "You have mastered the basics of two-dimensional arrays.",
                "Continue to the next level.",
                "continue"
            );

            completeBrowserLevel();

            return;
        }


        // NORMAL MOVEMENT
        else {

            setBrowserMessage(
                "Move successful!",
                "The knight is now at:\n\n"
                "maze[" + to_string(knightRow) + "]["
                + to_string(knightColumn) + "]\n\n"
                "Remember that the first index is the row "
                "and the second index is the column.",
                "Continue using W, A, S, or D.",
                "movement"
            );
        }

        return;
    }


    // BOUNDARY CHALLENGE ANSWER
    if (browserStep == 2) {

        if (answer == "7") {

            score += 5;
            boundaryChallengeDone = true;
            browserStep = 1;

            setBrowserMessage(
                "Correct! +5 points",
                "The maze has 7 rows.\n\n"
                "Its valid row indexes are 0, 1, 2, 3, 4, 5, and 6.\n\n"
                "Therefore, newRow >= 7 means the knight is outside "
                "the valid array.",
                "Try your movement again.",
                "movement"
            );

        } else {

            browserAttempts++;

            if (browserAttempts >= 3) {

                boundaryChallengeDone = true;
                browserStep = 1;

                setBrowserMessage(
                    "Challenge explanation",
                    "The correct answer is 7.\n\n"
                    "An array with 7 rows has indexes 0 through 6.\n"
                    "The first invalid row is 7.\n\n"
                    "The condition newRow >= 7 prevents the knight "
                    "from leaving the array.",
                    "Try your movement again.",
                    "movement"
                );

            } else {

                setBrowserMessage(
                    "Not quite!",
                    "Remember that array indexes start at 0.\n\n"
                    "If there are 7 rows, the valid indexes are 0 through 6.",
                    "Try again. Attempts remaining: " +
                    to_string(3 - browserAttempts),
                    "challenge"
                );
            }
        }

        return;
    }


    // WALL CHALLENGE ANSWER
    if (browserStep == 3) {

        if (answer == "#" || answer == "'#'" ||
            answer == "\"#\"") {

            score += 5;
            wallChallengeDone = true;
            browserStep = 1;

            setBrowserMessage(
                "Correct! +5 points",
                "The correct character is '#'.\n\n"
                "The expression maze[newRow][newColumn] == '#'\n"
                "checks whether the next cell contains a wall.\n\n"
                "The == operator compares two values.",
                "Try your movement again.",
                "movement"
            );

        } else {

            browserAttempts++;

            if (browserAttempts >= 3) {

                wallChallengeDone = true;
                browserStep = 1;

                setBrowserMessage(
                    "Challenge explanation",
                    "The correct character is '#'.\n\n"
                    "The condition checks whether the next cell "
                    "contains a wall before moving the knight.",
                    "Try your movement again.",
                    "movement"
                );

            } else {

                setBrowserMessage(
                    "Not quite!",
                    "Look at how walls are represented on the maze map.",
                    "Try again. Attempts remaining: " +
                    to_string(3 - browserAttempts),
                    "challenge"
                );
            }
        }

        return;
    }


    // TREASURE CHALLENGE ANSWER
    if (browserStep == 4) {

        if (answer == "." || answer == "'.'" ||
            answer == "\".\"") {

            score += 5;
            treasureChallengeDone = true;

            knightRow = pendingRow;
            knightColumn = pendingColumn;

            maze[knightRow][knightColumn] = '.';
            score += 10;

            browserStep = 1;

            setBrowserMessage(
                "TREASURE COLLECTED!",
                "Correct! +5 coding points.\n\n"
                "The assignment is:\n"
                "maze[knightRow][knightColumn] = '.';\n\n"
                "The assignment operator (=) changes a value.\n"
                "The treasure is replaced with an empty path.\n\n"
                "The knight also earned 10 treasure points!",
                "Continue exploring the maze.",
                "movement"
            );

        } else {

            browserAttempts++;

            if (browserAttempts >= 3) {

                treasureChallengeDone = true;

                knightRow = pendingRow;
                knightColumn = pendingColumn;

                maze[knightRow][knightColumn] = '.';
                score += 10;

                browserStep = 1;

                setBrowserMessage(
                    "Challenge explanation",
                    "The correct answer is '.'.\n\n"
                    "The assignment is:\n"
                    "maze[knightRow][knightColumn] = '.';\n\n"
                    "The assignment operator changes the value stored "
                    "in the array cell.\n\n"
                    "The treasure was collected, earning 10 points.",
                    "Continue exploring the maze.",
                    "movement"
                );

            } else {

                setBrowserMessage(
                    "Not quite!",
                    "Think about what character represents an empty "
                    "space on the maze.",
                    "Try again. Attempts remaining: " +
                    to_string(3 - browserAttempts),
                    "challenge"
                );
            }
        }

        return;
    }
}