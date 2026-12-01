#pragma once
#include <marlinspike/signal.hpp>
#include <functional>
#include <stdexcept>
#include <string>
#include <string_view>
namespace retroui {
enum class Variant { primary, secondary, outline, link, ghost, destructive };
enum class Size { sm, md, lg, icon };
inline std::string_view variant_name(Variant v) {
    switch(v) {
        case Variant::primary: return "default";
        case Variant::secondary: return "secondary";
        case Variant::outline: return "outline";
        case Variant::link: return "link";
        case Variant::ghost: return "ghost";
        case Variant::destructive: return "destructive";
    }
    throw std::invalid_argument("invalid variant");
}
inline std::string_view size_name(Size s) {
    switch(s) {
        case Size::sm: return "sm";
        case Size::md: return "md";
        case Size::lg: return "lg";
        case Size::icon: return "icon";
    }
    throw std::invalid_argument("invalid size");
}
struct Button {
    marlinspike::Signal<std::string> label{"Button"};
    marlinspike::Signal<std::string> classes{"retro-button retro-default retro-md"};
    marlinspike::Signal<bool> disabled{false};
    marlinspike::Signal<std::string> accessible_label{"Button"};
    std::function<void()> on_click;
    void appearance(Variant variant, Size size = Size::md) {
        classes.set("retro-button retro-" + std::string(variant_name(variant)) + " retro-" + std::string(size_name(size)));
    }
    void click() { if (!disabled.get() && on_click) on_click(); }
};
struct Badge {
    marlinspike::Signal<std::string> label{"Badge"};
    marlinspike::Signal<std::string> classes{"retro-badge retro-default"};
    void appearance(Variant variant) {
        if (variant == Variant::link || variant == Variant::ghost)
            throw std::invalid_argument("unsupported badge variant");
        classes.set("retro-badge retro-" + std::string(variant_name(variant)));
    }
};
struct Card {};
}
