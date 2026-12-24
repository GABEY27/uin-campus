#pragma once
#include "uincampus/note.hpp"
#include <string>

namespace uin {

int lireEntier(const std::string& invite, int min, int max);
double lireDouble(const std::string& invite, double min, double max);
std::string lireTexteNonVide(const std::string& invite);
Note lireNote(const std::string& invite);
[[nodiscard]] std::string lireTexte(const std::string& invite);

} // namespace uin