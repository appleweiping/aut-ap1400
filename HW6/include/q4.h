#ifndef Q4_H
#define Q4_H

#include <numeric>
#include <vector>

namespace q4 {

struct Vector2D {
    double x{};
    double y{};
};

struct Sensor {
    Vector2D pos;
    double accuracy;
};

// Combines several position sensors into a single best estimate using an
// accuracy-weighted mean: result = Σ(pos_i * accuracy_i) / Σ(accuracy_i).
// Implemented with std::accumulate (no explicit for-loop).
inline Vector2D kalman_filter(std::vector<Sensor> sensors) {
    double total_weight{std::accumulate(
        sensors.begin(), sensors.end(), 0.0,
        [](double acc, const Sensor& s) { return acc + s.accuracy; })};

    if (total_weight == 0.0)
        return Vector2D{};

    double weighted_x{std::accumulate(
        sensors.begin(), sensors.end(), 0.0,
        [](double acc, const Sensor& s) { return acc + s.pos.x * s.accuracy; })};
    double weighted_y{std::accumulate(
        sensors.begin(), sensors.end(), 0.0,
        [](double acc, const Sensor& s) { return acc + s.pos.y * s.accuracy; })};

    return Vector2D{weighted_x / total_weight, weighted_y / total_weight};
}

}  // namespace q4

#endif  // Q4_H
