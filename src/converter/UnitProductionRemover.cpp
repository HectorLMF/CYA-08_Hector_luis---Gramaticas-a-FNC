#include "../../include/converter/UnitProductionRemover.h"
#include <iostream>
#include <algorithm>

namespace grammar_cnf {
namespace converter {

UnitProductionRemover::UnitProductionRemover(bool verbose)
    : verbose_(verbose) {}

bool UnitProductionRemover::transform(model::Grammar& grammar) {
  if (!validateGrammar(grammar)) {
    return false;
  }

  logProgress("Starting unit production removal...");

  // Find all unit pairs
  std::set<std::pair<std::string, std::string>> unitPairs = findUnitPairs(grammar);

  if (verbose_) {
    printUnitPairs(unitPairs);
  }

  // Generate new non-unit productions
  std::vector<model::Production> newProductions = generateNonUnitProductions(grammar, unitPairs);

  // Remove unit productions
  int removedCount = removeUnitProductions(grammar);

  // Add the new productions
  auto currentProductions = grammar.getProductions();
  currentProductions.insert(currentProductions.end(), newProductions.begin(), newProductions.end());

  // Remove duplicates
  std::sort(currentProductions.begin(), currentProductions.end());
  currentProductions.erase(std::unique(currentProductions.begin(), currentProductions.end()),
                          currentProductions.end());

  grammar.setProductions(currentProductions);

  logProgress("Removed " + std::to_string(removedCount) + " unit productions, added " +
             std::to_string(newProductions.size()) + " new productions");
  return true;
}

std::string UnitProductionRemover::getName() const {
  return "Unit Production Removal";
}

std::string UnitProductionRemover::getDescription() const {
  return "Removes unit productions (A -> B where B is non-terminal) while preserving the language";
}

std::set<std::pair<std::string, std::string>> UnitProductionRemover::findUnitPairs(const model::Grammar& grammar) const {
  std::set<std::pair<std::string, std::string>> unitPairs;

  // Find direct unit productions
  for (const auto& production : grammar.getProductions()) {
    if (isUnitProduction(production, grammar)) {
      unitPairs.insert({production.getLeft(), production.getRight()[0]});
    }
  }

  // Find transitive unit pairs using Floyd-Warshall-like approach
  bool changed = true;
  while (changed) {
    changed = false;
    std::set<std::pair<std::string, std::string>> newUnitPairs = unitPairs;

    for (const auto& [A, B] : unitPairs) {
      for (const auto& [C, D] : unitPairs) {
        if (B == C && newUnitPairs.find({A, D}) == newUnitPairs.end()) {
          newUnitPairs.insert({A, D});
          changed = true;
        }
      }
    }
    unitPairs = newUnitPairs;
  }

  return unitPairs;
}

std::vector<model::Production> UnitProductionRemover::generateNonUnitProductions(
    const model::Grammar& grammar,
    const std::set<std::pair<std::string, std::string>>& unitPairs) const {

  std::vector<model::Production> newProductions;

  for (const auto& [A, B] : unitPairs) {
    for (const auto& production : grammar.getProductions()) {
      if (production.getLeft() == B && !isUnitProduction(production, grammar)) {
        model::Production newProduction(A, production.getRight());

        // Avoid duplicates with existing productions
        bool isDuplicate = false;
        for (const auto& existing : grammar.getProductions()) {
          if (existing == newProduction) {
            isDuplicate = true;
            break;
          }
        }

        if (!isDuplicate) {
          newProductions.push_back(newProduction);
        }
      }
    }
  }

  return newProductions;
}

int UnitProductionRemover::removeUnitProductions(model::Grammar& grammar) const {
  auto productions = grammar.getProductions();
  int removedCount = 0;

  auto it = productions.begin();
  while (it != productions.end()) {
    if (isUnitProduction(*it, grammar)) {
      it = productions.erase(it);
      removedCount++;
    } else {
      ++it;
    }
  }

  grammar.setProductions(productions);
  return removedCount;
}

bool UnitProductionRemover::isUnitProduction(const model::Production& production,
                                           const model::Grammar& grammar) const {
  return production.getRight().size() == 1 &&
         grammar.isNonTerminal(production.getRight()[0]);
}

void UnitProductionRemover::printUnitPairs(const std::set<std::pair<std::string, std::string>>& unitPairs) const {
  std::cout << "Unit pairs found: {";
  bool first = true;
  for (const auto& [A, B] : unitPairs) {
    if (!first) std::cout << ", ";
    std::cout << "(" << A << " -> " << B << ")";
    first = false;
  }
  std::cout << "}" << std::endl;
}

}  // namespace converter
}  // namespace grammar_cnf
