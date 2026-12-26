#include "portal.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <limits>

#include "gradebook.h"
#include "input.h"

namespace {

constexpr int kLoginAttempts = 3;

bool logIn(std::istream& in, std::ostream& out, const Credentials& login) {
    for (int left = kLoginAttempts - 1; left >= 0; --left) {
        const std::string user = readLine(in, out, "User name: ");
        const std::string password = readLine(in, out, "Password: ");
        if (user == login.user && password == login.password) {
            out << "Welcome, " << user << "!\n";
            return true;
        }
        out << "Wrong user name or password. Attempts left: " << left << "\n";
    }
    return false;
}

char readSection(std::istream& in, std::ostream& out) {
    while (true) {
        const std::string text = readLine(in, out, "Section (A, B, C, D): ");
        if (text.size() == 1) {
            const char section = static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
            if (section >= 'A' && section <= 'D') return section;
        }
        out << "  Please enter A, B, C or D.\n";
    }
}

void enterMarks(std::istream& in, std::ostream& out, const std::string& path) {
    Gradebook book = Gradebook::load(path);
    do {
        Student s;
        s.roll = readInt(in, out, "Roll number: ", 1, std::numeric_limits<int>::max());
        if (book.find(s.roll)) {
            out << "Roll number " << s.roll << " is already in this section.\n";
            continue;
        }
        s.name = readText(in, out, "Name: ");
        for (int i = 0; i < kLabCount; ++i)
            s.labs[i] = readNumber(in, out, "Lab " + std::to_string(i + 1) + " (0-15): ", 0, kMaxLab);
        s.mid = readNumber(in, out, "Midterm (0-15): ", 0, kMaxMid);
        s.final = readNumber(in, out, "Final (0-50): ", 0, kMaxFinal);
        s.project = readNumber(in, out, "Project (0-20): ", 0, kMaxProject);
        book.add(s);
        book.save(path);  // after every student, so nothing is lost on exit
        out << "Saved " << s.name << ", total " << std::fixed << std::setprecision(1) << s.total() << "/100.\n"
            << std::defaultfloat;
    } while (readYes(in, out, "Add another student?"));
}

void showMarks(std::ostream& out, char section, const std::string& path) {
    const Gradebook book = Gradebook::load(path);
    if (book.students().empty()) {
        out << "No marks saved for section " << section << " yet.\n";
        return;
    }
    std::size_t width = 4;
    for (const Student& s : book.students()) width = std::max(width, s.name.size());
    const int nameWidth = static_cast<int>(width) + 2;

    out << "\nSection " << section << "\n" << std::left << std::setw(12) << "Roll" << std::setw(nameWidth) << "Name"
        << std::right << std::setw(8) << "Lab avg" << std::setw(8) << "Mid" << std::setw(8) << "Final" << std::setw(9)
        << "Project" << std::setw(8) << "Total" << "\n"
        << std::string(static_cast<std::size_t>(nameWidth) + 53, '-') << "\n"
        << std::fixed << std::setprecision(1);
    for (const Student& s : book.students()) {
        out << std::left << std::setw(12) << s.roll << std::setw(nameWidth) << s.name << std::right << std::setw(8)
            << s.labAverage() << std::setw(8) << s.mid << std::setw(8) << s.final << std::setw(9) << s.project
            << std::setw(8) << s.total() << "\n";
    }
    out << "\n" << book.students().size() << " students, class average " << book.averageTotal() << "/100\n"
        << std::defaultfloat;
}

}  // namespace

Credentials credentialsFromEnvironment() {
    const char* user = std::getenv("AU_PORTAL_USER");
    const char* password = std::getenv("AU_PORTAL_PASSWORD");
    if (user && password) return {user, password};
    return {"teacher", "demo"};
}

void runPortal(std::istream& in, std::ostream& out, const std::string& dataDir, const Credentials& login) {
    out << "\n=== AU Portal ===\n";
    if (!logIn(in, out, login)) return;
    while (true) {
        out << "\n1. Enter marks\n2. View marks\n0. Log out\n";
        const int choice = readInt(in, out, "Choice: ", 0, 2);
        if (choice == 0) return;
        const char section = readSection(in, out);
        const std::string path = dataDir + "/section-" + static_cast<char>(std::tolower(section)) + ".csv";
        try {
            if (choice == 1)
                enterMarks(in, out, path);
            else
                showMarks(out, section, path);
        } catch (const InputClosed&) {
            throw;
        } catch (const std::exception& error) {
            out << "Error: " << error.what() << "\n";
        }
    }
}
