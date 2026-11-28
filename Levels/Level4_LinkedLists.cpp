#include "../game.h"
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool Game::playLinkedList() {
    cout << "\nLEVEL 4: THE BROKEN RIVER\n";
    cout << "A flood has damaged the path across the river.\n";
    cout << "Eight stepping stones remain, but their connections are broken.\n";
    cout << "You must reconstruct the linked list to reach the other bank.\n";

    cout << "\nYOUR MISSION:\n";
    cout << "1. Investigate all disconnected chains.\n";
    cout << "2. Determine which pointers are missing.\n";
    cout << "3. Repair all three broken connections.\n";
    cout << "4. Cross all eight stones without falling.\n";

    // 8 nodes
    ListNode* n3 = new ListNode;
    ListNode* n7 = new ListNode;
    ListNode* n2 = new ListNode;
    ListNode* n9 = new ListNode;
    ListNode* n1 = new ListNode;
    ListNode* n8 = new ListNode;
    ListNode* n4 = new ListNode;
    ListNode* n6 = new ListNode;

    n3->data = 3;
    n7->data = 7;
    n2->data = 2;
    n9->data = 9;
    n1->data = 1;
    n8->data = 8;
    n4->data = 4;
    n6->data = 6;

    // build OG list
    n3->next = n7;
    n7->next = n2;
    n2->next = n9;
    n9->next = n1;
    n1->next = n8;
    n8->next = n4;
    n4->next = n6;
    n6->next = nullptr;

    ListNode* head = n3;

    // break three connections
    n7->next = nullptr;
    n9->next = nullptr;
    n8->next = nullptr;

    // 4 seperate chains exist now
    ListNode* fragment2 = n2;
    ListNode* fragment3 = n1;
    ListNode* fragment4 = n4;

    bool inspected = false;
    bool analyzed = false;
    bool crossed = false;

    int repairs = 0;
    int stonesCrossed = 1;

    ListNode* current = head;

    while (!gameOver && !crossed) {

        cout << "              THE BROKEN RIVER\n";
        cout << "\n              THE EIGHT STONES\n\n";

        int stoneValues[8] = {3, 7, 2, 9, 1, 8, 4, 6};

        for (int i = 0; i < 8; i++) {
            cout << "   [" << stoneValues[i] << "]  ";
        }

        cout << "\n";

        for (int i = 0; i < 8; i++) {
            if (current != nullptr && current->data == stoneValues[i]) {
                cout << "    K   ";
            } else {
                cout << "        ";
            }
        }

        cout << "\n\n";

        cout << "                DEEP WATER\n";
        cout << "\nRepairs completed: " << repairs << "/3\n";
        cout << "Stones crossed: " << stonesCrossed << "/8\n";

        if (current != nullptr) {
            cout << "Current stone: " << current->data << "\n";
        }

        cout << "\nRIVER COMMAND CENTER\n";
        cout << "1. Inspect all linked-list chains\n";
        cout << "2. Analyze the missing connections\n";
        cout << "3. Repair a broken pointer\n";
        cout << "4. Jump to the next stone\n";
        cout << "5. View the river map\n";
        cout << "H. Hint\n";
        cout << "Q. Quit\n";

        cout << "\nChoice: ";

        char choice;
        cin >> choice;

        // HINT
        if (choice == 'H' || choice == 'h') {
            askForHelp(choice);

            cout << "\nHINT:\n";
            cout << "A linked list does not use neighboring positions.\n";
            cout << "Each node stores data and a pointer to another node.\n";
            cout << "Look for nodes whose next pointer is NULL.\n";
        }

        // quit
        else if (choice == 'Q' || choice == 'q') {
            askForHelp(choice);
            gameOver = true;
        }

        // Inspect chains
        else if (choice == '1') {

            inspected = true;
            cout << "\n========== LINKED LIST INSPECTION ==========\n";

            ListNode* temp = head;

            cout << "\nCHAIN 1: Starting from HEAD\n";

            while (temp != nullptr) {
                cout << "[" << temp->data << "] -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
            temp = fragment2;
            cout << "\nCHAIN 2:\n";
            while (temp != nullptr) {
                cout << "[" << temp->data << "] -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
            temp = fragment3;
            cout << "\nCHAIN 3:\n";

            while (temp != nullptr) {
                cout << "[" << temp->data << "] -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
            temp = fragment4;
            cout << "\nCHAIN 4:\n";

            while (temp != nullptr) {
                cout << "[" << temp->data << "] -> ";
                temp = temp->next;
            }

            cout << "NULL\n";

            cout << "\nIMPORTANT OBSERVATION:\n";
            cout << "A NULL pointer means that the chain stops there.\n";
            cout << "The other nodes still exist, but HEAD cannot reach them.\n";
        }

        // Analyze teh broken connections
        else if (choice == '2') {

            if (!inspected) {
                cout << "\nInspect the chains before analyzing them.\n";
            } else {

                cout << "\n========== POINTER ANALYSIS ==========\n";

                cout << "There are eight nodes but only four separate chains.\n";
                cout << "Three connections must be restored.\n";

                cout << "\nCHALLENGE 1:\n";
                cout << "Which pointer is responsible for moving from one node to another?\n";
                cout << "1. data\n";
                cout << "2. next\n";
                cout << "3. head->data\n";

                char answer1;
                cout << "Answer: ";
                cin >> answer1;

                if (answer1 == '2') {

                    cout << "\nCorrect! The next pointer stores the address of the next node.\n";

                    cout << "\nCHALLENGE 2:\n";
                    cout << "If node 7 has next = NULL, what happens during traversal?\n";
                    cout << "1. Traversal stops at node 7\n";
                    cout << "2. Traversal automatically jumps to node 2\n";
                    cout << "3. The entire list is deleted\n";

                    char answer2;
                    cout << "Answer: ";
                    cin >> answer2;

                    if (answer2 == '1') {

                        cout << "\nCorrect! Traversal stops when the pointer is NULL.\n";

                        cout << "\nCHALLENGE 3:\n";
                        cout << "Which expression moves a pointer to the next node?\n";
                        cout << "1. current = current->data;\n";
                        cout << "2. current = current->next;\n";
                        cout << "3. current->next = current;\n";

                        char answer3;
                        cout << "Answer: ";
                        cin >> answer3;

                        if (answer3 == '2') {
                            analyzed = true;

                            cout << "\nALL THREE CHALLENGES COMPLETED!\n";
                            cout << "You understand linked-list traversal.\n";

                            score += 10;
                            cout << "You earned 10 points!\n";

                        } else {
                            cout << "\nIncorrect. Think about how traversal moves between nodes.\n";
                        }
                    } else {
                        cout << "\nIncorrect. NULL means there is no next node.\n";
                    }
                } else {
                    cout << "\nIncorrect. Each node uses its next pointer to connect to another node.\n";
                }
            }
        }
        // REPAIR A POINTER
        else if (choice == '3') {

            if (!inspected || !analyzed) {
                cout << "\nYou must inspect and analyze the list first.\n";
            } else if (repairs == 3) {
                cout << "\nAll three connections have already been repaired!\n";
            } else {

                cout << "\n========== POINTER REPAIR! ==========\n";

                cout << "Choose the node whose next pointer you want to repair.\n";
                cout << "Available broken nodes: 7, 9, 8\n";

                cout << "\nSource node: ";
                int source;
                cin >> source;

                cout << "Which node should it point to? ";
                int target;
                cin >> target;

                bool correct = false;

                if (source == 7 && target == 2 && n7->next == nullptr) {
                    n7->next = fragment2;
                    fragment2 = nullptr;
                    correct = true;
                }

                else if (source == 9 && target == 1 && n9->next == nullptr) {
                    n9->next = fragment3;
                    fragment3 = nullptr;
                    correct = true;
                }

                else if (source == 8 && target == 4 && n8->next == nullptr) {
                    n8->next = fragment4;
                    fragment4 = nullptr;
                    correct = true;
                }

                if (correct) {

                    repairs++;

                    cout << "\nPOINTER SUCCESSFULLY REPAIRED!\n";
                    cout << "Node " << source << " now points to node " << target << ".\n";

                    cout << "\nThe linked list is becoming connected!\n";

                    score += 5;
                    cout << "You earned 5 points!\n";

                } else {

                    cout << "\nINCORRECT CONNECTION!\n";
                    cout << "That is not the correct connection in the original path.\n";

                    cout << "Think about the order of the disconnected chains.\n";

                    loseLife();
                }
            }
        }

        // CROSS TO THE NEXT STONE
        else if (choice == '4') {

            if (current == nullptr) {
                cout << "\nYou are not standing on a connected stone.\n";
            }

            else if (current->next == nullptr) {

                cout << "\nTHE PATH ENDS HERE!\n";
                cout << "There is no next pointer to follow.\n";

                if (repairs < 3) {
                    cout << "Repair the remaining connections before continuing.\n";
                } else {
                    cout << "Something is wrong with the linked list.\n";
                }
            }

            else {

                cout << "\nThe next pointer leads to node "
                     << current->next->data << ".\n";

                cout << "Enter the number of the stone you want to jump to: ";

                int jump;
                cin >> jump;

                if (jump == current->next->data) {

                    current = current->next;
                    stonesCrossed++;

                    cout << "\nPERFECT JUMP!\n";
                    cout << "You followed the next pointer correctly.\n";

                    if (current->data == 6) {
                        crossed = true;
                    }
                } else {
                    cout << "\nYOU MISSED THE STONE!\n";
                    cout << "You cannot jump to a node that is not connected.\n";

                    loseLife();

                    cout << "You are swept back to the starting bank.\n";

                    current = head;
                    stonesCrossed = 0;
                }
            }
        }

        // VIEW THE MAP
        else if (choice == '5') {

            cout << "\n========== RIVER MAP ==========\n";

            cout << "Original path:\n";
            cout << "3 -> 7 -> 2 -> 9 -> 1 -> 8 -> 4 -> 6 -> NULL\n";

            cout << "\nBroken connections still remaining:\n";

            if (n7->next == nullptr) {
                cout << "7 -> NULL\n";
            }

            if (n9->next == nullptr) {
                cout << "9 -> NULL\n";
            }
            if (n8->next == nullptr) {
                cout << "8 -> NULL\n";
            }
            if (repairs == 3) {
                cout << "All connections restored!\n";
            }
        }

        else {
            cout << "\nInvalid choice. Try again.\n";
        }
    }

    // Reconnect all nodes after delteing memory
    // This ensures every allocated node is deleted, even if the player quits.
    n3->next = n7;
    n7->next = n2;
    n2->next = n9;
    n9->next = n1;
    n1->next = n8;
    n8->next = n4;
    n4->next = n6;
    n6->next = nullptr;

    deleteList(head);

    if (gameOver) {
        return false;
    }
    if (crossed) {
        cout << "             RIVER CONQUERED!\n";

        cout << "You successfully crossed all eight stones!\n";
        cout << "You repaired three pointers and reconstructed the list.\n";
        cout << "You earned 20 crossing points!\n";

        score += 20;
    }

    return crossed;
}


// ==========================================
// BROWSER VERSION: LEVEL 4 - THE BROKEN RIVER
// ==========================================

namespace {
    // Strip spaces, tabs, and trailing semicolons for flexible code grading.
    string normalizeCodeInput(const string& raw) {
        string out = "";
        for (int i = 0; i < (int)raw.length(); i++) {
            char ch = (char)tolower((unsigned char)raw[i]);
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n' && ch != ';') {
                out += ch;
            }
        }
        return out;
    }
}

void Game::startBrowserLevel4() {
    level = 4;

    // Clean up an earlier Level 4 linked list, if one exists.
    if (riverNodes[0] != nullptr) {
        for (int i = 0; i < 7; i++) {
            riverNodes[i]->next = riverNodes[i + 1];
        }

        riverNodes[7]->next = nullptr;
        deleteList(riverNodes[0]);

        for (int i = 0; i < 8; i++) {
            riverNodes[i] = nullptr;
        }
    }

    int values[8] = {3, 7, 2, 9, 1, 8, 4, 6};

    // Create the eight nodes.
    for (int i = 0; i < 8; i++) {
        riverNodes[i] = new ListNode;
        riverNodes[i]->data = values[i];
        riverNodes[i]->next = nullptr;
    }

    // Connect the original linked list.
    for (int i = 0; i < 7; i++) {
        riverNodes[i]->next = riverNodes[i + 1];
    }

    // Break the three connections.
    riverNodes[1]->next = nullptr;
    riverNodes[3]->next = nullptr;
    riverNodes[5]->next = nullptr;

    riverHead = riverNodes[0];
    riverCurrent = riverHead;

    riverInspected = false;
    riverAnalyzed = false;
    riverCrossed = false;

    riverRepairs = 0;
    riverStonesCrossed = 1;
    riverAnalysisStep = 0;

    browserStep = 0;
    browserAttempts = 0;

    setBrowserMessage(
        "LEVEL 4: THE BROKEN RIVER",
        "A flood has damaged the path across the river. "
        "Eight stepping stones remain, but their connections are broken.\n\n"

        "YOUR MISSION:\n"
        "1. Investigate all disconnected chains.\n"
        "2. Determine which pointers are missing.\n"
        "3. Repair all three broken connections using C++ pointer assignments.\n"
        "4. Cross all eight stones by following each next pointer.\n\n"

        "QUICK LESSON: Each ListNode stores data and a next pointer.\n"
        "current = current->next;\n"
        "When node->next == nullptr, the chain ends there.",
        "Enter 1 to inspect the linked-list chains.",
        "challenge"
    );
}


void Game::inputBrowserLevel4(const string& input) {

    string cleaned = normalizeCodeInput(input);

    // ==========================================
    // HINT
    // ==========================================

    if (cleaned == "h") {
        setBrowserMessage(
            "LINKED LIST HINT",
            "Nodes in a linked list are linked by pointers, not array indices.\n\n"
            "When a node's next pointer is nullptr, traversal stops.\n"
            "To link node n7 to n2, write: n7->next = n2;",
            "Enter 1 to inspect, 2 to analyze, 3 to repair, "
            "4 to cross, or 5 to view the map.",
            "challenge"
        );
        return;
    }

    // ==========================================
    // QUIT
    // ==========================================

    if (cleaned == "q") {
        gameOver = true;

        setBrowserMessage(
            "RIVER CHALLENGE EXITED",
            "You left the river before completing the crossing.",
            "Restart the quest to try again.",
            "continue"
        );
        return;
    }

    // ==========================================
    // MAIN COMMAND MENU
    // ==========================================

    if (browserStep == 0) {

        // INSPECT CHAINS
        if (cleaned == "1") {

            riverInspected = true;

            string inspection =
                "CHAIN 1: STARTING FROM HEAD\n";

            ListNode* temp = riverHead;

            while (temp != nullptr) {
                inspection += "[" + to_string(temp->data) + "] -> ";
                temp = temp->next;
            }

            inspection += "nullptr\n\nCHAIN 2 (disconnected):\n";

            temp = riverNodes[2];

            while (temp != nullptr) {
                inspection += "[" + to_string(temp->data) + "] -> ";
                temp = temp->next;
            }

            inspection += "nullptr\n\nCHAIN 3 (disconnected):\n";

            temp = riverNodes[4];

            while (temp != nullptr) {
                inspection += "[" + to_string(temp->data) + "] -> ";
                temp = temp->next;
            }

            inspection += "nullptr\n\nCHAIN 4 (disconnected):\n";

            temp = riverNodes[6];

            while (temp != nullptr) {
                inspection += "[" + to_string(temp->data) + "] -> ";
                temp = temp->next;
            }

            inspection += "nullptr\n\n";
            inspection +=
                "IMPORTANT OBSERVATION:\n"
                "A nullptr next pointer stops traversal. "
                "Nodes 2, 1, and 4 exist in memory, but HEAD cannot reach them yet.";

            setBrowserMessage(
                "LINKED LIST INSPECTION",
                inspection,
                "Enter 2 to analyze the missing connections.",
                "challenge"
            );

            return;
        }

        // ANALYZE (FILL-IN-THE-BLANK)
        else if (cleaned == "2") {

            if (!riverInspected) {
                setBrowserMessage(
                    "INSPECTION REQUIRED",
                    "You must inspect all four chains before analyzing "
                    "the missing connections.",
                    "Enter 1 to inspect the linked-list chains.",
                    "challenge"
                );
                return;
            }

            browserStep = 1;
            riverAnalysisStep = 1;

            setBrowserMessage(
                "POINTER ANALYSIS 1/3: MEMBER NAME",
                "Each ListNode has two fields: data and a pointer to the next node.\n"
                "n3->data = 3;\n"
                "n3->___ = n7;",
                "Type the pointer member name that links one node to the next (e.g. next).",
                "challenge"
            );

            return;
        }

        // REPAIR
        else if (cleaned == "3") {

            if (!riverInspected || !riverAnalyzed) {
                setBrowserMessage(
                    "ANALYSIS REQUIRED",
                    "You must inspect and analyze the linked list "
                    "before repairing its pointers.",
                    "Complete options 1 and 2 first.",
                    "challenge"
                );
                return;
            }

            if (riverRepairs >= 3) {
                setBrowserMessage(
                    "ALL CONNECTIONS REPAIRED",
                    "All three broken pointers have already been restored.",
                    "Enter 4 to begin crossing the river.",
                    "challenge"
                );
                return;
            }

            browserStep = 4;

            setBrowserMessage(
                "POINTER REPAIR: SELECT SOURCE NODE",
                "Broken next pointers currently point to nullptr:\n"
                "Node 7 (riverNodes[1]), Node 9 (riverNodes[3]), Node 8 (riverNodes[5]).",
                "Enter the broken source node value (7, 9, or 8).",
                "challenge"
            );

            return;
        }

        // CROSS
        else if (cleaned == "4") {

            if (riverRepairs < 3) {
                setBrowserMessage(
                    "PATH STILL BROKEN",
                    "You cannot safely cross the river until all "
                    "three broken connections have been repaired.",
                    "Enter 3 to repair the missing pointers.",
                    "challenge"
                );
                return;
            }

            riverCurrent = riverHead;
            riverStonesCrossed = 1;
            riverCrossed = false;

            browserStep = 6;

            string nextInfo = (riverCurrent != nullptr && riverCurrent->next != nullptr)
                ? to_string(riverCurrent->next->data)
                : "nullptr";

            setBrowserMessage(
                "CROSS THE RIVER",
                "All eight stones are connected into one linked list.\n"
                "Current node: current->data = " + to_string(riverCurrent->data) + "\n"
                "Next pointer target: current->next->data = " + nextInfo,
                "Advance by typing current = current->next; or the next stone number (" + nextInfo + ").",
                "challenge"
            );

            return;
        }

        // VIEW MAP
        else if (cleaned == "5") {

            string map =
                "TARGET LINKED LIST:\n"
                "3 -> 7 -> 2 -> 9 -> 1 -> 8 -> 4 -> 6 -> nullptr\n\n"
                "BROKEN CONNECTIONS REMAINING:\n";

            if (riverNodes[1]->next == nullptr) {
                map += "n7->next is nullptr (should point to n2)\n";
            }

            if (riverNodes[3]->next == nullptr) {
                map += "n9->next is nullptr (should point to n1)\n";
            }

            if (riverNodes[5]->next == nullptr) {
                map += "n8->next is nullptr (should point to n4)\n";
            }

            if (riverRepairs == 3) {
                map += "All three pointer connections restored!\n";
            }

            map += "\nRepairs completed: ";
            map += to_string(riverRepairs);
            map += "/3";

            setBrowserMessage(
                "RIVER MAP",
                map,
                "Enter 1 to inspect, 2 to analyze, 3 to repair, "
                "or 4 to cross.",
                "challenge"
            );

            return;
        }

        else {
            setBrowserMessage(
                "INVALID COMMAND",
                "Choose one of the available river commands.",
                "1 = Inspect | 2 = Analyze | 3 = Repair | "
                "4 = Cross | 5 = View Map | H = Hint | Q = Quit",
                "challenge"
            );
            return;
        }
    }

    // ==========================================
    // ANALYSIS CHALLENGE 1: POINTER FIELD
    // ==========================================

    if (browserStep == 1) {

        if (cleaned == "next" || cleaned == "node->next" || cleaned == "n3->next") {

            browserStep = 2;
            riverAnalysisStep = 2;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "The next pointer stores the address of the next ListNode.\n"
                "Suppose n7->next = nullptr; during traversal.",
                "What happens when traversal reaches n7? Type: stop or continue",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "Each ListNode holds data and a pointer to the following node.",
                "Fill in the blank: n3->___ = n7;",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // ANALYSIS CHALLENGE 2: NULL TERMINATION
    // ==========================================

    if (browserStep == 2) {

        if (cleaned == "stop" || cleaned == "stops" || cleaned == "itstops" || cleaned == "traversalstops") {

            browserStep = 3;
            riverAnalysisStep = 3;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "When next is nullptr, there is no next node to follow, so traversal stops.",
                "Complete the traversal step: current = current->___;",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "A nullptr next pointer marks the end of a chain.",
                "Type stop to show traversal halts at nullptr.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // ANALYSIS CHALLENGE 3: TRAVERSAL STATEMENT
    // ==========================================

    if (browserStep == 3) {

        if (cleaned == "next" || cleaned == "current=current->next") {

            riverAnalyzed = true;
            score += 4;

            browserStep = 0;

            setBrowserMessage(
                "LINKED LIST ANALYZED!",
                "You traced how next links nodes and how current = current->next advances.",
                "Enter 3 to repair the broken next pointers.",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "To advance a traversal pointer to the following node, follow its next pointer.",
                "Fill in the blank: current = current->___;",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // REPAIR: ENTER SOURCE NODE
    // ==========================================

    if (browserStep == 4) {

        if (cleaned == "7" || cleaned == "9" || cleaned == "8") {

            browserChoice = stoi(cleaned);
            browserStep = 5;

            int expectedTarget = (browserChoice == 7) ? 2 : (browserChoice == 9) ? 1 : 4;

            setBrowserMessage(
                "WRITE POINTER ASSIGNMENT",
                "Node " + to_string(browserChoice) + " currently has next = nullptr.\n"
                "In the original list, stone " + to_string(browserChoice) +
                " connects to stone " + to_string(expectedTarget) + ".",
                "Write the C++ pointer assignment (e.g. n" + to_string(browserChoice) +
                "->next = n" + to_string(expectedTarget) + ";).",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "INVALID SOURCE",
                "Choose one of the three broken source nodes: 7, 9, or 8.",
                "Enter 7, 9, or 8.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // REPAIR: WRITE C++ POINTER ASSIGNMENT
    // ==========================================

    if (browserStep == 5) {

        int source = browserChoice;
        bool correct = false;

        if (source == 7 && riverNodes[1]->next == nullptr) {
            if (cleaned == "n7->next=n2" || cleaned == "7->next=2" || cleaned == "n7->next=2" || cleaned == "7->next=n2" || cleaned == "2") {
                riverNodes[1]->next = riverNodes[2];
                correct = true;
            }
        }
        else if (source == 9 && riverNodes[3]->next == nullptr) {
            if (cleaned == "n9->next=n1" || cleaned == "9->next=1" || cleaned == "n9->next=1" || cleaned == "9->next=n1" || cleaned == "1") {
                riverNodes[3]->next = riverNodes[4];
                correct = true;
            }
        }
        else if (source == 8 && riverNodes[5]->next == nullptr) {
            if (cleaned == "n8->next=n4" || cleaned == "8->next=4" || cleaned == "n8->next=4" || cleaned == "8->next=n4" || cleaned == "4") {
                riverNodes[5]->next = riverNodes[6];
                correct = true;
            }
        }

        if (correct) {

            riverRepairs++;
            score += 5;
            browserStep = 0;

            string message =
                "Pointer repaired!\n\n"
                "Repairs completed: " + to_string(riverRepairs) + "/3";

            if (riverRepairs == 3) {
                message += "\n\nAll three next pointers are restored from head (3) to 6.";
                setBrowserMessage(
                    "RIVER REPAIRED!",
                    message,
                    "Enter 4 to cross the river using next pointers.",
                    "challenge"
                );
            }
            else {
                setBrowserMessage(
                    "POINTER SUCCESSFULLY REPAIRED!",
                    message,
                    "Enter 3 to repair another broken pointer.",
                    "challenge"
                );
            }
        }
        else {

            loseLife();
            browserStep = 0;

            if (gameOver) {
                setBrowserMessage(
                    "RIVER CHALLENGE FAILED",
                    "You ran out of lives while repairing the river.",
                    "Restart the quest to try again.",
                    "continue"
                );
                return;
            }

            setBrowserMessage(
                "INCORRECT POINTER ASSIGNMENT!",
                "Check which node comes after stone " + to_string(source) +
                " in 3 -> 7 -> 2 -> 9 -> 1 -> 8 -> 4 -> 6.\n\n"
                "You lost a life.",
                "Enter 3 to try repairing a pointer again.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // CROSS THE RIVER
    // ==========================================

    if (browserStep == 6) {

        if (riverCurrent == nullptr) {

            riverCrossed = true;
            completeBrowserLevel();
            return;
        }

        if (riverCurrent->next == nullptr) {

            if (riverCurrent->data == 6) {
                riverCrossed = true;
                score += 20;

                setBrowserMessage(
                    "RIVER CROSSED!",
                    "The knight successfully crossed all eight stones "
                    "by following each next pointer.\n\n"
                    "You earned 20 crossing points!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
                return;
            }

            setBrowserMessage(
                "THE PATH ENDS HERE!",
                "current->next is nullptr at stone " + to_string(riverCurrent->data) + ".",
                "Enter 0 or return to the command center (enter 3) to fix missing links.",
                "challenge"
            );

            browserStep = 0;
            return;
        }

        int nextStone = riverCurrent->next->data;
        bool validAdvance =
            (cleaned == to_string(nextStone)) ||
            (cleaned == "current=current->next") ||
            (cleaned == "next");

        if (validAdvance) {

            riverCurrent = riverCurrent->next;
            riverStonesCrossed++;

            if (riverCurrent->data == 6) {

                riverCrossed = true;
                score += 20;

                setBrowserMessage(
                    "RIVER CROSSED!",
                    "The knight followed next pointers across all eight stones "
                    "and reached stone 6!\n\n"
                    "You earned 20 crossing points!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
            }
            else {

                int upcoming = (riverCurrent->next != nullptr) ? riverCurrent->next->data : -1;
                string nextHint = (upcoming != -1) ? to_string(upcoming) : "nullptr";

                setBrowserMessage(
                    "PERFECT JUMP!",
                    "current = current->next moved the knight to stone " +
                    to_string(riverCurrent->data) +
                    " (next stone: " + nextHint + ").",
                    "Type current = current->next; or " + nextHint + " to keep crossing.",
                    "challenge"
                );
            }
        }
        else {

            loseLife();

            if (gameOver) {
                setBrowserMessage(
                    "RIVER CROSSING FAILED",
                    "You ran out of lives while crossing the river.",
                    "Restart the quest to try again.",
                    "continue"
                );
                return;
            }

            riverCurrent = riverHead;
            riverStonesCrossed = 1;

            setBrowserMessage(
                "YOU MISSED THE STONE!",
                "You must follow current->next (" + to_string(nextStone) +
                ") or write current = current->next;\n\n"
                "You lost a life and were swept back to stone 3.",
                "Enter " + to_string(nextStone) + " or current = current->next; to try again.",
                "challenge"
            );
        }

        return;
    }
}