#pragma once
#include <string>

namespace uin {

class UE {
public:
    UE(std::string code, std::string intitule, int coefficient, int credits);

    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& intitule() const;
    [[nodiscard]] int coefficient() const;
    [[nodiscard]] int credits() const;

    bool operator==(const UE& autre) const;

private:
    std::string code_;
    std::string intitule_;
    int coefficient_;
    int credits_;
};

} // namespace uin