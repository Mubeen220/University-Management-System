#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#include "cafe.h"
#include "games.h"
#include "gradebook.h"
#include "input.h"
#include "portal.h"

static int failures = 0;
#define CHECK(condition)                                                         \
    do {                                                                         \
        if (!(condition)) {                                                      \
            std::cerr << "FAILED line " << __LINE__ << ": " << #condition << "\n"; \
            ++failures;                                                          \
        }                                                                        \
    } while (0)

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

static void testInput() {
    std::istringstream in("abc\n12x\n99\n7\n");
    std::ostringstream out;
    CHECK(readInt(in, out, "", 1, 10) == 7);
    bool closed = false;
    try {
        readInt(in, out, "", 1, 10);
    } catch (const InputClosed&) {
        closed = true;
    }
    CHECK(closed);
    double value = 0;
    CHECK(!parseNumber("nan", value));
    CHECK(parseNumber("7.5", value) && value == 7.5);
}

static void testGradebook(const std::string& dir) {
    const std::string path = dir + "/book.csv";
    CHECK(Gradebook::load(path).students().empty());

    Student s;
    s.roll = 1;
    s.name = "Two Words";
    s.labs.fill(10);
    s.mid = 12.5;
    s.final = 40;
    s.project = 15;
    CHECK(std::abs(s.total() - 77.5) < 1e-9);

    Gradebook book;
    CHECK(book.add(s));
    CHECK(!book.add(s));
    book.save(path);
    book.save(path);  // replacing an existing file works
    const Gradebook loaded = Gradebook::load(path);
    CHECK(loaded.students().size() == 1);
    CHECK(loaded.find(1) && loaded.find(1)->name == "Two Words" && loaded.find(1)->mid == 12.5);

    std::ofstream(path, std::ios::app) << "2,Broken,1,2\n";
    std::string message;
    try {
        Gradebook::load(path);
    } catch (const std::runtime_error& error) {
        message = error.what();
    }
    CHECK(contains(message, "line 3"));
}

// Regression: in the original program, entered marks could never be viewed.
static void testEnteredMarksCanBeViewed(const std::string& dir) {
    std::string script = "teacher\ndemo\n1\nb\n42\nTest Student\n";
    for (int i = 0; i < kLabCount; ++i) script += "15\n";
    script += "15\n50\n20\nn\n2\nB\n0\n";
    std::istringstream in(script);
    std::ostringstream out;
    runPortal(in, out, dir, {"teacher", "demo"});
    CHECK(contains(out.str(), "1 students, class average 100.0/100"));
}

static void testLoginIsLimited(const std::string& dir) {
    std::istringstream in("a\nb\na\nb\na\nb\n");
    std::ostringstream out;
    runPortal(in, out, dir, {"teacher", "demo"});
    CHECK(!contains(out.str(), "Welcome"));
}

// Regression: an invalid item used to add an uninitialised price to the bill.
static void testCafe() {
    std::istringstream in("1\n9\n1\n2\n4\n2\n1\n0\n");
    std::ostringstream out;
    CHECK(runCafe(in, out) == 2 * 300 + 650);
}

static void testTicTacToe() {
    TicTacToe win;
    for (int cell : {1, 4, 2, 5}) CHECK(win.play(cell));
    CHECK(!win.play(1));
    CHECK(win.turn() == 'X');  // a rejected move does not pass the turn
    CHECK(win.play(3));
    CHECK(win.winner() == 'X' && win.finished() && !win.play(9));

    TicTacToe draw;
    for (int cell : {1, 2, 3, 5, 4, 6, 8, 7, 9}) CHECK(draw.play(cell));
    CHECK(draw.winner() == ' ' && draw.finished());
}

static void testGuessing() {
    std::ostringstream out;
    std::istringstream win("50\n75\n"), lose("1\n2\n3\n4\n5\n");
    CHECK(playGuessing(win, out, 75));
    CHECK(!playGuessing(lose, out, 75));
}

int main(int argc, char** argv) {
    const std::string dir = (std::filesystem::temp_directory_path() / "university-tests").string();
    std::filesystem::remove_all(dir);
    std::filesystem::create_directories(dir);

    testInput();
    testGradebook(dir);
    testEnteredMarksCanBeViewed(dir);
    testLoginIsLimited(dir);
    testCafe();
    testTicTacToe();
    testGuessing();
    if (argc > 1)  // the sample files in the repository must load
        for (char section : {'a', 'b', 'c', 'd'})
            CHECK(!Gradebook::load(std::string(argv[1]) + "/section-" + section + ".csv").students().empty());

    std::filesystem::remove_all(dir);
    if (failures == 0) std::cout << "All tests passed\n";
    return failures == 0 ? 0 : 1;
}
