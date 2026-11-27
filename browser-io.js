
var Module = {
    preRun: [],
    print: function(text) {
        writeOutput(text + "\n");
    },
    printErr: function(text) {
        writeOutput(text + "\n");
    }
};

var inputBuffer = [];

function writeOutput(text) {
    var output = document.getElementById("cpp-output");

    if (output) {
        output.textContent += text;
        output.scrollTop = output.scrollHeight;
    }
}

Module.preRun.push(function() {
    FS.init(
        function() {
            if (inputBuffer.length === 0) {
                var answer = prompt("Enter your C++ game input:");

                if (answer === null) {
                    answer = "Q";
                }

                inputBuffer = (answer + "\n").split("").map(function(c) {
                    return c.charCodeAt(0);
                });
            }

            return inputBuffer.shift();
        },

        function(character) {
            writeOutput(String.fromCharCode(character));
        },

        function(character) {
            writeOutput(String.fromCharCode(character));
        }
    );
});
