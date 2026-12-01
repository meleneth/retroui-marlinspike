#include <catch2/catch_test_macros.hpp>
#include <retroui/models.hpp>
TEST_CASE("button variants and sizes match the Rails contract") {
    retroui::Button button;
    button.appearance(retroui::Variant::destructive, retroui::Size::lg);
    REQUIRE(button.classes.get() == "retro-button retro-destructive retro-lg");
    REQUIRE(retroui::variant_name(retroui::Variant::primary) == "default");
}
TEST_CASE("disabled buttons suppress callbacks") {
    retroui::Button button;
    int clicks = 0;
    button.on_click = [&] { ++clicks; };
    button.click();
    button.disabled.set(true);
    button.click();
    REQUIRE(clicks == 1);
}
TEST_CASE("badge rejects button-only variants") {
    retroui::Badge badge;
    badge.appearance(retroui::Variant::secondary);
    REQUIRE(badge.classes.get() == "retro-badge retro-secondary");
    REQUIRE_THROWS_AS(badge.appearance(retroui::Variant::ghost), std::invalid_argument);
}
