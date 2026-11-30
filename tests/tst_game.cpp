// Automatic tests for Viikkotehtava 2: Arvauspeli oliopohjaisesti.
//
// The tests feed guesses to Game::play() through std::cin and compare the
// text written to std::cout line by line, exactly, with the expected output.
// The secret number is random, so every possible secret number 1..maxNumber
// is tried and the test passes if the output matches one of them exactly.

#include <QtTest>

#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

#include "Game.h"

// ---------------------------------------------------------------------------
// Expected texts, exactly as in the assignment's example screenshot.
// ---------------------------------------------------------------------------
namespace expected {
std::string constructor(int max)
{
    return "GAME CONSTRUCTOR: object initialized with " + std::to_string(max)
           + " as a maximum value";
}
std::string prompt(int max) { return "Give your guess between 1-" + std::to_string(max); }
const std::string tooSmall = "Your guess is too small";
const std::string tooBig = "Your guess is too big";
std::string right(int n) { return "Your quess is right = " + std::to_string(n); }
std::string result(int n, int guesses)
{
    return "You quessed the right answer = " + std::to_string(n) + " with "
           + std::to_string(guesses) + " quesses";
}
const std::string destructor = "GAME DESTRUCTOR: object cleared from stack memory";
} // namespace expected

// ---------------------------------------------------------------------------
// Class structure checks (class diagram). Evaluated at compile time but
// reported as normal test results so that a mismatch does not stop the build.
// ---------------------------------------------------------------------------
constexpr bool hasPublicIntConstructor = std::is_constructible_v<Game, int>;
constexpr bool hasNoDefaultConstructor = !std::is_default_constructible_v<Game>;
// (Templates are needed so that a private member gives "false", not a compile error.)
template<class T> concept PublicVoidPlay = requires(T &g) {
    { g.play() } -> std::same_as<void>;
};
template<class T> concept PublicPrintGameResult = requires(T &g) { g.printGameResult(); };
template<class T> concept PublicMaxNumber = requires(T &g) { g.maxNumber; };
template<class T> concept PublicPlayerGuess = requires(T &g) { g.playerGuess; };
template<class T> concept PublicRandomNumber = requires(T &g) { g.randomNumber; };
template<class T> concept PublicNumOfGuesses = requires(T &g) { g.numOfGuesses; };

constexpr bool playIsPublicVoid = PublicVoidPlay<Game>;
constexpr bool printGameResultIsPublic = PublicPrintGameResult<Game>;
constexpr bool maxNumberIsPublic = PublicMaxNumber<Game>;
constexpr bool playerGuessIsPublic = PublicPlayerGuess<Game>;
constexpr bool randomNumberIsPublic = PublicRandomNumber<Game>;
constexpr bool numOfGuessesIsPublic = PublicNumOfGuesses<Game>;

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
using GuessOrder = std::function<std::vector<int>(int max)>;
Q_DECLARE_METATYPE(GuessOrder)

static std::vector<int> ascending(int max)
{
    std::vector<int> v;
    for (int i = 1; i <= max; ++i)
        v.push_back(i);
    return v;
}

static std::vector<int> descending(int max)
{
    std::vector<int> v;
    for (int i = max; i >= 1; --i)
        v.push_back(i);
    return v;
}

static std::vector<std::string> splitLines(const std::string &text)
{
    std::vector<std::string> lines;
    std::string line;
    std::istringstream in(text);
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        lines.push_back(line);
    }
    return lines;
}

// Output the game should print when the secret number is n.
static std::vector<std::string> expectedLines(int max, int n, const std::vector<int> &guesses)
{
    std::vector<std::string> lines{expected::constructor(max)};
    int count = 0;
    for (int g : guesses) {
        lines.push_back(expected::prompt(max));
        ++count;
        if (g < n) {
            lines.push_back(expected::tooSmall);
        } else if (g > n) {
            lines.push_back(expected::tooBig);
        } else {
            lines.push_back(expected::right(n));
            lines.push_back(expected::result(n, count));
            break;
        }
    }
    lines.push_back(expected::destructor);
    return lines;
}

struct GameRun
{
    std::string output;
    bool ranOutOfInput = false;
};

// Creates a Game on the stack, plays it with the given input and returns
// everything printed, including the destructor's message.
static GameRun runGame(int max, const std::vector<int> &guesses)
{
    std::string input;
    for (int g : guesses)
        input += std::to_string(g) + "\n";

    std::istringstream fakeIn(input);
    std::ostringstream fakeOut;
    std::streambuf *oldIn = std::cin.rdbuf(fakeIn.rdbuf());
    std::streambuf *oldOut = std::cout.rdbuf(fakeOut.rdbuf());
    const auto oldExceptions = std::cin.exceptions();
    std::cin.clear();
    // Reading past the given guesses throws instead of looping forever.
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);

    GameRun run;
    try {
        Game game(max);
        game.play();
    } catch (const std::ios_base::failure &) {
        run.ranOutOfInput = true;
    }

    std::cin.exceptions(oldExceptions);
    std::cin.clear();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    run.output = fakeOut.str();
    return run;
}

static std::string joinLines(const std::vector<std::string> &lines)
{
    std::string s;
    for (const auto &l : lines)
        s += "    | " + l + "\n";
    return s;
}

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------
class TestGame : public QObject
{
    Q_OBJECT

private slots:
    void classStructure();
    void fullGame_data();
    void fullGame();
};

void TestGame::classStructure()
{
    QVERIFY2(hasPublicIntConstructor, "Game(int) constructor must be public");
    QVERIFY2(hasNoDefaultConstructor, "Game should only have the Game(int) constructor");
    QVERIFY2(playIsPublicVoid, "play() must be public and return void");
    QVERIFY2(!printGameResultIsPublic, "printGameResult() must be private");
    QVERIFY2(!maxNumberIsPublic, "maxNumber must be private");
    QVERIFY2(!playerGuessIsPublic, "playerGuess must be private");
    QVERIFY2(!randomNumberIsPublic, "randomNumber must be private");
    QVERIFY2(!numOfGuessesIsPublic, "numOfGuesses must be private");
}

void TestGame::fullGame_data()
{
    QTest::addColumn<int>("max");
    QTest::addColumn<GuessOrder>("order");

    QTest::newRow("max 10, guesses 1,2,3...") << 10 << GuessOrder(ascending);
    QTest::newRow("max 10, guesses 10,9,8...") << 10 << GuessOrder(descending);
    QTest::newRow("max 1, guess 1") << 1 << GuessOrder(ascending);
    QTest::newRow("max 100, guesses 1,2,3...") << 100 << GuessOrder(ascending);
    QTest::newRow("max 37, guesses 37,36,35...") << 37 << GuessOrder(descending);
}

void TestGame::fullGame()
{
    QFETCH(int, max);
    QFETCH(GuessOrder, order);

    const std::vector<int> guesses = order(max);

    // Play several times so that different secret numbers get tested.
    for (int round = 1; round <= 20; ++round) {
        const GameRun run = runGame(max, guesses);
        const std::vector<std::string> actual = splitLines(run.output);

        if (run.ranOutOfInput) {
            QFAIL(qPrintable(QString("play() kept asking for guesses after all numbers 1-%1 "
                                     "were guessed. It should stop at the right answer.\n"
                                     "  Output was:\n%2")
                                 .arg(max)
                                 .arg(QString::fromStdString(joinLines(actual)))));
        }

        // Find the secret number whose expected output matches best.
        std::vector<std::string> best;
        size_t bestPrefix = 0;
        bool matched = false;
        for (int n = 1; n <= max && !matched; ++n) {
            std::vector<std::string> exp = expectedLines(max, n, guesses);
            if (exp == actual) {
                matched = true;
                break;
            }
            size_t prefix = 0;
            while (prefix < exp.size() && prefix < actual.size() && exp[prefix] == actual[prefix])
                ++prefix;
            if (best.empty() || prefix > bestPrefix) {
                bestPrefix = prefix;
                best = exp;
            }
        }

        if (!matched) {
            const size_t i = bestPrefix;
            const QString exp = i < best.size() ? QString::fromStdString(best[i])
                                                : QString("<no more lines>");
            const QString act = i < actual.size() ? QString::fromStdString(actual[i])
                                                  : QString("<no more lines>");
            QFAIL(qPrintable(QString("Output differs on line %1 (round %2)\n"
                                     "  Expected: \"%3\"\n"
                                     "  Actual:   \"%4\"\n"
                                     "  Expected output:\n%5"
                                     "  Actual output:\n%6")
                                 .arg(i + 1)
                                 .arg(round)
                                 .arg(exp, act)
                                 .arg(QString::fromStdString(joinLines(best)),
                                      QString::fromStdString(joinLines(actual)))));
        }
    }
}

QTEST_APPLESS_MAIN(TestGame)
#include "tst_game.moc"
