
cmake_minimum_required(VERSION 3.15)

project(CISC220_Final)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GAME_FILES
        game.cpp
        Levels/Level1_Maze.cpp
        Levels/Level2_Stack.cpp
        Levels/Level3_HashMap.cpp
        Levels/Level4_LinkedLists.cpp
        Levels/Level5_Graph.cpp
        Levels/Level6_BST.cpp
)

if(EMSCRIPTEN)

    add_executable(KnightsQuest
            wasm.cpp
            ${GAME_FILES}
    )

    set_target_properties(KnightsQuest PROPERTIES
            SUFFIX ".js"
    )

    target_link_options(KnightsQuest PRIVATE
            "--bind"
            "-sALLOW_MEMORY_GROWTH=1"
            "-sMODULARIZE=1"
            "-sEXPORT_NAME=createKnightsQuest"
            "-sENVIRONMENT=web"
    )

else()

    add_executable(CISC220_Final
            main.cpp
            ${GAME_FILES}
    )

endif()
