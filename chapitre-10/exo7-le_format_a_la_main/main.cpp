#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Lecteur {
    const std::vector<std::uint8_t> &buf;
    std::size_t pos = 0;

    std::size_t restant() const {
        return buf.size() - pos;
    }

    bool lire_u8(std::uint8_t &out) {
        if (restant() < 1) {
            return false;
        }
        out = buf[pos++];
        return true;
    }

    bool lire_u32(std::uint32_t &out) {
        if (restant() < 4) {
            return false;
        }
        out = static_cast<std::uint32_t>(buf[pos]) |
              (static_cast<std::uint32_t>(buf[pos + 1]) << 8) |
              (static_cast<std::uint32_t>(buf[pos + 2]) << 16) |
              (static_cast<std::uint32_t>(buf[pos + 3]) << 24);
        pos += 4;
        return true;
    }

    bool lire_f32(float &out) {
        std::uint32_t bits = 0;
        if (!lire_u32(bits)) {
            return false;
        }
        std::memcpy(&out, &bits, sizeof(float));
        return true;
    }

    bool sauter(std::size_t n) {
        if (n > restant()) {
            return false;
        }
        pos += n;
        return true;
    }
};

struct ImageDecod {
    float x = 0.0f;
    float y = 0.0f;
    float echelle = 0.0f;
    float rotation = 0.0f;
    float opacite = 0.0f;
    int mx = 0;
    int my = 0;
    std::uint32_t largeur = 0;
    std::uint32_t hauteur = 0;
    std::uint32_t taille = 0;
};

struct PointDecod {
    float x = 0.0f;
    float y = 0.0f;
};

struct TraitDecod {
    std::uint8_t r = 0;
    std::uint8_t g = 0;
    std::uint8_t b = 0;
    std::uint8_t a = 0;
    float epaisseur = 0.0f;
    std::vector<PointDecod> points;
};

std::string formater2(float valeur) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%.2f", static_cast<double>(valeur));
    if (std::strcmp(buf, "-0.00") == 0) {
        return "0.00";
    }
    return buf;
}

} // namespace

int main() {
    std::size_t total = 0;
    if (!(std::cin >> total)) {
        return 0;
    }

    std::vector<std::uint8_t> octets;
    octets.reserve(total);
    for (std::size_t i = 0; i < total; ++i) {
        std::string tok;
        if (!(std::cin >> tok)) {
            break;
        }
        const unsigned long val = std::stoul(tok, nullptr, 16);
        octets.push_back(static_cast<std::uint8_t>(val & 0xFFu));
    }

    Lecteur r{octets, 0};

    std::uint8_t m0 = 0, m1 = 0, m2 = 0, m3 = 0;
    if (!r.lire_u8(m0) || !r.lire_u8(m1) || !r.lire_u8(m2) || !r.lire_u8(m3)) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    if (m0 != 'N' || m1 != 'K' || m2 != 'R' || m3 != 'F') {
        std::cout << "PAS_UNE_PLANCHE\n";
        return 0;
    }

    std::uint32_t version = 0;
    if (!r.lire_u32(version)) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    if (version != 1u) {
        std::cout << "VERSION_INCONNUE " << version << '\n';
        return 0;
    }

    float cx = 0.0f, cy = 0.0f, zoom = 0.0f;
    std::uint8_t theme_sombre = 0;
    std::uint8_t grille_cachee = 0;
    std::uint8_t pad0 = 0, pad1 = 0;
    std::uint32_t n_images = 0;
    if (!r.lire_f32(cx) || !r.lire_f32(cy) || !r.lire_f32(zoom) ||
        !r.lire_u8(theme_sombre) || !r.lire_u8(grille_cachee) ||
        !r.lire_u8(pad0) || !r.lire_u8(pad1) ||
        !r.lire_u32(n_images)) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    if (static_cast<std::size_t>(n_images) > r.restant() / 36u) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    std::vector<ImageDecod> images;
    images.reserve(n_images);
    for (std::uint32_t i = 0; i < n_images; ++i) {
        ImageDecod im;
        std::uint8_t mx = 0, my = 0, ip0 = 0, ip1 = 0;
        if (!r.lire_f32(im.x) || !r.lire_f32(im.y) || !r.lire_f32(im.echelle) ||
            !r.lire_f32(im.rotation) || !r.lire_f32(im.opacite) ||
            !r.lire_u8(mx) || !r.lire_u8(my) || !r.lire_u8(ip0) || !r.lire_u8(ip1) ||
            !r.lire_u32(im.largeur) || !r.lire_u32(im.hauteur) || !r.lire_u32(im.taille) ||
            !r.sauter(im.taille)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        im.mx = (mx != 0) ? 1 : 0;
        im.my = (my != 0) ? 1 : 0;
        images.push_back(im);
    }

    std::uint32_t n_traits = 0;
    if (!r.lire_u32(n_traits)) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    if (static_cast<std::size_t>(n_traits) > r.restant() / 12u) {
        std::cout << "TRONQUE\n";
        return 0;
    }

    std::vector<TraitDecod> traits;
    traits.reserve(n_traits);
    for (std::uint32_t s = 0; s < n_traits; ++s) {
        TraitDecod tr;
        std::uint32_t n_points = 0;
        if (!r.lire_u8(tr.r) || !r.lire_u8(tr.g) || !r.lire_u8(tr.b) || !r.lire_u8(tr.a) ||
            !r.lire_f32(tr.epaisseur) || !r.lire_u32(n_points)) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        if (static_cast<std::size_t>(n_points) > r.restant() / 8u) {
            std::cout << "TRONQUE\n";
            return 0;
        }
        tr.points.reserve(n_points);
        for (std::uint32_t p = 0; p < n_points; ++p) {
            PointDecod pt;
            if (!r.lire_f32(pt.x) || !r.lire_f32(pt.y)) {
                std::cout << "TRONQUE\n";
                return 0;
            }
            tr.points.push_back(pt);
        }
        traits.push_back(std::move(tr));
    }

    std::cout << "VUE " << formater2(cx) << ' ' << formater2(cy) << ' ' << formater2(zoom) << '\n';
    std::cout << "THEME " << (theme_sombre != 0 ? "SOMBRE" : "CLAIR") << '\n';
    std::cout << "GRILLE " << (grille_cachee == 0 ? "AFFICHEE" : "CACHEE") << '\n';
    std::cout << "IMAGES " << images.size() << '\n';
    for (std::size_t i = 0; i < images.size(); ++i) {
        const ImageDecod &im = images[i];
        std::cout << "IMAGE " << (i + 1)
                  << ' ' << formater2(im.x)
                  << ' ' << formater2(im.y)
                  << ' ' << formater2(im.echelle)
                  << ' ' << formater2(im.rotation)
                  << ' ' << formater2(im.opacite)
                  << ' ' << im.mx
                  << ' ' << im.my
                  << ' ' << im.largeur
                  << ' ' << im.hauteur
                  << ' ' << im.taille << '\n';
    }
    std::cout << "TRAITS " << traits.size() << '\n';
    for (std::size_t s = 0; s < traits.size(); ++s) {
        const TraitDecod &tr = traits[s];
        std::cout << "TRAIT " << (s + 1)
                  << ' ' << static_cast<unsigned int>(tr.r)
                  << ' ' << static_cast<unsigned int>(tr.g)
                  << ' ' << static_cast<unsigned int>(tr.b)
                  << ' ' << static_cast<unsigned int>(tr.a)
                  << ' ' << formater2(tr.epaisseur)
                  << ' ' << tr.points.size() << '\n';
        for (const PointDecod &pt : tr.points) {
            std::cout << "POINT " << formater2(pt.x) << ' ' << formater2(pt.y) << '\n';
        }
    }

    return 0;
}
