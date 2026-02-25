#pragma once
#include <IEPForge/Walker.h>
#include <nxsd/parse/SchemaLoader.h>
#include <nxsd/data/Registry.h>
#include <tinyxml2.h>

#include <filesystem>
#include <vector>
#include <string>

using namespace iep;
using namespace nxsd;

static SchemaRegistry LoadEmptySchema() {
    SchemaRegistry reg;
    return reg;
}

static SchemaRegistry LoadTestSchema() {
    SchemaRegistry reg;
    SchemaLoader loader;

    std::filesystem::path xsd =
        std::filesystem::path(TEST_DATA_DIR) / "schema/test.xsd";

    bool ok = loader.LoadFile(xsd, reg);
    ASSERT_TRUE(ok);

    return reg;
}