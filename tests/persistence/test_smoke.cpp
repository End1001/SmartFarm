#include <string>

#include <catch2/catch.hpp>
#include <nlohmann/json.hpp>
#include <picosha2/picosha2.h>

TEST_CASE("Persistence smoke test for JSON and SHA-256", "[persistence]") {
    const nlohmann::json original = {
        {"module", "persistence"},
        {"version", 1}
    };

    const std::string serialized = original.dump();
    const nlohmann::json restored = nlohmann::json::parse(serialized);

    REQUIRE(restored.at("module").get<std::string>() == "persistence");
    REQUIRE(restored.at("version").get<int>() == 1);

    const std::string digest = picosha2::hash256_hex_string(std::string("abc"));
    REQUIRE(digest == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}
