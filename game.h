
#ifndef GAME_H
#define GAME_H

#include <string>

class Game {
private:
    int lives;
    int score;
    int level;
    bool gameOver;
    bool gameComplete;

    std::string messageTitle;
    std::string messageText;
    std::string promptText;
    std::string codeText;
    std::string inputMode;

    int browserStep;
    int browserAttempts;
    int browserChoice;
    bool browserWaiting;
    bool browserHintUsed;

    // LEVEL 1: ARRAY
    char maze[7][9];
    int knightRow;
    int knightColumn;
    int mazeChallenge;
    int pendingRow;
    int pendingColumn;
    int pendingAction;

    bool wallChallengeDone;
    bool boundaryChallengeDone;
    bool treasureChallengeDone;

    // LEVEL 2: STACK
    char tower[7][16];
    int towerKnightRow;
    int towerKnightColumn;
    int items[5];
    int top;

    bool pushChallengeDone;
    bool debugChallengeDone;
    bool popChallengeDone;
    bool guardChallengeDone;
    bool exitChallengeDone;
    bool guardDefeated;
    bool hasKey;

    // LEVEL 3: HASH TABLE
    struct HashEntry {
        int key;
        const char* value;
        bool occupied;
    };

    HashEntry hashTable[11];

    int hashStep;
    int hashCurrent;
    int hashAttempt;
    int hashSearchIndex;
    bool hashFound;

    // LEVEL 4: LINKED LIST
    struct ListNode {
        int data;
        ListNode* next;
    };

    ListNode* riverNodes[8];
    ListNode* riverHead;
    ListNode* riverCurrent;

    bool riverInspected;
    bool riverAnalyzed;
    bool riverCrossed;

    int riverRepairs;
    int riverStonesCrossed;
    int riverAnalysisStep;

    // LEVEL 5: GRAPH
    int graph[4][4];
    int distances[4];
    bool visited[4];

    int graphStep;
    int graphNearest;
    int graphNeighbor;
    int graphNewDistance;

    // LEVEL 6: BST
    struct TreeNode {
        int data;
        TreeNode* left;
        TreeNode* right;
    };

    TreeNode* treeRoot;
    TreeNode* treeCurrent;
    int treeComparisons;

    // ORIGINAL TERMINAL FUNCTIONS
    void showStatus();
    bool askForHelp(char choice);
    bool loseLife();
    void giveHint();

    bool playMaze();
    bool playStack();
    bool playHashMap();
    bool playLinkedList();
    bool playGraph();
    bool playTree();

    int hashFunction(int key);
    void setupHashTable();
    void insertHash(int key, const char* value);
    const char* searchHash(int key);

    ListNode* createList();
    void deleteList(ListNode* head);

    TreeNode* insertTree(TreeNode* root, int value);
    TreeNode* rotateLeft(TreeNode* root);
    TreeNode* rotateRight(TreeNode* root);
    bool searchTree(TreeNode* root, int target, int& comparisons);
    void deleteTree(TreeNode* root);

    // BROWSER INITIALIZATION
    void startBrowserLevel1();
    void startBrowserLevel2();
    void startBrowserLevel3();
    void startBrowserLevel4();
    void startBrowserLevel5();
    void startBrowserLevel6();

    // BROWSER INPUT
    void inputBrowserLevel1(const std::string& input);
    void inputBrowserLevel2(const std::string& input);
    void inputBrowserLevel3(const std::string& input);
    void inputBrowserLevel4(const std::string& input);
    void inputBrowserLevel5(const std::string& input);
    void inputBrowserLevel6(const std::string& input);

    void completeBrowserLevel();

    void setBrowserMessage(
        const std::string& title,
        const std::string& message,
        const std::string& prompt,
        const std::string& mode
    );

public:
    Game();
    ~Game();

    void play();
    void playTestLevel(int selectedLevel);

    // BROWSER INTERFACE
    void startBrowserGame();
    void submitBrowserInput(const std::string& input);
    void requestBrowserHint();
    void startBrowserLevel(int selectedLevel);

    int getLives();
    int getScore();
    int getLevel();

    int getKnightRow();
    int getKnightColumn();
    char getMazeTile(int row, int column);

    char getTowerTile(int row, int column);
    int getStackTop();
    int getStackItem(int index);

    int getTowerKnightRow();
    int getTowerKnightColumn();

    int getHashKey(int index);
    std::string getHashValue(int index);
    bool getHashOccupied(int index);

    int getRiverStone(int index);
    bool getRiverConnection(int index);
    int getRiverCurrent();

    int getDistance(int index);
    bool getVisited(int index);

    int getTreeRoom();
    int getTreeKnightRoom();
    int getTreeNodeValue(int position);

    std::string getMessageTitle();
    std::string getMessageText();
    std::string getPromptText();
    std::string getCodeText();
    std::string getInputMode();

    bool isGameOver();
    bool isGameComplete();
};

#endif
