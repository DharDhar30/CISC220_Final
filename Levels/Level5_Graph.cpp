
#include <iostream>
#include "../game.h"
#include <string>
#include <cctype>

using namespace std;

// ==========================================
// TERMINAL VERSION: LEVEL 5 - THE CURSED FOREST
// ==========================================

bool Game::playGraph() {
    cout << "\nLEVEL 5: THE CURSED FOREST\n";
    cout << "DATA STRUCTURE: GRAPH\n\n";

    cout << "A graph contains vertices and edges.\n";
    cout << "Vertices are locations. Edges are roads.\n";
    cout << "Each road has a travel cost.\n";
    cout << "Dijkstra's algorithm finds a shortest path by cost.\n\n";

    cout << "The forest has four locations: A, B, C, D.\n";

    cout << "       2        1        2\n";
    cout << "   A ------ B ------ C ------ D\n";
    cout << "    \\                         /\n";
    cout << "     ----------- 5 ----------\n";
    cout << "          B to D: 5\n\n";

    cout << "Road costs:\n";
    cout << "A to B: 2\n";
    cout << "A to C: 5\n";
    cout << "B to C: 1\n";
    cout << "B to D: 5\n";
    cout << "C to D: 2\n\n";

    cout << "HOW DIJKSTRA'S ALGORITHM WORKS:\n";
    cout << "1. Start at A with distance 0.\n";
    cout << "2. Give every other vertex distance infinity.\n";
    cout << "3. Visit the unvisited vertex with the smallest distance.\n";
    cout << "4. Check its neighbors and update their distances if a\n";
    cout << "   shorter route has been found.\n";
    cout << "5. Repeat until every vertex is visited.\n\n";

    int graph[4][4] = {
        {0, 2, 5, 0},
        {2, 0, 1, 5},
        {5, 1, 0, 2},
        {0, 5, 2, 0}
    };

    int distance[4];
    bool visited[4];

    for (int i = 0; i < 4; i++) {
        distance[i] = 9999;
        visited[i] = false;
    }

    distance[0] = 0;

    cout << "INITIAL DISTANCES:\n";
    cout << "A = 0, B = infinity, C = infinity, D = infinity\n\n";

    for (int step = 0; step < 4 && !gameOver; step++) {
        int nearest = -1;

        for (int i = 0; i < 4; i++) {
            if (!visited[i] &&
                (nearest == -1 || distance[i] < distance[nearest])) {
                nearest = i;
            }
        }

        cout << "CURRENT DISTANCE TABLE:\n";

        for (int i = 0; i < 4; i++) {
            cout << char('A' + i) << ": ";

            if (distance[i] == 9999) {
                cout << "infinity";
            } else {
                cout << distance[i];
            }

            if (visited[i]) {
                cout << " (visited)";
            } else {
                cout << " (unvisited)";
            }

            cout << "\n";
        }

        cout << "\nWhich unvisited vertex has the smallest distance?\n";
        cout << "Enter A, B, C, or D: ";

        char choice;
        cin >> choice;

        if (askForHelp(choice)) {
            if (gameOver) return false;
            step--;
            continue;
        }

        if (choice >= 'a' && choice <= 'z') {
            choice = choice - 32;
        }

        while (!gameOver &&
               (choice < 'A' || choice > 'D' ||
                visited[choice - 'A'] ||
                choice - 'A' != nearest)) {

            cout << "\nIncorrect choice.\n";
            cout << "Remember: choose the unvisited vertex with the smallest current distance.\n";

            loseLife();
            if (gameOver) return false;

            cout << "Try again: ";
            cin >> choice;

            if (choice >= 'a' && choice <= 'z') {
                choice = choice - 32;
            }

            if (askForHelp(choice)) {
                if (gameOver) return false;
                cout << "Try again: ";
                cin >> choice;

                if (choice >= 'a' && choice <= 'z') {
                    choice = choice - 32;
                }
            }
        }

        if (gameOver) return false;

        cout << "\nCorrect! " << choice;
        cout << " has the smallest unvisited distance.\n";

        visited[nearest] = true;
        score += 2;

        cout << "Location " << choice << " is now visited.\n";

        for (int next = 0; next < 4 && !gameOver; next++) {
            if (graph[nearest][next] > 0 && !visited[next]) {
                int newDistance =
                    distance[nearest] + graph[nearest][next];

                cout << "\nChecking edge ";
                cout << choice << " to " << char('A' + next) << ".\n";

                cout << "Current distance to ";
                cout << char('A' + next) << ": ";

                if (distance[next] == 9999) {
                    cout << "infinity\n";
                } else {
                    cout << distance[next] << "\n";
                }

                cout << "Distance through " << choice << ": ";
                cout << distance[nearest] << " + ";
                cout << graph[nearest][next] << " = ";
                cout << newDistance << "\n";

                if (newDistance < distance[next]) {
                    cout << "A shorter route exists!\n";
                    cout << "Enter 1 to update the distance or 2 to keep it: ";

                    int update;
                    cin >> update;

                    while (!gameOver && update != 1) {
                        cout << "You should update it because ";
                        cout << newDistance;
                        cout << " is smaller than the current distance.\n";

                        loseLife();

                        if (gameOver) return false;

                        cout << "Try again. Enter 1 to update: ";
                        cin >> update;
                    }

                    if (gameOver) return false;

                    distance[next] = newDistance;

                    cout << "Distance to " << char('A' + next);
                    cout << " updated to " << newDistance << ".\n";

                    score += 1;
                } else {
                    cout << "The current distance is already shorter.\n";
                    cout << "No update is needed.\n";
                }
            }
        }
    }

    if (gameOver) return false;

    cout << "ALL LOCATIONS VISITED!\n";
    cout << "Final distances:\n";

    for (int i = 0; i < 4; i++) {
        cout << char('A' + i) << ": " << distance[i] << "\n";
    }

    cout << "\nShortest cost from A to D: ";
    cout << distance[3] << "\n";

    cout << "The shortest route is A -> B -> C -> D.\n";
    cout << "You escaped the Cursed Forest!\n";

    score += 10;
    return true;
}


// ==========================================
// LEVEL 5: BROWSER VERSION - DIJKSTRA
// ==========================================

namespace {
    string dijkstraSteps() {
        return "DIJKSTRA STEPS:\n"
               "1. Start at A = 0, others = INF.\n"
               "2. Pick the unvisited node with the smallest distance.\n"
               "3. Check neighbors: if (current + road) < known distance, update it.\n"
               "4. Mark the chosen node as visited.\n"
               "5. Repeat until all nodes are visited.\n";
    }

    string liveDistanceTable(const int distances[4], const bool visited[4]) {
        string out = "NODE | DIST | STATUS\n";
        out +=       "-----+------+----------\n";
        for (int i = 0; i < 4; i++) {
            char v = (char)('A' + i);
            string d = (distances[i] >= 9999) ? "INF" : to_string(distances[i]);
            while (d.length() < 4) d += " ";
            string st = visited[i] ? "VISITED" : "UNVISITED";
            out += "  " + string(1, v) + "  | " + d + " | " + st + "\n";
        }
        return out;
    }
}

void Game::startBrowserLevel5() {
    level = 5;

    int graphData[4][4] = {
        {0, 2, 5, 0},
        {2, 0, 1, 5},
        {5, 1, 0, 2},
        {0, 5, 2, 0}
    };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            graph[i][j] = graphData[i][j];
        }

        distances[i] = 9999;
        visited[i] = false;
    }

    distances[0] = 0;
    visited[0] = true;

    distances[1] = 2;
    distances[2] = 5;

    graphStep = 0;
    graphNearest = 0;
    graphNeighbor = 0;
    graphNewDistance = 0;

    browserStep = 0;
    browserAttempts = 0;

    setBrowserMessage(
        "LEVEL 5: THE CURSED FOREST",
        dijkstraSteps() + "\n" +
        liveDistanceTable(distances, visited),
        "Enter 1 to begin.",
        "challenge"
    );
}


void Game::inputBrowserLevel5(const string& input) {

    string answer = input;

    for (int i = 0; i < (int)answer.length(); i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }

    // HINT
    if (answer == "h") {
        setBrowserMessage(
            "DIJKSTRA HINT",
            dijkstraSteps() + "\n"
            "Look only at UNVISITED nodes and compare their DIST values.\n"
            "Then check if (node_dist + road_cost) is smaller than a neighbor's DIST.\n\n" +
            liveDistanceTable(distances, visited),
            "Try your move again.",
            "challenge"
        );
        return;
    }

    // QUIT
    if (answer == "q") {
        gameOver = true;

        setBrowserMessage(
            "FOREST CHALLENGE EXITED",
            "The knight left the forest before finding the shortest route.",
            "Restart the quest to try again.",
            "continue"
        );
        return;
    }

    // INTRODUCTION
    if (browserStep == 0) {

        if (answer != "1") {
            setBrowserMessage(
                "BEGIN THE JOURNEY",
                dijkstraSteps() + "\n" +
                liveDistanceTable(distances, visited),
                "Enter 1 to begin.",
                "challenge"
            );
            return;
        }

        browserStep = 1;

        setBrowserMessage(
            "STEP 2: PICK SMALLEST UNVISITED NODE",
            dijkstraSteps() + "\n" +
            liveDistanceTable(distances, visited),
            "Which unvisited node has the smallest distance? (B, C, or D)",
            "challenge"
        );
        return;
    }

    // SELECT NODE B
    if (browserStep == 1) {

        if (answer != "b") {
            browserAttempts++;

            setBrowserMessage(
                "NOT THE SMALLEST DISTANCE",
                dijkstraSteps() + "\n"
                "Check the UNVISITED rows in the table and pick the lowest DIST.\n\n" +
                liveDistanceTable(distances, visited),
                "Try again.",
                "challenge"
            );
            return;
        }

        visited[1] = true;

        if (distances[1] + graph[1][2] < distances[2]) {
            distances[2] = distances[1] + graph[1][2];
        }

        if (distances[1] + graph[1][3] < distances[3]) {
            distances[3] = distances[1] + graph[1][3];
        }

        browserStep = 2;

        setBrowserMessage(
            "VISITED B & CHECKED NEIGHBORS",
            dijkstraSteps() + "\n"
            "B (cost 2) connects to C (road 1 -> 2 + 1 = 3) and D (road 5 -> 2 + 5 = 7).\n\n" +
            liveDistanceTable(distances, visited),
            "Which unvisited node has the smallest distance now? (C or D)",
            "challenge"
        );
        return;
    }

    // SELECT NODE C
    if (browserStep == 2) {

        if (answer != "c") {
            browserAttempts++;

            setBrowserMessage(
                "CHECK THE DISTANCE TABLE",
                dijkstraSteps() + "\n"
                "Compare the DIST values of the remaining UNVISITED nodes.\n\n" +
                liveDistanceTable(distances, visited),
                "Try again.",
                "challenge"
            );
            return;
        }

        visited[2] = true;

        if (distances[2] + graph[2][3] < distances[3]) {
            distances[3] = distances[2] + graph[2][3];
        }

        browserStep = 3;

        setBrowserMessage(
            "VISITED C & CHECKED NEIGHBORS",
            dijkstraSteps() + "\n"
            "C (cost 3) connects to D (road 2 -> 3 + 2 = 5), which beats D's old distance of 7.\n\n" +
            liveDistanceTable(distances, visited),
            "Which unvisited node should be visited next?",
            "challenge"
        );
        return;
    }

    // SELECT NODE D
    if (browserStep == 3) {

        if (answer != "d") {
            browserAttempts++;

            setBrowserMessage(
                "CHECK THE DISTANCE TABLE",
                dijkstraSteps() + "\n"
                "Look at which node is still UNVISITED in the table.\n\n" +
                liveDistanceTable(distances, visited),
                "Try again.",
                "challenge"
            );
            return;
        }

        visited[3] = true;
        browserStep = 4;

        score += 20;

        setBrowserMessage(
            "FOREST CLEARED: SHORTEST PATH FOUND!",
            dijkstraSteps() + "\n"
            "Shortest path: A -> B -> C -> D (total cost = " + to_string(distances[3]) + ")\n\n" +
            liveDistanceTable(distances, visited),
            "Enter 1 to continue to the next level.",
            "continue"
        );
        return;
    }

    // LEVEL COMPLETE
    if (browserStep == 4) {
        if (answer == "1") {
            completeBrowserLevel();
            return;
        }

        setBrowserMessage(
            "LEVEL 5 COMPLETE",
            liveDistanceTable(distances, visited),
            "Enter 1 to continue.",
            "continue"
        );
    }
}
