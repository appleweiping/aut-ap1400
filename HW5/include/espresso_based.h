#ifndef ESPRESSO_BASED_H
#define ESPRESSO_BASED_H

#include <string>
#include <vector>

#include "ingredient.h"

// Abstract base for every espresso-based coffee. Holds the base ingredients and
// knows how to brew and price them; concrete coffees fill in the recipe.
class EspressoBased {
public:
    virtual std::string get_name() = 0;
    virtual double price() = 0;

    void brew();
    std::vector<Ingredient*>& get_ingredients();

    // virtual so `delete base_ptr` on a derived coffee runs the derived
    // destructor (the tests delete via EspressoBased*).
    virtual ~EspressoBased();

protected:
    EspressoBased();
    EspressoBased(const EspressoBased& esp);
    void operator=(const EspressoBased& esp);

    std::vector<Ingredient*> ingredients;
    std::string name;
};

#endif  // ESPRESSO_BASED_H
