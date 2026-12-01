#include "../game.h"
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

namespace {
    string normalizeCodeInput(const string& raw) {
        string out = "";

        for (char ch : raw) {
            ch = (char)tolower((unsigned char)ch);

            if (ch != ' ' && ch != '\t' &&
                ch != '\r' && ch != '\n' && ch != ';') {
                out += ch;
            }
        }

        return out;
    }

    int riverNodeIndex(int value) {
        int values[8] = {3, 7, 2, 9, 1, 8, 4, 6};

        for (int i = 0; i < 8; i++) {
            if (values[i] == value) return i;
        }

        return -1;
    }
}

void Game::startBrowserLevel4() {
    level = 4;

    // Clean up a previous browser linked list.
    if (riverNodes[0] != nullptr) {
        for (int i = 0; i < 7; i++) {
            if (riverNodes[i] != nullptr) {
                riverNodes[i]->next = riverNodes[i + 1];
            }
        }

        if (riverNodes[7] != nullptr) {
            riverNodes[7]->next = nullptr;
        }

        deleteList(riverNodes[0]);
    }

    for (int i = 0; i < 8; i++) {
        riverNodes[i] = nullptr;
    }

    int values[8] = {3, 7, 2, 9, 1, 8, 4, 6};

    // Create nodes.
    for (int i = 0; i < 8; i++) {
        riverNodes[i] = new ListNode;
        riverNodes[i]->data = values[i];
        riverNodes[i]->next = nullptr;
    }

    // Connect the original list.
    for (int i = 0; i < 7; i++) {
        riverNodes[i]->next = riverNodes[i + 1];
    }

    // Break three connections.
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
        "Eight stepping stones remain, but three pointers have been lost.\n\n"
        "Your task is to reconstruct the linked list and cross the river.\n\n"
        "Each node stores:\n"
        "data: the value inside the node\n"
        "next: a pointer to the next node\n\n"
        "A nullptr means that the node does not point anywhere.",
        "Enter 1 to inspect the disconnected chains.",
        "challenge"
    );
}


// ==========================================
// BROWSER INPUT
// ==========================================

void Game::inputBrowserLevel4(const string& input) {

    string cleaned = normalizeCodeInput(input);

    // HINT
    if (cleaned == "h") {
        setBrowserMessage(
            "LINKED LIST HINT",
            "Look at the end of each disconnected chain.\n\n"
            "A node with next = nullptr cannot reach the next part "
            "of the original list.\n\n"
            "Compare the four chains with the original order.",
            "Enter 1 to inspect or 5 to view the map.",
            "challenge"
        );
        return;
    }

    // QUIT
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

    // ======================================
    // STAGE 1: INSPECT
    // ======================================

    if (browserStep == 0) {

        if (cleaned == "1") {

            riverInspected = true;

            string result = "THE FOUR DISCONNECTED CHAINS\n\n";

            int starts[4] = {0, 2, 4, 6};

            for (int chain = 0; chain < 4; chain++) {

                ListNode* temp = riverNodes[starts[chain]];

                result += "CHAIN " + to_string(chain + 1) + "\n";

                while (temp != nullptr) {
                    result += "[data: " + to_string(temp->data) + "]";

                    if (temp->next != nullptr) {
                        result += " -> ";
                    } else {
                        result += " -> nullptr";
                    }

                    temp = temp->next;
                }

                result += "\n\n";
            }

            result +=
                "OBSERVE:\n"
                "Some nodes contain nullptr instead of another node's address.\n"
                "All eight nodes still exist, but HEAD cannot reach every node.";

            setBrowserMessage(
                "INSPECT THE NODES",
                result,
                "Enter 2 to analyze how linked-list pointers work.",
                "challenge"
            );

            return;
        }

        // STAGE 2: UNDERSTAND POINTERS


        if (cleaned == "2") {

            if (!riverInspected) {
                setBrowserMessage(
                    "INSPECTION REQUIRED",
                    "Inspect the disconnected chains before continuing.",
                    "Enter 1 to inspect the nodes.",
                    "challenge"
                );
                return;
            }

            browserStep = 1;

            setBrowserMessage(
                "UNDERSTAND THE NODE",
                "A linked-list node contains two members:\n\n"
                "struct ListNode {\n"
                "    int data;\n"
                "    ListNode* next;\n"
                "};\n\n"
                "The data member stores a value. The next member stores "
                "the address of another ListNode.",
                "Complete this statement: n7->_____ = n2;",
                "challenge"
            );

            return;
        }

        // REPAIR
        if (cleaned == "3") {

            if (!riverAnalyzed) {
                setBrowserMessage(
                    "ANALYSIS REQUIRED",
                    "Learn how next pointers work before repairing the river.",
                    "Enter 2 to understand the linked-list structure.",
                    "challenge"
                );
                return;
            }

            if (riverRepairs == 3) {
                setBrowserMessage(
                    "ALL POINTERS REPAIRED",
                    "The three missing connections have been restored.",
                    "Enter 4 to cross the river.",
                    "challenge"
                );
                return;
            }

            browserStep = 4;

            setBrowserMessage(
                "REPAIR THE LINKED LIST",
                "Inspect the four chains and compare their order.\n\n"
                "Choose a node whose next pointer is currently nullptr.\n"
                "You must determine which node should come after it.",
                "Enter the source node value.",
                "challenge"
            );

            return;
        }

        // CROSS
        if (cleaned == "4") {

            if (riverRepairs < 3) {
                setBrowserMessage(
                    "PATH STILL BROKEN",
                    "The knight cannot cross until all three missing "
                    "connections are repaired.",
                    "Enter 3 to repair the linked list.",
                    "challenge"
                );
                return;
            }

            riverCurrent = riverHead;
            riverStonesCrossed = 1;
            browserStep = 6;

            setBrowserMessage(
                "BEGIN THE CROSSING",
                "The knight starts at HEAD.\n\n"
                "current points to node 3.\n\n"
                "To move forward, execute:\n"
                "current = current->next;",
                "Enter current = current->next; to move to the next node.",
                "challenge"
            );

            return;
        }

        // MAP
        if (cleaned == "5") {

            string map = "ORIGINAL LINKED LIST\n\n"
                         "3 -> 7 -> 2 -> 9 -> 1 -> 8 -> 4 -> 6\n\n"
                         "CURRENT CONNECTIONS\n";

            for (int i = 0; i < 8; i++) {
                map += to_string(riverNodes[i]->data);
                map += " -> ";

                if (riverNodes[i]->next == nullptr) {
                    map += "nullptr";
                } else {
                    map += to_string(riverNodes[i]->next->data);
                }

                map += "\n";
            }

            map += "\nRepairs completed: " +
                   to_string(riverRepairs) + "/3";

            setBrowserMessage(
                "RIVER MAP",
                map,
                "Enter 1 to inspect, 2 to analyze, 3 to repair, or 4 to cross.",
                "challenge"
            );

            return;
        }

        setBrowserMessage(
            "RIVER COMMAND CENTER",
            "Choose an action to continue.",
            "1 = Inspect | 2 = Analyze | 3 = Repair | 4 = Cross | 5 = Map",
            "challenge"
        );

        return;
    }

    // ======================================
    // ANALYSIS: FILL IN next
    // ======================================

    if (browserStep == 1) {

        if (cleaned == "next") {

            browserStep = 2;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "next stores the address of another ListNode.\n\n"
                "Now consider what happens when next is nullptr.",
                "If n7->next == nullptr, does traversal stop or continue?",
                "challenge"
            );
        } else {
            setBrowserMessage(
                "NOT QUITE",
                "The node needs a pointer to the next node, not another data value.",
                "Complete: n7->_____ = n2;",
                "challenge"
            );
        }

        return;
    }

    // ANALYSIS: nullptr
    if (browserStep == 2) {

        if (cleaned == "stop" || cleaned == "stops") {

            browserStep = 3;
            score += 3;

            setBrowserMessage(
                "CORRECT!",
                "When next is nullptr, there is no next node to follow.\n\n"
                "That is why the chain ends.",
                "Complete the traversal statement: current = current->___;",
                "challenge"
            );
        } else {
            setBrowserMessage(
                "TRY AGAIN",
                "A nullptr means the pointer does not point to another node.",
                "Does traversal stop or continue?",
                "challenge"
            );
        }

        return;
    }

    // ANALYSIS: traversal
    if (browserStep == 3) {

        if (cleaned == "next" || cleaned == "current=current->next") {

            riverAnalyzed = true;
            riverAnalysisStep = 0;
            browserStep = 0;
            score += 4;

            setBrowserMessage(
                "LINKED LIST ANALYZED!",
                "You now understand how next connects nodes, how nullptr "
                "ends a chain, and how current moves through a list.",
                "Now reconstruct the missing connections. Enter 3.",
                "challenge"
            );
        } else {
            setBrowserMessage(
                "NOT QUITE",
                "Traversal follows the next pointer to reach another node.",
                "Complete: current = current->___;",
                "challenge"
            );
        }

        return;
    }

    // ======================================
    // STAGE 3: CHOOSE SOURCE NODE
    // ======================================

    if (browserStep == 4) {

        if (cleaned != "7" && cleaned != "9" && cleaned != "8") {
            setBrowserMessage(
                "INVALID NODE",
                "Choose one of the nodes whose next pointer is nullptr.",
                "Enter 7, 9, or 8.",
                "challenge"
            );
            return;
        }

        int source = stoi(cleaned);
        int index = riverNodeIndex(source);

        if (index < 0 || riverNodes[index]->next != nullptr) {
            setBrowserMessage(
                "ALREADY CONNECTED",
                "That node does not have a broken next pointer.",
                "Choose another disconnected node.",
                "challenge"
            );
            return;
        }

        riverAnalysisStep = source;
        browserStep = 5;

        setBrowserMessage(
            "WRITE THE POINTER ASSIGNMENT",
            "You selected node " + to_string(source) + ".\n\n"
            "Look at the four disconnected chains and determine "
            "which node follows this one in the original list.\n\n"
            "Use the node names in your C++ assignment.",
            "Write the full pointer assignment.",
            "challenge"
        );

        return;
    }

    // ======================================
    // REPAIR: ENTER POINTER ASSIGNMENT
    // ======================================

    if (browserStep == 5) {

        int source = riverAnalysisStep;
        bool correct = false;
        int sourceIndex = riverNodeIndex(source);

        if (sourceIndex >= 0 && riverNodes[sourceIndex]->next == nullptr) {

            if (source == 7 &&
                (cleaned == "n7->next=n2" || cleaned == "n7->next=2")) {
                riverNodes[1]->next = riverNodes[2];
                correct = true;
            }

            else if (source == 9 &&
                     (cleaned == "n9->next=n1" || cleaned == "n9->next=1")) {
                riverNodes[3]->next = riverNodes[4];
                correct = true;
            }

            else if (source == 8 &&
                     (cleaned == "n8->next=n4" || cleaned == "n8->next=4")) {
                riverNodes[5]->next = riverNodes[6];
                correct = true;
            }
        }

        if (correct) {

            riverRepairs++;
            score += 5;
            browserStep = 0;

            string message =
                "The pointer assignment was successful.\n\n"
                "The node's next pointer now stores the address "
                "of the node you connected.\n\n"
                "Repairs completed: " + to_string(riverRepairs) + "/3";

            if (riverRepairs == 3) {
                riverHead = riverNodes[0];

                setBrowserMessage(
                    "ALL POINTERS RESTORED!",
                    message + "\n\nThe complete linked list is now connected.",
                    "Enter 4 to begin crossing the river.",
                    "challenge"
                );
            } else {
                setBrowserMessage(
                    "CONNECTION RESTORED!",
                    message,
                    "Inspect the updated chains and enter 3 to repair another pointer.",
                    "challenge"
                );
            }
        } else {

            loseLife();
            browserStep = 0;

            if (gameOver) {
                setBrowserMessage(
                    "RIVER CHALLENGE FAILED",
                    "You ran out of lives while repairing the linked list.",
                    "Restart the quest to try again.",
                    "continue"
                );
                return;
            }

            setBrowserMessage(
                "INCORRECT ASSIGNMENT",
                "That pointer assignment does not correctly reconnect "
                "the original linked list.\n\n"
                "You lost a life. Compare the disconnected chains again.",
                "Enter 3 to try another pointer repair.",
                "challenge"
            );
        }

        return;
    }

    // ======================================
    // STAGE 4: TRAVERSE THE LINKED LIST
    // ======================================

    if (browserStep == 6) {

        if (riverCurrent == nullptr) {
            setBrowserMessage(
                "INVALID POINTER",
                "The current pointer does not refer to a node.",
                "Restart the crossing by entering 4.",
                "challenge"
            );

            browserStep = 0;
            return;
        }

        if (cleaned != "current=current->next" &&
            cleaned != "next" &&
            cleaned != to_string(
                riverCurrent->next != nullptr
                    ? riverCurrent->next->data
                    : -1
            )) {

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
                "INCORRECT TRAVERSAL",
                "The knight returned to the starting stone.\n\n"
                "To advance, follow current->next.",
                "Enter current = current->next; to try again.",
                "challenge"
            );

            return;
        }

        if (riverCurrent->next == nullptr) {

            if (riverCurrent->data == 6) {
                riverCrossed = true;
                score += 20;
                browserStep = 0;

                setBrowserMessage(
                    "RIVER CROSSED!",
                    "The knight followed every next pointer and reached node 6.\n\n"
                    "You earned 20 crossing points!",
                    "Continue to the next level.",
                    "continue"
                );

                completeBrowserLevel();
                return;
            }

            setBrowserMessage(
                "NULL POINTER REACHED",
                "The current node does not point to another node.\n\n"
                "The list should not end before node 6.",
                "Return to the command center and inspect your connections.",
                "challenge"
            );

            browserStep = 0;
            return;
        }

        // Execute the actual linked-list traversal.
        riverCurrent = riverCurrent->next;
        riverStonesCrossed++;

        if (riverCurrent->data == 6) {

            riverCrossed = true;
            score += 20;
            browserStep = 0;

            setBrowserMessage(
                "RIVER CROSSED!",
                "The knight followed current = current->next "
                "until reaching node 6.\n\n"
                "You successfully crossed all eight stones!\n"
                "You earned 20 crossing points.",
                "Continue to the next level.",
                "continue"
            );

            completeBrowserLevel();
            return;
        }

        string message =
            "The current pointer advanced to node " +
            to_string(riverCurrent->data) + ".\n\n"
            "current->data = " + to_string(riverCurrent->data) + "\n";

        if (riverCurrent->next != nullptr) {
            message += "current->next->data = " +
                       to_string(riverCurrent->next->data);
        } else {
            message += "current->next = nullptr";
        }

        setBrowserMessage(
            "PERFECT MOVE!",
            message,
            "Execute current = current->next; to advance again.",
            "challenge"
        );

        return;
    }
}