#include <NTest.h>
#include "IEPForgeTestUtils.h"

TEST(IEPWalker_BasicTraversal) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    std::vector<std::string> visited;

    walker.WalkFile(xml,
        [&](const WalkContext&, const ElementVisit& ev) {
            visited.push_back(ev.name.local);
        });

    ASSERT_EQ(visited.size(), 4);
    ASSERT_EQ(visited[0], "root");
    ASSERT_EQ(visited[1], "Person");
    ASSERT_EQ(visited[2], "PersonSSNIdentification");
    ASSERT_EQ(visited[3], "IdentificationID");
}

TEST(IEPWalker_CommentAttachment) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    bool found = false;

    walker.WalkFile(xml,
        [&](const WalkContext&, const ElementVisit& ev) {
            if (ev.name.local == "PersonSSNIdentification") {
                ASSERT_FALSE(ev.comments.lines.empty());
                ASSERT_TRUE(
                    ev.comments.lines[0].find("2.016") != std::string::npos
                );
                found = true;
            }
        });

    ASSERT_TRUE(found);
}

TEST(IEPWalker_ContextStack) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    walker.WalkFile(xml,
        [&](const WalkContext& ctx, const ElementVisit& ev) {
            if (ev.name.local == "IdentificationID") {
                ASSERT_EQ(ctx.element_stack.size(), 4);
                ASSERT_EQ(ctx.element_stack[0].local, "root");
                ASSERT_EQ(ctx.element_stack[1].local, "Person");
                ASSERT_EQ(ctx.element_stack[2].local, "PersonSSNIdentification");
                ASSERT_EQ(ctx.element_stack[3].local, "IdentificationID");
            }
        });
}

TEST(IEPWalker_QNameResolution) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    walker.WalkFile(xml,
        [&](const WalkContext&, const ElementVisit& ev) {
            if (ev.name.local == "Person") {
                ASSERT_EQ(ev.name.ns, "http://example.org/nc");
            }
        });
}

TEST(IEPWalker_CommentIsolation) {
    SchemaRegistry schema = LoadEmptySchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    walker.WalkFile(xml,
        [&](const WalkContext&, const ElementVisit& ev) {
            if (ev.name.local == "IdentificationID") {
                ASSERT_TRUE(ev.comments.lines.empty());
            }
        });
}

TEST(IEPWalker_SchemaExposed) {
    SchemaRegistry schema = LoadTestSchema();
    Walker walker(schema);

    bool sawSchema = false;

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    walker.WalkFile(xml, [&](const WalkContext& ctx, const ElementVisit&) {
        ASSERT_NE(ctx.schema, nullptr);
        ASSERT_EQ(ctx.schema, &schema);
        sawSchema = true;
    });

    ASSERT_TRUE(sawSchema);
}

TEST(IEPWalker_WorksWithoutSchema) {
    SchemaRegistry empty;
    Walker walker(empty);
    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    size_t count = 0;
    walker.WalkFile(xml, [&](const WalkContext&, const ElementVisit&) {
        count++;
    });

    ASSERT_GT(count, 0);
}

TEST(IEPWalker_CommentsNotInherited) {
    SchemaRegistry schema = LoadTestSchema();
    Walker walker(schema);
    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";
    std::vector<std::pair<std::string, size_t>> seen;

    walker.WalkFile(xml, [&](const WalkContext&, const ElementVisit& ev) {
        seen.emplace_back(ev.name.local, ev.comments.lines.size());
    });

    // Explicit expected comment counts per element
    ASSERT_EQ(seen[0].second, 0); // root
    ASSERT_EQ(seen[1].second, 1); // Person
    ASSERT_EQ(seen[2].second, 1); // PersonSSNIdentification
    ASSERT_EQ(seen[3].second, 0); // PersonSSNIdentification
}

TEST(IEPWalker_SchemaImmutable) {
    SchemaRegistry schema = LoadTestSchema();
    auto snapshot = schema; // copy

    Walker walker(schema);
    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";
    walker.WalkFile(xml, [](const WalkContext&, const ElementVisit&) {});

    ASSERT_EQ(schema.types.size(), snapshot.types.size());
    ASSERT_EQ(schema.globalElements.size(), snapshot.globalElements.size());
}

TEST(IEPWalker_SchemaLookup) {
    SchemaRegistry schema = LoadTestSchema();
    Walker walker(schema);

    std::filesystem::path xml =
        std::filesystem::path(TEST_DATA_DIR) / "simple.xml";

    bool foundSSN = false;

    walker.WalkFile(xml, [&](const WalkContext& ctx, const ElementVisit& ev) {
        ASSERT_NE(ctx.schema, nullptr);

        if (ev.name.local == "PersonSSNIdentification") {
            foundSSN = true;

            auto it = ctx.schema->types.find(
                QName{"http://example.org/test", "SSNType"});

            ASSERT_NE(it, ctx.schema->types.end());
            ASSERT_TRUE(it->second.primitive.has_value());
        }
    });

    ASSERT_TRUE(foundSSN);
}