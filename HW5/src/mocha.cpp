#include "mocha.h"

#include "sub_ingredients.h"

// Cappuccino's constructor already added espresso + milk + milk foam; a mocha
// just adds chocolate on top and renames the drink.
Mocha::Mocha() : Cappuccino() {
    name = "Mocha";
    ingredients.push_back(new Chocolate{1});
}

std::string Mocha::get_name() { return name; }
