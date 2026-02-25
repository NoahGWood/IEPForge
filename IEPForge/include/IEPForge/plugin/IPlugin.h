#pragma once
#include <IEPForge/Walker.h>

namespace iep {

    struct IPlugin {
        virtual ~IPlugin() = default;

        // Called for every element visit
        virtual void OnElement(const WalkContext& ctx,
                               const ElementVisit& ev) = 0;

        // Optional lifecycle hooks
        virtual void BeginDocument() {}
        virtual void EndDocument() {}
    };

} // namespace iep