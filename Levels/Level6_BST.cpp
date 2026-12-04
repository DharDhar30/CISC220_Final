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


Game::TreeNode* Game::rotateRight(TreeNode* root) {
    if (root == nullptr || root->left == nullptr) {
        return root;
    }

    TreeNode* newRoot = root->left;
    root->left = newRoot->right;
    newRoot->right = root;

    return newRoot;
}

Game::TreeNode* Game::rotateLeft(TreeNode* root) {
    if (root == nullptr || root->right == nullptr) {
        return root;
    }

    TreeNode* newRoot = root->right;
    root->right = newRoot->left;
    newRoot->left = root;

    return newRoot;
}

int Game::getTreeNodeValue(int position) {
    TreeNode* node = treeRoot;

    if (node == nullptr) return -1;

    if (position == 0) return node->data;

    if (position == 1) node = node->left;
    else if (position == 2) node = node->right;
    else if (position == 3) node = node->left ? node->left->left : nullptr;
    else if (position == 4) node = node->left ? node->left->right : nullptr;
    else if (position == 5) node = node->right ? node->right->left : nullptr;
    else if (position == 6) node = node->right ? node->right->right : nullptr;
    else return -1;

    return node == nullptr ? -1 : node->data;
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

    treeRoot = insertTree(treeRoot, 70);
    treeRoot = insertTree(treeRoot, 50);
    treeRoot = insertTree(treeRoot, 80);
    treeRoot = insertTree(treeRoot, 40);
    treeRoot = insertTree(treeRoot, 60);

    treeCurrent = treeRoot;
    treeComparisons = 0;

    browserStep = 0;
    browserAttempts = 0;
    browserHintUsed = false;

    gameOver = false;
    gameComplete = false;

    setBrowserMessage(
        "THE FINAL CHALLENGE: BST ROTATIONS",
        "The castle's Binary Search Tree is unbalanced!\n\n"
        "You will perform a RIGHT rotation and a LEFT rotation. "
        "Then you will check the final tree.",
        "STAGE 1 OF 4\n\n"
        "Room 70 has a LEFT child, room 50. "
        "Room 50 also has a LEFT child, room 40.\n\n"
        "Which rotation should you perform at room 70?\n"
        "Type RIGHT or LEFT.",
        "text"
    );
}

void Game::inputBrowserLevel6(const std::string& answer) {
    std::string input = answer;

    for (int i = 0; i < input.length(); i++) {
        input[i] = static_cast<char>(
            tolower(static_cast<unsigned char>(input[i]))
        );
    }

    if (input == "h" || input == "hint") {
        requestBrowserHint();
        return;
    }

    if (input == "q" || input == "quit") {
        gameOver = true;
        return;
    }

    browserAttempts++;

    bool correct = false;

    if (browserStep == 0) {
        if (input == "right" || input == "rotate right" ||
            input == "rotateright") {

            treeRoot = rotateRight(treeRoot);
            treeCurrent = treeRoot;
            treeComparisons++;
            score += 10;
            correct = true;

            setBrowserMessage(
                "RIGHT ROTATION COMPLETE!",
                "Correct! You performed a RIGHT rotation at room 70.\n\n"
                "Room 50 moved up and became the new root.\n"
                "Room 70 moved down and became the RIGHT child.\n"
                "Room 60 became the LEFT child of room 70.\n\n"
                "The BST ordering is still correct!",
                "STAGE 2 OF 4\n\n"
                "Room 50 is now the root. Its RIGHT child is room 70.\n\n"
                "Which rotation moves room 70 above room 50?\n"
                "Type LEFT or RIGHT.",
                "text"
            );
        }
    }
    else if (browserStep == 1) {
        if (input == "left" || input == "rotate left" ||
            input == "rotateleft") {

            treeRoot = rotateLeft(treeRoot);
            treeCurrent = treeRoot;
            treeComparisons++;
            score += 10;
            correct = true;

            setBrowserMessage(
                "LEFT ROTATION COMPLETE!",
                "Correct! You performed a LEFT rotation at room 50.\n\n"
                "Room 70 moved up and became the new root.\n"
                "Room 50 moved down and became its LEFT child.\n"
                "Room 80 stayed on the RIGHT side.\n\n"
                "Room 60 is now the RIGHT child of room 50.",
                "STAGE 3 OF 4\n\n"
                "Look at the rearranged castle.\n\n"
                "Which room is now the ROOT of the tree?\n"
                "Type the room number.",
                "text"
            );
        }
    }
    else if (browserStep == 2) {
        if (input == "70" || input == "room 70") {
            correct = true;

            setBrowserMessage(
                "NEW ROOT FOUND!",
                "Correct! Room 70 is the new root.\n\n"
                "A rotation changes the tree's structure, "
                "but it keeps the BST ordering correct.",
                "STAGE 4 OF 4\n\n"
                "Room 50 has two children: room 40 and room 60.\n\n"
                "Room 60 is which child of room 50?\n"
                "Type LEFT or RIGHT.",
                "text"
            );
        }
    }
    else if (browserStep == 3) {
        if (input == "right" || input == "right child" ||
            input == "the right child") {

            correct = true;
            score += 20;
            gameComplete = true;

            setBrowserMessage(
                "CASTLE COMPLETE!",
                "Correct! Room 60 is the RIGHT child of room 50.\n\n"
                "You completed both rotations and checked the final tree.\n\n"
                "Final tree:\n"
                "70 is the root.\n"
                "50 is the LEFT child of 70.\n"
                "80 is the RIGHT child of 70.\n"
                "40 is the LEFT child of 50.\n"
                "60 is the RIGHT child of 50.\n\n"
                "You successfully used BST rotations!",
                "ALL FOUR STAGES COMPLETE!\n\n"
                "You earned 20 bonus points.\n"
                "The princess has been rescued!",
                "text"
            );
            return;
        }
    }

    if (!correct) {
        bool gameEnded = loseLife();

        if (gameEnded) {
            return;
        }

        if (browserStep == 0) {
            setBrowserMessage(
                "NOT QUITE!",
                "Room 70 has a left child. Think about which rotation "
                "moves that left child upward.",
                "STAGE 1 OF 4\n"
                "Which rotation should you perform at room 70?\n"
                "Type RIGHT or LEFT.",
                "text"
            );
        }
        else if (browserStep == 1) {
            setBrowserMessage(
                "NOT QUITE!",
                "Room 70 is the RIGHT child of room 50. "
                "A left rotation moves the right child upward.",
                "STAGE 2 OF 4\n"
                "Which rotation should you perform at room 50?\n"
                "Type LEFT or RIGHT.",
                "text"
            );
        }
        else if (browserStep == 2) {
            setBrowserMessage(
                "NOT QUITE!",
                "Look at the top room after the second rotation. "
                "The root has no parent.",
                "STAGE 3 OF 4\n"
                "Which room is now the root?\n"
                "Type the room number.",
                "text"
            );
        }
        else if (browserStep == 3) {
            setBrowserMessage(
                "NOT QUITE!",
                "Room 60 is greater than room 50, "
                "so it belongs on the right.",
                "STAGE 4 OF 4\n"
                "Room 60 is which child of room 50?\n"
                "Type LEFT or RIGHT.",
                "text"
            );
        }

        return;
    }

    browserStep++;
}
