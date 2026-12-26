#include "uincampus/restauration/Montant.hpp"

namespace uin::restauration {

std::string Montant::format_fcfa() const
{
    return std::to_string(valeur_) + " FCFA";
}

std::ostream& operator<<(std::ostream& os, Montant montant)
{
    return os << montant.format_fcfa();
}

} // namespace uin::restauration