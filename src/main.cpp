//Mouanes Bouali, VUT FIT Brno, xboualm00

#include <iostream>
#include <string>
#include "Parser.hpp"

int main(int argc, char* argv[]) {
  std::string source;

  if (argc > 1) {
    for (int i = 1; i < argc; i++) {
      if (i > 1) source += " ";
      source += argv[i];
    }
  } else {
    char c;
    while (std::cin.get(c)) {
      source += c;
    }
  }

  Scanner scanner(source, ErrorHandler());
  Parser parser(scanner);
  parser.startParsing();
  std::cout << parser.getExpression() << std::endl;

  return 0;
}   