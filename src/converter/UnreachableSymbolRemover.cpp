#include "../../include/converter/UnreachableSymbolRemover.h"
#include <iostream>
#include <algorithm>

namespace grammar_cnf {
namespace converter {

UnreachableSymbolRemover::UnreachableSymbolRemover(bool verbose)
    : verbose_(verbose) {}

bool UnreachableSymbolRemover::transform(model::Grammar& grammar) {
  if (!validateGrammar(grammar)) {
    return false;
  }

  logProgress("Starting unreachable symbol removal...");

  // Find all reachable symbols from start symbol
  std::set<std::string> reachableSymbols = findReachableSymbols(grammar);

  if (verbose_) {
    printUnreachableSymbols(grammar, reachableSymbols);
  }

  // Remove unreachable productions
  int removedProductions = removeUnreachableProductions(grammar, reachableSymbols);

  // Update symbol sets
  updateSymbolSets(grammar, reachableSymbols);

  logProgress("Removed " + std::to_string(removedProductions) + " unreachable productions");
  return true;
}

std::string UnreachableSymbolRemover::getName() const {
  return "Unreachable Symbol Removal";
}

std::string UnreachableSymbolRemover::getDescription() const {
  return "Removes symbols and productions that cannot be reached from the start symbol";
}

std::set<std::string> UnreachableSymbolRemover::findReachableSymbols(const model::Grammar& grammar) const {
  std::set<std::string> visited;
  std::set<std::string> reachable;

  dfsReachable(grammar.getStartSymbol(), grammar, visited, reachable);

  return reachable;
}

void UnreachableSymbolRemover::dfsReachable(const std::string& symbol,
                                           const model::Grammar& grammar,
                                           std::set<std::string>& visited,
                                           std::set<std::string>& reachable) const {
  if (visited.find(symbol) != visited.end()) {
    return;
  }

  visited.insert(symbol);
  reachable.insert(symbol);

  // Explore all productions from this symbol
  for (const auto& production : grammar.getProductions()) {
    if (production.getLeft() == symbol) {
      for (const auto& rightSymbol : production.getRight()) {
        // Skip epsilon symbol
        if (rightSymbol == "&") {
          continue;
        }

        reachable.insert(rightSymbol);

        // If it's a non-terminal, recursively explore
        if (grammar.isNonTerminal(rightSymbol)) {
          dfsReachable(rightSymbol, grammar, visited, reachable);
        }
      }
    }
  }
}

int UnreachableSymbolRemover::removeUnreachableProductions(model::Grammar& grammar,
                                                          const std::set<std::string>& reachableSymbols) const {
  int removedCount = 0;
  auto productions = grammar.getProductions();

  auto it = productions.begin();
  while (it != productions.end()) {
    // Remove production if left side is unreachable
    if (reachableSymbols.find(it->getLeft()) == reachableSymbols.end()) {
      it = productions.erase(it);
      removedCount++;
    } else {
      ++it;
    }
  }

  grammar.setProductions(productions);
  return removedCount;
}

void UnreachableSymbolRemover::updateSymbolSets(model::Grammar& grammar,
                                               const std::set<std::string>& reachableSymbols) const {
  // Filter non-terminals
  auto nonTerminals = grammar.getNonTerminals();
  nonTerminals.erase(
    std::remove_if(nonTerminals.begin(), nonTerminals.end(),
                   [&reachableSymbols](const std::string& nt) {
                     return reachableSymbols.find(nt) == reachableSymbols.end();
                   }),
    nonTerminals.end()
  );

  // Filter terminals
  auto terminals = grammar.getTerminals();
  terminals.erase(
    std::remove_if(terminals.begin(), terminals.end(),
                   [&reachableSymbols](char t) {
                     return reachableSymbols.find(std::string(1, t)) == reachableSymbols.end();
                   }),
    terminals.end()
  );

  grammar.setNonTerminals(nonTerminals);
  grammar.setTerminals(terminals);
}

void UnreachableSymbolRemover::printUnreachableSymbols(const model::Grammar& grammar,
                                                      const std::set<std::string>& reachableSymbols) const {
  std::cout << "Non-terminals not reachable from " << grammar.getStartSymbol() << ": {";

  bool first = true;
  for (const auto& nt : grammar.getNonTerminals()) {
    if (nt != grammar.getStartSymbol() &&
        reachableSymbols.find(nt) == reachableSymbols.end()) {
      if (!first) std::cout << ", ";
      std::cout << nt;
      first = false;
    }
  }
  std::cout << "}" << std::endl;

  if (verbose_) {
    std::cout << "Reachable symbols: {";
    first = true;
    for (const auto& symbol : reachableSymbols) {
      if (!first) std::cout << ", ";
      std::cout << symbol;
      first = false;
    }
    std::cout << "}" << std::endl;
  }
}

}  // namespace converter
}  // namespace grammar_cnf
