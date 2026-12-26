#include "gradebook.h"

#include <filesystem>
#include <fstream>
#include <numeric>
#include <sstream>
#include <stdexcept>

#include "input.h"

namespace {

std::string header() {
    std::string text = "roll,name";
    for (int i = 1; i <= kLabCount; ++i) text += ",lab" + std::to_string(i);
    return text + ",mid,final,project";
}

double parseMark(const std::string& text, double max) {
    double value = 0;
    if (!parseNumber(text, value) || value < 0 || value > max)
        throw std::runtime_error("invalid mark '" + text + "'");
    return value;
}

Student parseStudent(const std::string& line) {
    std::vector<std::string> cells;
    std::istringstream row(line);
    for (std::string cell; std::getline(row, cell, ',');) cells.push_back(trim(cell));
    if (cells.size() != kLabCount + 5) throw std::runtime_error("wrong number of columns");

    Student s;
    if (!parseInt(cells[0], s.roll) || s.roll <= 0)
        throw std::runtime_error("invalid roll number '" + cells[0] + "'");
    s.name = cells[1];
    for (int i = 0; i < kLabCount; ++i) s.labs[i] = parseMark(cells[2 + i], kMaxLab);
    s.mid = parseMark(cells[2 + kLabCount], kMaxMid);
    s.final = parseMark(cells[3 + kLabCount], kMaxFinal);
    s.project = parseMark(cells[4 + kLabCount], kMaxProject);
    return s;
}

}  // namespace

double Student::labAverage() const {
    return std::accumulate(labs.begin(), labs.end(), 0.0) / kLabCount;
}

double Student::total() const { return labAverage() + mid + final + project; }

Gradebook Gradebook::load(const std::string& path) {
    Gradebook book;
    if (!std::filesystem::exists(path)) return book;
    std::ifstream file(path);
    if (!file) throw std::runtime_error("cannot open " + path);

    std::string line;
    for (int number = 1; std::getline(file, line); ++number) {
        line = trim(line);
        try {
            if (number == 1) {
                if (line != header()) throw std::runtime_error("unexpected header");
            } else if (!line.empty() && !book.add(parseStudent(line))) {
                throw std::runtime_error("duplicate roll number");
            }
        } catch (const std::runtime_error& error) {
            throw std::runtime_error(path + ", line " + std::to_string(number) + ": " + error.what());
        }
    }
    return book;
}

void Gradebook::save(const std::string& path) const {
    const std::filesystem::path target(path);
    if (target.has_parent_path()) std::filesystem::create_directories(target.parent_path());

    // Write a temporary file first, so a failed save cannot damage existing marks.
    const std::string temporary = path + ".tmp";
    {
        std::ofstream file(temporary);
        file << header() << '\n';
        for (const Student& s : students_) {
            file << s.roll << ',' << s.name;
            for (double mark : s.labs) file << ',' << mark;
            file << ',' << s.mid << ',' << s.final << ',' << s.project << '\n';
        }
        file.close();
        if (!file) throw std::runtime_error("cannot write " + temporary);
    }
    std::filesystem::rename(temporary, target);
}

bool Gradebook::add(const Student& student) {
    if (find(student.roll)) return false;
    students_.push_back(student);
    return true;
}

const Student* Gradebook::find(int roll) const {
    for (const Student& s : students_)
        if (s.roll == roll) return &s;
    return nullptr;
}

double Gradebook::averageTotal() const {
    if (students_.empty()) return 0;
    double sum = 0;
    for (const Student& s : students_) sum += s.total();
    return sum / static_cast<double>(students_.size());
}
