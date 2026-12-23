#pragma once
#include <string>

namespace uin {

class UE {
public:
    UE(std::string code, std::string intitule, int credits, double coefficient);

    // Constructeur délégant : coefficient égal aux crédits.
    UE(std::string code, std::string intitule, int credits);

    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& intitule() const;
    [[nodiscard]] int credits() const;
    [[nodiscard]] double coefficient() const;

    bool operator==(const UE& autre) const;

private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
};

} // namespace uin