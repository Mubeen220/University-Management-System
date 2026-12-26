#pragma once
#include <array>
#include <string>
#include <vector>

constexpr int kLabCount = 14;
constexpr double kMaxLab = 15;
constexpr double kMaxMid = 15;
constexpr double kMaxFinal = 50;
constexpr double kMaxProject = 20;

struct Student {
    int roll = 0;
    std::string name;
    std::array<double, kLabCount> labs{};
    double mid = 0;
    double final = 0;
    double project = 0;

    double labAverage() const;  // out of 15
    double total() const;       // lab average + mid + final + project, out of 100
};

// The marks of one section, stored in a CSV file.
class Gradebook {
public:
    // A missing file is an empty gradebook. Throws std::runtime_error, naming
    // the line, if the file contains anything invalid.
    static Gradebook load(const std::string& path);
    void save(const std::string& path) const;

    bool add(const Student& student);  // false if the roll number already exists
    const Student* find(int roll) const;
    const std::vector<Student>& students() const { return students_; }
    double averageTotal() const;

private:
    std::vector<Student> students_;
};
