#ifndef KOCIEMBA_FACELET_CUBE_HPP
#define KOCIEMBA_FACELET_CUBE_HPP

#include <array>
#include <cstddef>
#include <string>

namespace kociemba {

class FaceletCube {
public:
    static constexpr std::size_t kFaceletCount = 54;

    explicit FaceletCube(const std::string& facelets);

    const std::array<char, kFaceletCount>& facelets() const noexcept;

    std::string toString() const;

private:
    std::array<char, kFaceletCount> facelets_{};

    void validate() const;
};

}

#endif // KOCIEMBA_FACELETE_CUBE_HPP
