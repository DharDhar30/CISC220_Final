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

    codeText =
        "int hashFunction(int key) {\n"
        "    return key % 11;\n"
        "}\n\n"
        "// Each index stores a key and value.";

    setBrowserMessage(
        "LEVEL 3: THE LOCKED GATE",
        "The knight has reached another section of the castle.\n"
        "A guardian stands before two encrypted locks.\n\n"

        "The guardian points to a table containing the castle's "
        "treasures. Each treasure is stored using a key and a value.\n\n"

        "YOUR GOAL\n"
        "Insert the Royal Key into both locks, then search for it "
        "to prove that it was stored correctly.\n\n"

        "HASH TABLE BASICS\n"
        "A hash table stores information in numbered positions "
        "called indexes.\n\n"

        "The KEY is the number used to calculate where an item "
        "should be stored.\n\n"

        "The VALUE is the information stored with that key.\n\n"

        "The HASH FUNCTION calculates the starting index:\n"
        "key % 11\n\n"

        "For example, key 12 gives 12 % 11 = 1. "
        "So Old Coin is stored at index 1.\n\n"

        "A COLLISION happens when two keys calculate the same "
        "starting index, or when the calculated position is "
        "already occupied.",
        "The Royal Key has key 37. Calculate its starting index.",
        "challenge"
    );
}


// ==========================================
// BROWSER INPUT: LEVEL 3
// ==========================================

void Game::inputBrowserLevel3(const string& input) {

    string answer = input;

    // Normalize input.
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // Remove spaces and tabs.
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

            hint =
                "The hash function divides the key by the table size.\n\n"
                "The index is the REMAINDER, not the quotient.\n\n"
                "Calculate 37 % 11.";
        }

        else if (hashStep == 1) {

            hint =
                "Linear probing checks the next index in order.\n\n"
                "If the current position is 4, add 1 to find "
                "the next position.";
        }

        else if (hashStep == 2 || hashStep == 5) {

            hint =
                "Searching begins at the same index calculated "
                "by the hash function during insertion.\n\n"
                "Use the Royal Key's original key.";
        }

        else if (hashStep == 6) {

            hint =
                "Linear probing moves forward one position at a time.\n\n"
                "Use the index that was just checked, then move "
                "forward by one.";
        }

        else if (hashStep == 4) {

            hint =
                "Quadratic probing uses the ORIGINAL hash index.\n\n"
                "Square the current attempt number, add it to "
                "the original index, and take the remainder.";
        }

        else if (hashStep == 7) {

            hint =
                "The search must follow the same quadratic sequence "
                "used during insertion.\n\n"
                "Use the original hash index and the next attempt number.";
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


    // CHALLENGE 1: CALCULATE THE STARTING INDEX

    if (hashStep == 0) {

        if (answer == "4") {

            score += 5;

            hashCurrent = hashFunction(37);
            hashStep = 1;
            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT! +5 POINTS",
                "The hash function calculates the starting index:\n\n"
                "37 % 11 = 4\n\n"

                "The Royal Key begins at index 4.\n\n"

                "Look at the current table. Index 4 already contains "
                "key 48, the Empty Bottle.\n\n"

                "This is a COLLISION. The key cannot be inserted "
                "into an occupied position.\n\n"

                "The first lock uses LINEAR PROBING, which checks "
                "the next position in the table.",
                "Which index should we check next?",
                "challenge"
            );
        }

        else {

            browserAttempts++;

            setBrowserMessage(
                "NOT QUITE!",
                "The Royal Key has key 37.\n\n"
                "The hash function is:\n"
                "key % 11\n\n"
                "The remainder tells us the starting index.\n\n"
                "Remember, 11 goes into 37 three times, with "
                "a remainder left over.",
                "CHALLENGE 1: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // LINEAR PROBING: INSERT THE KEY
    // ======================================

    if (hashStep == 1) {

        int nextIndex = (hashCurrent + 1) % 11;

        if (answer == to_string(nextIndex)) {

            hashCurrent = nextIndex;

            if (hashTable[hashCurrent].occupied) {

                string explanation =
                    "Index [" + to_string(hashCurrent) + "] "
                    "is occupied.\n\n"

                    "The table contains key "
                    + to_string(hashTable[hashCurrent].key)
                    + ": "
                    + string(hashTable[hashCurrent].value)
                    + ".\n\n"

                    "A collision means we cannot insert the Royal Key "
                    "here.\n\n"

                    "LINEAR PROBING checks the next index by adding 1.";

                setBrowserMessage(
                    "COLLISION!",
                    explanation,
                    "Which index should we check next?",
                    "challenge"
                );
            }

            else {

                hashTable[hashCurrent].key = 37;
                hashTable[hashCurrent].value = "Royal Key";
                hashTable[hashCurrent].occupied = true;

                score += 10;

                hashStep = 2;
                hashSearchIndex = 4;
                browserAttempts = 0;

                setBrowserMessage(
                    "ROYAL KEY INSERTED! +10 POINTS",
                    "Index [" + to_string(hashCurrent) + "] "
                    "was empty, so the Royal Key could be inserted.\n\n"

                    "LINEAR PROBING checked each position in order:\n\n"
                    "4 -> 5 -> 6 -> 7\n\n"

                    "The key 37 is now stored at index 7.\n\n"

                    "Notice that the key is stored at index 7, "
                    "even though its original hash index was 4.\n\n"

                    "The next challenge is to SEARCH for the key.",
                    "CHALLENGE 2: Where does the search for key 37 begin?",
                    "challenge"
                );
            }
        }

        else {

            browserAttempts++;

            setBrowserMessage(
                "INCORRECT INDEX",
                "Linear probing moves forward one position at a time.\n\n"
                "The next position is calculated by:\n\n"
                "(current index + 1) % 11\n\n"
                "Try following the table in order.",
                "Which index should we check next?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // CHALLENGE 2: START LINEAR SEARCH
    // ======================================

    if (hashStep == 2) {

        if (answer == "4") {

            hashSearchIndex = hashFunction(37);
            hashStep = 6;
            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT!",
                "A search begins at the index calculated by "
                "the hash function.\n\n"

                "37 % 11 = 4\n\n"

                "We are searching for key 37.\n\n"

                "Checking index [4]:\n"
                "Key 48: Empty Bottle\n\n"

                "This is not the Royal Key. Because the key was "
                "inserted using linear probing, the search must "
                "continue to the next position.",
                "Which index should the search check next?",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "WRONG STARTING INDEX",
                "The search begins at the original hash index.\n\n"
                "Use the same hash function that was used "
                "when the Royal Key was inserted.",
                "CHALLENGE 2: Where does the search for key 37 begin?",
                "challenge"
            );
        }

        return;
    }


    // LINEAR SEARCH: FOLLOW EACH POSITION

    if (hashStep == 6) {

        int nextIndex = (hashSearchIndex + 1) % 11;

        if (answer == to_string(nextIndex)) {

            hashSearchIndex = nextIndex;

            string explanation =
                "The search is now checking index ["
                + to_string(hashSearchIndex) + "].\n\n";

            if (!hashTable[hashSearchIndex].occupied) {

                explanation +=
                    "This position is EMPTY.\n\n"
                    "The search stops because the Royal Key would "
                    "have been inserted before this empty position "
                    "if it existed in this probing sequence.";

                setBrowserMessage(
                    "KEY NOT FOUND",
                    explanation,
                    "The search has stopped.",
                    "challenge"
                );

                return;
            }

            explanation +=
                "Key "
                + to_string(hashTable[hashSearchIndex].key)
                + ": "
                + string(hashTable[hashSearchIndex].value)
                + "\n\n";

            if (hashTable[hashSearchIndex].key == 37) {

                score += 5;

                setupHashTable();

                hashStep = 3;
                hashCurrent = 4;
                hashAttempt = 1;
                browserAttempts = 0;

                setBrowserMessage(
                    "ROYAL KEY FOUND! LOCK 1 UNLOCKED!",
                    explanation
                    + "MATCH! The key 37 was found.\n\n"
                    + "The search followed the same linear probing "
                    "sequence used during insertion.\n\n"
                    + "You earned 5 points.\n\n"
                    + "The guardian activates the second lock.\n\n"
                    + "The table has been reset. This time, the lock "
                    "uses QUADRATIC PROBING.",
                    "CHALLENGE 3: Calculate the starting index for key 37.",
                    "challenge"
                );
            }

            else {

                explanation +=
                    "This is not the Royal Key.\n\n"
                    "Linear probing moves forward by one position.";

                setBrowserMessage(
                    "KEEP SEARCHING",
                    explanation,
                    "Which index should the search check next?",
                    "challenge"
                );
            }
        }

        else {

            setBrowserMessage(
                "INCORRECT INDEX",
                "Linear probing checks the next position in order.\n\n"
                "Add 1 to the index that was just checked.\n\n"
                "If you reach index 10, the table wraps around to 0.",
                "Which index should the search check next?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // LOCK 2: QUADRATIC PROBING
    // ======================================


    // CHALLENGE 3: CALCULATE THE STARTING INDEX

    if (hashStep == 3) {

        if (answer == "4") {

            score += 5;

            hashCurrent = 4;
            hashAttempt = 1;
            hashStep = 4;
            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT! +5 POINTS",
                "The hash function is still:\n\n"
                "37 % 11 = 4\n\n"

                "Both locks use the same starting hash index.\n\n"

                "However, the second lock uses QUADRATIC PROBING.\n\n"

                "Instead of checking the next position by adding 1, "
                "quadratic probing uses squared increments.\n\n"

                "FORMULA:\n"
                "(original hash index + i * i) % 11\n\n"

                "For the first attempt, i = 1.",
                "CHALLENGE 3: Calculate the next index using i = 1.",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "NOT QUITE!",
                "The hash function has not changed.\n\n"
                "The Royal Key still has key 37, and the table "
                "still has 11 positions.\n\n"
                "Calculate the remainder of 37 divided by 11.",
                "CHALLENGE 3: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // QUADRATIC PROBING: INSERT THE KEY
    // ======================================

    if (hashStep == 4) {

        int originalIndex = hashFunction(37);

        int expectedIndex =
            (originalIndex + hashAttempt * hashAttempt) % 11;

        if (answer == to_string(expectedIndex)) {

            hashCurrent = expectedIndex;

            string calculation =
                "(" + to_string(originalIndex)
                + " + " + to_string(hashAttempt)
                + " * " + to_string(hashAttempt)
                + ") % 11 = "
                + to_string(expectedIndex);

            if (hashTable[hashCurrent].occupied) {

                string explanation =
                    "QUADRATIC PROBING calculation:\n\n"
                    + calculation
                    + "\n\nIndex ["
                    + to_string(hashCurrent)
                    + "] is occupied by "
                    + string(hashTable[hashCurrent].value)
                    + ".\n\n"

                    "We have another collision.\n\n"
                    "Increase the attempt number and square it "
                    "to calculate the next position.";

                hashAttempt++;

                setBrowserMessage(
                    "COLLISION!",
                    explanation,
                    "Calculate the next index using the new attempt number.",
                    "challenge"
                );
            }

            else {

                hashTable[hashCurrent].key = 37;
                hashTable[hashCurrent].value = "Royal Key";
                hashTable[hashCurrent].occupied = true;

                score += 10;

                hashStep = 5;
                hashSearchIndex = 4;
                browserAttempts = 0;

                setBrowserMessage(
                    "ROYAL KEY INSERTED! +10 POINTS",
                    "The quadratic calculation was:\n\n"
                    + calculation
                    + "\n\n"

                    "Index [" + to_string(hashCurrent) + "] "
                    "was empty.\n\n"

                    "The Royal Key has been inserted using "
                    "QUADRATIC PROBING.\n\n"

                    "Notice how quadratic probing checked a different "
                    "position from linear probing.\n\n"

                    "Linear probing checked 4 -> 5 -> 6 -> 7.\n"
                    "Quadratic probing checked 4 -> 5 -> 8.\n\n"

                    "Now prove that the key can be found.",
                    "CHALLENGE 4: Where does the quadratic search begin?",
                    "challenge"
                );
            }
        }

        else {

            string calculation =
                "The original hash index is 4.\n\n"
                "The current attempt number is "
                + to_string(hashAttempt)
                + ".\n\n"

                "Use:\n"
                "(4 + i * i) % 11\n\n"

                "Remember to square the attempt number first.";

            setBrowserMessage(
                "INCORRECT INDEX",
                calculation,
                "Calculate the next quadratic position.",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // CHALLENGE 4: START QUADRATIC SEARCH
    // ======================================

    if (hashStep == 5) {

        if (answer == "4") {

            hashSearchIndex = hashFunction(37);
            hashAttempt = 1;
            hashStep = 7;
            browserAttempts = 0;

            setBrowserMessage(
                "CORRECT!",
                "The search begins at the original hash index:\n\n"
                "37 % 11 = 4\n\n"

                "Checking index [4]:\n"
                "Key 48: Empty Bottle\n\n"

                "This is not the Royal Key.\n\n"

                "The key was inserted using quadratic probing, "
                "so the search must follow the same quadratic "
                "sequence.",
                "Calculate the next position using i = 1.",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "WRONG STARTING INDEX",
                "Quadratic searching still begins at the original "
                "hash index.\n\n"
                "The probing formula changes the later positions, "
                "not the starting position.",
                "CHALLENGE 4: Which index should we check first?",
                "challenge"
            );
        }

        return;
    }


    // ======================================
    // QUADRATIC SEARCH: FOLLOW EACH POSITION
    // ======================================

    if (hashStep == 7) {

        int originalIndex = hashFunction(37);

        int expectedIndex =
            (originalIndex + hashAttempt * hashAttempt) % 11;

        if (answer == to_string(expectedIndex)) {

            hashSearchIndex = expectedIndex;

            string calculation =
                "(" + to_string(originalIndex)
                + " + " + to_string(hashAttempt)
                + " * " + to_string(hashAttempt)
                + ") % 11 = "
                + to_string(expectedIndex);

            string explanation =
                "QUADRATIC SEARCH CALCULATION:\n\n"
                + calculation
                + "\n\n"

                "Checking index ["
                + to_string(hashSearchIndex)
                + "].\n\n";

            if (!hashTable[hashSearchIndex].occupied) {

                explanation +=
                    "This position is EMPTY.\n\n"
                    "The search stops because the key would have "
                    "been inserted before this empty position "
                    "in the same probing sequence.";

                setBrowserMessage(
                    "KEY NOT FOUND",
                    explanation,
                    "The search has stopped.",
                    "challenge"
                );

                return;
            }

            explanation +=
                "Key "
                + to_string(hashTable[hashSearchIndex].key)
                + ": "
                + string(hashTable[hashSearchIndex].value)
                + "\n\n";

            if (hashTable[hashSearchIndex].key == 37) {

                hashFound = true;
                score += 10;

                hashStep = 8;

                setBrowserMessage(
                    "THE GUARDIAN HAS BEEN DEFEATED!",
                    explanation
                    + "MATCH! The Royal Key was found.\n\n"
                    + "The search followed the same quadratic "
                    "probing sequence used during insertion.\n\n"
                    + "You earned 10 points.\n\n"
                    + "Both locks have been successfully opened.\n"
                    + "You found the Royal Key and unlocked the gate!\n\n"
                    + "LEVEL 3 COMPLETE!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
            }

            else {

                hashAttempt++;

                explanation +=
                    "This is not the Royal Key.\n\n"
                    "Increase the attempt number and use the "
                    "quadratic formula again.";

                setBrowserMessage(
                    "KEEP SEARCHING",
                    explanation,
                    "Calculate the next quadratic position.",
                    "challenge"
                );
            }
        }

        else {

            setBrowserMessage(
                "INCORRECT INDEX",
                "Use the original hash index and the current "
                "attempt number.\n\n"

                "The formula is:\n"
                "(original hash index + i * i) % 11\n\n"

                "Square i before adding it to the original index.",
                "Calculate the next quadratic position.",
                "challenge"
            );
        }

        return;
    }
}