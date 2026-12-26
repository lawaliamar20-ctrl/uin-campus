#pragma once
#include "uincampus/regles.hpp"

namespace uin {

class Note {
  public:
    explicit Note(double valeur);
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const { return valeur_; }
    [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }
    [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }

  private:
    double valeur_;
};

} // namespace uin
