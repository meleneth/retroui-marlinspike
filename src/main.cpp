#include "RetroButton.gen.hpp"
#include "RetroBadge.gen.hpp"
#include "RetroCard.gen.hpp"
#include <memory>
#include <vector>
int main() {
    using namespace marlinspike::generated;
    using marlinspike::dom::Element;
    auto root = Element::query("#app");
    if (!root) throw std::runtime_error("missing showcase root");
    static RetroCardView card;
    card.set_slot("header", [](const Element& parent) {
        auto heading = Element::create("h2");
        heading.text("RetroUI component laboratory");
        heading.append_to(parent);
    });
    card.set_slot("default", [](const Element& parent) {
        auto group = Element::create("div");
        group.attribute("class", "showcase-row");
        group.append_to(parent);
        static std::vector<std::unique_ptr<RetroButtonView>> buttons;
        for (auto variant : {retroui::Variant::primary, retroui::Variant::secondary, retroui::Variant::outline, retroui::Variant::link, retroui::Variant::ghost, retroui::Variant::destructive}) {
            auto button = std::make_unique<RetroButtonView>();
            auto name = std::string(retroui::variant_name(variant));
            button->model().label.set(name);
            button->model().accessible_label.set(name);
            button->model().appearance(variant);
            button->mount(group);
            buttons.push_back(std::move(button));
        }
    });
    auto badge = std::make_shared<RetroBadgeView>();
    badge->model().label.set("0 clicks");
    auto button = std::make_shared<RetroButtonView>();
    button->model().label.set("Click me");
    button->model().accessible_label.set("Click me");
    button->model().on_click = [badge, count = 0]() mutable {
        badge->model().label.set(std::to_string(++count) + " clicks");
    };
    card.set_slot("footer", [button, badge](const Element& parent) {
        auto row = Element::create("div");
        row.attribute("class", "showcase-row");
        row.append_to(parent);
        button->mount(row);
        badge->mount(row);
    });
    card.mount(root);
}
