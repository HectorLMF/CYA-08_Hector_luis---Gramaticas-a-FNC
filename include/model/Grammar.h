#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <string>
#include <vector>
#include <set>
#include "Production.h"

namespace grammar_cnf {
namespace model {

/**
 * @brief Represents a context-free grammar.
 *
 * A context-free grammar G = (V, Σ, P, S) where:
 * - V is a finite set of non-terminal symbols
 * - Σ is a finite set of terminal symbols
 * - P is a finite set of production rules
 * - S is the start symbol (element of V)
 */
class Grammar {
 public:
  /**
   * @brief Default constructor for Grammar.
   */
  Grammar() = default;

  /**
   * @brief Constructs a grammar with given components.
   * @param terminals Set of terminal symbols
   * @param nonTerminals Set of non-terminal symbols
   * @param startSymbol The start symbol of the grammar
   * @param productions Set of production rules
   */
  Grammar(const std::vector<char>& terminals,
          const std::vector<std::string>& nonTerminals,
          const std::string& startSymbol,
          const std::vector<Production>& productions);

  // Getters
  const std::vector<char>& getTerminals() const { return terminals_; }
  const std::vector<std::string>& getNonTerminals() const { return nonTerminals_; }
  const std::string& getStartSymbol() const { return startSymbol_; }
  const std::vector<Production>& getProductions() const { return productions_; }

  // Setters
  void setTerminals(const std::vector<char>& terminals) { terminals_ = terminals; }
  void setNonTerminals(const std::vector<std::string>& nonTerminals) { nonTerminals_ = nonTerminals; }
  void setStartSymbol(const std::string& startSymbol) { startSymbol_ = startSymbol; }
  void setProductions(const std::vector<Production>& productions) { productions_ = productions; }

  /**
   * @brief Adds a terminal symbol to the grammar.
   * @param terminal The terminal symbol to add
   */
  void addTerminal(char terminal);

  /**
   * @brief Adds a non-terminal symbol to the grammar.
   * @param nonTerminal The non-terminal symbol to add
   */
  void addNonTerminal(const std::string& nonTerminal);

  /**
   * @brief Adds a production rule to the grammar.
   * @param production The production rule to add
   */
  void addProduction(const Production& production);

  /**
   * @brief Removes a production rule from the grammar.
   * @param production The production rule to remove
   */
  void removeProduction(const Production& production);

  /**
   * @brief Checks if a symbol is a terminal.
   * @param symbol The symbol to check
   * @return true if the symbol is terminal, false otherwise
   */
  bool isTerminal(const std::string& symbol) const;

  /**
   * @brief Checks if a symbol is a non-terminal.
   * @param symbol The symbol to check
   * @return true if the symbol is non-terminal, false otherwise
   */
  bool isNonTerminal(const std::string& symbol) const;

  /**
   * @brief Gets all symbols that can be derived from a given non-terminal.
   * @param nonTerminal The non-terminal to analyze
   * @return Set of symbols reachable from the given non-terminal
   */
  std::set<std::string> getReachableSymbols(const std::string& nonTerminal) const;

  /**
   * @brief Gets all non-terminals that can reach the given symbol.
   * @param symbol The target symbol
   * @return Set of non-terminals that can derive the given symbol
   */
  std::set<std::string> getGeneratingSymbols(const std::string& symbol) const;

  /**
   * @brief Checks if the grammar is in Chomsky Normal Form.
   * @return true if all productions are in CNF, false otherwise
   */
  bool isInCNF() const;

  /**
   * @brief Gets the string representation of the grammar.
   * @return String representation showing all components
   */
  std::string toString() const;

  /**
   * @brief Validates the grammar for consistency.
   * @return true if the grammar is valid, false otherwise
   */
  bool isValid() const;

 private:
  std::vector<char> terminals_;              ///< Set of terminal symbols
  std::vector<std::string> nonTerminals_;    ///< Set of non-terminal symbols
  std::string startSymbol_;                  ///< Start symbol of the grammar
  std::vector<Production> productions_;      ///< Set of production rules

  /**
   * @brief Helper method for reachability analysis using DFS.
   * @param symbol Current symbol being analyzed
   * @param visited Set of already visited symbols
   * @param reachable Set of reachable symbols found so far
   */
  void dfsReachable(const std::string& symbol,
                   std::set<std::string>& visited,
                   std::set<std::string>& reachable) const;
};

}  // namespace model
}  // namespace grammar_cnf

#endif  // GRAMMAR_H
