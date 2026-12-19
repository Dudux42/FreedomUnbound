#pragma once
#include <cstdint>
#include <array>
#include <optional>
#include "equipment_style.hpp"
namespace psprecomp { struct AllegrexContext; class AotFastView; }
namespace portablekit::fu::gathering_nodes {
enum class Kind { None, Gather, Bugs, Mine, Carve };
struct Status { Kind kind{}; bool tool{}; std::uint64_t timestamp{}; std::array<float, 3> head{};
    std::optional<equipment::IconStyle> native_icon; };
void set_enabled(bool);
void clear();
Status snapshot();
void update(const psprecomp::AllegrexContext &, const psprecomp::AotFastView &);
void repeat_input(psprecomp::AllegrexContext &, const psprecomp::AotFastView &);
void register_renderer();
}
