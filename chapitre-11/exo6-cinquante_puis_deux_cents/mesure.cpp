#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"
#include <cstdio>
#include <cstdlib>

using namespace nkentseu;
using namespace nkref;

int main(int argc, char **argv) {
    int n = 50;
    if (argc >= 2) {
        n = std::atoi(argv[1]);
        if (n < 0) {
            n = 0;
        }
    }

    NkRefBoard board;
    NkVector<uint8> rawBytes;
    rawBytes.Resize(1000);
    for (usize b = 0; b < 1000; ++b) {
        rawBytes[b] = static_cast<uint8>((b * 37u + 13u) & 0xFFu);
    }

    NkVector<NkRefFileImage> imgs;
    for (int i = 0; i < n; ++i) {
        board.AddItem({static_cast<float32>(i * 110), 0.0f}, 100, 80, NkString());
        imgs.PushBack({rawBytes.Data(), rawBytes.Size()});
    }

    NkRefView view;
    NkVector<uint8> out;
    const int kRuns = 20;

    NkChrono cWrite;
    for (int r = 0; r < kRuns; ++r) {
        NkRefSerialize(out, board, imgs.Data(), view, true, true);
    }
    const float64 writeMs = cWrite.Elapsed().milliseconds / static_cast<float64>(kRuns);

    NkVector<NkRefLoadedItem> loadedItems;
    NkVector<NkRefStroke> loadedStrokes;
    NkRefView outView;
    bool outDark = true;
    bool outGrid = true;

    NkChrono cRead;
    for (int r = 0; r < kRuns; ++r) {
        NkRefDeserialize(out.Data(), out.Size(), loadedItems, loadedStrokes, outView, outDark, outGrid);
    }
    const float64 readMs = cRead.Elapsed().milliseconds / static_cast<float64>(kRuns);

    std::printf("images : %d, octets : %zu, ecrire : %.3f ms, relire : %.3f ms\n",
                n, static_cast<std::size_t>(out.Size()), writeMs, readMs);
    return 0;
}
