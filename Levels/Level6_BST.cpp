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
void Game::startBrowserLevel6() {
    level = 6;

    treeRoot = nullptr;
    treeCurrent = nullptr;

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
    browserHintUsed = false;

    gameOver = false;
    gameComplete = false;

    setBrowserMessage(
        "THE FINAL CHALLENGE",
        "The princess is trapped in room 60. The castle uses a Binary Search Tree (BST). "
        "Every search begins at the root. Smaller numbers are placed to the LEFT, "
        "and larger numbers are placed to the RIGHT.",
        "Your goal is to follow the BST pointers from room 50 until you reach room 60. "
        "You will need to identify rooms, compare values, choose directions, "
        "and complete a C++ pointer statement.",
        "STAGE 1: Look at the tree diagram. The root is the topmost node. "
        "What number is stored in the root node? Type the number only."
    );
}


void Game::inputBrowserLevel6(const std::string& answer) {
    std::string input = answer;

    // Make the answer lowercase.
    for (int i = 0; i < input.length(); i++) {
        input[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(input[i]))
        );
    }

    // Handle hints.
    if (input == "h" || input == "hint") {
        requestBrowserHint();
        return;
    }

    // Handle quitting.
    if (input == "q" || input == "quit") {
        gameOver = true;
        return;
    }

    browserAttempts++;

    // STAGE 1: Identify the root.
    if (browserStep == 0) {
        if (input == "50") {
            browserStep = 1;
            score += 5;

            setBrowserMessage(
                "ROOT IDENTIFIED!",
                "Correct! Room 50 is the root because it is the first node at the top "
                "of the tree. All BST searches begin at this node.",
                "The princess is in room 60. Before choosing a hallway, compare "
                "the target value (60) with the current room (50). "
                "In a BST, larger values are found in the right subtree.",
                "STAGE 2: Is 60 smaller or larger than 50? "
                "Type LEFT or RIGHT. You are choosing which child pointer to follow."
            );
        } else {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "THAT IS NOT THE ROOT",
                "The root is the first node at the very top of the tree. "
                "It has no parent node above it.",
                "Look at the top of the castle tree diagram. "
                "Do not choose one of the rooms underneath it.",
                "Try again: What number is written in the topmost room? "
                "Type the number only."
            );
        }
        return;
    }

    // STAGE 2: Compare 60 with 50.
    if (browserStep == 1) {
        if (input == "right" || input == "r") {
            browserStep = 2;
            treeCurrent = treeRoot->right;
            treeComparisons++;
            score += 5;

            setBrowserMessage(
                "CORRECT! THE KNIGHT MOVES RIGHT",
                "60 is greater than 50. In a Binary Search Tree, values greater "
                "than the current node are stored in its right subtree. "
                "The knight follows the right pointer from room 50 to room 70.",
                "The entire left subtree of 50 contains values smaller than 50. "
                "Since the target is 60, that subtree cannot contain the princess.",
                "STAGE 3: You are now at room 70. Follow the tree diagram. "
                "What number is stored in the room directly to the RIGHT of room 50? "
                "Type the number only."
            );
        } else {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "WRONG HALLWAY!",
                "The knight cannot go left. The target is 60, and the current room "
                "is 50. Since 60 is greater than 50, the correct search direction "
                "is the right subtree.",
                "Compare the values: 60 and 50. Which value is larger? "
                "Larger values belong on the right.",
                "Try again: Type RIGHT to follow the correct child pointer."
            );
        }
        return;
    }

    // STAGE 3: Identify room 70.
    if (browserStep == 2) {
        if (input == "70") {
            browserStep = 3;
            score += 5;

            setBrowserMessage(
                "ROOM 70 FOUND!",
                "Correct! Room 70 is the right child of room 50. "
                "The knight has followed the pointer from 50 to 70.",
                "The princess is still in room 60. You must compare 60 with "
                "your current room, 70. Remember: smaller values are stored "
                "in the left subtree.",
                "STAGE 4: Is 60 smaller or larger than 70? "
                "Type LEFT or RIGHT to choose the next pointer."
            );
        } else {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "WRONG ROOM!",
                "You are looking for the right child of room 50. "
                "The right child is connected directly to 50 on the right side "
                "of the tree diagram.",
                "Trace the line from room 50 to its right child. "
                "Do not jump to one of the rooms on the bottom row.",
                "Try again: What number is stored in the right child of 50? "
                "Type the number only."
            );
        }
        return;
    }

    // STAGE 4: Compare 60 with 70.
    if (browserStep == 3) {
        if (input == "left" || input == "l") {
            browserStep = 4;
            treeCurrent = treeRoot->right->left;
            treeComparisons++;
            score += 5;

            setBrowserMessage(
                "YOU FOUND ROOM 60!",
                "Correct! 60 is smaller than 70, so the knight follows the left "
                "pointer from room 70. The knight has reached the princess's room!",
                "Before the door opens, you must complete one final C++ challenge. "
                "In a BST, the left child of a node is accessed using the pointer "
                "expression current->left.",
                "STAGE 5: Complete this C++ statement by typing the missing expression. "
                "Type exactly: current->left\n\n"
                "current = ______;"
            );
        } else {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "WRONG DIRECTION!",
                "The target is 60, and the current room is 70. "
                "Because 60 is smaller than 70, the knight must move LEFT.",
                "A BST search moves left when the target is smaller than "
                "the current node.",
                "Try again: Type LEFT to follow the left child pointer."
            );
        }
        return;
    }

    // STAGE 5: Complete the C++ pointer statement.
    if (browserStep == 4) {
        if (input == "current->left" || input == "left") {
            browserStep = 5;
            score += 10;
            score += 20;

            gameComplete = true;

            setBrowserMessage(
                "THE PRINCESS IS RESCUED!",
                "You completed the Binary Search Tree search! You started at "
                "the root, compared the target with each node, followed the "
                "correct child pointers, and reached room 60.",
                "Your final search path was 50 -> 70 -> 60. "
                "You also completed the C++ pointer expression: "
                "current = current->left;",
                "QUEST COMPLETE! You have rescued the princess and finished "
                "all six levels of The Knight's Quest!"
            );
        } else {
            lives--;

            if (lives <= 0) {
                gameOver = true;
            }

            setBrowserMessage(
                "CHECK YOUR C++ POINTER",
                "The missing expression must access the left child of the "
                "current node. In C++, the arrow operator (->) accesses a "
                "member through a pointer.",
                "The full statement should assign the left child pointer "
                "back to current.",
                "Try again. Complete this exact line:\n\n"
                "current = ______;\n\n"
                "Type: current->left"
            );
        }
        return;
    }
}