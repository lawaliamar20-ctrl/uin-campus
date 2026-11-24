#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/version.hpp"

#include <cstddef>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {
std::string_view informationCompilateur()
{
#if defined(__clang__)
    return "Clang " __clang_version__;
#elif defined(__GNUC__)
    return "GCC " __VERSION__;
#elif defined(_MSC_VER)
    return "MSVC";
#else
    return "Compilateur inconnu";
#endif
}
void afficherAide()
{
    std::println("Usage : uin-campus [--version] [--aide]");
    std::println("  --version   Affiche la version de l'application");
    std::println("  --aide      Affiche cette aide");
}

} // namespace

int main(int argc, char* argv[])
{
    const std::span<char*> args{argv, static_cast<std::size_t>(argc)};
    for (std::string_view arg : args.subspan(1)) {
    if (arg == "--version") {
        std::println("UIN-Campus {}", uin::version());
        std::println("Compilateur : {}", informationCompilateur());
        return 0;
    }

    if (arg == "--aide") {
        afficherAide();
        return 0;
    }
}
    std::println("UIN-Campus {} — Calcul de la moyenne d'un étudiant\n", uin::version());

    const std::string nom = uin::lireTexte("Nom de l'étudiant : ");
    const int nbNotes = uin::lireEntier("Nombre de notes (1 à 30) : ", 1, 30);

    std::vector<double> notes;
    notes.reserve(static_cast<std::size_t>(nbNotes));
    for (int i{1}; i <= nbNotes; ++i) {
        notes.push_back(uin::lireNote(std::format("  Note {} : ", i)));
    }

    const uin::Statistiques stats = uin::calculerStatistiques(notes);
    const uin::Mention mention = uin::mentionPour(stats.moyenne);

    std::println("\n{:-<40}", "");
    std::println("{:<20}{:>20}", "Étudiant", nom);
    std::println("{:<20}{:>20}", "Nombre de notes", notes.size());
    std::println("{:<20}{:>20.2f}", "Moyenne", stats.moyenne);
    std::println("{:<20}{:>20.2f}", "Minimum", stats.minimum);
    std::println("{:<20}{:>20.2f}", "Maximum", stats.maximum);
    std::println("{:<20}{:>20.2f}", "Écart-type", stats.ecartType);
    std::println("{:<20}{:>20}", "Mention", uin::libelle(mention));
    std::println("{:<20}{:>20}", "Décision",
                 stats.moyenne >= uin::seuilValidation ? "Validé" : "Non validé");
    std::println("{:-<40}", "");
}
