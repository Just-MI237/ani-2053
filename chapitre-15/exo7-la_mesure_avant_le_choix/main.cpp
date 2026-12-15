#include <cstdint>
#include <iostream>

int main() {
    std::uint64_t taille = 0;
    std::uint64_t profondeur = 0;
    std::uint64_t budget = 0;
    if (!(std::cin >> taille >> profondeur >> budget)) {
        return 0;
    }

    constexpr std::uint64_t kMio = 1048576ULL;
    const std::uint64_t par_element = taille * profondeur;
    std::uint64_t planches = 0;

    std::uint64_t n = 0;
    while (std::cin >> n) {
        ++planches;
        const std::uint64_t cout = par_element * n;

        const std::uint64_t q = cout / kMio;
        const std::uint64_t r = cout % kMio;
        const std::uint64_t rem_cent = (r * 100ULL + (kMio / 2ULL)) / kMio;
        const std::uint64_t entier = q + (rem_cent / 100ULL);
        const std::uint64_t frac = rem_cent % 100ULL;

        std::cout << n << " COUT " << cout << " MIO " << entier << '.'
                  << (frac < 10ULL ? "0" : "") << frac
                  << " VERDICT " << (cout <= budget ? "INSTANTANE" : "INVERSE") << '\n';
    }

    const std::uint64_t seuil = (par_element > 0ULL) ? (budget / par_element) : 0ULL;
    std::cout << "PLANCHES " << planches << '\n';
    std::cout << "PAR_ELEMENT " << par_element << '\n';
    std::cout << "SEUIL " << seuil << '\n';

    return 0;
}
