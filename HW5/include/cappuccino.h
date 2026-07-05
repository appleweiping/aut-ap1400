#ifndef CAPPUCCINO
#define CAPPUCCINO

#include <string>
#include <vector>

#include "espresso_based.h"
#include "ingredient.h"

// A cappuccino = 2 espresso + 2 milk + 1 milk foam, plus optional side items.
class Cappuccino : public EspressoBased {
public:
    Cappuccino();
    Cappuccino(const Cappuccino& cap);
    ~Cappuccino();
    void operator=(const Cappuccino& cap);

    std::string get_name() override;
    double price() override;

    void add_side_item(Ingredient* side);
    std::vector<Ingredient*>& get_side_items();

private:
    std::vector<Ingredient*> side_items;

    void build_base();  // (re)populate the base recipe with fresh ingredients
};

#endif  // CAPPUCCINO
