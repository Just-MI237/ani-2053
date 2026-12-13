#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string motTexture;
    int w = 0, h = 0;
    if (!(std::cin >> motTexture >> w >> h)) {
        return 0;
    }

    std::vector<int> tex(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), 0);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            std::cin >> tex[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)];
        }
    }

    int k = 0;
    std::cin >> k;

    int aveugles = 0;
    int echecs = 0;

    std::vector<int> attendue(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), 0);
    std::vector<int> obtenue(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), 0);

    for (int t = 0; t < k; ++t) {
        std::string nom;
        std::string flip;
        std::cin >> nom >> flip;

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                std::cin >> obtenue[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)];
            }
        }

        bool flipX = (flip == "X" || flip == "XY");
        bool flipY = (flip == "Y" || flip == "XY");

        bool distingue = false;
        int distX = 0;
        int distY = 0;
        int distAttendu = 0;

        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                int sx = flipX ? (w - 1 - x) : x;
                int sy = flipY ? (h - 1 - y) : y;
                std::size_t idx = static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x);
                std::size_t sidx = static_cast<std::size_t>(sy) * static_cast<std::size_t>(w) + static_cast<std::size_t>(sx);
                attendue[idx] = tex[sidx];
                if (!distingue && attendue[idx] != tex[idx]) {
                    distingue = true;
                    distX = x;
                    distY = y;
                    distAttendu = attendue[idx];
                }
            }
        }

        if (!distingue) {
            ++aveugles;
            std::cout << nom << " AVEUGLE\n";
        } else {
            int diffs = 0;
            for (std::size_t i = 0; i < attendue.size(); ++i) {
                if (obtenue[i] != attendue[i]) {
                    ++diffs;
                }
            }
            if (diffs == 0) {
                std::cout << nom << " PIXEL " << distX << ' ' << distY
                          << " ATTENDU " << distAttendu << " OK\n";
            } else {
                ++echecs;
                std::cout << nom << " PIXEL " << distX << ' ' << distY
                          << " ATTENDU " << distAttendu << " ECHEC " << diffs << '\n';
            }
        }
    }

    std::cout << "AVEUGLES " << aveugles << '\n';
    std::cout << "ECHECS " << echecs << '\n';

    return 0;
}
