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


#include "../game.h"
#include <string>
#include <cctype>

using namespace std;

// ==========================================
// BROWSER VERSION: LEVEL 2 - THE TOWER
// ==========================================

void Game::startBrowserLevel2() {
    level = 2;

    const char* rows[7] = {
        "###############",
        "#...S....#...E#",
        "#.......#.....#",
        "#.......G.....#",
        "#.......#.....#",
        "#...P...#..R..#",
        "###############"
    };

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 15; c++) {
            tower[r][c] = rows[r][c];
        }
    }

    towerKnightRow = 1;
    towerKnightColumn = 1;

    top = -1;

    for (int i = 0; i < 5; i++) {
        items[i] = 0;
    }

    pushChallengeDone = false;
    debugChallengeDone = false;
    popChallengeDone = false;
    guardChallengeDone = false;
    exitChallengeDone = false;

    guardDefeated = false;
    hasKey = false;

    browserStep = 1;
    browserAttempts = 0;

    codeText = "";

    setBrowserMessage(
        "LEVEL 2: THE TOWER OF TRIALS",
        "The tower is collapsing! Retrieve the Royal Key and escape safely.\n\n"
        "QUICK LESSON: A stack follows LIFO: Last In, First Out.\n\n"
        "Your inventory uses an array:\n"
        "int items[5];\n"
        "int top = -1;\n\n"
        "top = -1 means the stack is empty.\n"
        "PUSH inserts an item onto the top of the stack.\n"
        "POP removes the item currently at the top.\n"
        "You cannot remove an item from the middle directly.\n\n"
        "CONTROLS:\n"
        "W = Move up\n"
        "A = Move left\n"
        "S = Move down\n"
        "D = Move right\n"
        "P = Pop the top item\n"
        "H = Hint\n"
        "Q = Quit",
        "Explore the tower and find the Shield.",
        "movement"
    );
}


// ==========================================
// LEVEL 2 INPUT
// ==========================================

void Game::inputBrowserLevel2(const string& input) {

    string answer = input;

    // Normalize the answer
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // Remove spaces
    string cleanedAnswer = "";

    for (int i = 0; i < (int)answer.length(); i++) {
        if (answer[i] != ' ' && answer[i] != '\t') {
            cleanedAnswer += answer[i];
        }
    }

    answer = cleanedAnswer;


    // ======================================
    // QUIT
    // ======================================

    if (answer == "q") {
        gameOver = true;

        setBrowserMessage(
            "QUEST PAUSED",
            "You left the tower.",
            "Your adventure has ended.",
            "movement"
        );

        return;
    }


    // ======================================
    // PUSH CHALLENGE
    // ======================================

    if (browserStep == 10) {

        if (answer == "++top" || answer=="top+1") {

            pushChallengeDone = true;

            items[++top] = 1;

            tower[towerKnightRow][towerKnightColumn] = '.';

            score += 5;

            browserStep = 1;
            browserAttempts = 0;

            setBrowserMessage(
                "PUSH SUCCESSFUL!",
                "Correct! You pushed the Shield onto the stack.\n\n"
                "The expression ++top increases the top index before "
                "the item is stored.\n\n"
                "The Shield is now at the top of your inventory.",
                "You earned 5 points! Continue through the tower.",
                "movement"
            );
        }

        else {

            browserAttempts++;

            if (browserAttempts == 1) {

                setBrowserMessage(
                    "NOT QUITE!",
                    "The stack begins with top = -1.\n\n"
                    "Think about what must happen to the index "
                    "before a new item can be stored.",
                    "PUSH CHALLENGE: What expression increments top?",
                    "challenge"
                );
            }

            else if (browserAttempts == 2) {

                setBrowserMessage(
                    "TRY AGAIN!",
                    "The new item needs an available position in the array.\n\n"
                    "Remember that PUSH adds an item to the top.",
                    "PUSH CHALLENGE: What expression increments top?",
                    "challenge"
                );
            }

            else {

                lives--;

                browserAttempts = 0;

                if (lives <= 0) {
                    gameOver = true;

                    setBrowserMessage(
                        "GAME OVER",
                        "You ran out of lives while repairing the push mechanism.",
                        "Restart the quest to try again.",
                        "movement"
                    );

                    return;
                }

                setBrowserMessage(
                    "PUSH CHALLENGE FAILED",
                    "You lost a life.\n\n"
                    "Remember: top must be increased before the item "
                    "is stored. You can try the challenge again.",
                    "PUSH CHALLENGE: What expression increments top?",
                    "challenge"
                );
            }
        }

        return;
    }


    // ======================================
    // DEBUG CHALLENGE
    // ======================================

    if (browserStep == 2) {

        if (answer == "items[++top]=item;" ||
            answer == "items[++top]=item") {

            debugChallengeDone = true;

            if (top < 4) {
                items[++top] = 4;
            }

            tower[towerKnightRow][towerKnightColumn] = '.';

            score += 5;

            browserStep = 1;
            browserAttempts = 0;

            setBrowserMessage(
                "STACK FIXED!",
                "Correct! You fixed the broken push function.\n\n"
                "The index now increases before the item is stored.\n\n"
                "You collected the Potion.",
                "You earned 5 points! Continue through the tower.",
                "movement"
            );
        }

        else {

            browserAttempts++;

            if (browserAttempts == 1) {

                setBrowserMessage(
                    "NOT QUITE!",
                    "The broken code stores the item before increasing top.\n\n"
                    "The order of these operations matters.",
                    "DEBUG CHALLENGE: Rewrite the complete assignment statement.",
                    "challenge"
                );
            }

            else if (browserAttempts == 2) {

                setBrowserMessage(
                    "TRY AGAIN!",
                    "The new index must be calculated as part of "
                    "the array position.\n\n"
                    "Make sure the item is stored after top increases.",
                    "DEBUG CHALLENGE: Rewrite the complete assignment statement.",
                    "challenge"
                );
            }

            else {

                lives--;

                browserAttempts = 0;

                if (lives <= 0) {
                    gameOver = true;

                    setBrowserMessage(
                        "GAME OVER",
                        "You ran out of lives while debugging the stack.",
                        "Restart the quest to try again.",
                        "movement"
                    );

                    return;
                }

                setBrowserMessage(
                    "DEBUG CHALLENGE FAILED",
                    "You lost a life.\n\n"
                    "Review the order of the operations and try again.",
                    "DEBUG CHALLENGE: Rewrite the complete assignment statement.",
                    "challenge"
                );
            }
        }

        return;
    }


    // ======================================
    // POP CHALLENGE
    // ======================================

    if (browserStep == 4) {

        string expected = "";

        if (items[top] == 1) {
            expected = "shield";
        }
        else if (items[top] == 2) {
            expected = "royalkey";
        }
        else if (items[top] == 4) {
            expected = "potion";
        }

        if (answer == expected) {

            popChallengeDone = true;

            int removedItem = items[top--];

            browserStep = 1;
            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT PREDICTION!",
                "You correctly identified the item at the top of the stack.\n\n"
                "The statement items[top--] retrieves the current top item "
                "and then decreases top.\n\n"
                "The item was removed from your inventory.",
                "Continue exploring the tower.",
                "movement"
            );
        }

        else {

            browserAttempts++;

            if (browserAttempts == 1) {

                setBrowserMessage(
                    "NOT QUITE!",
                    "Remember LIFO: Last In, First Out.\n\n"
                    "The most recently inserted item is the first one removed.",
                    "POP CHALLENGE: What item is currently at the top of your inventory?",
                    "challenge"
                );
            }

            else if (browserAttempts == 2) {

                setBrowserMessage(
                    "TRY AGAIN!",
                    "Look at the item marked TOP in your inventory.\n\n"
                    "POP does not search the entire array.",
                    "POP CHALLENGE: What item is currently at the top of your inventory?",
                    "challenge"
                );
            }

            else {

                string itemName = "";

                if (items[top] == 1) {
                    itemName = "Shield";
                }
                else if (items[top] == 2) {
                    itemName = "Royal Key";
                }
                else if (items[top] == 4) {
                    itemName = "Potion";
                }

                popChallengeDone = true;

                int removedItem = items[top--];

                browserStep = 1;
                browserAttempts = 0;

                setBrowserMessage(
                    "POP EXPLANATION",
                    "The item at the top was " + itemName + ".\n\n"
                    "The statement items[top--] removes the current top item "
                    "and then decreases top.",
                    "Continue exploring the tower.",
                    "movement"
                );
            }
        }

        return;
    }


    // ======================================
    // EMPTY STACK CHALLENGE
    // ======================================

    if (browserStep == 3) {

        if (answer == "top==-1") {

            guardChallengeDone = true;

            score += 5;

            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT!",
                "A stack is empty when top == -1.\n\n"
                "You correctly identified the empty-stack condition.",
                "You earned 5 points!",
                "movement"
            );
        }

        else {

            browserAttempts++;

            if (browserAttempts == 1) {

                setBrowserMessage(
                    "NOT QUITE!",
                    "Think about the initial value of top.\n\n"
                    "What value represents an empty stack?",
                    "GUARD CHALLENGE: Enter the condition that checks whether the stack is empty.",
                    "challenge"
                );

                return;
            }

            else if (browserAttempts == 2) {

                setBrowserMessage(
                    "TRY AGAIN!",
                    "An empty stack has no valid item index.\n\n"
                    "Compare the current top value with its starting value.",
                    "GUARD CHALLENGE: Enter the condition that checks whether the stack is empty.",
                    "challenge"
                );

                return;
            }

            else {

                guardChallengeDone = true;
                browserAttempts = 0;

                setBrowserMessage(
                    "STACK EXPLANATION",
                    "The empty-stack condition is top == -1.\n\n"
                    "This checks whether the stack contains any items.",
                    "Continue through the tower.",
                    "movement"
                );
            }
        }

        // The guard checks the current top item
        if (top == -1) {

            setBrowserMessage(
                "YOUR INVENTORY IS EMPTY!",
                "The guard needs to check your inventory, but there are "
                "no items in the stack.\n\n"
                "You need to collect an item before you can pass.",
                "Find an item and return to the guard.",
                "movement"
            );

            browserStep = 1;
            return;
        }

        if (items[top] == 2) {

            hasKey = true;
            guardDefeated = true;

            tower[towerKnightRow][towerKnightColumn] = '.';

            browserStep = 1;

            setBrowserMessage(
                "GUARD DEFEATED!",
                "The guard notices the Royal Key at the top of your stack.\n\n"
                "He recognizes it and steps aside without taking it.",
                "Continue toward the exit.",
                "movement"
            );
        }

        else {

            int sacrificedItem = items[top--];

            guardDefeated = true;

            tower[towerKnightRow][towerKnightColumn] = '.';

            browserStep = 1;

            setBrowserMessage(
                "THE GUARD TOOK YOUR ITEM!",
                "The guard removed the item that was at the top "
                "of your stack.\n\n"
                "This is another example of POP. The top index decreased.",
                "The guard steps aside. Continue through the tower.",
                "movement"
            );
        }

        return;
    }


    // ======================================
    // EXIT CHALLENGE
    // ======================================

    if (browserStep == 5) {

        if (answer == "1") {

            exitChallengeDone = true;
            score += 5;

            if (top == -1 || items[top] != 2) {

                browserStep = 1;
                browserAttempts = 0;

                setBrowserMessage(
                    "EXIT STILL LOCKED",
                    "The exit checks whether the Royal Key is at the top "
                    "of the stack.\n\n"
                    "You must have the Royal Key at the top before leaving.",
                    "Find the Royal Key and return to the exit.",
                    "movement"
                );

                return;
            }

            top--;

            hasKey = true;

            completeBrowserLevel();
        }

        else {

            browserAttempts++;

            setBrowserMessage(
                "THE EXIT REMAINS LOCKED",
                "The exit needs to know whether the condition is true.\n\n"
                "Remember to access the item using the current top index.",
                "FINAL CHALLENGE: Enter 1 for true or 2 for false.",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // MOVEMENT AND MAP
    // ======================================

    if (browserStep != 1) {
        return;
    }


    // POP CONTROL
    if (answer == "p") {

        if (top == -1) {

            setBrowserMessage(
                "EMPTY INVENTORY",
                "Your inventory is empty.\n\n"
                "You cannot POP an item from an empty stack.",
                "Collect an item before trying to POP.",
                "movement"
            );

            return;
        }

        if (!popChallengeDone) {

            browserStep = 4;
            browserAttempts = 0;

            codeText = "int removed = items[top--];";

            setBrowserMessage(
                "TRAP ROOM: TRACE POP",
                "The inventory removal system activates.\n\n"
                "Study this statement:\n"
                "int removed = items[top--];\n\n"
                "Predict the item assigned to removed.",
                "POP CHALLENGE: Enter the name of the item currently at the top of your inventory.",
                "challenge"
            );

            return;
        }

        int removedItem = items[top--];

        string itemName = "";

        if (removedItem == 1) {
            itemName = "Shield";
        }
        else if (removedItem == 2) {
            itemName = "Royal Key";
        }
        else if (removedItem == 4) {
            itemName = "Potion";
        }

        if (removedItem == 2) {
            hasKey = false;
        }

        setBrowserMessage(
            "POP EXECUTED!",
            "You removed the " + itemName + " from the top of your stack.\n\n"
            "The top index decreased by one.",
            "Continue exploring the tower.",
            "movement"
        );

        return;
    }


    // HINT CONTROL
    if (answer == "h") {

        if (score >= 2) {
            score -= 2;

            if (browserStep == 1) {

                setBrowserMessage(
                    "STACK HINT",
                    "The last item pushed is the first item popped.\n\n"
                    "The top is the only position you can remove from.",
                    "This hint costs 2 points. Continue exploring.",
                    "movement"
                );
            }
        }

        else {

            setBrowserMessage(
                "NOT ENOUGH POINTS",
                "A hint costs 2 points.",
                "Continue exploring the tower.",
                "movement"
            );
        }

        return;
    }


    // MOVEMENT INPUT
    if (answer != "w" && answer != "a" &&
        answer != "s" && answer != "d") {

        setBrowserMessage(
            "INVALID INPUT",
            "Use W, A, S, or D to move.\n"
            "Use P to pop an item, H for a hint, or Q to quit.",
            "Enter a movement key.",
            "movement"
        );

        return;
    }


    int newRow = towerKnightRow;
    int newColumn = towerKnightColumn;

    if (answer == "w") {
        newRow--;
    }
    else if (answer == "s") {
        newRow++;
    }
    else if (answer == "a") {
        newColumn--;
    }
    else if (answer == "d") {
        newColumn++;
    }


    // BOUNDARY CHECK
    if (newRow < 0 || newRow >= 7 ||
        newColumn < 0 || newColumn >= 15) {

        setBrowserMessage(
            "BLOCKED!",
            "You cannot leave the tower map.",
            "Try another direction.",
            "movement"
        );

        return;
    }


    // WALL CHECK
    if (tower[newRow][newColumn] == '#') {

        setBrowserMessage(
            "A WALL BLOCKS YOUR PATH!",
            "The tower walls cannot be crossed.",
            "Try another direction.",
            "movement"
        );

        return;
    }


    char nextCell = tower[newRow][newColumn];


    // ======================================
    // SHIELD: PUSH CHALLENGE
    // ======================================

    if (nextCell == 'S' && !pushChallengeDone) {

        towerKnightRow = newRow;
        towerKnightColumn = newColumn;

        browserStep = 10;
        browserAttempts = 0;

        codeText = "items[________] = item;";

        setBrowserMessage(
            "CODING CHALLENGE: PUSH",
            "You found a Shield!\n\n"
            "Your inventory uses an array to store items.\n\n"
            "The stack currently has top = -1.\n"
            "Before storing a new item, the top index must increase.\n\n"
            "Complete the missing expression.",
            "PUSH CHALLENGE: What expression increments top?",
            "challenge"
        );

        return;
    }


    // ======================================
    // POTION: DEBUG CHALLENGE
    // ======================================

    if (nextCell == 'P' && !debugChallengeDone) {

        towerKnightRow = newRow;
        towerKnightColumn = newColumn;

        browserStep = 2;
        browserAttempts = 0;

        codeText =
            "void pushItem(int item) {\n"
            "    items[top] = item;\n"
            "    top++;\n"
            "}";

        setBrowserMessage(
            "BROKEN MECHANISM: DEBUG",
            "You found a Potion, but the tower's push function is damaged.\n\n"
            "BROKEN CODE:\n"
            "void pushItem(int item) {\n"
            "    items[top] = item;\n"
            "    top++;\n"
            "}\n\n"
            "The item is stored before top is increased.\n"
            "Rewrite the assignment statement so the index increases first.",
            "DEBUG CHALLENGE: Enter the corrected C++ assignment statement.",
            "challenge"
        );

        return;
    }


    // ======================================
    // ROYAL KEY
    // ======================================

    if (nextCell == 'R') {

        if (top >= 4) {

            setBrowserMessage(
                "STACK FULL",
                "There is no more room in your inventory.\n\n"
                "Remove an item before collecting another.",
                "Use P to pop the top item.",
                "movement"
            );

            return;
        }

        towerKnightRow = newRow;
        towerKnightColumn = newColumn;

        items[++top] = 2;

        hasKey = true;

        tower[newRow][newColumn] = '.';

        score += 5;

        setBrowserMessage(
            "ROYAL KEY FOUND!",
            "You found the Royal Key!\n\n"
            "The key was pushed onto the top of your stack.\n"
            "Remember that the newest item is now at index top.",
            "You earned 5 points! Find the exit.",
            "movement"
        );

        return;
    }


    // ======================================
    // GUARD
    // ======================================

    if (nextCell == 'G' && !guardDefeated) {

        towerKnightRow = newRow;
        towerKnightColumn = newColumn;

        if (!guardChallengeDone) {

            browserStep = 3;
            browserAttempts = 0;

            codeText =
                "if (________________) {\n"
                "    cout << \"Stack is empty\";\n"
                "}";

            setBrowserMessage(
                "THE STACK GUARD",
                "A guard blocks the passage!\n\n"
                "Before removing an item, a program should check "
                "whether the stack is empty.\n\n"
                "An empty stack has no valid item index.",
                "GUARD CHALLENGE: Enter the condition that detects an empty stack.",
                "challenge"
            );

            return;
        }

        if (top == -1) {

            setBrowserMessage(
                "YOUR INVENTORY IS EMPTY!",
                "The guard needs an item to inspect, but your stack is empty.\n\n"
                "Collect an item before trying to pass.",
                "Find an item and return to the guard.",
                "movement"
            );

            return;
        }

        if (items[top] == 2) {

            hasKey = true;
            guardDefeated = true;

            tower[newRow][newColumn] = '.';

            setBrowserMessage(
                "GUARD DEFEATED!",
                "The guard notices the Royal Key at the top of your stack.\n\n"
                "He recognizes it and steps aside without taking it.",
                "Continue toward the exit.",
                "movement"
            );
        }

        else {

            int sacrificedItem = items[top--];

            guardDefeated = true;

            tower[newRow][newColumn] = '.';

            setBrowserMessage(
                "THE GUARD TOOK YOUR ITEM!",
                "The guard removed the item at the top of your stack.\n\n"
                "This is a POP operation. The top index decreased.",
                "The guard steps aside. Continue toward the exit.",
                "movement"
            );
        }

        return;
    }


    // ======================================
    // EXIT
    // ======================================

    if (nextCell == 'E') {

        towerKnightRow = newRow;
        towerKnightColumn = newColumn;

        browserStep = 5;
        browserAttempts = 0;

        codeText = "items[top] == 2";

        setBrowserMessage(
            "LOCKED EXIT",
            "The tower exit is locked!\n\n"
            "You need the Royal Key at the TOP of your stack.\n\n"
            "The Royal Key has the value 2.\n"
            "The exit must check the item currently at the top.",
            "FINAL CHALLENGE: Enter 1 if items[top] == 2 is true, or 2 if false.",
            "challenge"
        );

        return;
    }


    // ======================================
    // NORMAL MOVEMENT
    // ======================================

    towerKnightRow = newRow;
    towerKnightColumn = newColumn;

    setBrowserMessage(
        "KEEP MOVING!",
        "You moved through the tower.\n\n"
        "Remember: a stack follows Last In, First Out.",
        "Use W, A, S, or D to continue.",
        "movement"
    );
}
