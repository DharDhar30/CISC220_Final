let cppGame;
let questStarted = false;
let developerUnlocked = false;

const DEVELOPER_PASSWORD = "KNIGHT2026";

createKnightsQuest().then((Module) => {

    cppGame = new Module.Game();

    const introButton = document.getElementById("intro-start-button");

    if (introButton) {
        introButton.disabled = false;
        introButton.textContent = "START QUEST";

        introButton.addEventListener("click", () => {

            if (questStarted) return;

            questStarted = true;

            document.getElementById("intro-screen").style.display = "none";
            document.body.classList.remove("quest-not-started");

            cppGame.start();
            updateBrowser();

        });
    }

    document.getElementById("submit-button")
        .addEventListener("click", submitInput);

    document.getElementById("hint-button")
        .addEventListener("click", () => {

            if (!questStarted) return;

            cppGame.hint();
            updateBrowser();

        });

    document.getElementById("player-input")
        .addEventListener("keydown", (event) => {

            if (event.key === "Enter") {
                submitInput();
            }

        });

    document.addEventListener("keydown", (event) => {

        if (!questStarted || !cppGame) return;

        const direction = event.key.toUpperCase();
        const input = document.getElementById("player-input");

        if (
            ["W", "A", "S", "D"].includes(direction) &&
            document.activeElement !== input
        ) {

            event.preventDefault();

            if (cppGame.getInputMode() === "movement") {
                cppGame.submit(direction);
                updateBrowser();
            }

        }

    });

    setupDeveloperMode();

});


function submitInput() {

    if (!cppGame || !questStarted) return;

    const input = document.getElementById("player-input");
    const value = input.value.trim();

    if (!value) return;

    cppGame.submit(value);
    input.value = "";

    updateBrowser();

}


function updateBrowser() {

    if (!cppGame) return;

    document.getElementById("level-number").textContent = cppGame.getLevel();
    document.getElementById("score").textContent = cppGame.getScore();
    document.getElementById("lives").textContent = cppGame.getLives();

    const title = cppGame.getMessageTitle();
    const message = cppGame.getMessageText();
    const prompt = cppGame.getPromptText();
    const code = cppGame.getCodeText();
    const mode = cppGame.getInputMode();

    document.getElementById("level-title").textContent = title;
    document.getElementById("game-message").textContent = message;

    const input = document.getElementById("player-input");
    const submitButton = document.getElementById("submit-button");

    input.placeholder = prompt || "Enter your answer";
    input.disabled = mode === "none";
    submitButton.disabled = mode === "none";

    const challengeText = document.getElementById("challenge-text");
    challengeText.textContent = prompt || message;

    const codeElement = document.getElementById("code-display");
    codeElement.textContent = code;
    codeElement.style.display = code ? "block" : "none";

    drawCurrentLevel();

}


function drawCurrentLevel() {

    const level = cppGame.getLevel();

    document.querySelectorAll(".level-environment").forEach((element) => {

        element.style.display =
            Number(element.dataset.level) === level ? "block" : "none";

    });

    if (level === 1) drawMaze();
    if (level === 2) drawTower();
    if (level === 3) drawHashTable();
    if (level === 4) drawRiver();
    if (level === 5) drawGraph();
    if (level === 6) drawCastle();

}


function drawMaze() {

    const grid = document.querySelector(".maze-grid");
    if (!grid) return;

    grid.innerHTML = "";

    for (let row = 0; row < 7; row++) {

        for (let column = 0; column < 9; column++) {

            const tile = document.createElement("div");
            tile.className = "tile";

            const character = String.fromCharCode(
                cppGame.getMazeTile(row, column)
            );

            tile.classList.add("tile-" + character);

            if (
                row === cppGame.getKnightRow() &&
                column === cppGame.getKnightColumn()
            ) {

                tile.textContent = "♞";
                tile.classList.add("knight");

            } else {

                tile.textContent = character === "#" ? "" : character;

            }

            grid.appendChild(tile);

        }

    }

}


function drawTower() {

    const map = document.getElementById("tower-map");
    const stack = document.getElementById("tower-stack");

    if (!map || !stack) return;

    map.innerHTML = "";

    for (let row = 0; row < 7; row++) {

        for (let column = 0; column < 15; column++) {

            const tile = document.createElement("div");
            tile.className = "tower-tile";

            const character = String.fromCharCode(
                cppGame.getTowerTile(row, column)
            );

            if (character === "#") {
                tile.classList.add("tower-wall");
            } else {
                tile.classList.add("tower-path");
            }

            if (
                row === cppGame.getTowerKnightRow() &&
                column === cppGame.getTowerKnightColumn()
            ) {

                tile.textContent = "♞";
                tile.classList.add("knight");

            } else if (character !== ".") {

                tile.textContent = character;
                tile.classList.add("tower-" + character);

            }

            map.appendChild(tile);

        }

    }

    const top = cppGame.getStackTop();

    document.getElementById("tower-top-index").textContent = top;
    document.getElementById("tower-stack-count").textContent = top + 1;

    stack.innerHTML = "";

    if (top === -1) {

        stack.innerHTML = '<div class="empty-stack">Stack is empty</div>';

    } else {

        for (let i = top; i >= 0; i--) {

            const item = cppGame.getStackItem(i);
            const itemBox = document.createElement("div");

            itemBox.className = "stack-item";

            if (item === 1) itemBox.textContent = "Shield";
            else if (item === 2) itemBox.textContent = "Royal Key";
            else if (item === 4) itemBox.textContent = "Potion";
            else itemBox.textContent = item;

            if (i === top) {
                itemBox.classList.add("stack-top-item");
            }

            stack.appendChild(itemBox);

        }

    }

}


function drawHashTable() {

    for (let i = 0; i < 11; i++) {

        const cell = document.querySelector(
            `#hash-table [data-index="${i}"]`
        );

        if (!cell) continue;

        cell.textContent = cppGame.getHashOccupied(i)
            ? cppGame.getHashKey(i) + ": " + cppGame.getHashValue(i)
            : "EMPTY";

    }

}


function drawRiver() {

    for (let i = 0; i < 8; i++) {

        const stone = document.querySelector(
            `#river-stones [data-stone="${i}"]`
        );

        if (!stone) continue;

        stone.textContent = cppGame.getRiverStone(i);

        stone.classList.toggle(
            "connected",
            i < 7 && cppGame.getRiverConnection(i)
        );

    }

}


function drawGraph() {

    for (let i = 0; i < 4; i++) {

        const vertex = document.querySelector(
            `#forest-map [data-vertex="${i}"]`
        );

        if (!vertex) continue;

        vertex.dataset.distance = cppGame.getDistance(i);
        vertex.classList.toggle("visited", cppGame.getVisited(i));

    }

}


function drawCastle() {

    const currentRoom = cppGame.getTreeKnightRoom();

    document.querySelectorAll("#castle-rooms [data-room]").forEach((room) => {

        room.classList.toggle(
            "knight-present",
            Number(room.dataset.room) === currentRoom
        );

    });

}

