#include "cappuccino.h"

#include "sub_ingredients.h"

namespace {
// Re-create a matching ingredient by name so a copy owns its own memory.
// Side items are always concrete sub-ingredients, identified by get_name().
Ingredient* clone_ingredient(Ingredient* src) {
    const std::string n{src->get_name()};
    size_t u{src->get_units()};
    if (n == "Cinnamon") return new Cinnamon{u};
    if (n == "Chocolate") return new Chocolate{u};
    if (n == "Sugar") return new Sugar{u};
    if (n == "Cookie") return new Cookie{u};
    if (n == "Espresso") return new Espresso{u};
    if (n == "Milk") return new Milk{u};
    if (n == "MilkFoam") return new MilkFoam{u};
    if (n == "Water") return new Water{u};
    return nullptr;
}
}  // namespace

void Cappuccino::build_base() {
    ingredients.push_back(new Espresso{2});
    ingredients.push_back(new Milk{2});
    ingredients.push_back(new MilkFoam{1});
}

Cappuccino::Cappuccino() : EspressoBased() {
    name = "Cappuccino";
    build_base();
}

// Deep copy: build our own fresh base ingredients, then clone side items so no
// heap pointer is shared with `cap`.
Cappuccino::Cappuccino(const Cappuccino& cap) : EspressoBased(cap) {
    name = "Cappuccino";
    build_base();
    for (const auto& s : cap.side_items)
        side_items.push_back(clone_ingredient(s));
}

Cappuccino::~Cappuccino() {
    for (const auto& i : side_items)
        delete i;
    side_items.clear();
}

void Cappuccino::operator=(const Cappuccino& cap) {
    if (this == &cap)
        return;
    for (const auto& i : side_items)
        delete i;
    side_items.clear();
    for (const auto& s : cap.side_items)
        side_items.push_back(clone_ingredient(s));
}

std::string Cappuccino::get_name() { return name; }

double Cappuccino::price() {
    double total{0};
    for (const auto& i : ingredients)
        total += i->price();
    for (const auto& s : side_items)
        total += s->price();
    return total;
}

void Cappuccino::add_side_item(Ingredient* side) {
    side_items.push_back(side);
}

std::vector<Ingredient*>& Cappuccino::get_side_items() { return side_items; }
