#include <iostream>
#include "../game.h"
using namespace std;

Game::TreeNode* Game::insertTree(TreeNode* root, int value) {
    if (root == 0) {
        TreeNode* newNode = new TreeNode;
        newNode->data = value;
        newNode->left = 0;
        newNode->right = 0;
        return newNode;
    }

    if (value < root->data) {
        root->left = insertTree(root->left, value);
    } else if (value > root->data) {
        root->right = insertTree(root->right, value);
    }

    return root;
}

bool Game::searchTree(TreeNode* root, int target, int& comparisons){
    if (root == 0) {
        return false;
    }

    comparisons++;
    cout << "Compare target " << target;
    cout << " with node " << root->data << ".\n";

    if (root->data == target) {
        return true;
    }

    if (target < root->data) {
        cout << "Target is smaller. Go LEFT.";
        return searchTree(root->left, target, comparisons);
    }

    cout << "Target is larger. Go RIGHT.\n";
    return searchTree(root->right, target, comparisons);
}

void Game::deleteTree(TreeNode* root) {
    if (root == 0) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

bool Game::playTree() {
    cout << "Level 6: The Final Castle\n";
    cout << "The princess is locked in room 60!\n";

    cout << "The castle is organized as a binary search tree.\n";
    cout << "Smaller values are on the LEFT.\n";
    cout << "Larger values are on the RIGHT.\n";
    cout << "Use the tree to find the shortest search path!\n\n";

    cout << "You must follow the tree to find node 60.\n";
    cout << "Start at the ROOT node, 50.\n\n";

    TreeNode* root = 0;

    root = insertTree(root, 50);
    root = insertTree(root, 30);
    root = insertTree(root, 70);
    root = insertTree(root, 20);
    root = insertTree(root, 40);
    root = insertTree(root, 60);
    root = insertTree(root, 80);

    cout << "              [50]\n";
    cout << "             /    \\\n";
    cout << "          [30]    [70]\n";
    cout << "          /  \\    /  \\\n";
    cout << "       [20] [40][60] [80]\n\n";

    cout << "Your knight starts at room 50.\n";
    cout << "Your goal is room 60.\n";
    cout << "Each correct hallway earns 5 points.\n";
    cout << "Wrong hallways cost one life.\n\n";

    TreeNode* current = root;
    bool rescued = false;
    int comparisons = 0;

    while (!gameOver && !rescued) {
        cout << "CURRENT ROOM: " << current->data << "\n";
        cout << "TARGET ROOM: 60\n";

        comparisons++;

        if (current->data == 60) {
            rescued = true;
        } else {
            cout << "Compare target room 60 with current room ";
            cout << current->data << ".\n";
            cout << "Which direction should you go?\n";

            cout << "\nChoose your move:\n";
            cout << "1. Go LEFT\n";
            cout << "2. Go RIGHT\n";
            cout << "H. Get a hint\n";
            cout << "Q. Quit level\n";
            cout << "Choice: ";

            char choice;
            cin >> choice;

            if (choice == 'H' || choice == 'h') {
                askForHelp(choice);

                if (!gameOver) {
                    cout << "Hint: In a Binary Search Tree, smaller values";
                    cout << " are on the LEFT and larger values are on the RIGHT.\n";

                }
            } else if (choice == 'Q' || choice == 'q') {
                askForHelp(choice);
                deleteTree(root);
                return false;
            } else if (choice == '1') {
                if (60 < current->data && current->left != 0) {
                    current = current->left;
                    score += 5;
                    cout << "Correct! You entered the left room.\n";
                } else {
                    cout << "Wrong hallway! You lost one life.\n";
                    loseLife();
                }
            } else if (choice == '2') {
                if (60 > current->data && current->right != nullptr) {
                    current = current->right;
                    score += 5;
                    cout << "Correct! You entered the right room.\n";
                } else {
                    cout << "Wrong hallway! You lost one life.\n";
                    loseLife();
                }
            }
        }
    }
    if (gameOver) {
        deleteTree(root);
        return false;
    }
    if (rescued) {
        cout << "\nTHE PRINCESS IS FREE! YIPEEE!!!\n";
        cout << "You followed the path: 50 -> 70 -> 60\n";
        cout << "Nodes visited: " << comparisons << "\n";
        cout << "You earned 20 bonus points!\n";
        score += 20;
    }
    deleteTree(root);
    return rescued;
}
Game::ListNode* Game::createList() {
    ListNode* head = new ListNode;
    head->data = 2;

    head->next = new ListNode;
    head->next->data = 4;

    head->next->next = new ListNode;
    head->next->next->data = 1;

    head->next->next->next = new ListNode;
    head->next->next->next->data = 5;
    head->next->next->next->next = nullptr;

    return head;
}
void Game::deleteList(ListNode* head) {
    while (head != nullptr) {
        ListNode* nextNode = head->next;
        delete head;
        head = nextNode;
    }
}

#include "../game.h"
#include <string>
#include <cctype>

using namespace std;

// ==========================================
// BROWSER VERSION: LEVEL 6 - THE PRINCESS'S CASTLE
// ==========================================

void Game::startBrowserLevel6() {
    level = 6;

    // Clear any previous tree.
    deleteTree(treeRoot);

    treeRoot = nullptr;
    treeCurrent = nullptr;

    // Build the binary search tree.
    treeRoot = insertTree(treeRoot, 50);
    treeRoot = insertTree(treeRoot, 30);
    treeRoot = insertTree(treeRoot, 70);
    treeRoot = insertTree(treeRoot, 20);
    treeRoot = insertTree(treeRoot, 40);
    treeRoot = insertTree(treeRoot, 60);
    treeRoot = insertTree(treeRoot, 80);

    treeCurrent = treeRoot;

    treeComparisons = 0;

    browserStep = 0;
    browserAttempts = 0;

    setBrowserMessage(
        "LEVEL 6: THE PRINCESS'S CASTLE",
        "The princess is locked inside the final castle!\n\n"

        "DATA STRUCTURE: BINARY SEARCH TREE\n\n"

        "The castle rooms are organized as a Binary Search Tree.\n\n"

        "BST RULES:\n"
        "1. Smaller values are placed on the LEFT.\n"
        "2. Larger values are placed on the RIGHT.\n"
        "3. Each comparison helps determine which room to visit next.\n\n"

        "The knight starts at the ROOT node, room 50.\n"
        "Your goal is to find room 60 and rescue the princess.",
        "Compare the target room with your current room. "
        "Choose your direction.",
        "challenge"
    );
}


void Game::inputBrowserLevel6(const string& input) {

    string answer = input;

    // Convert input to lowercase.
    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // ==========================================
    // HINT
    // ==========================================

    if (answer == "h") {

        setBrowserMessage(
            "BINARY SEARCH TREE HINT",
            "Remember the two BST rules:\n\n"
            "Smaller values are stored on the LEFT.\n"
            "Larger values are stored on the RIGHT.\n\n"
            "Compare the target room with the room where "
            "the knight is currently standing.",
            "Choose the direction that follows the BST rules.",
            "challenge"
        );

        return;
    }

    // ==========================================
    // QUIT
    // ==========================================

    if (answer == "q") {

        gameOver = true;

        setBrowserMessage(
            "CASTLE CHALLENGE EXITED",
            "The knight left the castle before finding the princess.",
            "Restart the quest to try again.",
            "continue"
        );

        return;
    }

    // ==========================================
    // CHECK CURRENT ROOM
    // ==========================================

    if (treeCurrent == nullptr) {

        setBrowserMessage(
            "INVALID ROOM",
            "The knight cannot continue because this room "
            "does not exist in the tree.",
            "Restart the quest.",
            "continue"
        );

        return;
    }

    // Count the current room comparison.
    treeComparisons++;

    // ==========================================
    // PRINCESS FOUND
    // ==========================================

    if (treeCurrent->data == 60) {

        score += 20;

        setBrowserMessage(
            "THE PRINCESS IS FREE!",
            "You successfully followed the Binary Search Tree "
            "to find room 60!\n\n"

            "FINAL PATH:\n"
            "50 -> 70 -> 60\n\n"

            "Nodes visited: " + to_string(treeComparisons) +
            "\n\nYou earned 20 bonus points!\n\n"
            "CONGRATULATIONS! YOU COMPLETED THE KNIGHT'S QUEST!",
            "The princess has been rescued!",
            "continue"
        );

        completeBrowserLevel();
        return;
    }

    // ==========================================
    // DETERMINE THE CORRECT DIRECTION
    // ==========================================

    int target = 60;

    // TARGET IS LARGER: GO RIGHT
    if (target > treeCurrent->data) {

        if (answer == "2" || answer == "right" || answer == "r") {

            if (treeCurrent->right != nullptr) {

                int previousRoom = treeCurrent->data;

                treeCurrent = treeCurrent->right;

                score += 5;

                string message =
                    "Correct! You followed the BST rule.\n\n";

                message += "Room ";
                message += to_string(target);
                message += " is larger than room ";
                message += to_string(previousRoom);
                message += ".\n\n";

                message += "The knight entered room ";
                message += to_string(treeCurrent->data);
                message += ".";

                setBrowserMessage(
                    "CORRECT HALLWAY!",
                    message,
                    "Compare the target room with your new room. "
                    "Choose your next direction.",
                    "challenge"
                );
            }
            else {

                setBrowserMessage(
                    "NO ROOM THERE!",
                    "There is no connected room in that direction.",
                    "Try again.",
                    "challenge"
                );
            }

        }

        else if (answer == "1" || answer == "left" || answer == "l") {

            loseLife();

            if (gameOver) {
                setBrowserMessage(
                    "CASTLE CHALLENGE FAILED",
                    "The knight ran out of lives before reaching "
                    "the princess.",
                    "Restart the quest to try again.",
                    "continue"
                );
                return;
            }

            setBrowserMessage(
                "WRONG HALLWAY!",
                "You entered the wrong room.\n\n"
                "Remember that a Binary Search Tree places "
                "smaller values on the left and larger values "
                "on the right.\n\n"
                "You lost one life.",
                "Try again from your current room.",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "INVALID MOVE",
                "Choose one of the available directions.",
                "Enter 1 for LEFT or 2 for RIGHT.",
                "challenge"
            );
        }

        return;
    }

    // TARGET IS SMALLER: GO LEFT
    if (target < treeCurrent->data) {

        if (answer == "1" || answer == "left" || answer == "l") {

            if (treeCurrent->left != nullptr) {

                int previousRoom = treeCurrent->data;

                treeCurrent = treeCurrent->left;

                score += 5;

                string message =
                    "Correct! You followed the BST rule.\n\n";

                message += "Room ";
                message += to_string(target);
                message += " is smaller than room ";
                message += to_string(previousRoom);
                message += ".\n\n";

                message += "The knight entered room ";
                message += to_string(treeCurrent->data);
                message += ".";

                setBrowserMessage(
                    "CORRECT HALLWAY!",
                    message,
                    "Compare the target room with your new room.",
                    "challenge"
                );
            }

            else {

                setBrowserMessage(
                    "NO ROOM THERE!",
                    "There is no connected room in that direction.",
                    "Try again.",
                    "challenge"
                );
            }
        }

        else if (answer == "2" || answer == "right" || answer == "r") {

            loseLife();

            if (gameOver) {
                setBrowserMessage(
                    "CASTLE CHALLENGE FAILED",
                    "The knight ran out of lives before reaching "
                    "the princess.",
                    "Restart the quest to try again.",
                    "continue"
                );
                return;
            }

            setBrowserMessage(
                "WRONG HALLWAY!",
                "You entered the wrong room.\n\n"
                "Remember that a Binary Search Tree places "
                "smaller values on the left and larger values "
                "on the right.\n\n"
                "You lost one life.",
                "Try again from your current room.",
                "challenge"
            );
        }

        else {

            setBrowserMessage(
                "INVALID MOVE",
                "Choose one of the available directions.",
                "Enter 1 for LEFT or 2 for RIGHT.",
                "challenge"
            );
        }

        return;
    }
}
