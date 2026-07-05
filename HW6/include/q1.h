#ifndef Q1_H
#define Q1_H

#include <cmath>
#include <cstddef>

namespace q1 {

// Gradient descent for a 1-D function. `init` is the starting point, `step`
// the learning rate, and `func` any callable (function pointer, lambda, or
// functor). The derivative is estimated numerically with a small central
// difference, and we walk downhill until a step no longer moves us.
template <typename T, typename Func>
T gradient_descent(T init, T step, Func func = Func{}) {
    const T delta{static_cast<T>(1e-6)};      // finite-difference half-width
    const T tolerance{static_cast<T>(1e-9)};  // convergence threshold
    const std::size_t max_iters{1000000};

    T x{init};
    for (std::size_t i{0}; i < max_iters; ++i) {
        T gradient{(func(x + delta) - func(x - delta)) / (2 * delta)};
        T next{x - step * gradient};
        if (std::abs(next - x) < tolerance)
            return next;
        x = next;
    }
    return x;
}

}  // namespace q1

#endif  // Q1_H
