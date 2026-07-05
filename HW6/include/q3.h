#ifndef Q3_H
#define Q3_H

#include <cstddef>
#include <fstream>
#include <functional>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace q3 {

struct Flight {
    std::string flight_number;
    std::size_t duration;          // minutes
    std::size_t connections;
    std::size_t connection_times;  // total minutes across all connections
    std::size_t price;
};

// Lower weight => better flight (should come off the queue first).
inline std::size_t weight(const Flight& f) {
    return f.duration + f.connection_times + 3 * f.price;
}

// Comparator: std::priority_queue is a max-heap on operator<, so returning
// weight(a) > weight(b) puts the *smallest*-weight flight on top.
struct FlightCompare {
    bool operator()(const Flight& a, const Flight& b) const {
        return weight(a) > weight(b);
    }
};

using FlightQueue =
    std::priority_queue<Flight, std::vector<Flight>, FlightCompare>;

// Parses a duration/connection string like "11h30m" or "1h" into minutes.
inline std::size_t parse_hm(const std::string& s) {
    std::size_t minutes{0};
    std::string number;
    auto flush = [&](char unit) {
        if (number.empty())
            return;
        std::size_t v{std::stoul(number)};
        if (unit == 'h')
            minutes += v * 60;
        else if (unit == 'm')
            minutes += v;
        number.clear();
    };
    std::size_t i{0};
    while (i < s.size()) {
        char c{s[i]};
        if (c >= '0' && c <= '9')
            number.push_back(c);
        else if (c == 'h')
            flush('h');
        else if (c == 'm')
            flush('m');
        ++i;
    }
    return minutes;
}

// Sums a comma-separated list of durations, e.g. "2h,1h30m,4h15m".
inline std::size_t parse_connection_times(const std::string& s) {
    std::size_t total{0};
    std::stringstream ss{s};
    std::string part;
    while (std::getline(ss, part, ','))
        total += parse_hm(part);
    return total;
}

// Extracts the value after the first ':' in a "key:value" token.
inline std::string value_of(const std::string& token) {
    std::size_t pos{token.find(':')};
    if (pos == std::string::npos)
        return "";
    return token.substr(pos + 1);
}

// Trims leading/trailing spaces.
inline std::string trim(const std::string& s) {
    std::size_t a{s.find_first_not_of(" \t")};
    if (a == std::string::npos)
        return "";
    std::size_t b{s.find_last_not_of(" \t")};
    return s.substr(a, b - a + 1);
}

// Reads every flight from the file into a priority queue. No for-loops.
inline FlightQueue gather_flights(std::string filename) {
    std::ifstream file{filename};
    if (!file.is_open())
        throw std::runtime_error("q3::gather_flights: cannot open " + filename);

    FlightQueue flights;
    std::string line;
    while (std::getline(file, line)) {
        if (trim(line).empty())
            continue;

        // Drop the leading "N- " index prefix.
        std::size_t dash{line.find("- ")};
        if (dash != std::string::npos)
            line = line.substr(dash + 2);

        // Split the remainder on " - " into key:value tokens.
        std::vector<std::string> tokens;
        std::string remaining{line};
        std::size_t sep{0};
        while ((sep = remaining.find(" - ")) != std::string::npos) {
            tokens.push_back(trim(remaining.substr(0, sep)));
            remaining = remaining.substr(sep + 3);
        }
        tokens.push_back(trim(remaining));

        Flight f{};
        std::size_t idx{0};
        while (idx < tokens.size()) {
            const std::string& tok{tokens[idx]};
            if (tok.rfind("flight_number:", 0) == 0)
                f.flight_number = value_of(tok);
            else if (tok.rfind("duration:", 0) == 0)
                f.duration = parse_hm(value_of(tok));
            else if (tok.rfind("connections:", 0) == 0)
                f.connections = std::stoul(value_of(tok));
            else if (tok.rfind("connection_times:", 0) == 0)
                f.connection_times = parse_connection_times(value_of(tok));
            else if (tok.rfind("price:", 0) == 0)
                f.price = std::stoul(value_of(tok));
            ++idx;
        }
        flights.push(f);
    }
    return flights;
}

}  // namespace q3

#endif  // Q3_H
