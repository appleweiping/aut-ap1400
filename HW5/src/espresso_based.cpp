#include "espresso_based.h"

#include <iostream>

EspressoBased::EspressoBased() : ingredients{}, name{} {}

// Copy only the name here; concrete coffees rebuild their own (freshly-owned)
// base ingredients in their copy constructors so the two objects never share
// heap pointers (which the destructor deletes).
EspressoBased::EspressoBased(const EspressoBased& esp)
    : ingredients{}, name{esp.name} {}

void EspressoBased::operator=(const EspressoBased& esp) {
    if (this == &esp)
        return;
    name = esp.name;
}

std::vector<Ingredient*>& EspressoBased::get_ingredients() {
    return ingredients;
}

void EspressoBased::brew() {
    std::cout << "brewing " << get_name() << " ..." << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    for (const auto& ing : ingredients)
        std::cout << "  + " << ing->get_name() << " (" << ing->get_units()
                  << " unit" << (ing->get_units() == 1 ? "" : "s") << ")"
                  << std::endl;
    std::cout << std::string(40, '=') << std::endl;
    std::cout << get_name() << " is ready! total price: " << price()
              << std::endl;
}

EspressoBased::~EspressoBased() {
    for (const auto& i : ingredients)
        delete i;
    ingredients.clear();
}
