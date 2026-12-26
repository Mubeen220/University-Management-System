#include "input.h"

#include <cmath>

std::string trim(const std::string& text) {
    const char* blanks = " \t\r\n";
    const auto first = text.find_first_not_of(blanks);
    if (first == std::string::npos) return "";
    return text.substr(first, text.find_last_not_of(blanks) - first + 1);
}

bool parseNumber(const std::string& text, double& value) {
    try {
        std::size_t used = 0;
        const double parsed = std::stod(text, &used);
        if (used != text.size() || !std::isfinite(parsed)) return false;
        value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseInt(const std::string& text, int& value) {
    try {
        std::size_t used = 0;
        const int parsed = std::stoi(text, &used);
        if (used != text.size()) return false;
        value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

std::string readLine(std::istream& in, std::ostream& out, const std::string& prompt) {
    out << prompt << std::flush;
    std::string line;
    if (!std::getline(in, line)) throw InputClosed();
    return trim(line);
}

std::string readText(std::istream& in, std::ostream& out, const std::string& prompt) {
    while (true) {
        const std::string text = readLine(in, out, prompt);
        if (text.empty()) {
            out << "  This cannot be empty.\n";
        } else if (text.find(',') != std::string::npos) {
            out << "  Commas are not allowed.\n";  // would break the CSV columns
        } else {
            return text;
        }
    }
}

int readInt(std::istream& in, std::ostream& out, const std::string& prompt, int min, int max) {
    while (true) {
        int value = 0;
        if (parseInt(readLine(in, out, prompt), value) && value >= min && value <= max) return value;
        out << "  Please enter a whole number from " << min << " to " << max << ".\n";
    }
}

double readNumber(std::istream& in, std::ostream& out, const std::string& prompt, double min, double max) {
    while (true) {
        double value = 0;
        if (parseNumber(readLine(in, out, prompt), value) && value >= min && value <= max) return value;
        out << "  Please enter a number from " << min << " to " << max << ".\n";
    }
}

bool readYes(std::istream& in, std::ostream& out, const std::string& prompt) {
    const std::string answer = readLine(in, out, prompt + " (y/n): ");
    return !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y');
}
