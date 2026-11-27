#include "../game.h"
#include <iostream>
#include <string>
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

#include "../game.h"
#include <string>
#include <cctype>

using namespace std;

// ==========================================
// BROWSER VERSION: LEVEL 4 - THE BROKEN RIVER
// ==========================================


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
        "3. Repair all three broken connections.\n"
        "4. Cross all eight stones without falling.\n\n"

        "QUICK LESSON: A linked list consists of nodes. "
        "Each node stores data and a pointer called next. "
        "The next pointer connects one node to another. "
        "A NULL pointer means that the chain ends.",
        "Enter 1 to inspect the linked-list chains.",
        "challenge"
    );
}


void Game::inputBrowserLevel4(const string& input) {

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

    // ==========================================
    // HINT
    // ==========================================

    if (cleaned == "h") {
        setBrowserMessage(
            "LINKED LIST HINT",
            "A linked list does not use neighboring array positions. "
            "Each node stores a pointer to another node.\n\n"
            "Look for nodes whose next pointer is NULL. "
            "Those are the places where a chain stops.",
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
                inspection += to_string(temp->data) + " -> ";
                temp = temp->next;
            }

            inspection += "NULL\n\nCHAIN 2:\n";

            temp = riverNodes[2];

            while (temp != nullptr) {
                inspection += to_string(temp->data) + " -> ";
                temp = temp->next;
            }

            inspection += "NULL\n\nCHAIN 3:\n";

            temp = riverNodes[4];

            while (temp != nullptr) {
                inspection += to_string(temp->data) + " -> ";
                temp = temp->next;
            }

            inspection += "NULL\n\nCHAIN 4:\n";

            temp = riverNodes[6];

            while (temp != nullptr) {
                inspection += to_string(temp->data) + " -> ";
                temp = temp->next;
            }

            inspection += "NULL\n\n";
            inspection +=
                "IMPORTANT OBSERVATION:\n"
                "A NULL pointer means that the chain stops there.\n"
                "The other nodes still exist, but HEAD cannot reach them.";

            setBrowserMessage(
                "LINKED LIST INSPECTION",
                inspection,
                "Enter 2 to analyze the missing connections.",
                "challenge"
            );

            return;
        }

        // ANALYZE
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
                "POINTER ANALYSIS: CHALLENGE 1",
                "There are eight nodes but only four separate chains.\n\n"
                "Each node contains data and a pointer to another node.",
                "Which part of a linked-list node moves from one node "
                "to another?\n\n"
                "1. data\n"
                "2. next\n"
                "3. head->data",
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
                "POINTER REPAIR",
                "The river contains three broken connections.\n\n"
                "Choose the node whose next pointer you want to repair.",
                "Enter the source node number.",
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

            setBrowserMessage(
                "CROSS THE RIVER",
                "All eight stones are now connected.\n\n"
                "Follow the linked list one node at a time. "
                "The knight is standing on the first stone.\n\n"
                "Use the current node's next pointer to determine "
                "which stone comes next.",
                "Enter the number of the next stone.",
                "challenge"
            );

            return;
        }

        // VIEW MAP
        else if (cleaned == "5") {

            string map =
                "ORIGINAL LINKED LIST:\n"
                "3 -> 7 -> 2 -> 9 -> 1 -> 8 -> 4 -> 6 -> NULL\n\n"
                "BROKEN CONNECTIONS REMAINING:\n";

            if (riverNodes[1]->next == nullptr) {
                map += "Node 7 has a NULL next pointer.\n";
            }

            if (riverNodes[3]->next == nullptr) {
                map += "Node 9 has a NULL next pointer.\n";
            }

            if (riverNodes[5]->next == nullptr) {
                map += "Node 8 has a NULL next pointer.\n";
            }

            if (riverRepairs == 3) {
                map += "All connections have been restored!\n";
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
    // ANALYSIS CHALLENGE 1
    // ==========================================

    if (browserStep == 1) {

        if (cleaned == "2") {

            browserStep = 2;
            riverAnalysisStep = 2;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "The next pointer stores the connection to another node.",
                "If node 7 has next = NULL, what happens during traversal?\n\n"
                "1. Traversal stops at node 7.\n"
                "2. Traversal automatically jumps to node 2.\n"
                "3. The entire list is deleted.",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "Think about the pointer that connects one node "
                "to another.",
                "Try again.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // ANALYSIS CHALLENGE 2
    // ==========================================

    if (browserStep == 2) {

        if (cleaned == "1") {

            browserStep = 3;
            riverAnalysisStep = 3;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "Traversal stops when the next pointer is NULL. "
                "It cannot automatically move to a disconnected node.",
                "Which expression moves a pointer to the next node?\n\n"
                "1. current = current->data;\n"
                "2. current = current->next;\n"
                "3. current->next = current;",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "NULL means there is no next node to follow.",
                "Try again.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // ANALYSIS CHALLENGE 3
    // ==========================================

    if (browserStep == 3) {

        if (cleaned == "2") {

            riverAnalyzed = true;
            score += 4;

            browserStep = 0;

            setBrowserMessage(
                "LINKED LIST ANALYZED!",
                "All three analysis challenges are complete!\n\n"
                "You understand how the next pointer connects nodes "
                "and how traversal works.",
                "Enter 3 to begin repairing the broken pointers.",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "NOT QUITE!",
                "Traversal must follow the pointer stored in "
                "the current node.",
                "Try again.",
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

            setBrowserMessage(
                "SOURCE NODE SELECTED",
                "Now choose the node that the source node should point to.",
                "Enter the target node number.",
                "challenge"
            );
        }
        else {
            setBrowserMessage(
                "INVALID SOURCE",
                "Choose one of the three nodes with a broken next pointer.",
                "Enter the source node number again.",
                "challenge"
            );
        }

        return;
    }

    // ==========================================
    // REPAIR: ENTER TARGET NODE
    // ==========================================

    if (browserStep == 5) {

        int source = browserChoice;
        int target = -1;

        if (cleaned == "2") target = 2;
        else if (cleaned == "1") target = 1;
        else if (cleaned == "4") target = 4;

        bool correct = false;

        if (source == 7 && target == 2 &&
            riverNodes[1]->next == nullptr) {

            riverNodes[1]->next = riverNodes[2];
            correct = true;
        }
        else if (source == 9 && target == 1 &&
                 riverNodes[3]->next == nullptr) {

            riverNodes[3]->next = riverNodes[4];
            correct = true;
        }
        else if (source == 8 && target == 4 &&
                 riverNodes[5]->next == nullptr) {

            riverNodes[5]->next = riverNodes[6];
            correct = true;
        }

        if (correct) {

            riverRepairs++;
            score += 5;
            browserStep = 0;

            string message =
                "The pointer connection has been restored!\n\n"
                "Repairs completed: ";

            message += to_string(riverRepairs);
            message += "/3";

            if (riverRepairs == 3) {

                message +=
                    "\n\nAll three broken connections have been repaired. "
                    "The linked list is now connected from HEAD to NULL.";

                setBrowserMessage(
                    "RIVER REPAIRED!",
                    message,
                    "Enter 4 to begin crossing the river.",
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
                "INCORRECT CONNECTION!",
                "That is not the correct connection in the original path.\n\n"
                "Think about the order of the disconnected chains.\n\n"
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
                    "by following the linked list.\n\n"
                    "You earned 20 crossing points!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
                return;
            }

            setBrowserMessage(
                "THE PATH ENDS HERE!",
                "There is no next pointer to follow from this stone.",
                "Return to the command center and check your repairs.",
                "challenge"
            );

            browserStep = 0;
            return;
        }

        int nextStone = riverCurrent->next->data;

        if (cleaned == to_string(nextStone)) {

            riverCurrent = riverCurrent->next;
            riverStonesCrossed++;

            if (riverCurrent->data == 6) {

                riverCrossed = true;
                score += 20;

                setBrowserMessage(
                    "RIVER CROSSED!",
                    "The knight successfully crossed all eight stones "
                    "by following each next pointer.\n\n"
                    "You repaired three connections and reconstructed "
                    "the linked list.\n\n"
                    "You earned 20 crossing points!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
            }
            else {

                setBrowserMessage(
                    "PERFECT JUMP!",
                    "You followed the next pointer correctly.\n\n"
                    "The knight is now standing on stone " +
                    to_string(riverCurrent->data) + ".",
                    "Enter the number of the next stone.",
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
                "You cannot jump to a node that is not connected.\n\n"
                "You lost a life and were swept back to the starting bank.",
                "Start crossing again by entering the next connected stone.",
                "challenge"
            );
        }

        return;
    }
}