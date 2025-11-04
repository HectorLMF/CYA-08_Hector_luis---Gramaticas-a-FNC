#include "../../include/io/GraFileHandler.h"
#include "../../include/model/Production.h"
#include <fstream>
#include <iostream>
#include <sstream>

namespace grammar_cnf {
namespace io {

bool GraFileHandler::loadFromFile(const std::string& filename,
                                 model::Grammar& grammar) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Cannot open file " << filename << " for reading." << std::endl;
    return false;
  }

  try {
    // Read terminals
    int numTerminals;
    file >> numTerminals;
    if (numTerminals < 0) {
      std::cerr << "Error: Invalid number of terminals in " << filename << std::endl;
      return false;
    }

    std::vector<char> terminals(numTerminals);
    for (int i = 0; i < numTerminals; ++i) {
      file >> terminals[i];
    }

    // Read non-terminals
    int numNonTerminals;
    file >> numNonTerminals;
    if (numNonTerminals < 1) {
      std::cerr << "Error: Invalid number of non-terminals in " << filename << std::endl;
      return false;
    }

    std::vector<std::string> nonTerminals(numNonTerminals);
    for (int i = 0; i < numNonTerminals; ++i) {
      file >> nonTerminals[i];
    }

    // First non-terminal is the start symbol
    std::string startSymbol = nonTerminals[0];

    // Read productions
    int numProductions;
    file >> numProductions;
    if (numProductions < 0) {
      std::cerr << "Error: Invalid number of productions in " << filename << std::endl;
      return false;
    }

    std::vector<model::Production> productions;
    std::string line;
    std::getline(file, line); // Consume the newline after numProductions

    for (int i = 0; i < numProductions; ++i) {
      std::getline(file, line);

      std::string leftSide;
      std::vector<std::string> rightSide;

      if (!parseProductionLine(line, leftSide, rightSide)) {
        std::cerr << "Error: Invalid production format at line " << (i + 1)
                  << " in file " << filename << std::endl;
        return false;
      }

      productions.emplace_back(leftSide, rightSide);
    }

    // Set the grammar data
    grammar.setTerminals(terminals);
    grammar.setNonTerminals(nonTerminals);
    grammar.setStartSymbol(startSymbol);
    grammar.setProductions(productions);

    return true;

  } catch (const std::exception& e) {
    std::cerr << "Error reading file " << filename << ": " << e.what() << std::endl;
    return false;
  }
}

bool GraFileHandler::saveToFile(const std::string& filename,
                               const model::Grammar& grammar) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Error: Cannot open file " << filename << " for writing." << std::endl;
    return false;
  }

  try {
    // Write terminals
    const auto& terminals = grammar.getTerminals();
    file << terminals.size() << "\n";
    for (const auto& terminal : terminals) {
      file << terminal << "\n";
    }

    // Write non-terminals
    const auto& nonTerminals = grammar.getNonTerminals();
    file << nonTerminals.size() << "\n";
    for (const auto& nonTerminal : nonTerminals) {
      file << nonTerminal << "\n";
    }

    // Write productions
    const auto& productions = grammar.getProductions();
    file << productions.size() << "\n";
    for (const auto& production : productions) {
      file << production.getLeft();
      for (const auto& symbol : production.getRight()) {
        file << " " << symbol;
      }
      file << "\n";
    }

    return true;

  } catch (const std::exception& e) {
    std::cerr << "Error writing file " << filename << ": " << e.what() << std::endl;
    return false;
  }
}

std::string GraFileHandler::getFormatDescription() const {
  return "Grammar file format (.gra): "
         "Terminals count, terminals, non-terminals count, non-terminals, "
         "productions count, productions";
}

bool GraFileHandler::validateFormat(const std::string& filename,
                                   int lineNumber,
                                   int expectedItems,
                                   int actualItems) const {
  if (expectedItems != actualItems) {
    std::cerr << "Error: Format validation failed in " << filename
              << " at line " << lineNumber
              << ". Expected " << expectedItems << " items, got " << actualItems << std::endl;
    return false;
  }
  return true;
}

bool GraFileHandler::parseProductionLine(const std::string& line,
                                        std::string& leftSide,
                                        std::vector<std::string>& rightSide) const {
  std::istringstream stream(line);
  std::string rightSideStr;

  // Read left-hand side
  if (!(stream >> leftSide)) {
    return false;
  }

  // Read right-hand side as a single string
  if (!(stream >> rightSideStr)) {
    return false;
  }

  // Parse each character in the right side as a separate symbol
  rightSide.clear();
  for (char c : rightSideStr) {
    rightSide.push_back(std::string(1, c));
  }

  // A production must have at least one symbol on the right side
  return !rightSide.empty();
}

}  // namespace io
}  // namespace grammar_cnf
