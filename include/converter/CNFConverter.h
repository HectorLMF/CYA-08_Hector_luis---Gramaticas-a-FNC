#ifndef CNF_CONVERTER_H
#define CNF_CONVERTER_H

#include "GrammarTransformer.h"
#include <map>

namespace grammar_cnf {
namespace converter {

/**
 * @brief Converts a grammar to Chomsky Normal Form (CNF).
 *
 * This transformer performs the final step of CNF conversion by ensuring
 * all productions are in the form A -> BC (two non-terminals) or A -> a (single terminal).
 * It introduces new non-terminals as needed and splits long productions.
 */
class CNFConverter : public GrammarTransformer {
 public:
  /**
   * @brief Constructs a CNFConverter.
   * @param verbose If true, prints detailed information about the process
   */
  explicit CNFConverter(bool verbose = false);

  /**
   * @brief Converts the grammar to Chomsky Normal Form.
   * @param grammar Reference to the grammar to transform
   * @return true if transformation was successful, false otherwise
   */
  bool transform(model::Grammar& grammar) override;

  /**
   * @brief Gets the name of this transformation.
   * @return "CNF Conversion"
   */
  std::string getName() const override;

  /**
   * @brief Gets a detailed description of this transformation.
   * @return String describing what this transformation does
   */
  std::string getDescription() const override;

 private:
  bool verbose_;                              ///< Whether to print verbose output
  int terminalCounter_;                       ///< Counter for new terminal non-terminals
  int nonTerminalCounter_;                    ///< Counter for new intermediate non-terminals
  std::map<std::string, std::string> terminalMap_; ///< Maps terminals to their non-terminals

  /**
   * @brief Replaces terminals in productions with new non-terminals.
   * @param grammar The grammar to modify
   * @return Number of new non-terminals created for terminals
   */
  int replaceTerminalsWithNonTerminals(model::Grammar& grammar);

  /**
   * @brief Splits productions longer than 2 symbols into binary productions.
   * @param grammar The grammar to modify
   * @return Number of new intermediate non-terminals created
   */
  int splitLongProductions(model::Grammar& grammar);

  /**
   * @brief Creates a new non-terminal for a terminal symbol.
   * @param terminal The terminal symbol
   * @return The new non-terminal name
   */
  std::string createTerminalNonTerminal(const std::string& terminal);

  /**
   * @brief Creates a new intermediate non-terminal.
   * @return The new intermediate non-terminal name
   */
  std::string createIntermediateNonTerminal();

  /**
   * @brief Splits a single production into multiple binary productions.
   * @param production The production to split
   * @param grammar The grammar to add new non-terminals to
   * @return Vector of new binary productions
   */
  std::vector<model::Production> splitProduction(const model::Production& production,
                                                model::Grammar& grammar);

  /**
   * @brief Checks if a production needs terminal replacement.
   * @param production The production to check
   * @param grammar The grammar containing the production
   * @return true if terminals need to be replaced, false otherwise
   */
  bool needsTerminalReplacement(const model::Production& production,
                               const model::Grammar& grammar) const;

  /**
   * @brief Resets internal counters and maps for a new conversion.
   */
  void reset();
};

}  // namespace converter
}  // namespace grammar_cnf

#endif  // CNF_CONVERTER_H
