#include "kociemba/FaceletCube.hpp"

#include <algorithm>
#include <stdexcept>

namespace kociemba {

FaceletCube::FaceletCube(const std::string& facelets) {
    if (facelets.size() != kFaceletCount) {
        throw std::invalid_argument(
            "FaceletCube must contain exactly 54 facelets."
        );
    }

    std::copy(facelets.begin(), facelets.end(), facelets_.begin());

    validate();
}

void FaceletCube::validate() const {
    std::array<std::size_t, 6> counts{};

    for (char facelet : facelets_) {
        switch (facelet) {
            case 'U':
                ++counts[0];
                break;
            case 'R':
                ++counts[1];
                break;
            case 'F':
                ++counts[2];
                break;
            case 'D':
                ++counts[3];
                break;
            case 'L':
                ++counts[4];
                break;
            case 'B':
                ++counts[5];
                break;
            default:
                throw std::invalid_argument(
                    "FaceletCube contains an invalid facelet character."
                );
        }
    }

    for (std::size_t count : counts) {
        if (count != 9) {
            throw std::invalid_argument(
                "Each facelet character must occur exactly 9 times."
            );
        }
    }
}

const std::array<char, FaceletCube::kFaceletCount>&
FaceletCube::facelets() const noexcept {
    return facelets_;
}

std::string FaceletCube::toString() const {
    return std::string(facelets_.begin(), facelets_.end());
}

}