#pragma once

#include <cstdint>
#include <ostream>
#include <string>

namespace uin::restauration {

class Montant {
public:
    constexpr Montant() noexcept = default;
    constexpr explicit Montant(std::int64_t fcfa) : valeur_(fcfa) {}

    [[nodiscard]] constexpr std::int64_t valeur() const noexcept { return valeur_; }
    [[nodiscard]] constexpr bool est_negatif() const noexcept { return valeur_ < 0; }
    [[nodiscard]] constexpr bool est_nul() const noexcept { return valeur_ == 0; }

    [[nodiscard]] constexpr Montant operator+(Montant autre) const {
        return Montant{valeur_ + autre.valeur_};
    }
    [[nodiscard]] constexpr Montant operator-(Montant autre) const {
        return Montant{valeur_ - autre.valeur_};
    }
    constexpr Montant& operator+=(Montant autre) {
        valeur_ += autre.valeur_;
        return *this;
    }
    constexpr Montant& operator-=(Montant autre) {
        valeur_ -= autre.valeur_;
        return *this;
    }
    [[nodiscard]] constexpr auto operator<=>(const Montant&) const = default;

    [[nodiscard]] std::string format_fcfa() const;

private:
    std::int64_t valeur_{0};
};

std::ostream& operator<<(std::ostream& os, Montant montant);

}
