#ifndef MOCHA_H
#define MOCHA_H

#include <string>

#include "cappuccino.h"

// A mocha is a cappuccino (2 espresso + 2 milk + 1 milk foam) plus 1 chocolate.
// Deriving from Cappuccino reuses its side-item machinery and, crucially, keeps
// an identical object layout so the tests' reinterpret_cast<Cappuccino*> on a
// Mocha* is well-defined.
class Mocha : public Cappuccino {
public:
    Mocha();

    std::string get_name() override;
};

#endif  // MOCHA_H
