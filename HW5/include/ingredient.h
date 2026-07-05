#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <cstddef>
#include <string>

// Abstract base for every coffee ingredient. get_name() is pure virtual, so
// Ingredient itself cannot be instantiated.
class Ingredient {
public:
    double get_price_unit() { return price_unit; }
    size_t get_units() { return units; }
    virtual std::string get_name() = 0;  // pure virtual => abstract class

    double price() { return price_unit * units; }

    virtual ~Ingredient() = default;

protected:
    // protected (not private) so derived ingredient classes can initialise the
    // base sub-object and set `name` in their own constructors.
    Ingredient(double price_unit, size_t units)
        : price_unit{price_unit}, units{units}, name{} {}

    double price_unit;
    size_t units;
    std::string name;
};

#endif  // INGREDIENT_H
