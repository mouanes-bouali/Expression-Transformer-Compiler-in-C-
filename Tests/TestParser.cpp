//Mouanes Bouali, VUT FIT Brno, xboualm00
// generated with Claude LLM

#include <cstdio>
#define CATCH_CONFIG_MAIN

#include "../src/Parser.hpp"
#include "catch.hpp"

TEST_CASE("Test: add with mul and sub and pow") {
    std::string input = "begin add(5, mul(3, sub(10, pow(6, 4)))) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "5 + 3 * (10 - 6^4)");
}

TEST_CASE("Test: pow right-associative, left child needs parens") {
    std::string input = "begin pow(pow(2,3),1) end";
    auto scanner = Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "(2^3)^1");
}

TEST_CASE("Test: tern simple") {
    std::string input = "begin tern(5e2, 2.7, 1) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "5e2?2.7:1");
}

TEST_CASE("Test: tern nested in middle, no parens needed") {
    std::string input = "begin tern(1, tern(2, 3, 4), 5) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "1?2?3:4:5");
}

TEST_CASE("Test: mul higher priority than add, no parens on left") {
    std::string input = "begin add(mul(2, 3), 4) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "2 * 3 + 4");
}

TEST_CASE("Test: add lower priority than mul, parens needed") {
    std::string input = "begin mul(add(2, 3), 4) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "(2 + 3) * 4");
}

TEST_CASE("Test: same priority left-assoc, left child no parens") {
    std::string input = "begin sub(sub(10, 5), 2) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "10 - 5 - 2");
}

TEST_CASE("Test: same priority left-assoc, right child needs parens") {
    std::string input = "begin sub(10, sub(5, 2)) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "10 - (5 - 2)");
}

TEST_CASE("Test: pow same priority right-assoc, right child no parens") {
    std::string input = "begin pow(2, pow(3, 4)) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "2^3^4");
}

TEST_CASE("Test: pow same priority right-assoc, left child needs parens") {
    std::string input = "begin pow(pow(2, 3), 4) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "(2^3)^4");
}

TEST_CASE("Test: tern with nested tern in right child") {
    std::string input = "begin tern(1, 2, tern(3, 4, 5)) end";
    auto scanner =  Scanner(input, ErrorHandler());
    Parser parser(scanner);
    parser.startParsing();
    REQUIRE(parser.getExpression() == "1?2:3?4:5");
}   