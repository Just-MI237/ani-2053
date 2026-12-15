#include "NKRenderer/Mesh/NkDAELoader.h"

#include <cstdio>

namespace {

void ChargerEtAfficher(const char *nom) {
    nkentseu::renderer::NkGLTFMeshData donnees;
    if (!nkentseu::renderer::LoadDAE(nkentseu::NkString(nom), donnees)) {
        std::printf("%s : REFUSE\n", nom);
        return;
    }

    const unsigned int n = static_cast<unsigned int>(donnees.vertices.Size());
    std::printf("%s : %u sommets\n", nom, n);
    for (nkentseu::usize i = 0; i < donnees.vertices.Size(); ++i) {
        const nkentseu::math::NkVec3f &p = donnees.vertices[i].pos;
        std::printf("(%.6g, %.6g, %.6g)\n",
                    static_cast<double>(p.x),
                    static_cast<double>(p.y),
                    static_cast<double>(p.z));
    }
}

} // namespace

int main() {
    ChargerEtAfficher("zup.dae");
    ChargerEtAfficher("yup.dae");
    return 0;
}
