#include "../../include/converter/CNFConverter.h"
#include <iostream>
#include <algorithm>

namespace grammar_cnf {
namespace converter {

CNFConverter::CNFConverter(bool verbose)
    : verbose_(verbose), terminalCounter_(1), nonTerminalCounter_(1) {}

bool CNFConverter::transform(model::Grammar& grammar) {
  if (!validateGrammar(grammar)) {
    return false;
  }

  logProgress("Starting CNF conversion...");
  reset();

  // Step 1: Replace terminals in mixed productions with new non-terminals
  int terminalReplacements = replaceTerminalsWithNonTerminals(grammar);

  // Step 2: Split productions longer than 2 symbols
  int intermediateNTs = splitLongProductions(grammar);

  logProgress("Created " + std::to_string(terminalReplacements) +
             " terminal non-terminals and " + std::to_string(intermediateNTs) +
             " intermediate non-terminals");

  if (verbose_) {
    logProgress("Grammar after CNF conversion:");
    std::cout << grammar.toString() << std::endl;
  }

  // Verify CNF
  if (grammar.isInCNF()) {
    logProgress("Grammar successfully converted to CNF");
    return true;
  } else {
    logProgress("Warning: Grammar may not be fully in CNF");
    // Print problematic productions for debugging
    if (verbose_) {
      logProgress("Productions not in CNF:");
      for (const auto& production : grammar.getProductions()) {
        if (!production.isInCNF(grammar.getTerminals(), grammar.getNonTerminals())) {
          std::cout << "  " << production.toString() << std::endl;
        }
      }
    }
    return false;
  }
}

std::string CNFConverter::getName() const {
  return "CNF Conversion";
}

std::string CNFConverter::getDescription() const {
  return "Converts grammar to Chomsky Normal Form (A -> BC or A -> a)";
}

int CNFConverter::replaceTerminalsWithNonTerminals(model::Grammar& grammar) {
  std::vector<model::Production> newProductions;
  std::vector<model::Production> modifiedProductions;
  int replacementCount = 0;

  for (const auto& production : grammar.getProductions()) {
    if (needsTerminalReplacement(production, grammar)) {
      // Create new production with terminal replacements
      std::vector<std::string> newRight;

      for (const auto& symbol : production.getRight()) {
        if (grammar.isTerminal(symbol)) {
          // Replace terminal with non-terminal
          std::string terminalNT = createTerminalNonTerminal(symbol);
          newRight.push_back(terminalNT);

          // Add new non-terminal to grammar
          grammar.addNonTerminal(terminalNT);

          // Add new production for terminal
          model::Production terminalProduction(terminalNT, {symbol});
          newProductions.push_back(terminalProduction);
          replacementCount++;
        } else {
          newRight.push_back(symbol);
        }
      }

      // Create modified production
      modifiedProductions.emplace_back(production.getLeft(), newRight);
    } else {
      modifiedProductions.push_back(production);
    }
  }

  // Update grammar with modified and new productions
  modifiedProductions.insert(modifiedProductions.end(), newProductions.begin(), newProductions.end());
  grammar.setProductions(modifiedProductions);

  return replacementCount;
}

int CNFConverter::splitLongProductions(model::Grammar& grammar) {
  std::vector<model::Production> newProductions;
  auto productions = grammar.getProductions();
  int intermediateCount = 0;

  auto it = productions.begin();
  while (it != productions.end()) {
    if (it->getRight().size() > 2) {
      // Split this production
      auto splitProds = splitProduction(*it, grammar);
      newProductions.insert(newProductions.end(), splitProds.begin(), splitProds.end());
      intermediateCount += splitProds.size() - 1; // -1 because original is replaced

      it = productions.erase(it);
    } else {
      ++it;
    }
  }

  // Add new productions
  productions.insert(productions.end(), newProductions.begin(), newProductions.end());
  grammar.setProductions(productions);

  return intermediateCount;
}

std::string CNFConverter::createTerminalNonTerminal(const std::string& terminal) {
  if (terminalMap_.find(terminal) == terminalMap_.end()) {
    std::string newNT = "T" + std::to_string(terminalCounter_++);
    terminalMap_[terminal] = newNT;
    return newNT;
  }
  return terminalMap_[terminal];
}

std::string CNFConverter::createIntermediateNonTerminal() {
  return "N" + std::to_string(nonTerminalCounter_++);
}

std::vector<model::Production> CNFConverter::splitProduction(const model::Production& production,
                                                           model::Grammar& grammar) {
  std::vector<model::Production> result;
  const auto& rightSide = production.getRight();

  if (rightSide.size() <= 2) {
    result.push_back(production);
    return result;
  }

  std::string currentLeft = production.getLeft();

  // Create intermediate productions: A -> B N1, N1 -> C N2, ..., Nn-1 -> Y Z
  for (size_t i = 0; i < rightSide.size() - 2; ++i) {
    std::string intermediateNT = createIntermediateNonTerminal();
    grammar.addNonTerminal(intermediateNT);

    result.emplace_back(currentLeft, std::vector<std::string>{rightSide[i], intermediateNT});
    currentLeft = intermediateNT;
  }

  // Final production
  result.emplace_back(currentLeft,
                     std::vector<std::string>{rightSide[rightSide.size()-2],
                                             rightSide[rightSide.size()-1]});

  return result;
}

bool CNFConverter::needsTerminalReplacement(const model::Production& production,
                                          const model::Grammar& grammar) const {
  // Only replace terminals in productions with more than one symbol on the right
  if (production.getRight().size() <= 1) {
    return false;
  }

  // Check if there are any terminals
  for (const auto& symbol : production.getRight()) {
    if (grammar.isTerminal(symbol)) {
      return true;
    }
  }

  return false;
}

void CNFConverter::reset() {
  terminalCounter_ = 1;
  nonTerminalCounter_ = 1;
  terminalMap_.clear();
}

}  // namespace converter
}  // namespace grammar_cnf
