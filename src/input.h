#pragma once
#include <iostream>
#include <stdexcept>
#include <string>

// Thrown when input ends (Ctrl+Z / Ctrl+D), so every menu exits cleanly.
struct InputClosed : std::runtime_error {
    InputClosed() : std::runtime_error("input closed") {}
};

// Each function reads a whole line and asks again until the answer is valid.
std::string readLine(std::istream& in, std::ostream& out, const std::string& prompt);
std::string readText(std::istream& in, std::ostream& out, const std::string& prompt);
int readInt(std::istream& in, std::ostream& out, const std::string& prompt, int min, int max);
double readNumber(std::istream& in, std::ostream& out, const std::string& prompt, double min, double max);
bool readYes(std::istream& in, std::ostream& out, const std::string& prompt);

// Strict parsing: the whole text must be a number ("12abc" is rejected).
bool parseNumber(const std::string& text, double& value);
bool parseInt(const std::string& text, int& value);
std::string trim(const std::string& text);
