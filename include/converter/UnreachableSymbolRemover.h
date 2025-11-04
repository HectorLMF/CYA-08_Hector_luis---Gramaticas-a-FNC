#ifndef UNREACHABLE_SYMBOL_REMOVER_H
#define UNREACHABLE_SYMBOL_REMOVER_H

#include "GrammarTransformer.h"
#include <set>

namespace grammar_cnf {
namespace converter {

/**
 * @brief Removes unreachable symbols from a context-free grammar.
 *
 * This transformer identifies and removes symbols that cannot be reached
 * from the start symbol. A symbol is reachable if there exists a derivation
 * sequence from the start symbol that contains that symbol.
 */
class UnreachableSymbolRemover : public GrammarTransformer {
 public:
  /**
   * @brief Constructs an UnreachableSymbolRemover.
   * @param verbose If true, prints detailed information about removed symbols
   */
  explicit UnreachableSymbolRemover(bool verbose = false);

  /**
   * @brief Removes unreachable symbols from the grammar.
   * @param grammar Reference to the grammar to transform
   * @return true if transformation was successful, false otherwise
   */
  bool transform(model::Grammar& grammar) override;

  /**
   * @brief Gets the name of this transformation.
   * @return "Unreachable Symbol Removal"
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
   * @brief Finds all symbols reachable from the start symbol.
   * @param grammar The grammar to analyze
   * @return Set of all reachable symbols
   */
  std::set<std::string> findReachableSymbols(const model::Grammar& grammar) const;

  /**
   * @brief Performs depth-first search to find reachable symbols.
   * @param symbol Current symbol being explored
   * @param grammar The grammar being analyzed
   * @param visited Set of already visited symbols
   * @param reachable Set of reachable symbols found so far
   */
  void dfsReachable(const std::string& symbol,
                   const model::Grammar& grammar,
                   std::set<std::string>& visited,
                   std::set<std::string>& reachable) const;

  /**
   * @brief Removes unreachable productions from the grammar.
   * @param grammar The grammar to modify
   * @param reachableSymbols Set of symbols that are reachable
   * @return Number of productions removed
   */
  int removeUnreachableProductions(model::Grammar& grammar,
                                  const std::set<std::string>& reachableSymbols) const;

  /**
   * @brief Updates the grammar's symbol sets to remove unreachable symbols.
   * @param grammar The grammar to modify
   * @param reachableSymbols Set of symbols that are reachable
   */
  void updateSymbolSets(model::Grammar& grammar,
                       const std::set<std::string>& reachableSymbols) const;

  /**
   * @brief Prints information about unreachable symbols if verbose mode is on.
   * @param grammar The original grammar
   * @param reachableSymbols Set of reachable symbols
   */
  void printUnreachableSymbols(const model::Grammar& grammar,
                              const std::set<std::string>& reachableSymbols) const;
};

}  // namespace converter
}  // namespace grammar_cnf

#endif  // UNREACHABLE_SYMBOL_REMOVER_H
