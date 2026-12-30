#include "NkRef/NkRefFile.h"

#include <cmath>
#include <cstdio>
#include <cstring>

using namespace nkref;

namespace {

	int gNum = 0;
	int gEchecs = 0;

	bool Proche(float32 a, float32 b, float32 tol = 1e-4f) {
		return std::fabs(a - b) <= tol;
	}

	bool ProcheVec(const NkVec2f &a, const NkVec2f &b, float32 tol = 1e-4f) {
		return Proche(a.x, b.x, tol) && Proche(a.y, b.y, tol);
	}

	void Verifier(const char *nom, bool cond) {
		++gNum;
		if (cond) {
			std::printf("%d. %s : OK\n", gNum, nom);
		} else {
			std::printf("%d. %s : ECHEC\n", gNum, nom);
			++gEchecs;
		}
	}

	struct AABB {
			float32 minX, maxX, minY, maxY;
	};

	AABB CalculerAABB(const NkRefItem &it) {
		NkVec2f c[4];
		NkRefBoard::Corners(it, c);
		AABB b{c[0].x, c[0].x, c[0].y, c[0].y};
		for (int i = 1; i < 4; ++i) {
			if (c[i].x < b.minX) b.minX = c[i].x;
			if (c[i].x > b.maxX) b.maxX = c[i].x;
			if (c[i].y < b.minY) b.minY = c[i].y;
			if (c[i].y > b.maxY) b.maxY = c[i].y;
		}
		return b;
	}

} // namespace

int main() {
	// === NkRefView ===
	{
		NkRefView v;
		v.center = {120.5f, -45.25f};
		v.zoom = 2.5f;
		const NkVec2f vp{1280.0f, 720.0f};
		const NkVec2f px{315.0f, 540.0f};
		const NkVec2f w = v.PixelToWorld(px, vp);
		const NkVec2f back = v.WorldToPixel(w, vp);
		Verifier("NkRefView aller-retour PixelToWorld puis WorldToPixel", ProcheVec(px, back, 1e-3f));
	}

	{
		NkRefView v;
		v.center = {-33.0f, 77.0f};
		v.zoom = 3.2f;
		const NkVec2f vp{1000.0f, 600.0f};
		const NkVec2f p = v.WorldToPixel(v.center, vp);
		Verifier("NkRefView WorldToPixel du centre tombe au milieu du viewport",
				 ProcheVec(p, {500.0f, 300.0f}, 1e-4f));
	}

	{
		NkRefView v;
		v.center = {10.0f, 20.0f};
		v.zoom = 4.0f;
		v.PanByPixels(40.0f, -20.0f);
		Verifier("NkRefView PanByPixels deplace le centre en sens inverse divise par zoom",
				 ProcheVec(v.center, {0.0f, 25.0f}, 1e-4f));
	}

	{
		NkRefView v;
		v.center = {15.0f, -25.0f};
		v.zoom = 1.5f;
		const NkVec2f vp{800.0f, 600.0f};
		const NkVec2f curseur{620.0f, 140.0f};
		const NkVec2f avant = v.PixelToWorld(curseur, vp);
		v.ZoomAtPixel(2.4f, curseur, vp);
		const NkVec2f apres = v.PixelToWorld(curseur, vp);
		Verifier("NkRefView ZoomAtPixel immobilise le point monde sous le curseur",
				 ProcheVec(avant, apres, 1e-3f));
	}

	{
		NkRefView v;
		const NkVec2f vp{800.0f, 600.0f};
		v.ZoomAtPixel(1e-6f, {400.0f, 300.0f}, vp);
		Verifier("NkRefView ZoomAtPixel borne le zoom inferieur a kZoomMin",
				 Proche(v.zoom, NkRefView::kZoomMin, 1e-6f));
	}

	{
		NkRefView v;
		v.center = {500.0f, -300.0f};
		v.zoom = 5.0f;
		v.Reset();
		Verifier("NkRefView Reset remet center a (0,0) et zoom a 1",
				 ProcheVec(v.center, {0.0f, 0.0f}, 1e-6f) && Proche(v.zoom, 1.0f, 1e-6f));
	}

	{
		NkRefView v;
		v.zoom = 0.25f;
		const float32 s = v.GridSpacing(20.0f);
		const float32 ratio = std::log2(s);
		const bool estPuissance2 = Proche(ratio, std::round(ratio), 1e-5f);
		Verifier("NkRefView GridSpacing retourne une puissance de 2 atteignant minPixels",
				 estPuissance2 && (s * v.zoom >= 20.0f - 1e-4f));
	}

	{
		NkRefView v;
		v.zoom = 8.0f;
		const float32 s = v.GridSpacing(16.0f);
		Verifier("NkRefView GridSpacing est minimal (moitie sous minPixels)",
				 (s * v.zoom >= 16.0f - 1e-4f) && (s * 0.5f * v.zoom < 16.0f + 1e-4f) && Proche(s, 2.0f, 1e-5f));
	}

	{
		NkRefView v;
		v.center = {40.0f, -12.0f};
		v.zoom = 2.0f;
		const NkVec2f vp{1024.0f, 768.0f};
		const NkVec2f px{200.0f, 500.0f};
		const NkVec2f centreInit = v.center;
		v.ZoomAtPixel(2.5f, px, vp);
		v.ZoomAtPixel(0.4f, px, vp);
		Verifier("NkRefView ZoomAtPixel aller-retour restaure zoom et centre",
				 Proche(v.zoom, 2.0f, 1e-4f) && ProcheVec(v.center, centreInit, 1e-3f));
	}

	// === NkRefBoard ===
	{
		NkRefBoard b;
		const uint32 id1 = b.AddItem({10.0f, 20.0f}, 200, 100, NkString("a.png"));
		const uint32 id2 = b.AddItem({30.0f, 40.0f}, 50, 80, NkString("b.png"));
		const bool ok = (b.items.Size() == 2) && (id2 > id1) &&
						ProcheVec(b.items[0].pos, {10.0f, 20.0f}) &&
						(b.items[0].texW == 200) && (b.items[0].texH == 100) &&
						(b.items[1].sourcePath == NkString("b.png"));
		Verifier("NkRefBoard AddItem attribue des identifiants croissants et conserve les champs", ok);
	}

	{
		NkRefItem it;
		it.texW = 120;
		it.texH = 80;
		it.scale = 1.5f;
		const NkVec2f h = NkRefBoard::HalfSize(it);
		Verifier("NkRefBoard HalfSize applique l'echelle uniforme aux dimensions",
				 ProcheVec(h, {90.0f, 60.0f}, 1e-4f));
	}

	{
		NkRefItem it;
		it.pos = {10.0f, 20.0f};
		it.rotationDeg = 90.0f;
		const NkVec2f loc = NkRefBoard::WorldToLocal(it, {10.0f, 30.0f});
		Verifier("NkRefBoard WorldToLocal inverse une rotation de 90 degres",
				 ProcheVec(loc, {10.0f, 0.0f}, 1e-3f));
	}

	{
		NkRefItem it;
		it.pos = {0.0f, 0.0f};
		it.texW = 100;
		it.texH = 20;
		it.rotationDeg = 45.0f;
		const bool dedans = NkRefBoard::Contains(it, {30.0f, 30.0f});
		const bool dehors = !NkRefBoard::Contains(it, {30.0f, -30.0f});
		Verifier("NkRefBoard Contains distingue interieur et exterieur sur un item tourne de 45 degres",
				 dedans && dehors);
	}

	{
		NkRefItem it;
		it.pos = {50.0f, -20.0f};
		it.texW = 80;
		it.texH = 40;
		it.scale = 2.0f;
		it.rotationDeg = 30.0f;
		NkVec2f c[4];
		NkRefBoard::Corners(it, c);
		const NkVec2f attenduLocal[4] = {{-80.0f, -40.0f}, {80.0f, -40.0f}, {80.0f, 40.0f}, {-80.0f, 40.0f}};
		bool ok = true;
		for (int i = 0; i < 4; ++i) {
			const NkVec2f loc = NkRefBoard::WorldToLocal(it, c[i]);
			if (!ProcheVec(loc, attenduLocal[i], 1e-3f)) ok = false;
		}
		Verifier("NkRefBoard Corners est coherent avec WorldToLocal dans l'ordre HG/HD/BD/BG", ok);
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 100, 100, NkString("fond"));
		b.AddItem({20.0f, 0.0f}, 100, 100, NkString("dessus"));
		const int32 hitChevauche = b.HitTest({10.0f, 0.0f});
		const int32 hitFondSeul = b.HitTest({-40.0f, 0.0f});
		const int32 hitVide = b.HitTest({500.0f, 500.0f});
		Verifier("NkRefBoard HitTest renvoie l'item le plus haut puis -1 hors zone",
				 (hitChevauche == 1) && (hitFondSeul == 0) && (hitVide == -1));
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 20, 20, NkString("0"));
		b.AddItem({50.0f, 0.0f}, 20, 20, NkString("1"));
		b.Select(0, false);
		b.Select(1, false);
		Verifier("NkRefBoard Select non additif remplace la selection et met a jour active",
				 !b.items[0].selected && b.items[1].selected && (b.active == 1));
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 20, 20, NkString("0"));
		b.AddItem({50.0f, 0.0f}, 20, 20, NkString("1"));
		b.Select(0, false);
		b.Select(1, true);
		Verifier("NkRefBoard Select additif conserve la selection precedente et deplace active",
				 b.items[0].selected && b.items[1].selected && (b.active == 1));
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 20, 20, NkString("0"));
		b.Select(0, false);
		const bool avant = b.HasSelection();
		b.ClearSelection();
		Verifier("NkRefBoard ClearSelection efface la selection et remet active a -1",
				 avant && !b.HasSelection() && (b.active == -1));
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 40, 40, NkString("in"));
		b.AddItem({200.0f, 200.0f}, 40, 40, NkString("out"));
		b.SelectInRect({30.0f, 30.0f}, {-10.0f, -10.0f}, false);
		Verifier("NkRefBoard SelectInRect gere les coins inverses et le critere d'intersection",
				 b.items[0].selected && !b.items[1].selected && (b.active == 0));
	}

	{
		NkRefBoard b;
		b.AddItem({10.0f, 10.0f}, 20, 20, NkString("sel"));
		b.AddItem({100.0f, 100.0f}, 20, 20, NkString("fixe"));
		b.Select(0, false);
		b.MoveSelected({-5.0f, 12.5f});
		Verifier("NkRefBoard MoveSelected ne deplace que les items selectionnes",
				 ProcheVec(b.items[0].pos, {5.0f, 22.5f}) && ProcheVec(b.items[1].pos, {100.0f, 100.0f}));
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 60, 40, NkString("sel"));
		b.AddItem({100.0f, 0.0f}, 60, 40, NkString("fixe"));
		b.Select(0, false);
		b.MirrorSelected(true);
		b.MirrorSelected(false);
		const bool ok = b.items[0].mirrorX && b.items[0].mirrorY &&
						!b.items[1].mirrorX && !b.items[1].mirrorY &&
						NkRefBoard::Contains(b.items[0], {25.0f, 15.0f});
		Verifier("NkRefBoard MirrorSelected bascule X/Y sans alterer Contains", ok);
	}

	{
		NkRefBoard b;
		const uint32 id0 = b.AddItem({0.0f, 0.0f}, 20, 20, NkString("0"));
		const uint32 id1 = b.AddItem({0.0f, 0.0f}, 20, 20, NkString("1"));
		b.Select(0, false);
		const int32 refusBas = b.RaiseActive(false);
		const int32 monte = b.RaiseActive(true);
		const int32 refusHaut = b.RaiseActive(true);
		const bool ok = (refusBas == -1) && (monte == 1) && (refusHaut == -1) &&
						(b.active == 1) && (b.items[1].id == id0) && (b.items[0].id == id1);
		Verifier("NkRefBoard RaiseActive echange l'item actif et refuse les depassements", ok);
	}

	{
		NkRefBoard b;
		b.AddItem({100.0f, 50.0f}, 80, 60, NkString("0"));
		b.AddItem({105.0f, 55.0f}, 100, 120, NkString("1"));
		b.AddItem({95.0f, 45.0f}, 60, 40, NkString("2"));
		b.AddItem({100.0f, 50.0f}, 90, 90, NkString("3"));
		NkVec2f centreAvant{0.0f, 0.0f};
		for (usize i = 0; i < b.items.Size(); ++i) {
			centreAvant.x += b.items[i].pos.x;
			centreAvant.y += b.items[i].pos.y;
		}
		centreAvant.x /= 4.0f;
		centreAvant.y /= 4.0f;

		b.Pack(10.0f);

		AABB boxes[4];
		float32 gMinX = 1e9f, gMaxX = -1e9f, gMinY = 1e9f, gMaxY = -1e9f;
		for (int i = 0; i < 4; ++i) {
			boxes[i] = CalculerAABB(b.items[(usize)i]);
			if (boxes[i].minX < gMinX) gMinX = boxes[i].minX;
			if (boxes[i].maxX > gMaxX) gMaxX = boxes[i].maxX;
			if (boxes[i].minY < gMinY) gMinY = boxes[i].minY;
			if (boxes[i].maxY > gMaxY) gMaxY = boxes[i].maxY;
		}
		bool aucunChevauchement = true;
		for (int i = 0; i < 4; ++i) {
			for (int j = i + 1; j < 4; ++j) {
				const bool chevX = boxes[i].minX < boxes[j].maxX - 1e-3f && boxes[i].maxX > boxes[j].minX + 1e-3f;
				const bool chevY = boxes[i].minY < boxes[j].maxY - 1e-3f && boxes[i].maxY > boxes[j].minY + 1e-3f;
				if (chevX && chevY) aucunChevauchement = false;
			}
		}
		const NkVec2f centreBloc{(gMinX + gMaxX) * 0.5f, (gMinY + gMaxY) * 0.5f};
		Verifier("NkRefBoard Pack elimine les chevauchements et recentre le bloc sur le centroide",
				 aucunChevauchement && ProcheVec(centreBloc, centreAvant, 1e-2f));
	}

	{
		NkRefBoard b;
		b.BeginStroke(10, 20, 30, 4.5f, {0.0f, 0.0f});
		b.AppendStrokePoint({10.0f, 0.0f}, 2.0f);
		b.AppendStrokePoint({20.0f, 15.0f}, 2.0f);
		const bool ok = (b.strokes.Size() == 1) && (b.strokes[0].r == 10) && (b.strokes[0].g == 20) &&
						(b.strokes[0].b == 30) && Proche(b.strokes[0].widthWorld, 4.5f) &&
						(b.strokes[0].points.Size() == 3) && ProcheVec(b.strokes[0].points[2], {20.0f, 15.0f});
		Verifier("NkRefBoard BeginStroke et AppendStrokePoint construisent une polyligne", ok);
	}

	{
		NkRefBoard b;
		b.BeginStroke(255, 0, 0, 2.0f, {0.0f, 0.0f});
		b.BeginStroke(0, 255, 0, 2.0f, {5.0f, 5.0f});
		b.BeginStroke(0, 0, 255, 2.0f, {9.0f, 9.0f});
		b.UndoStroke();
		const bool apresUndo = (b.strokes.Size() == 2) && (b.strokes[1].g == 255);
		b.ClearStrokes();
		Verifier("NkRefBoard UndoStroke depile le dernier trait et ClearStrokes vide tout",
				 apresUndo && b.strokes.Empty());
	}

	// === NkRefFile ===
	{
		NkRefBoard b;
		b.AddItem({12.5f, -8.25f}, 320, 240, NkString("img1.png"));
		b.items[0].scale = 0.75f;
		b.items[0].rotationDeg = 15.0f;
		b.items[0].opacity = 0.8f;
		b.items[0].mirrorX = true;
		b.BeginStroke(100, 150, 200, 3.5f, {1.0f, 2.0f});
		b.AppendStrokePoint({10.0f, 20.0f}, 1.0f);

		const uint8 raw1[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A};
		NkRefFileImage imgs[1] = {{raw1, sizeof(raw1)}};
		NkRefView v;
		v.center = {7.0f, -3.0f};
		v.zoom = 1.75f;

		nkentseu::NkVector<uint8> buf1, buf2;
		NkRefSerialize(buf1, b, imgs, v, true, true);
		NkRefSerialize(buf2, b, imgs, v, true, true);

		bool identiques = (buf1.Size() == buf2.Size()) && (buf1.Size() > 0);
		for (usize i = 0; identiques && i < buf1.Size(); ++i) {
			if (buf1[i] != buf2[i]) identiques = false;
		}
		Verifier("NkRefSerialize deterministe : deux ecritures donnent des octets identiques", identiques);
	}

	{
		NkRefBoard b;
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, nullptr, v, false, true);
		const bool ok = (buf.Size() >= 8) &&
						(buf[0] == 'N') && (buf[1] == 'K') && (buf[2] == 'R') && (buf[3] == 'F') &&
						(buf[4] == 1) && (buf[5] == 0) && (buf[6] == 0) && (buf[7] == 0);
		Verifier("NkRefSerialize ecrit le nombre magique NKRF et la version 1 en little-endian", ok);
	}

	{
		NkRefBoard b;
		NkRefView v;
		v.center = {-123.5f, 456.25f};
		v.zoom = 3.5f;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, nullptr, v, true, true);

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = false;
		bool outGrid = false;
		const bool ok = NkRefDeserialize(buf.Data(), buf.Size(), outItems, outStrokes, outView, outDark, outGrid) &&
						ProcheVec(outView.center, v.center, 1e-4f) && Proche(outView.zoom, v.zoom, 1e-4f) &&
						outDark && outGrid;
		Verifier("NkRefFile aller-retour conserve la vue et le theme sombre", ok);
	}

	{
		NkRefBoard b;
		b.AddItem({42.0f, -17.5f}, 640, 480, NkString("photo.jpg"));
		b.items[0].scale = 1.25f;
		b.items[0].rotationDeg = -22.5f;
		b.items[0].opacity = 0.65f;
		b.items[0].mirrorX = true;
		b.items[0].mirrorY = false;

		b.AddItem({-10.0f, 88.0f}, 128, 256, NkString("clip.png"));
		b.items[1].mirrorX = false;
		b.items[1].mirrorY = true;

		const uint8 rawA[] = {1, 2, 3, 4, 5};
		const uint8 rawB[] = {9, 8, 7};
		NkRefFileImage imgs[2] = {{rawA, sizeof(rawA)}, {rawB, sizeof(rawB)}};
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, imgs, v, false, true);

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = true;
		bool outGrid = false;
		bool ok = NkRefDeserialize(buf.Data(), buf.Size(), outItems, outStrokes, outView, outDark, outGrid);
		ok = ok && (outItems.Size() == 2) && !outDark;
		if (ok) {
			const NkRefItem &it0 = outItems[0].item;
			const NkRefItem &it1 = outItems[1].item;
			ok = ok && ProcheVec(it0.pos, {42.0f, -17.5f}) && Proche(it0.scale, 1.25f) &&
				 Proche(it0.rotationDeg, -22.5f) && Proche(it0.opacity, 0.65f) &&
				 it0.mirrorX && !it0.mirrorY && (it0.texW == 640) && (it0.texH == 480) &&
				 (outItems[0].src.Size() == sizeof(rawA)) &&
				 (std::memcmp(outItems[0].src.Data(), rawA, sizeof(rawA)) == 0);
			ok = ok && ProcheVec(it1.pos, {-10.0f, 88.0f}) && !it1.mirrorX && it1.mirrorY &&
				 (it1.texW == 128) && (it1.texH == 256) &&
				 (outItems[1].src.Size() == sizeof(rawB)) &&
				 (std::memcmp(outItems[1].src.Data(), rawB, sizeof(rawB)) == 0);
		}
		Verifier("NkRefFile aller-retour conserve les items, miroirs et octets d'image embarques", ok);
	}

	{
		NkRefBoard b;
		b.BeginStroke(12, 34, 56, 7.25f, {-5.0f, 6.0f});
		b.strokes[0].a = 200;
		b.AppendStrokePoint({15.0f, -25.0f}, 1.0f);
		b.AppendStrokePoint({35.0f, 45.0f}, 1.0f);
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, nullptr, v, true, true);

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = false;
		bool outGrid = false;
		bool ok = NkRefDeserialize(buf.Data(), buf.Size(), outItems, outStrokes, outView, outDark, outGrid);
		ok = ok && (outStrokes.Size() == 1);
		if (ok) {
			const NkRefStroke &st = outStrokes[0];
			ok = (st.r == 12) && (st.g == 34) && (st.b == 56) && (st.a == 200) &&
				 Proche(st.widthWorld, 7.25f) && (st.points.Size() == 3) &&
				 ProcheVec(st.points[0], {-5.0f, 6.0f}) && ProcheVec(st.points[2], {35.0f, 45.0f});
		}
		Verifier("NkRefFile aller-retour conserve les traits de crayon et leurs points", ok);
	}

	{
		NkRefBoard b;
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, nullptr, v, true, true);

		nkentseu::NkVector<uint8> badMagic = buf;
		badMagic[3] = 'X';
		nkentseu::NkVector<uint8> badVersion = buf;
		badVersion[4] = 2;

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = false;
		bool outGrid = false;
		const bool rejMagic = !NkRefDeserialize(badMagic.Data(), badMagic.Size(), outItems, outStrokes, outView, outDark, outGrid);
		const bool rejVer = !NkRefDeserialize(badVersion.Data(), badVersion.Size(), outItems, outStrokes, outView, outDark, outGrid);
		Verifier("NkRefDeserialize rejette un mauvais nombre magique et une mauvaise version", rejMagic && rejVer);
	}

	{
		NkRefBoard b;
		b.AddItem({0.0f, 0.0f}, 10, 10, NkString("x"));
		const uint8 raw[] = {10, 20, 30, 40, 50, 60};
		NkRefFileImage imgs[1] = {{raw, sizeof(raw)}};
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, imgs, v, false, true);

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = false;
		bool outGrid = false;
		const bool rejEntete = !NkRefDeserialize(buf.Data(), 6, outItems, outStrokes, outView, outDark, outGrid);
		const bool rejCorps = !NkRefDeserialize(buf.Data(), buf.Size() - 3, outItems, outStrokes, outView, outDark, outGrid);
		Verifier("NkRefDeserialize rejette un tampon tronque dans l'en-tete ou le corps", rejEntete && rejCorps);
	}

	// === Tests ajoutes apres les 10 sabotages ===
	{
		NkRefView v;
		const NkVec2f vp{800.0f, 600.0f};
		v.ZoomAtPixel(1000.0f, {400.0f, 300.0f}, vp);
		Verifier("NkRefView ZoomAtPixel borne le zoom superieur a kZoomMax",
				 Proche(v.zoom, NkRefView::kZoomMax, 1e-4f));
	}

	{
		NkRefView v;
		v.zoom = 32.0f;
		const float32 s = v.GridSpacing(16.0f);
		Verifier("NkRefView GridSpacing divise par 2 sous 1.0 a fort zoom",
				 Proche(s, 0.5f, 1e-5f) && (s * v.zoom >= 16.0f - 1e-4f) && (s * 0.5f * v.zoom < 16.0f - 1e-4f));
	}

	{
		NkRefBoard b;
		b.BeginStroke(247, 154, 40, 3.0f, {0.0f, 0.0f});
		b.AppendStrokePoint({0.5f, 0.5f}, 2.0f);
		b.AppendStrokePoint({1.0f, 0.0f}, 2.0f);
		b.AppendStrokePoint({3.0f, 0.0f}, 2.0f);
		Verifier("NkRefBoard AppendStrokePoint ignore les micro-mouvements sous minDist",
				 (b.strokes[0].points.Size() == 2) && ProcheVec(b.strokes[0].points[1], {3.0f, 0.0f}));
	}

	{
		NkRefBoard b;
		NkRefView v;
		nkentseu::NkVector<uint8> buf;
		NkRefSerialize(buf, b, nullptr, v, false, false);

		nkentseu::NkVector<NkRefLoadedItem> outItems;
		nkentseu::NkVector<NkRefStroke> outStrokes;
		NkRefView outView;
		bool outDark = true;
		bool outGrid = true;
		const bool ok = NkRefDeserialize(buf.Data(), buf.Size(), outItems, outStrokes, outView, outDark, outGrid) &&
						!outDark && !outGrid;
		Verifier("NkRefFile aller-retour conserve showGrid a faux (grille masquee)", ok);
	}

	{
		NkRefBoard b;
		const uint32 id0 = b.AddItem({0.0f, 0.0f}, 20, 20, NkString("0"));
		b.AddItem({30.0f, 0.0f}, 20, 20, NkString("1"));
		const uint32 id2 = b.AddItem({60.0f, 0.0f}, 20, 20, NkString("2"));
		b.AddItem({90.0f, 0.0f}, 20, 20, NkString("3"));
		b.Select(1, false);
		b.Select(3, true);
		nkentseu::NkVector<int32> removed;
		b.RemoveSelected(removed);
		const bool ok = (removed.Size() == 2) && (removed[0] == 1) && (removed[1] == 3) &&
						(b.items.Size() == 2) && (b.items[0].id == id0) && (b.items[1].id == id2) &&
						(b.active == -1);
		Verifier("NkRefBoard RemoveSelected retire les selectionnes, renvoie les indices croissants et reinitialise active", ok);
	}

	if (gEchecs == 0) {
		std::printf("TOUS LES TESTS PASSENT\n");
		return 0;
	}
	std::printf("ECHECS: %d\n", gEchecs);
	return 1;
}
