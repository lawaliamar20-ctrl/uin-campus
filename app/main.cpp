#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite {
    Continuer,
    Terminer,
    Erreur,
};

std::string_view informationCompilateur()
{
#if defined(__clang__)
    return "Clang";
#elif defined(__GNUC__)
    return "GCC";
#elif defined(_MSC_VER)
    return "MSVC";
#else
    return "inconnu";
#endif
}

void afficherAide()
{
    std::println("Usage : uin-campus [--version] [--help]");
    std::println("  --version   Affiche la version et le compilateur");
    std::println("  --help      Affiche cette aide");
}

Suite traiterOptions(std::span<char*> args)
{
    for (std::size_t i{1}; i < args.size(); ++i) {
        const std::string_view arg{args[i]};
        if (arg == "--version") {
            std::println("UIN-Campus {} ({})", uin::version(), informationCompilateur());
            return Suite::Terminer;
        }
        if (arg == "--help") {
            afficherAide();
            return Suite::Terminer;
        }
        std::println(stderr, "Option inconnue : {}", arg);
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}

void afficherReleve(const uin::Etudiant& etudiant)
{
    std::println("\n=== Relevé de notes ===");
    std::println("Matricule : {}", etudiant.matricule());
    std::println("Étudiant  : {}", etudiant.nomComplet());

    for (const uin::ResultatUE& r : etudiant.resultats()) {
        std::println("  - {} ({}) : {}/20 | crédits={} | coef={}", r.ue.code(), r.ue.intitule(),
                     r.note.valeur(), r.ue.credits(), r.ue.coefficient());
    }

    if (etudiant.aDesResultats()) {
        std::println("Moyenne pondérée : {:.2f}", etudiant.moyenne());
        std::println("Crédits obtenus  : {} / {}", etudiant.creditsObtenus(),
                     etudiant.creditsInscrits());
        std::println("Mention          : {}", uin::libelle(etudiant.mention()));
    }
}

void afficherClassement(const uin::Promotion& promotion)
{
    std::println("\n{:=<64}", "");
    std::println("Classement {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    int rang{1};
    for (const uin::Etudiant* e : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f} {}", rang++, e->nomComplet(),
                     uin::arrondir(e->moyenne()), uin::libelle(e->mention()));
    }
}

[[nodiscard]] uin::UE saisirUE(int numero)
{
    std::println("\nUE {}", numero);
    std::string code = uin::lireTexte("  Code : ");
    std::string intitule = uin::lireTexte("  Intitulé : ");
    const int credits = uin::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    const int coefficient = uin::lireEntier("  Coefficient (1 à 10, 0 égal aux crédits) : ", 0, 10);

    if (coefficient == 0) {
        return uin::UE{std::move(code), std::move(intitule), credits};
    }
    return uin::UE{std::move(code), std::move(intitule), credits, static_cast<double>(coefficient)};
}

} // namespace

int main(int argc, char* argv[])
{
    switch (traiterOptions(std::span{argv, static_cast<std::size_t>(argc)})) {
    case Suite::Terminer:
        return EXIT_SUCCESS;
    case Suite::Erreur:
        return EXIT_FAILURE;
    case Suite::Continuer:
        break;
    }

    try {
        std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());
        uin::Promotion promotion{uin::lireTexte("Nom de la promotion : ")};

        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {}", i);
            const std::string matricule = uin::lireTexte("  Matricule : ");
            const std::string nom = uin::lireTexte("  Nom : ");
            const std::string prenom = uin::lireTexte("  Prénom : ");
            uin::Etudiant etudiant{
                uin::Identite{.matricule = matricule, .nom = nom, .prenom = prenom}};

            for (const uin::UE& ue : ues) {
                const double note = uin::lireNote(std::format("  Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uin::Note{note});
            }

            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument& e) {
                std::println(stderr, "{} — étudiant ignoré", e.what());
            }
        }

        for (const uin::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
