
#include "game.h"
#include <emscripten/bind.h>

using namespace emscripten;

EMSCRIPTEN_BINDINGS(knights_quest) {
    class_<Game>("Game")
        .constructor<>()

        // GAME CONTROLS
        .function("startBrowserGame", &Game::startBrowserGame)
        .function("startBrowserLevel", &Game::startBrowserLevel)
        .function("submitBrowserInput", &Game::submitBrowserInput)
        .function("requestBrowserHint", &Game::requestBrowserHint)

        // PLAYER STATUS
        .function("getLives", &Game::getLives)
        .function("getScore", &Game::getScore)
        .function("getLevel", &Game::getLevel)

        // LEVEL 1: MAZE
        .function("getKnightRow", &Game::getKnightRow)
        .function("getKnightColumn", &Game::getKnightColumn)
        .function("getMazeTile", &Game::getMazeTile)

        // LEVEL 2: STACK
        .function("getTowerTile", &Game::getTowerTile)
        .function("getStackTop", &Game::getStackTop)
        .function("getStackItem", &Game::getStackItem)
        .function("getTowerKnightRow", &Game::getTowerKnightRow)
        .function("getTowerKnightColumn", &Game::getTowerKnightColumn)

        // LEVEL 3: HASH TABLE
        .function("getHashKey", &Game::getHashKey)
        .function("getHashValue", &Game::getHashValue)
        .function("getHashOccupied", &Game::getHashOccupied)

        // LEVEL 4: LINKED LIST
        .function("getRiverStone", &Game::getRiverStone)
        .function("getRiverConnection", &Game::getRiverConnection)
        .function("getRiverCurrent", &Game::getRiverCurrent)

        // LEVEL 5: GRAPH
        .function("getDistance", &Game::getDistance)
        .function("getVisited", &Game::getVisited)

        // LEVEL 6: BINARY SEARCH TREE
        .function("getTreeRoom", &Game::getTreeRoom)
        .function("getTreeKnightRoom", &Game::getTreeKnightRoom)
        .function("getTreeNodeValue", &Game::getTreeNodeValue)

        // MESSAGE DISPLAY
        .function("getMessageTitle", &Game::getMessageTitle)
        .function("getMessageText", &Game::getMessageText)
        .function("getPromptText", &Game::getPromptText)
        .function("getCodeText", &Game::getCodeText)
        .function("getInputMode", &Game::getInputMode)

        // GAME STATUS
        .function("isGameOver", &Game::isGameOver)
        .function("isGameComplete", &Game::isGameComplete);
}
