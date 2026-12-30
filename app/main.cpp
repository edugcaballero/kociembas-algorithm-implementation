#include "kociemba/FaceletCube.hpp"

#include <exception>
#include <iostream>
#include <string>

int main() {
    const std::string state =
        "UUUUUUUUURRRRRRRRRFFFFFFFFFDDDDDDDDDLLLLLLLLLBBBBBBBBB";

    try {
        const kociemba::FaceletCube cube(state);

        std::cout << "Cube state: " << cube.toString() << '\n';
        std::cout << "Number of facelets: "
                  << kociemba::FaceletCube::kFaceletCount << '\n';

    } catch (const std::exception& exception) {
        std::cerr << "Error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}