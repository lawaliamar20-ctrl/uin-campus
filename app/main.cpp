#include "uincampus/uincampus.hpp"

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <print>
#include <span>
#include <string>
#include <string_view>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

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

Suite traiterOptions(std::span<char*> args)
{
    for (const std::string_view arg : args.subspan(1)) {
        if (arg == "--version") {
            std::println("UIN-Campus {}", uin::version());
            std::println("Compilateur : {}", informationCompilateur());
            return Suite::Terminer;
        }
        if (arg == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }
        std::println(stderr, "Option inconnue : {}", arg);
        return Suite::Erreur;
    }
    return Suite::Continuer;
}

/// Lit une ligne non vide ; redemande tant que la saisie est vide.
std::string lireTexteNonVide(std::string_view invite)
{
    while (std::cin) {
        std::string ligne = uin::lireTexte(invite);
        if (ligne.find_first_not_of(" \t") != std::string::npos) {
            return ligne;
        }
        std::println("  Ce champ est obligatoire.");
    }
    return {}; // fin d'entrée : le constructeur appelant lèvera une exception
}

void afficherReleve(const uin::Etudiant& etudiant)
{
    std::println("\n{:=<72}", "");
    std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef", "Crédits", "Note",
                 "Statut");
    std::println("{:-<72}", "");
    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(), ue.intitule(),
                     ue.coefficient(), ue.credits(), note.valeur(),
                     note.estValidante() ? "Validée" : "Non validée");
    }
    std::println("{:-<72}", "");
    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f}   Crédits : {} / {}   Mention : {}", etudiant.moyenne(),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits(),
                     uin::libelle(etudiant.mention()));
    }
}

[[nodiscard]] uin::UE saisirUE(int numero)
{
    std::println("\nUE {}", numero);
    // Avec des accolades, les arguments sont évalués de gauche à droite :
    // les questions sont donc posées dans l'ordre.
    return uin::UE{
        lireTexteNonVide("  Code : "),
        lireTexteNonVide("  Intitulé : "),
        uin::lireEntier("  Crédits (1 à 30) : ", 1, 30),
        static_cast<double>(uin::lireEntier("  Coefficient (1 à 10) : ", 1, 10)),
    };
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
        std::println("UIN-Campus {} — Relevé d'un étudiant\n", uin::version());

        const std::string matricule = lireTexteNonVide("Matricule : ");
        const std::string nom = lireTexteNonVide("Nom : ");
        const std::string prenom = lireTexteNonVide("Prénom : ");
        uin::Etudiant etudiant{uin::Identite{.matricule = matricule, .nom = nom, .prenom = prenom}};

        const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
        for (int i{1}; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);
            etudiant.enregistrerResultat(ue, uin::Note{uin::lireNote("  Note : ")});
        }

        afficherReleve(etudiant);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
