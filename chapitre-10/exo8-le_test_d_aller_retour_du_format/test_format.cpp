#include "NkRef/NkRefFile.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkref;

int main() {
    NkRefBoard board1;
    board1.AddItem({120.5f, -45.25f}, 100, 80, NkString("img1.png"));
    board1.items[0].scale = 1.5f;
    board1.items[0].rotationDeg = 30.0f;
    board1.items[0].opacity = 0.75f;
    board1.items[0].mirrorX = true;
    board1.items[0].mirrorY = false;

    board1.AddItem({-300.0f, 210.0f}, 200, 150, NkString("img2.jpg"));
    board1.items[1].scale = 0.8f;
    board1.items[1].rotationDeg = -15.0f;
    board1.items[1].opacity = 0.9f;
    board1.items[1].mirrorX = false;
    board1.items[1].mirrorY = true;

    board1.BeginStroke(247, 154, 40, 4.5f, {10.0f, 20.0f});
    board1.AppendStrokePoint({50.0f, 80.0f}, 1.0f);
    board1.AppendStrokePoint({90.0f, 60.0f}, 1.0f);

    const uint8 src1[8] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
    const uint8 src2[6] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10};
    const NkRefFileImage imgs1[2] = {
        {src1, sizeof(src1)},
        {src2, sizeof(src2)},
    };

    NkRefView view1;
    view1.center = {42.0f, -18.5f};
    view1.zoom = 2.25f;
    const bool dark1 = false;
    const bool grid1 = false;

    NkVector<uint8> bytes1;
    NkRefSerialize(bytes1, board1, imgs1, view1, dark1, grid1);

    NkVector<NkRefLoadedItem> loadedItems;
    NkVector<NkRefStroke> loadedStrokes;
    NkRefView view2;
    bool dark2 = true;
    bool grid2 = true;
    const bool relu = NkRefDeserialize(bytes1.Data(), bytes1.Size(),
                                       loadedItems, loadedStrokes, view2, dark2, grid2);

    bool identiques = false;
    if (relu) {
        NkRefBoard board2;
        NkVector<NkRefFileImage> imgs2;
        for (usize i = 0; i < loadedItems.Size(); ++i) {
            board2.items.PushBack(loadedItems[i].item);
            imgs2.PushBack({loadedItems[i].src.Data(), loadedItems[i].src.Size()});
        }
        for (usize s = 0; s < loadedStrokes.Size(); ++s) {
            board2.strokes.PushBack(loadedStrokes[s]);
        }

        NkVector<uint8> bytes2;
        NkRefSerialize(bytes2, board2, imgs2.Data(), view2, dark2, grid2);

        if (bytes1.Size() == bytes2.Size()) {
            identiques = true;
            for (usize i = 0; i < bytes1.Size(); ++i) {
                if (bytes1[i] != bytes2[i]) {
                    identiques = false;
                    break;
                }
            }
        }
    }

    std::printf("octets : %zu, relu : %s, identiques : %s\n",
                static_cast<std::size_t>(bytes1.Size()),
                relu ? "OUI" : "NON",
                identiques ? "OUI" : "NON");
    return (relu && identiques) ? 0 : 1;
}
