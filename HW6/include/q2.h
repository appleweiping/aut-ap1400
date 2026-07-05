#ifndef Q2_H
#define Q2_H

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace q2 {

// Trims surrounding whitespace (and stray CR) from a CSV field. The data file
// has quirks such as "Richard " with a trailing space.
inline std::string trim(const std::string& s) {
    std::size_t a{s.find_first_not_of(" \t\r\n")};
    if (a == std::string::npos)
        return "";
    std::size_t b{s.find_last_not_of(" \t\r\n")};
    return s.substr(a, b - a + 1);
}

struct Patient {
    std::string name;  // "FirstName LastName"
    std::size_t age;
    std::size_t smokes;
    std::size_t area_q;
    std::size_t alkhol;
};

// Risk score used to order patients (higher => more likely to have cancer).
inline std::size_t risk(const Patient& p) {
    return 3 * p.age + 5 * p.smokes + 2 * p.area_q + 4 * p.alkhol;
}

// Reads the lung-cancer CSV. The file has a title line ("lung_cancer") and a
// column-header line, then rows: Name,Surname,Age,Smokes,AreaQ,Alkhol.
inline std::vector<Patient> read_file(std::string filename) {
    std::ifstream file{filename};
    if (!file.is_open())
        throw std::runtime_error("q2::read_file: cannot open " + filename);

    std::vector<Patient> patients;
    std::string line;
    std::getline(file, line);  // skip "lung_cancer"
    std::getline(file, line);  // skip column header

    while (std::getline(file, line)) {
        if (line.empty())
            continue;
        std::stringstream ss{line};
        std::string first, last, age, smokes, area_q, alkhol;
        std::getline(ss, first, ',');
        std::getline(ss, last, ',');
        std::getline(ss, age, ',');
        std::getline(ss, smokes, ',');
        std::getline(ss, area_q, ',');
        std::getline(ss, alkhol, ',');

        Patient p;
        p.name = trim(first) + " " + trim(last);
        p.age = std::stoul(trim(age));
        p.smokes = std::stoul(trim(smokes));
        p.area_q = std::stoul(trim(area_q));
        p.alkhol = std::stoul(trim(alkhol));
        patients.push_back(std::move(p));
    }
    return patients;
}

// Sorts patients by their possibility of having lung cancer, most-likely
// first (i.e. decreasing risk score). No explicit for-loop (std::sort only).
inline void sort(std::vector<Patient>& patients) {
    std::sort(patients.begin(), patients.end(),
              [](const Patient& a, const Patient& b) {
                  return risk(a) > risk(b);
              });
}

}  // namespace q2

#endif  // Q2_H
