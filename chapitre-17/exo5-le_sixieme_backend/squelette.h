#pragma once

#include "NKCanvas/Renderer/Core/NkIRenderer2D.h"

namespace nkentseu {
	namespace renderer {

		class NkWebGPURenderer2D final : public NkIRenderer2D {
			public:
				NkWebGPURenderer2D() = default;
				~NkWebGPURenderer2D() override = default;

				using NkIRenderer2D::Draw;

				bool Initialize(NkIGraphicsContext *ctx) override {
					// Squelette WebGPU : verifier ctx, recuperer WGPUDevice et WGPUQueue, preparer pipelines et texture blanche.
					(void)ctx;
					return false;
				}

				void Shutdown() override {
					// Squelette WebGPU : liberer les pipelines, tampons, groupes de liaison et ressources WebGPU.
				}

				bool IsValid() const override {
					// Squelette WebGPU : indiquer si l'initialisation sur le contexte WebGPU a reussi.
					return false;
				}

				bool Begin() override {
					// Squelette WebGPU : ouvrir un encodeur de commandes et preparer une nouvelle image.
					return false;
				}

				void End() override {
					// Squelette WebGPU : vider les lots en attente, clore la passe de rendu et soumettre a la file.
				}

				bool IsInFrame() const override {
					// Squelette WebGPU : indiquer si une image est ouverte entre Begin et End.
					return false;
				}

				void Flush() override {
					// Squelette WebGPU : televerser sommets et indices accumules et soumettre les lots WebGPU.
				}

				void Clear(const NkColor2D &color = NkColor2D::Black) override {
					// Squelette WebGPU : enregistrer la couleur d'effacement pour la passe WGPURenderPassColorAttachment.
					(void)color;
				}

				void SetView(const NkView2D &view) override {
					// Squelette WebGPU : vider le lot courant puis mettre a jour la vue et la matrice de projection.
					(void)view;
				}

				NkView2D GetView() const override {
					// Squelette WebGPU : retourner la vue 2D courante.
					return NkView2D{};
				}

				NkView2D GetDefaultView() const override {
					// Squelette WebGPU : retourner la vue par defaut calquee sur la taille de la cible.
					return NkView2D{};
				}

				void SetViewport(const NkRect2i &viewport) override {
					// Squelette WebGPU : vider le lot courant puis appliquer wgpuRenderPassEncoderSetViewport.
					(void)viewport;
				}

				NkRect2i GetViewport() const override {
					// Squelette WebGPU : retourner la zone d'affichage active en pixels.
					return NkRect2i{};
				}

				void SetBlendMode(NkBlendMode mode) override {
					// Squelette WebGPU : selectionner le pipeline WebGPU correspondant au mode de melange.
					(void)mode;
				}

				NkBlendMode GetBlendMode() const override {
					// Squelette WebGPU : retourner le mode de melange courant.
					return NkBlendMode::NK_BlendMode_Alpha;
				}

				void Draw(const NkSprite &sprite) override {
					// Squelette WebGPU : transformer le quad du sprite et l'ajouter au lot de sommets.
					(void)sprite;
				}

				void Draw(const NkText &text) override {
					// Squelette WebGPU : emettre un quad par glyphe depuis l'atlas de police du texte.
					(void)text;
				}

				void DrawPoint(NkVec2f pos, const NkColor2D &color = NkColor2D::White, float32 size = 1.f) override {
					// Squelette WebGPU : emettre un carre plein centre sur pos avec la texture blanche.
					(void)pos;
					(void)color;
					(void)size;
				}

				void DrawLine(NkVec2f a, NkVec2f b, const NkColor2D &color = NkColor2D::White,
							  float32 thickness = 1.f) override {
					// Squelette WebGPU : emettre un quad oriente entre a et b d'epaisseur thickness.
					(void)a;
					(void)b;
					(void)color;
					(void)thickness;
				}

				void DrawRect(NkRect2f rect, const NkColor2D &color = NkColor2D::White, float32 outline = 0.f,
							  const NkColor2D &outlineColor = NkColor2D::Black) override {
					// Squelette WebGPU : emettre le rectangle plein puis son contour si outline est positif.
					(void)rect;
					(void)color;
					(void)outline;
					(void)outlineColor;
				}

				void DrawFilledRect(NkRect2f rect, const NkColor2D &color = NkColor2D::White) override {
					// Squelette WebGPU : emettre deux triangles couvrant rect.
					(void)rect;
					(void)color;
				}

				void DrawCircle(NkVec2f center, float32 radius, const NkColor2D &color = NkColor2D::White,
								uint32 segments = 32, float32 outline = 0.f,
								const NkColor2D &outlineColor = NkColor2D::Black) override {
					// Squelette WebGPU : emettre le disque en eventail puis une couronne si outline est positif.
					(void)center;
					(void)radius;
					(void)color;
					(void)segments;
					(void)outline;
					(void)outlineColor;
				}

				void DrawFilledCircle(NkVec2f center, float32 radius, const NkColor2D &color = NkColor2D::White,
									  uint32 segments = 32) override {
					// Squelette WebGPU : emettre un eventail de segments triangles autour de center.
					(void)center;
					(void)radius;
					(void)color;
					(void)segments;
				}

				void DrawTriangle(NkVec2f a, NkVec2f b, NkVec2f c, const NkColor2D &color = NkColor2D::White,
								  float32 outline = 0.f, const NkColor2D &outlineColor = NkColor2D::Black) override {
					// Squelette WebGPU : emettre le triangle plein puis ses trois cotes si outline est positif.
					(void)a;
					(void)b;
					(void)c;
					(void)color;
					(void)outline;
					(void)outlineColor;
				}

				void DrawFilledTriangle(NkVec2f a, NkVec2f b, NkVec2f c,
										const NkColor2D &color = NkColor2D::White) override {
					// Squelette WebGPU : emettre un triangle plein sur les sommets a, b et c.
					(void)a;
					(void)b;
					(void)c;
					(void)color;
				}

				void DrawVertices(const NkVertex2D *vertices, uint32 vertexCount, const uint32 *indices,
								  uint32 indexCount, const NkTexture *texture = nullptr) override {
					// Squelette WebGPU : copier les sommets et indices dans le lot courant avec la texture donnee.
					(void)vertices;
					(void)vertexCount;
					(void)indices;
					(void)indexCount;
					(void)texture;
				}

				NkRenderStats2D GetStats() const override {
					// Squelette WebGPU : retourner les compteurs de lots, sommets et vidages de la trame.
					return NkRenderStats2D{};
				}

				void ResetStats() override {
					// Squelette WebGPU : remettre les compteurs de dessin a zero.
				}

				NkVec2f MapPixelToCoords(NkVec2i pixel) const override {
					// Squelette WebGPU : convertir les coordonnees pixel en coordonnees monde via la vue courante.
					(void)pixel;
					return NkVec2f{0.f, 0.f};
				}

				NkVec2i MapCoordsToPixel(NkVec2f point) const override {
					// Squelette WebGPU : convertir un point monde en pixel cible via la vue et le viewport courants.
					(void)point;
					return NkVec2i{0, 0};
				}
		};

	} // namespace renderer
} // namespace nkentseu
