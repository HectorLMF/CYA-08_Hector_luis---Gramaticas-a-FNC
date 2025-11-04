#include "../../include/model/Grammar.h"
#include <algorithm>
#include <sstream>

namespace grammar_cnf {
namespace model {

Grammar::Grammar(const std::vector<char>& terminals,
                const std::vector<std::string>& nonTerminals,
                const std::string& startSymbol,
                const std::vector<Production>& productions)
    : terminals_(terminals), nonTerminals_(nonTerminals),
      startSymbol_(startSymbol), productions_(productions) {}

void Grammar::addTerminal(char terminal) {
  if (std::find(terminals_.begin(), terminals_.end(), terminal) == terminals_.end()) {
    terminals_.push_back(terminal);
  }
}

void Grammar::addNonTerminal(const std::string& nonTerminal) {
  if (std::find(nonTerminals_.begin(), nonTerminals_.end(), nonTerminal) == nonTerminals_.end()) {
    nonTerminals_.push_back(nonTerminal);
  }
}

void Grammar::addProduction(const Production& production) {
  if (std::find(productions_.begin(), productions_.end(), production) == productions_.end()) {
    productions_.push_back(production);
  }
}

void Grammar::removeProduction(const Production& production) {
  productions_.erase(
    std::remove(productions_.begin(), productions_.end(), production),
    productions_.end()
  );
}

bool Grammar::isTerminal(const std::string& symbol) const {
  return symbol.size() == 1 &&
         std::find(terminals_.begin(), terminals_.end(), symbol[0]) != terminals_.end();
}

bool Grammar::isNonTerminal(const std::string& symbol) const {
  return std::find(nonTerminals_.begin(), nonTerminals_.end(), symbol) != nonTerminals_.end();
}

std::set<std::string> Grammar::getReachableSymbols(const std::string& nonTerminal) const {
  std::set<std::string> visited;
  std::set<std::string> reachable;
  dfsReachable(nonTerminal, visited, reachable);
  return reachable;
}

void Grammar::dfsReachable(const std::string& symbol,
                          std::set<std::string>& visited,
                          std::set<std::string>& reachable) const {
  if (visited.find(symbol) != visited.end()) {
    return;
  }

  visited.insert(symbol);
  reachable.insert(symbol);

  for (const auto& production : productions_) {
    if (production.getLeft() == symbol) {
      for (const auto& rightSymbol : production.getRight()) {
        if (isNonTerminal(rightSymbol)) {
          dfsReachable(rightSymbol, visited, reachable);
        } else {
          reachable.insert(rightSymbol);
        }
      }
    }
  }
}

std::set<std::string> Grammar::getGeneratingSymbols(const std::string& symbol) const {
  std::set<std::string> generating;

  // Find all non-terminals that have productions leading to the symbol
  for (const auto& production : productions_) {
    for (const auto& rightSymbol : production.getRight()) {
      if (rightSymbol == symbol) {
        generating.insert(production.getLeft());
        break;
      }
    }
  }

  return generating;
}

bool Grammar::isInCNF() const {
  for (const auto& production : productions_) {
    if (!production.isInCNF(terminals_, nonTerminals_)) {
      return false;
    }
  }
  return true;
}

std::string Grammar::toString() const {
  std::ostringstream oss;

  oss << "Terminals: {";
  for (size_t i = 0; i < terminals_.size(); ++i) {
    if (i > 0) oss << ", ";
    oss << terminals_[i];
  }
  oss << "}\n";

  oss << "Non-terminals: {";
  for (size_t i = 0; i < nonTerminals_.size(); ++i) {
    if (i > 0) oss << ", ";
    oss << nonTerminals_[i];
  }
  oss << "}\n";

  oss << "Start symbol: " << startSymbol_ << "\n";

  oss << "Productions:\n";
  for (const auto& production : productions_) {
    oss << "  " << production.toString() << "\n";
  }

  return oss.str();
}

bool Grammar::isValid() const {
  // Check if start symbol is in non-terminals
  if (std::find(nonTerminals_.begin(), nonTerminals_.end(), startSymbol_) == nonTerminals_.end()) {
    return false;
  }

  // Check if all production left sides are non-terminals
  for (const auto& production : productions_) {
    if (!isNonTerminal(production.getLeft())) {
      return false;
    }
  }

  return true;
}

}  // namespace model
}  // namespace grammar_cnf
