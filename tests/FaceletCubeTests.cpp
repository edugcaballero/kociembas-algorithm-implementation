#include "kociemba/FaceletCube.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

int failureCount = 0;

void expect(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "[PASS] " << description << '\n';
    } else {
        std::cerr << "[FAIL] " << description << '\n';
        ++failureCount;
    }
}

template <typename Function>
void expectInvalidArgument(
    Function&& function,
    const std::string& description
) {
    try {
        function();

        expect(false, description + " (no exception was thrown)");
    } catch (const std::invalid_argument&) {
        expect(true, description);
    } catch (const std::exception& exception) {
        expect(
            false,
            description + " (unexpected exception: "
                + exception.what() + ")"
        );
    }
}

}

int main() {
    const std::string solvedState =
        "UUUUUUUUURRRRRRRRRFFFFFFFFFDDDDDDDDDLLLLLLLLLBBBBBBBBB";

    // Valid state
    try {
        const kociemba::FaceletCube cube(solvedState);

        expect(
            cube.toString() == solvedState,
            "Accepts and preserves a valid solved state"
        );

        const std::string facelets(
            cube.facelets().begin(),
            cube.facelets().end()
        );

        expect(
            facelets == solvedState,
            "Returns the correct facelet array"
        );

    } catch (const std::exception& exception) {
        expect(
            false,
            "Accepts a valid solved state: "
                + std::string(exception.what())
        );
    }

    // Invalid length
    expectInvalidArgument(
        [&] {
            const kociemba::FaceletCube cube(solvedState.substr(1));
            (void)cube;
        },
        "Rejects a state with an incorrect length"
    );

    // Invalid character
    std::string invalidCharacterState = solvedState;
    invalidCharacterState[0] = 'X';

    expectInvalidArgument(
        [&] {
            const kociemba::FaceletCube cube(invalidCharacterState);
            (void)cube;
        },
        "Rejects an invalid facelet character"
    );

    // Incorrect character counts
    std::string incorrectCountsState = solvedState;
    incorrectCountsState[0] = 'R';

    expectInvalidArgument(
        [&] {
            const kociemba::FaceletCube cube(incorrectCountsState);
            (void)cube;
        },
        "Rejects incorrect facelet character counts"
    );

    std::cout << "\nTest failures: " << failureCount << '\n';

    return failureCount == 0 ? 0 : 1;
}
