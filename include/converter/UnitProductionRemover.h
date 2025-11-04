#ifndef UNIT_PRODUCTION_REMOVER_H
#define UNIT_PRODUCTION_REMOVER_H

#include "GrammarTransformer.h"
#include <set>
#include <map>

namespace grammar_cnf {
namespace converter {

/**
 * @brief Removes unit productions from a context-free grammar.
 *
 * This transformer eliminates all unit productions (A -> B where B is a non-terminal)
 * from the grammar while preserving the language generated. It uses the standard
 * algorithm of finding unit pairs and replacing them with equivalent non-unit productions.
 */
class UnitProductionRemover : public GrammarTransformer {
 public:
  /**
   * @brief Constructs a UnitProductionRemover.
   * @param verbose If true, prints detailed information about the process
   */
  explicit UnitProductionRemover(bool verbose = false);

  /**
   * @brief Removes unit productions from the grammar.
   * @param grammar Reference to the grammar to transform
   * @return true if transformation was successful, false otherwise
   */
  bool transform(model::Grammar& grammar) override;

  /**
   * @brief Gets the name of this transformation.
   * @return "Unit Production Removal"
   */
  std::string getName() const override;

  /**
   * @brief Gets a detailed description of this transformation.
   * @return String describing what this transformation does
   */
  std::string getDescription() const override;

 private:
  bool verbose_;  ///< Whether to print verbose output

  /**
   * @brief Finds all unit pairs in the grammar.
   * @param grammar The grammar to analyze
   * @return Set of unit pairs (A, B) where A ->* B through unit productions
   */
  std::set<std::pair<std::string, std::string>> findUnitPairs(const model::Grammar& grammar) const;

  /**
   * @brief Generates new non-unit productions from unit pairs.
   * @param grammar The grammar to analyze
   * @param unitPairs Set of unit pairs found
   * @return Vector of new non-unit productions
   */
  std::vector<model::Production> generateNonUnitProductions(
      const model::Grammar& grammar,
      const std::set<std::pair<std::string, std::string>>& unitPairs) const;

  /**
   * @brief Removes all unit productions from the grammar.
   * @param grammar The grammar to modify
   * @return Number of unit productions removed
   */
  int removeUnitProductions(model::Grammar& grammar) const;

  /**
   * @brief Checks if a production is a unit production.
   * @param production The production to check
   * @param grammar The grammar containing the production
   * @return true if it's a unit production, false otherwise
   */
  bool isUnitProduction(const model::Production& production, const model::Grammar& grammar) const;

  /**
   * @brief Prints information about unit pairs if verbose mode is on.
   * @param unitPairs Set of unit pairs found
   */
  void printUnitPairs(const std::set<std::pair<std::string, std::string>>& unitPairs) const;
};

}  // namespace converter
}  // namespace grammar_cnf

#endif  // UNIT_PRODUCTION_REMOVER_H
