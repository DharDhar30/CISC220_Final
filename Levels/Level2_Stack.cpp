#include "../game.h"
#include <iostream>
#include <string>
using namespace std;

// LEVEL 2: STACK
bool Game::playStack() {
    cout << "\nLEVEL 2: The tower of trials!!! z\n";

    cout << "The tower is collapsing! Retrieve the key safely.\n";
    cout << "Find the Royal Key and escape before the tower falls.\n";
    cout << "Explore using WASD and collect items along the way.\n";

    cout << "GET READY FOR A QUICK LESSON :D";
    cout << "A stack follows LIFO: Last In, First Out.\n";

    cout << "Your inventory uses an array:\n";
    cout << "int items[5];\n";
    cout << "int top = -1;\n\n";

    cout << "top = -1 means the stack is empty.\n";
    cout << "PUSH inserts an item onto the top.\n";
    cout << "POP removes the item currently at the top.\n";
    cout << "You cannot remove an item from the middle directly.\n";


    cout << "\nCONTROLS\n";
    cout << "W = Move up\n";
    cout << "A = Move left\n";
    cout << "S = Move down\n";
    cout << "D = Move right\n";
    cout << "P = Pop the top item\n";
    cout << "H = Hint\n";
    cout << "Q = Quit\n";

    cout << "\nMAP SYMBOLS\n";
    cout << "K = Knight\n";
    cout << "S = Shield\n";
    cout << "P = Potion\n";
    cout << "G = Guard\n";
    cout << "R = Royal Key\n";
    cout << "E = Exit\n";
    cout << "# = Wall\n";

    // TOWER MAP
    char tower[7][16] = {
        "###############",
        "#...S....#...E#",
        "#.......#.....#",
        "#.......G.....#",
        "#.......#.....#",
        "#...P...#..R..#",
        "###############"
    };

    int knightRow = 1;
    int knightColumn = 1;

    //Inventory
    int items[5];
    int top = -1;

    bool pushChallengeDone = false;
    bool debugChallengeDone = false;
    bool popChallengeDone = false;
    bool guardChallengeDone = false;
    bool exitChallengeDone = false;

    // Gameplay flags
    bool guardDefeated = false;
    bool hasKey = false;
    bool escaped = false;

    //normalizing answers
    auto normalize = [](string answer) {

        string result = "";

        for (int i = 0; i < answer.length(); i++) {

            char ch = answer[i];

            if (ch != ' ' && ch != '\t') {

                if (ch >= 'A' && ch <= 'Z') {
                    ch = ch + 32;
                }

                result += ch;
            }
        }

        return result;
    };


    //Coding challenge
    auto codeChallenge = [&](string title,
                            string prompt,
                            string expected,
                            string hint1,
                            string hint2) {

        cout << "\n====================================\n";
        cout << title << "\n";
        cout << "====================================\n";
        cout << prompt << "\n";

        string answer;
        int attempts = 0;

        while (attempts < 3) {

            cout << "\nYour code: ";

            // Allows answers containing spaces and semicolons
            getline(cin >> ws, answer);

            if (normalize(answer) == normalize(expected)) {

                cout << "\nCorrect!\n";
                return true;
            }

            attempts++;

            cout << "\nNot quite.\n";

            if (attempts == 1) {
                cout << hint1 << "\n";
            }
            else if (attempts == 2) {
                cout << hint2 << "\n";
            }
        }

        cout << "\nThe mechanism reveals the solution:\n";
        cout << expected << "\n";

        cout << "Pay attention to why that code works.\n";

        return false;
    };


    // ITEM NAME FUNCTION
    auto getItemName = [](int item) {

        if (item == 1) {
            return string("Shield");
        }
        else if (item == 2) {
            return string("Royal Key");
        }
        else if (item == 4) {
            return string("Potion");
        }

        return string("Unknown Item");
    };


    while (!gameOver && !escaped) {
        cout << "\n\n              TOWER MAP\n";

        for (int r = 0; r < 7; r++) {

            for (int c = 0; c < 15; c++) {

                if (r == knightRow && c == knightColumn) {
                    cout << "K ";
                }
                else {
                    cout << tower[r][c] << " ";
                }
            }

            cout << "\n";
        }

        //Display the inventory
        cout << "             INVENTORY\n";

        if (top == -1) {
            cout << "[ EMPTY STACK ]\n";
        } else {
            for (int i = top; i >= 0; i--) {
                cout << "| " << getItemName(items[i]);
                if (i == top) {
                    cout << " <-- TOP";
                }
                cout << " | Index " << i << " |\n";
            }
            cout << "------------ BOTTOM ------------\n";
        }

        cout << "\nTop index: " << top << "\n";
        cout << "Inventory spaces: " << top + 1 << "/5\n";


        cout << "\nMove (W/A/S/D), P to pop, H for hint, Q to quit: ";

        char choice;
        cin >> choice;

        if (choice == 'H' || choice == 'h') {
            askForHelp(choice);
            cout << "Hint: The last item pushed is the first item popped.\n";
            continue;
        }
        if (choice == 'Q' || choice == 'q') {

            askForHelp(choice);

            cout << "\nSTACK HINT:\n";
            cout << "The top is the only position you can remove from.\n";
            cout << "The most recently inserted item is at index top.\n";
            cout << "Popping changes top. It does not rearrange the array.\n";


            return false;
        }

        if (choice == 'Q' || choice == 'q') {

            askForHelp(choice);
            return false;
        }

        // MANUAL POP
        if (choice == 'P' || choice == 'p') {
            if (top == -1) {
                cout << "\nYour inventory is empty!\n";
                cout << "You cannot pop an item from an empty stack.\n";
                continue;
            }

            cout << "\nCHALLENGE: TRACE POP\n";
            // CHALLENGE: TRACE POP

            if (!popChallengeDone) {

                cout << "\n--------------- TRAP ROOM ---------------\n";

                cout << "The inventory removal system activates.\n\n";

                cout << "Your current top index is: " << top << "\n";
                cout << "Your current top item is: ";
                cout << getItemName(items[top]) << "\n\n";

                cout << "Study the following statement:\n\n";
                cout << "int removed = items[top--];\n\n";

                cout << "Predict the item assigned to removed.\n";
                cout << "Type the item's name.\n";

                string answer;
                int attempts = 0;
                string expected = getItemName(items[top]);

                while (attempts < 3) {

                    cout << "\nYour prediction: ";
                    getline(cin >> ws, answer);

                    if (normalize(answer) == normalize(expected)) {

                        cout << "\nCorrect prediction!\n";
                        cout << "The item at the top is retrieved.\n";
                        cout << "Then top decreases by one.\n";

                        break;
                    }

                    attempts++;

                    cout << "\nNot quite.\n";

                    if (attempts == 1) {

                        cout << "Remember LIFO.\n";
                        cout << "Think about the last item placed into the stack.\n";
                    }
                    else if (attempts == 2) {

                        cout << "Look at the item marked TOP in the inventory.\n";
                        cout << "The pop operation does not search the entire array.\n";
                    }
                }

                if (attempts == 3) {

                    cout << "\nThe item was " << expected << ".\n";
                }

                popChallengeDone = true;
                score += 5;

                cout << "\nYou earned 5 points!\n";
            }

            int item = items[top--];

            cout << "\nPOP EXECUTED: items[top--]\n";
            cout << "Removed: " << getItemName(item) << "\n";
            cout << "New top index: " << top << "\n";
            cout << "Items remaining: " << top + 1 << "\n";

            if (item == 1) {

                cout << "You removed the Shield.\n";
            }
            else if (item == 2) {

                cout << "You retrieved the Royal Key!\n";
                hasKey = true;
            }
            else if (item == 4) {

                cout << "You removed the Potion.\n";
            }
            continue;
        }


        // Moving
        int newRow = knightRow;
        int newColumn = knightColumn;

        if (choice == 'W' || choice == 'w') {
            newRow--;
        } else if (choice == 'S' || choice == 's') {
            newRow++;
        } else if (choice == 'A' || choice == 'a') {
            newColumn--;
        } else if (choice == 'D' || choice == 'd') {
            newColumn++;
        } else {
            cout << "Invalid movement!\n";
            continue;
        }


        //Boundary check
        if (newRow < 0 || newRow >= 7 ||
        newColumn < 0 || newColumn >= 15) {
            cout << "\nYou cannot leave the tower map!\n";
            continue;
        }

        //If a wall block you
        if (tower[newRow][newColumn] == '#') {
            cout << "\nA wall blocks your path!\n";
            continue;
        }
        char nextCell = tower[newRow][newColumn];

        //Collect items
        if (nextCell == 'S' || nextCell == 'P' || nextCell == 'R') {
            if (top == 4) {
                cout << "\nYour inventory is full!\n";
                cout << "Remove an item before collecting another.\n";
                continue;
            }

            int item;

            if (nextCell == 'S') {
                item = 1;
                cout << "\nYou found a SHIELD!\n";
            } else if (nextCell == 'P') {
                item = 4;
                cout << "\nYou found a POTION!\n";
            } else {
                item = 2;
                cout << "\nYOU FOUND THE ROYAL KEY!\n";
            }

            // Push challenge
            if (!pushChallengeDone) {
                cout << "       CODING CHALLENGE: PUSH\n";

                cout << "You need to add this item to your inventory.\n";
                cout << "Complete the missing expression:\n\n";

                cout << "items[________] = item;\n\n";

                bool correct = codeChallenge(
                       "PUSH CHALLENGE",
                       "Type the expression that advances top before storing the item.",
                       "++top",
                       "The item needs a new index before it is inserted.",
                       "You need to increase top, not decrease it."
                   );

                if (!correct) {
                    lives--;

                    cout << "\nYou lost a life for failing the challenge!\n";
                    cout << "Lives remaining: " << lives << "\n";

                    if (lives <= 0) {
                        gameOver = true;
                        return false;
                    }

                    continue;
                }

                pushChallengeDone = true;
                score += 5;
                cout << "\nYou earned 5 points!\n";
            }

            //Challenge: Debug
            else if (!debugChallengeDone) {

                cout << "\n--------------- BROKEN MECHANISM ---------------\n";

                cout << "The tower's push function is damaged.\n\n";

                cout << "BROKEN CODE:\n";
                cout << "void pushItem(int item) {\n";
                cout << "    items[top] = item;\n";
                cout << "    top++;\n";
                cout << "}\n\n";

                cout << "Rewrite the correct assignment statement.\n";
                cout << "Type the entire C++ statement.\n";

                bool correct = codeChallenge(
        "DEBUG CHALLENGE",
        "Fix the code so top advances BEFORE the item is stored.",
        "items[++top] = item;",
        "The order of the operations matters.",
        "The index must increase inside the brackets before assignment."
    );

                if (!correct) {
                    lives--;

                    cout << "\nYou lost a life for failing the challenge!\n";
                    cout << "Lives remaining: " << lives << "\n";

                    if (lives <= 0) {
                        gameOver = true;
                        return false;
                    }

                    continue;
                }

                debugChallengeDone = true;
                score += 5;
                cout << "\nYou earned 5 points!\n";
            }

            // Pushing
            items[++top] = item;

            cout << "\nPUSH EXECUTED: items[++top] = item;\n";
            cout << "Stored " << getItemName(item);
            cout << " at index " << top << ".\n";
            cout << "top is now " << top << ".\n";

            // Remove item from map
            tower[newRow][newColumn] = '.';
        }

        // Guard
        if (nextCell == 'G' && !guardDefeated) {

            cout << "             GUARD!\n";

            cout << "A guard blocks the only passage!\n";
            cout << "You must use an item from your stack to get past.\n";

            //Guard challenge-> Empty the stack
            if (!guardChallengeDone) {

                cout << "\nCODING CHALLENGE: ACCESS THE TOP\n";
                cout << "Before removing an item, we need to check\n";
                cout << "that the stack is not empty.\n\n";

                cout << "if (________________) {\n";
                cout << "    cout << \"Stack is empty\";\n";
                cout << "}\n\n";

                bool correct = codeChallenge(
                    "EMPTY STACK CHECK",
                    "Type the condition that detects an empty stack.",
                    "top == -1",
                    "The stack begins with a special value when the stack is empty.",
                    "An empty stack has no valid item index."
                );

                guardChallengeDone = true;

                if (correct) {
                    score += 5;
                    cout << "\nYou earned 5 points!\n";
                }
            }

            // Check if the stack is empty
            if (top == -1) {

                cout << "\nYour inventory is empty!\n";
                cout << "You need an item before you can pass.\n";

                continue;
            }

            // Guard checks the top item
            if (items[top] == 2) {

                cout << "\nThe guard notices the Royal Key!\n";
                cout << "He refuses to take it and steps aside.\n";

                hasKey = true;
            }
            else {
                cout << "\nThe guard takes your top item!\n";

                int sacrificedItem = items[top--];

                cout << "\nPOP EXECUTED: items[top--]\n";
                cout << "The guard took ";
                cout << getItemName(sacrificedItem) << ".\n";

                cout << "New top index: " << top << "\n";
            }

            cout << "\nThe guard steps aside!\n";

            guardDefeated = true;
            tower[newRow][newColumn] = '.';
        }

        // Exit
        if (nextCell == 'E') {

            cout << "             LOCKED EXIT\n";

            cout << "The tower exit is locked!\n";
            cout << "You need the Royal Key at the TOP of your stack.\n";

            if (!exitChallengeDone) {

                cout << "\nFINAL CODING CHALLENGE\n";
                cout << "Which expression checks whether the top item\n";
                cout << "is the Royal Key?\n\n";

                cout << "1. items[top] == 2\n";
                cout << "2. items[0] == 2\n";
                cout << "3. top == 2\n";

                int answer = 0;
                while (answer != 1) {
                    cout << "Your answer: ";
                    cin >> answer;

                    if (answer != 1) {
                        cout << "Incorrect! Try again.\n";
                        cout << "Hint: Access the item using its top index.\n";
                    }
                }

                cout << "\nCorrect!\n";
                cout << "items[top] == 2\n";
                cout << "You can now check the item at the top of the stack.\n";

                exitChallengeDone = true;
                score += 5;
                cout << "You earned 5 points!\n";
            }

            if (top == -1 || items[top] != 2) {
                cout << "\nThe Royal Key is not at the top!\n";
                cout << "Find it before you can unlock the exit.\n";
                continue;
            }

            cout << "\nThe Royal Key is at the top of your stack!\n";
            cout << "Removing it now..\n";

            int key = items[top--];
            if (key == 2) {
                hasKey = true;
                cout << "You used the Royal Key!\n";
            }

            if (hasKey) {
                cout << "          TOWER ESCAPED!\n";

                cout << "You escaped the collapsing tower!\n";
                escaped = true;
            }

            continue;
        }
        // MOVE THE KNIGHT
        knightRow = newRow;
        knightColumn = newColumn;

        cout << "\nYou moved to row " << knightRow;
        cout << ", column " << knightColumn << ".\n";
    }

    if (gameOver) {
        return false;
    }
    return escaped;
}
