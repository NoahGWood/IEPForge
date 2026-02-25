#pragma once
#include <IEPForge/Walker.h>
#include <IEPForge/plugin/IPlugin.h>

#include <memory>
#include <vector>

namespace iep {

    class PluginRunner {
      public:
        explicit PluginRunner(Walker& walker)
            : m_Walker(walker) {}

        void Add(std::shared_ptr<IPlugin> plugin) {
            m_Plugins.push_back(std::move(plugin));
        }

        void RunFile(const std::filesystem::path& xmlPath) {
            for (auto& p : m_Plugins)
                p->BeginDocument();

            m_Walker.WalkFile(xmlPath,
                [&](const WalkContext& ctx, const ElementVisit& ev) {
                    for (auto& p : m_Plugins)
                        p->OnElement(ctx, ev);
                });

            for (auto& p : m_Plugins)
                p->EndDocument();
        }

      private:
        Walker& m_Walker;
        std::vector<std::shared_ptr<IPlugin>> m_Plugins;
    };

} // namespace iep