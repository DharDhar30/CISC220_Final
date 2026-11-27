#include "../game.h"
#include <iostream>
#include <string>
using namespace std;

void Game::setupHashTable() {
    for (int i = 0; i < 11; i++) {
        hashTable[i].occupied = false;
        hashTable[i].key = 0;
        hashTable[i].value = "";
    }
    insertHash(12, "Old Coin");
    insertHash(25, "Broken Glass");
    insertHash(17, "Cursed Ring");
    insertHash(27, "Broken Shield");
    insertHash(48, "Empty Bottle");
}

int Game::hashFunction(int key) {
    return key % 11;
}

void Game::insertHash(int key, const char* value) {
    int index = hashFunction(key);
    int attempts = 0;

    // Linear probing handles collisions.
    while (hashTable[index].occupied && attempts < 11) {
        index = (index + 1) % 11;
        attempts++;
    }
    if (attempts == 11) {
        return;
    }

    hashTable[index].key = key;
    hashTable[index].value = value;
    hashTable[index].occupied = true;
}

const char* Game::searchHash(int key) {
    int index = hashFunction(key);
    int attempts = 0;

    while (attempts < 11) {
        if (!hashTable[index].occupied) {
            return "NOT FOUND";
        }
        if (hashTable[index].key == key) {
            return hashTable[index].value;
        }

        // Check the next position after a collision.
        index = (index + 1) % 11;
        attempts++;
    }
    return "NOT FOUND";
}
// Level 3
bool Game::playHashMap() {
    cout << "\nLEVEL 3: THE LOCKED GATE\n";
    cout << "DATA STRUCTURE: HASH TABLE\n\n";

        cout << "The knight has reached another section of the castle.\n";
    cout << "A guardian stands in front of two encrypted locks.\n";
    cout << "To open the gate, you must solve both hash table puzzles.\n\n";

    cout << "       .-==============-.\n";
    cout << "       |   GUARDIAN     |\n";
    cout << "       |    [0_0]       |\n";
    cout << "       |   SECURITY     |\n";
    cout << "       |     GUARD      |\n";
    cout << "       '----------------'\n\n";

    cout << "The castle uses a hash table with 11 slots.\n";
    cout << "Its hash function is: key % 11\n";

    setupHashTable();

    auto showTable = [&]() {
        cout << "\nCURRENT HASH TABLE\n";

        for (int i = 0; i < 11; i++) {
            cout << "[" << i << "] ";
            if (hashTable[i].occupied) {
                cout << hashTable[i].key << ": "
                     << hashTable[i].value;
            } else {
                cout << "EMPTY";
            }
            cout << "\n";
        }
    };

    // Asks the player to enter an index.
    auto askForIndex = [&](const char* question, int correctIndex,
                           const char* hint) {
        char answer = ' ';

        while (!gameOver) {
            cout << question << "\n";
            cout << "Enter the index (H for hint, Q to quit): ";
            cin >> answer;

            if (answer == 'Q' || answer == 'q') {
                askForHelp(answer);
                return false;
            }

            if (answer == 'H' || answer == 'h') {
                askForHelp(answer);
                cout << hint << "\n";
            } else if (answer >= '0' && answer <= '9'
                       && answer - '0' == correctIndex) {
                cout << "Correct!\n";
                return true;
                       } else {
                           cout << "Not quite. Try again.\n";
                       }
        }

        return false;
    };

    // INITIAL TABLE
    showTable();

    // LOCK 1: LINEAR PROBING
    cout << "LOCK 1: THE LINEAR PROBING CHALLENGE\n";

    cout << "\nThe guardian blocks your path.\n";
    cout << "You must insert the Royal Key into the hash table.\n";
    cout << "The Royal Key has key 37.\n";

    cout << "\nCHALLENGE 1: FIND THE STARTING INDEX\n";

    cout << "Calculate: 37 % 11\n";

    if (!askForIndex(
        "Which index should we check first?",
        4,
        "Divide 37 by 11 and find the remainder."
    )) {
        return false;
    }

    score += 5;

    cout << "\nCorrect! 37 % 11 = 4.\n";
    cout << "We begin at index 4.\n";

    // Linear probing checks the next slot.
    int current = hashFunction(37);

    while (hashTable[current].occupied) {
        cout << "\nIndex [" << current << "] is occupied by "
             << hashTable[current].key << ": "
             << hashTable[current].value << ".\n";

        int nextIndex = (current + 1) % 11;

        cout << "Linear probing checks the next available position.\n";

        if (!askForIndex(
            "Which index should we check next?",
            nextIndex,
            "Linear probing moves forward by one slot."
        )) {
            return false;
        }
        current = nextIndex;
    }

    cout << "\nIndex [" << current << "] is EMPTY!\n";
    cout << "The Royal Key can be inserted here.\n";

    insertHash(37, "Royal Key");
    score += 10;

    cout << "\nThe Royal Key was inserted using LINEAR PROBING!\n";

    showTable();

    // Search using linear probing.
    cout << "\nCHALLENGE 2: SEARCH FOR THE ROYAL KEY\n";

    cout << "The hash table must now find key 37.\n";
    cout << "Where does the search begin?\n";

    if (!askForIndex(
        "Enter the starting index:",
        4,
        "The search begins at the hash function's calculated index."
    )) {
        return false;
    }

    int searchIndex = hashFunction(37);
    bool found = false;
    cout << "\nLINEAR SEARCH VISUALIZATION\n";
    for (int i = 0; i < 11 && !found; i++) {
        cout << "Checking index [" << searchIndex << "]: ";

        if (!hashTable[searchIndex].occupied) {
            cout << "EMPTY. Search stops.\n";
            break;
        }

        cout << hashTable[searchIndex].key << ": "
             << hashTable[searchIndex].value << "\n";

        if (hashTable[searchIndex].key == 37) {
            found = true;
            cout << "MATCH! The Royal Key was found.\n";
        } else {
            cout << "Not the correct key. Move to the next slot.\n";
            searchIndex = (searchIndex + 1) % 11;
        }
    }

    if (!found) {
        cout << "The Royal Key could not be found.\n";
        return false;
    }

    score += 5;

    cout << "\nLOCK 1 UNLOCKED!\n";
    cout << "The guardian activates the second lock.\n";

    // LOCK 2: QUADRATIC PROBING
    cout << "LOCK 2: THE QUADRATIC PROBING CHALLENGE\n";

    cout << "\nThe second lock uses a different hash table.\n";
    cout << "You must insert the Royal Key again.\n";
    cout << "This time, you must use QUADRATIC PROBING.\n";

    // Reset the table for the second lock.
    setupHashTable();

    showTable();

    cout << "\nQuadratic probing uses this formula:\n";
    cout << "(hash index + i * i) % 11\n";

    cout << "\nCHALLENGE 3: FIND THE STARTING INDEX\n";

    cout << "The Royal Key still has key 37.\n";
    cout << "Calculate: 37 % 11\n";

    if (!askForIndex(
        "Which index should we check first?",
        4,
        "Calculate the remainder of 37 divided by 11."
    )) {
        return false;
    }

    score += 5;

    cout << "\nCorrect! We begin at index 4.\n";

    // Quadratic probing checks positions using i * i.
    int hashIndex = hashFunction(37);
    int quadraticIndex = hashIndex;
    int i = 0;

    while (hashTable[quadraticIndex].occupied && i < 11) {
        cout << "\nIndex [" << quadraticIndex << "] is occupied by "
             << hashTable[quadraticIndex].key << ": "
             << hashTable[quadraticIndex].value << ".\n";

        i++;

        int nextIndex = (hashIndex + i * i) % 11;

        cout << "Using quadratic probing:\n";
        cout << "(" << hashIndex << " + " << i
             << " * " << i << ") % 11\n";

        if (!askForIndex(
            "Which index should we check next?",
            nextIndex,
            "Square the attempt number, add it to the original hash index, and take the remainder."
        )) {
            return false;
        }

        quadraticIndex = nextIndex;
    }

    if (i == 11 && hashTable[quadraticIndex].occupied) {
        cout << "No empty slot was found.\n";
        return false;
    }

    cout << "\nIndex [" << quadraticIndex << "] is EMPTY!\n";
    cout << "The Royal Key can be inserted here.\n";

    // Insert the key at the quadratic probing position.
    hashTable[quadraticIndex].key = 37;
    hashTable[quadraticIndex].value = "Royal Key";
    hashTable[quadraticIndex].occupied = true;

    score += 10;

    cout << "\nThe Royal Key was inserted using QUADRATIC PROBING!\n";

    showTable();

    // Search using quadratic probing.
    cout << "\nCHALLENGE 4: SEARCH USING QUADRATIC PROBING\n";

    cout << "Now search for key 37 using the quadratic formula.\n";
    cout << "The search starts at the original hash index.\n";

    if (!askForIndex(
        "Which index should we check first?",
        4,
        "Calculate 37 % 11."
    )) {
        return false;
    }

    cout << "\nQUADRATIC SEARCH VISUALIZATION\n";

    quadraticIndex = hashIndex;
    i = 0;
    found = false;

    while (i < 11 && !found) {
        cout << "Checking index [" << quadraticIndex << "]: ";

        if (!hashTable[quadraticIndex].occupied) {
            cout << "EMPTY. Search stops.\n";
            break;
        }

        cout << hashTable[quadraticIndex].key << ": "
             << hashTable[quadraticIndex].value << "\n";

        if (hashTable[quadraticIndex].key == 37) {
            found = true;
            cout << "MATCH! The Royal Key was found.\n";
        } else {
            i++;
            quadraticIndex = (hashIndex + i * i) % 11;
            cout << "Not the correct key. Calculate the next quadratic position.\n";
        }
    }

    if (!found) {
        cout << "The Royal Key could not be found.\n";
        return false;
    }
    score += 10;



//Exit: yayyyy we are done!
    cout << "THE GUARDIAN HAS BEEN DEFEATED!\n";

    cout << "\nBoth locks have been successfully opened.\n";
    cout << "You found the Royal Key and unlocked the gate!\n";

    cout << "\nLEVEL 3 COMPLETE!\n";

    cout << "\nYour score: " << score << "\n";

    return true;
    }


#include "../game.h"
#include <string>
#include <cctype>

using namespace std;


// ==========================================
// BROWSER VERSION: LEVEL 3 - THE LOCKED GATE
// ==========================================

void Game::startBrowserLevel3() {

    level = 3;

    setupHashTable();

    hashStep = 0;
    hashCurrent = 4;
    hashAttempt = 0;
    hashSearchIndex = 4;
    hashFound = false;

    browserStep = 0;
    browserAttempts = 0;

    codeText = "";

    setBrowserMessage(
        "LEVEL 3: THE LOCKED GATE",
        "The knight has reached another section of the castle.\n"
        "A guardian stands in front of two encrypted locks.\n"
        "To open the gate, you must solve both hash table puzzles.\n\n"

        "QUICK LESSON: A hash table stores information using keys "
        "and calculated indexes.\n\n"

        "This castle uses a hash table with 11 slots.\n"
        "Its hash function is:\n"
        "key % 11\n\n"

        "A collision happens when the calculated slot is already occupied.\n\n"

        "LINEAR PROBING: Check the next slot. Continue forward "
        "until an empty slot is found.\n\n"

        "QUADRATIC PROBING: Check positions using squared increments.\n"
        "The formula is:\n"
        "(hash index + i * i) % 11",
        "The Royal Key has key 37. Calculate its starting index.",
        "challenge"
    );
}


// ==========================================
// BROWSER INPUT: LEVEL 3
// ==========================================

void Game::inputBrowserLevel3(const string& input) {

    string answer = input;

    // Normalize input
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // Remove spaces
    string cleaned = "";

    for (int i = 0; i < (int)answer.length(); i++) {
        if (answer[i] != ' ' && answer[i] != '\t') {
            cleaned += answer[i];
        }
    }

    answer = cleaned;


    // ======================================
    // QUIT
    // ======================================

    if (answer == "q") {

        gameOver = true;

        setBrowserMessage(
            "QUEST PAUSED",
            "You left the locked gate.",
            "Your adventure has ended.",
            "movement"
        );

        return;
    }


    // ======================================
    // HINTS
    // ======================================

    if (answer == "h") {

        string hint = "";

        if (hashStep == 0 || hashStep == 3) {
            hint = "Use the hash function to calculate the remainder "
                   "when the key is divided by 11.";
        }
        else if (hashStep == 1) {
            hint = "Linear probing moves forward one slot at a time. "
                   "Remember to wrap around after index 10.";
        }
        else if (hashStep == 2) {
            hint = "The search begins at the index calculated by "
                   "the hash function.";
        }
        else if (hashStep == 4) {
            hint = "Use the original hash index and square the attempt "
                   "number before taking the remainder.";
        }
        else if (hashStep == 5) {
            hint = "The search begins at the original hash index. "
                   "Then follow the quadratic probing formula.";
        }

        setBrowserMessage(
            "HASH TABLE HINT",
            hint,
            "Return to the current challenge and enter your answer.",
            "challenge"
        );

        return;
    }


    // ======================================
    // LOCK 1: LINEAR PROBING
    // ======================================

    // CHALLENGE 1: STARTING INDEX

    if (hashStep == 0) {

        if (answer == "4") {

            score += 5;

            hashCurrent = 4;
            hashStep = 1;

            setBrowserMessage(
                "CORRECT!",
                "The hash function calculates the starting index.\n\n"
                "The Royal Key begins its search at index 4.\n\n"
                "Now use linear probing to find an empty slot.",
                "Which index should we check next?",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "NOT QUITE!",
                "The Royal Key has key 37.\n"
                "The hash function is key % 11.\n\n"
                "Calculate the remainder.",
                "CHALLENGE 1: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }


    // CHALLENGE 1 CONTINUED: LINEAR PROBING

    if (hashStep == 1) {

        int nextIndex = (hashCurrent + 1) % 11;

        if (answer == to_string(nextIndex)) {

            hashCurrent = nextIndex;

            if (hashTable[hashCurrent].occupied) {

                setBrowserMessage(
                    "COLLISION!",
                    "That slot is already occupied by "
                    + string(hashTable[hashCurrent].value) + ".\n\n"
                    "Linear probing checks the next available position.",
                    "Which index should we check next?",
                    "challenge"
                );
            }

            else {

                // Insert Royal Key
                hashTable[hashCurrent].key = 37;
                hashTable[hashCurrent].value = "Royal Key";
                hashTable[hashCurrent].occupied = true;

                score += 10;

                hashStep = 2;
                hashSearchIndex = 4;

                setBrowserMessage(
                    "ROYAL KEY INSERTED!",
                    "You found an empty slot using linear probing.\n\n"
                    "The Royal Key has been inserted into the hash table.\n\n"
                    "You earned 10 points!",
                    "CHALLENGE 2: Where does the search for key 37 begin?",
                    "challenge"
                );
            }
        }

        else {

            setBrowserMessage(
                "INCORRECT INDEX",
                "Linear probing checks the next position in the table.\n\n"
                "If the table reaches the end, it wraps around to index 0.",
                "Which index should we check next?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // CHALLENGE 2: LINEAR SEARCH
    // ======================================

    if (hashStep == 2) {

        if (answer == "4") {

            hashSearchIndex = hashFunction(37);
            hashFound = false;

            string searchMessage = "LINEAR SEARCH VISUALIZATION\n\n";

            for (int i = 0; i < 11 && !hashFound; i++) {

                searchMessage += "Checking index ["
                    + to_string(hashSearchIndex) + "]: ";

                if (!hashTable[hashSearchIndex].occupied) {
                    searchMessage += "EMPTY. Search stops.\n";
                    break;
                }

                searchMessage += to_string(hashTable[hashSearchIndex].key);
                searchMessage += ": ";
                searchMessage += hashTable[hashSearchIndex].value;
                searchMessage += "\n";

                if (hashTable[hashSearchIndex].key == 37) {

                    hashFound = true;
                    searchMessage += "MATCH! The Royal Key was found.\n";
                }

                else {

                    searchMessage += "Not the correct key. Move to the next slot.\n";

                    hashSearchIndex = (hashSearchIndex + 1) % 11;
                }
            }

            if (!hashFound) {

                setBrowserMessage(
                    "SEARCH FAILED",
                    searchMessage,
                    "The Royal Key could not be found.",
                    "movement"
                );

                return;
            }

            score += 5;

            // Prepare second lock
            setupHashTable();

            hashStep = 3;
            hashCurrent = 4;
            hashAttempt = 0;

            setBrowserMessage(
                "LOCK 1 UNLOCKED!",
                searchMessage
                + "\nThe guardian activates the second lock.\n\n"
                + "The second lock uses QUADRATIC PROBING.\n"
                + "The hash table has been reset.",
                "CHALLENGE 3: Calculate the starting index for key 37.",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "WRONG STARTING INDEX",
                "The search begins at the index calculated by "
                "the hash function.\n\n"
                "Use the same hash function from the insertion process.",
                "CHALLENGE 2: Where does the search for key 37 begin?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // LOCK 2: QUADRATIC PROBING
    // ======================================

    // CHALLENGE 3: STARTING INDEX

    if (hashStep == 3) {

        if (answer == "4") {

            score += 5;

            hashCurrent = 4;
            hashAttempt = 1;
            hashStep = 4;

            setBrowserMessage(
                "CORRECT!",
                "The starting index is calculated using the hash function.\n\n"
                "Quadratic probing uses this formula:\n"
                "(hash index + i * i) % 11\n\n"
                "Now calculate the next position using i = 1.",
                "CHALLENGE 3: Which index should we check next?",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "NOT QUITE!",
                "The Royal Key still has key 37.\n\n"
                "The second lock uses the same hash function.",
                "CHALLENGE 3: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }


    // CHALLENGE 3 CONTINUED: QUADRATIC PROBING

    if (hashStep == 4) {

        int expectedIndex =
            (4 + hashAttempt * hashAttempt) % 11;

        if (answer == to_string(expectedIndex)) {

            hashCurrent = expectedIndex;

            if (hashTable[hashCurrent].occupied) {

                hashAttempt++;

                setBrowserMessage(
                    "COLLISION!",
                    "That slot is occupied by "
                    + string(hashTable[hashCurrent].value) + ".\n\n"
                    "Increase the attempt number and use the quadratic formula again.",
                    "Which index should we check next?",
                    "challenge"
                );
            }

            else {

                // Insert Royal Key
                hashTable[hashCurrent].key = 37;
                hashTable[hashCurrent].value = "Royal Key";
                hashTable[hashCurrent].occupied = true;

                score += 10;

                hashStep = 5;

                setBrowserMessage(
                    "ROYAL KEY INSERTED!",
                    "You found an empty slot using quadratic probing.\n\n"
                    "The Royal Key has been inserted into the second hash table.\n\n"
                    "You earned 10 points!",
                    "CHALLENGE 4: Where does the quadratic search begin?",
                    "challenge"
                );
            }
        }

        else {

            setBrowserMessage(
                "INCORRECT INDEX",
                "Quadratic probing uses squared increments.\n\n"
                "Use the original hash index and the current attempt number.",
                "Which index should we check next?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // CHALLENGE 4: QUADRATIC SEARCH
    // ======================================

    if (hashStep == 5) {

        if (answer == "4") {

            int originalIndex = hashFunction(37);
            int attempt = 0;
            int searchIndex = originalIndex;

            hashFound = false;

            string searchMessage =
                "QUADRATIC SEARCH VISUALIZATION\n\n";

            while (attempt < 11 && !hashFound) {

                searchMessage += "Checking index ["
                    + to_string(searchIndex) + "]: ";

                if (!hashTable[searchIndex].occupied) {

                    searchMessage += "EMPTY. Search stops.\n";
                    break;
                }

                searchMessage += to_string(hashTable[searchIndex].key);
                searchMessage += ": ";
                searchMessage += hashTable[searchIndex].value;
                searchMessage += "\n";

                if (hashTable[searchIndex].key == 37) {

                    hashFound = true;
                    searchMessage += "MATCH! The Royal Key was found.\n";
                }

                else {

                    searchMessage +=
                        "Not the correct key. Calculate the next quadratic position.\n";

                    attempt++;

                    searchIndex =
                        (originalIndex + attempt * attempt) % 11;
                }
            }

            if (!hashFound) {

                setBrowserMessage(
                    "SEARCH FAILED",
                    searchMessage,
                    "The Royal Key could not be found.",
                    "movement"
                );

                return;
            }

            score += 10;

            hashStep = 6;

            setBrowserMessage(
                "THE GUARDIAN HAS BEEN DEFEATED!",
                searchMessage
                + "\nBoth locks have been successfully opened.\n\n"
                + "You found the Royal Key and unlocked the gate!\n\n"
                + "LEVEL 3 COMPLETE!",
                "You earned 10 points! Continue to the next level.",
                "continue"
            );

            completeBrowserLevel();
        }

        else {

            setBrowserMessage(
                "WRONG STARTING INDEX",
                "The quadratic search begins at the original hash index.\n\n"
                "Use the hash function to calculate that starting position.",
                "CHALLENGE 4: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }
}
