#include "uincampus/etudiant.hpp"
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)}
{
    if (identite_.matricule.texte().empty()) {
        throw std::invalid_argument("Étudiant : le matricule est obligatoire");
    }
    if (identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument(std::format(
            "Étudiant {} : le nom et le prénom sont obligatoires", identite_.matricule.texte()));
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite))
{
    for (const auto& [ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

std::string Etudiant::nomComplet() const
{
    return std::format("{} {}", identite_.prenom, identite_.nom);
}

void Etudiant::enregistrerResultat(UE ue, Note note)
{
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue.code() == ue.code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}

double Etudiant::moyenne() const
{
    if (resultats_.empty()) {
        throw std::logic_error("Etudiant::moyenne : aucun résultat enregistré");
    }
    double sommePonderee{0.0};
    double sommeCoefficients{0.0};
    for (const ResultatUE& r : resultats_) {
        sommePonderee += r.note.valeur() * r.ue.coefficient();
        sommeCoefficients += r.ue.coefficient();
    }
    return sommePonderee / sommeCoefficients;
}

int Etudiant::creditsObtenus() const
{
    int total{0};
    for (const ResultatUE& r : resultats_) {
        if (r.note.estValidante()) {
            total += r.ue.credits();
        }
    }
    return total;
}

int Etudiant::creditsInscrits() const
{
    int total{0};
    for (const ResultatUE& r : resultats_) {
        total += r.ue.credits();
    }
    return total;
}

Mention Etudiant::mention() const
{
    return mentionPour(moyenne());
}

} // namespace uin
