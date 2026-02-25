#include <NTest.h>
#include <IEPForge/IEPForge.h>
#include <IEPForgeTestUtils.h>

TEST(IEPPlugin_CommentCapture) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    PluginRunner runner(walker);
    auto plugin = std::make_shared<CommentCapturePlugin>();
    runner.Add(plugin);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    runner.RunFile(xml);

    const auto& results = plugin->Results();
    ASSERT_FALSE(results.empty());

    bool found = false;
    for (const auto& r : results) {
        if (r.name.local == "PersonSSNIdentification") {
            found = true;
            ASSERT_FALSE(r.comments.lines.empty());
        }
    }

    ASSERT_TRUE(found);
}