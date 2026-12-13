#pragma once

#include "NKContainers/String/NkString.h"
#include "NKCore/NkTypes.h"

namespace nkref {

    using nkentseu::NkString;
    using nkentseu::float32;

    class NkRefAutosaveModif {
        public:
            explicit NkRefAutosaveModif(float32 intervalSec = 60.0f) noexcept
                : mInterval(intervalSec > 0.0f ? intervalSec : 60.0f) {}

            void Touch() noexcept {
                mDirty = true;
                mElapsed = 0.0f;
            }

            bool Tick(float32 dt) noexcept {
                if (dt > 0.0f) {
                    mElapsed += dt;
                }
                return mDirty && mElapsed >= mInterval;
            }

            void Saved() noexcept {
                mDirty = false;
                mElapsed = 0.0f;
            }

            static NkString BackupPath(const NkString &docPath) {
                if (docPath.Empty()) {
                    return NkString("planche-sans-nom.nkref.auto");
                }
                NkString out(docPath);
                out.Append(".auto");
                return out;
            }

        private:
            float32 mInterval = 60.0f;
            float32 mElapsed = 0.0f;
            bool mDirty = false;
    };

} // namespace nkref
