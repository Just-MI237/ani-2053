#include "NKGraph/NkGraphDocument.h"

#include <cstdio>
#include <cstring>

using namespace nkentseu;
using namespace nkentseu::graph;

static float32 LireDefautOuZero(const NkNodeGraph &g, NkNodeId nodeId, const char *socketName) {
    const NkGraphValue *v = g.SocketDefault(nodeId, socketName, NkSocketDir::NK_SocketDir_Input);
    if (v && v->IsSet() && v->numbers.Size() > 0) {
        return v->numbers[0];
    }
    return 0.0f;
}

static float32 EvaluerPlan(const NkGraphDocument &doc, const NkEvalPlan &plan) {
    const uint32 nbEtapes = plan.Size();
    NkVector<float32> sorties;
    for (uint32 i = 0; i < nbEtapes; ++i) {
        sorties.PushBack(0.0f);
    }

    float32 valeurAffichee = 0.0f;

    for (uint32 i = 0; i < nbEtapes; ++i) {
        const NkEvalStep &etape = plan.steps[i];
        const NkNodeGraph &g = doc.GraphAt(etape.graph);
        const NkNode *noeud = g.Find(etape.node);
        if (!noeud) {
            continue;
        }

        auto lireEntree = [&](const char *nomSocket) -> float32 {
            const int32 idx = noeud->FindSocket(nomSocket, NkSocketDir::NK_SocketDir_Input);
            if (idx < 0) {
                return 0.0f;
            }
            for (uint32 k = 0; k < (uint32)etape.inputs.Size(); ++k) {
                if (etape.inputs[k].dstSocket == idx) {
                    if (etape.inputs[k].srcStep != NK_EVAL_NO_SOURCE &&
                        etape.inputs[k].srcStep < nbEtapes) {
                        return sorties[etape.inputs[k].srcStep];
                    }
                    return LireDefautOuZero(g, noeud->id, nomSocket);
                }
            }
            return LireDefautOuZero(g, noeud->id, nomSocket);
        };

        if (std::strcmp(noeud->type.CStr(), "addition") == 0) {
            const float32 a = lireEntree("A");
            const float32 b = lireEntree("B");
            sorties[i] = a + b;
        } else if (std::strcmp(noeud->type.CStr(), "afficher") == 0) {
            valeurAffichee = lireEntree("texte");
            sorties[i] = valeurAffichee;
        }
    }

    return valeurAffichee;
}

int main() {
    NkGraphDocument doc;
    const uint32 racine = doc.AddGraph("racine");
    doc.SetRoot(racine);

    NkNodeGraph &g = doc.GraphAt(racine);
    const NkTypeId tReel = g.RegisterType("reel");
    const NkTypeId tTexte = g.RegisterType("texte");

    const NkNodeId nEvt = g.AddNode("evenement", "evenement");
    g.AddSocket(nEvt, "apres", tReel, NkSocketDir::NK_SocketDir_Output,
                NkSocketFamily::NK_SocketFamily_Exec);

    const NkNodeId nAdd = g.AddNode("addition", "addition");
    g.AddSocket(nAdd, "A", tReel, NkSocketDir::NK_SocketDir_Input);
    g.AddSocket(nAdd, "B", tReel, NkSocketDir::NK_SocketDir_Input);
    g.AddSocket(nAdd, "resultat", tReel, NkSocketDir::NK_SocketDir_Output);
    g.SetSocketDefault(nAdd, "A", NkSocketDir::NK_SocketDir_Input, NkValueReal(tReel, 2.0f));
    g.SetSocketDefault(nAdd, "B", NkSocketDir::NK_SocketDir_Input, NkValueReal(tReel, 3.0f));

    const NkNodeId nAff = g.AddNode("afficher", "afficher");
    g.AddSocket(nAff, "avant", tReel, NkSocketDir::NK_SocketDir_Input,
                NkSocketFamily::NK_SocketFamily_Exec);
    g.AddSocket(nAff, "texte", tTexte, NkSocketDir::NK_SocketDir_Input);

    const NkLinkError errExec = g.Connect(nEvt, "apres", nAff, "avant");
    const NkLinkError errData = g.Connect(nAdd, "resultat", nAff, "texte");

    NkEvalPlan plan;
    const NkPlanError errPlan = doc.BuildPlan(plan);

    const float32 parLeGraphe = EvaluerPlan(doc, plan);
    const float32 noeudSeul =
        LireDefautOuZero(g, nAdd, "A") + LireDefautOuZero(g, nAdd, "B");

    std::printf("par le graphe : %g\n", (double)parLeGraphe);
    std::printf("le noeud seul : %g\n", (double)noeudSeul);
    std::printf("Connect(apres -> avant) : %s\n", NkLinkErrorName(errExec));
    std::printf("Connect(resultat -> texte) : %s\n", NkLinkErrorName(errData));
    std::printf("BuildPlan : %s (%u etapes)\n", NkPlanErrorName(errPlan), plan.Size());

    g.AllowConversion(tReel, tTexte);
    const NkLinkError errDataCorrige = g.Connect(nAdd, "resultat", nAff, "texte");
    NkEvalPlan planCorrige;
    const NkPlanError errPlanCorrige = doc.BuildPlan(planCorrige);
    const float32 apresCorrection = EvaluerPlan(doc, planCorrige);

    std::printf("Connect(resultat -> texte) apres AllowConversion : %s\n",
                NkLinkErrorName(errDataCorrige));
    std::printf("BuildPlan apres correction : %s (%u etapes)\n",
                NkPlanErrorName(errPlanCorrige), planCorrige.Size());
    std::printf("apres correction : %g\n", (double)apresCorrection);

    return 0;
}
