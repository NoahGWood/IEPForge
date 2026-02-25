#pragma once
#include <IEPForge/plugin/IPlugin.h>

#include <vector>

namespace iep {

    struct CommentedElement {
        nxsd::QName name;
        CommentBlock comments;
        std::vector<nxsd::QName> ancestry;
    };

    class CommentCapturePlugin : public IPlugin {
      public:
        void OnElement(const WalkContext& ctx,
                       const ElementVisit& ev) override {
            if (ev.comments.lines.empty())
                return;

            CommentedElement ce;
            ce.name = ev.name;
            ce.comments = ev.comments;
            ce.ancestry = ctx.element_stack;

            m_Elements.push_back(std::move(ce));
        }

        const std::vector<CommentedElement>& Results() const {
            return m_Elements;
        }

      private:
        std::vector<CommentedElement> m_Elements;
    };

} // namespace iep