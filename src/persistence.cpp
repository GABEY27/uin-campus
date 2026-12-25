#include "uincampus/persistence.hpp"

#include "uincampus/erreurs.hpp"

#include <nlohmann/json.hpp>

#include <format>
#include <fstream>
#include <ostream>
#include <string>
#include <utility>

namespace uin {
namespace {

using nlohmann::json;

constexpr int versionFormat = 1;

std::string nomType(TypeEvaluation type) {
    switch (type) {
        case TypeEvaluation::ExamenSeul: return "examen_seul";
        case TypeEvaluation::ControleContinuEtExamen:
            return "controle_continu_et_examen";
        case TypeEvaluation::MoyenneDesDevoirs: return "moyenne_des_devoirs";
    }
    return "examen_seul";
}

TypeEvaluation typeDepuisNom(const std::string& nom) {
    if (nom == "examen_seul") return TypeEvaluation::ExamenSeul;
    if (nom == "controle_continu_et_examen") {
        return TypeEvaluation::ControleContinuEtExamen;
    }
    if (nom == "moyenne_des_devoirs") return TypeEvaluation::MoyenneDesDevoirs;
    throw FormatInvalide{"Type d'evaluation inconnu : " + nom};
}

json modeVersJson(const ModeEvaluation& mode) {
    ParametresEvaluation p = mode.parametres();
    json j;
    j["type"] = nomType(p.type);
    if (p.type == TypeEvaluation::ControleContinuEtExamen) {
        j["poids_controle_continu"] = p.poidsControleContinu;
    }
    if (p.type == TypeEvaluation::MoyenneDesDevoirs) {
        j["nombre_devoirs"] = p.nombreDevoirs;
    }
    return j;
}

json ueVersJson(const UE& ue) {
    return {
        {"code", ue.code()},
        {"intitule", ue.intitule()},
        {"credits", ue.credits()},
        {"coefficient", ue.coefficient()},
        {"mode", modeVersJson(ue.mode())}
    };
}

json etatVersJson(const EtatApplication& etat) {
    json j;
    j["version"] = versionFormat;
    j["promotion"] = {
        {"nom", etat.promotion.nom()},
        {"annee", etat.promotion.annee()}
    };
    j["semestre"] = {
        {"nom", etat.semestre.nom()},
        {"numero", etat.semestre.numero()}
    };
    j["responsable"] = {
        {"nom", etat.responsable.nom()},
        {"prenom", etat.responsable.prenom()},
        {"grade", static_cast<int>(etat.responsable.grade())},
        {"departement", etat.responsable.departement()}
    };
    j["agent"] = {
        {"nom", etat.agent.nom()},
        {"prenom", etat.agent.prenom()},
        {"service", etat.agent.service()},
        {"fonction", etat.agent.fonction()}
    };
    j["generateur"] = {
        {"annee", etat.generateur.annee()},
        {"dernier_numero", etat.generateur.dernierNumero()}
    };

    j["ues"] = json::array();
    for (const auto& ue : etat.semestre.ues()) {
        j["ues"].push_back(ueVersJson(*ue));
    }

    j["etudiants"] = json::array();
    for (const auto& etudiant : etat.promotion.etudiants()) {
        json e;
        e["matricule"] = etudiant.matricule().valeur();
        e["nom"] = etudiant.nom();
        e["prenom"] = etudiant.prenom();
        e["resultats"] = json::array();
        for (const auto& r : etudiant.resultats()) {
            e["resultats"].push_back({
                {"ue", r.ue->code()},
                {"note", r.note.valeur()}
            });
        }
        j["etudiants"].push_back(std::move(e));
    }
    return j;
}

template <typename T>
T champ(const json& objet, const char* nom) {
    if (!objet.contains(nom)) {
        throw FormatInvalide{std::string{"Champ absent : "} + nom};
    }
    try {
        return objet.at(nom).get<T>();
    } catch (const json::exception&) {
        throw FormatInvalide{std::string{"Champ invalide : "} + nom};
    }
}

const json& objet(const json& parent, const char* nom) {
    if (!parent.contains(nom) || !parent.at(nom).is_object()) {
        throw FormatInvalide{std::string{"Objet absent : "} + nom};
    }
    return parent.at(nom);
}

const json& tableau(const json& parent, const char* nom) {
    if (!parent.contains(nom) || !parent.at(nom).is_array()) {
        throw FormatInvalide{std::string{"Tableau absent : "} + nom};
    }
    return parent.at(nom);
}

UE ueDepuisJson(const json& j) {
    const json& mode = objet(j, "mode");
    ParametresEvaluation p;
    p.type = typeDepuisNom(champ<std::string>(mode, "type"));
    if (p.type == TypeEvaluation::ControleContinuEtExamen) {
        p.poidsControleContinu = champ<double>(mode, "poids_controle_continu");
    }
    if (p.type == TypeEvaluation::MoyenneDesDevoirs) {
        p.nombreDevoirs = champ<int>(mode, "nombre_devoirs");
    }
    return UE{champ<std::string>(j, "code"),
              champ<std::string>(j, "intitule"),
              champ<int>(j, "credits"),
              champ<double>(j, "coefficient"),
              creerModeEvaluation(p)};
}

std::string champCSV(const std::string& texte) {
    if (texte.find_first_of(";\"\n\r") == std::string::npos) {
        return texte;
    }
    std::string resultat = "\"";
    for (char c : texte) {
        if (c == '"') resultat += "\"\"";
        else resultat += c;
    }
    resultat += '"';
    return resultat;
}

} // namespace

void sauvegarder(const EtatApplication& etat,
                 const std::filesystem::path& chemin) {
    std::filesystem::path temporaire = chemin;
    temporaire += ".tmp";
    {
        std::ofstream flux{temporaire};
        if (!flux) {
            throw ErreurFichier{"Impossible d'ouvrir " + temporaire.string()};
        }
        flux << etatVersJson(etat).dump(2) << '\n';
        flux.flush();
        if (!flux) {
            throw ErreurFichier{"Ecriture echouee dans " + temporaire.string()};
        }
    }
    std::error_code ec;
    std::filesystem::rename(temporaire, chemin, ec);
    if (ec) {
        throw ErreurFichier{"Renommage echoue : " + ec.message()};
    }
}

EtatApplication charger(const std::filesystem::path& chemin) {
    std::ifstream flux{chemin};
    if (!flux) {
        throw FormatInvalide{"Fichier introuvable : " + chemin.string()};
    }
    json j;
    try {
        flux >> j;
    } catch (const json::exception& e) {
        throw FormatInvalide{std::string{"JSON illisible : "} + e.what()};
    }

    try {
        if (champ<int>(j, "version") != versionFormat) {
            throw FormatInvalide{"Version de format non prise en charge"};
        }

        const json& promo = objet(j, "promotion");
        Promotion promotion{champ<std::string>(promo, "nom"),
                            champ<int>(promo, "annee")};

        const json& sem = objet(j, "semestre");
        Semestre semestre{champ<std::string>(sem, "nom"),
                          champ<int>(sem, "numero")};

        const json& resp = objet(j, "responsable");
        int grade = champ<int>(resp, "grade");
        if (grade < 0 || grade > 3) {
            throw FormatInvalide{"Grade invalide"};
        }
        Enseignant responsable{
            {.nom = champ<std::string>(resp, "nom"),
             .prenom = champ<std::string>(resp, "prenom")},
            static_cast<Grade>(grade),
            champ<std::string>(resp, "departement")};

        const json& ag = objet(j, "agent");
        Administratif agent{
            {.nom = champ<std::string>(ag, "nom"),
             .prenom = champ<std::string>(ag, "prenom")},
            champ<std::string>(ag, "service"),
            champ<std::string>(ag, "fonction")};

        const json& gen = objet(j, "generateur");
        Matricule::Generateur generateur{champ<int>(gen, "annee"),
                                         champ<int>(gen, "dernier_numero")};

        for (const auto& ueJson : tableau(j, "ues")) {
            auto ue = semestre.ajouterUE(ueDepuisJson(ueJson));
            responsable.attribuerUE(ue);
        }

        for (const auto& eJson : tableau(j, "etudiants")) {
            Etudiant etudiant{{
                .matricule = Matricule{champ<std::string>(eJson, "matricule")},
                .nom = champ<std::string>(eJson, "nom"),
                .prenom = champ<std::string>(eJson, "prenom")}};
            for (const auto& rJson : tableau(eJson, "resultats")) {
                std::string code = champ<std::string>(rJson, "ue");
                auto ue = semestre.chercher(code);
                if (!ue) {
                    throw FormatInvalide{"Resultat pour une UE inconnue : " + code};
                }
                etudiant.enregistrerResultat(
                    ue, Note{champ<double>(rJson, "note")});
            }
            promotion.inscrire(std::move(etudiant));
        }

        return EtatApplication{std::move(promotion), std::move(semestre),
                               std::move(responsable), std::move(agent),
                               generateur};
    } catch (const FormatInvalide&) {
        throw;
    } catch (const std::exception& e) {
        // Invariant metier viole pendant la reconstruction.
        throw FormatInvalide{e.what()};
    }
}

void exporterCSV(std::ostream& flux, const Promotion& promotion) {
    flux << "matricule;nom;prenom;moyenne;mention;credits_obtenus;credits_inscrits\n";
    for (const auto& ligne : promotion.classement()) {
        const Etudiant* e = ligne.etudiant;
        flux << champCSV(e->matricule().valeur()) << ';'
             << champCSV(e->nom()) << ';'
             << champCSV(e->prenom()) << ';'
             << std::format("{:.2f}", e->moyenne()) << ';'
             << champCSV(std::string{libelle(e->mention())}) << ';'
             << e->creditsObtenus() << ';'
             << e->creditsInscrits() << '\n';
    }
}

void exporterCSV(const std::filesystem::path& chemin, const Promotion& promotion) {
    std::ofstream flux{chemin};
    if (!flux) {
        throw ErreurFichier{"Impossible d'ouvrir " + chemin.string()};
    }
    exporterCSV(flux, promotion);
    flux.flush();
    if (!flux) {
        throw ErreurFichier{"Ecriture echouee dans " + chemin.string()};
    }
}

} // namespace uin