#ifndef GRAMMAR_TRANSFORMER_H
#define GRAMMAR_TRANSFORMER_H

#include "../model/Grammar.h"

namespace grammar_cnf {
namespace converter {

/**
 * @brief Abstract base class for grammar transformations.
 *
 * This class defines the interface for various grammar transformations.
 * Each transformation should be implemented as a separate concrete class
 * inheriting from this base class.
 */
class GrammarTransformer {
 public:
  /**
   * @brief Virtual destructor for proper inheritance.
   */
  virtual ~GrammarTransformer() = default;

  /**
   * @brief Applies the transformation to the given grammar.
   * @param grammar Reference to the grammar to transform
   * @return true if transformation was successful, false otherwise
   */
  virtual bool transform(model::Grammar& grammar) = 0;

  /**
   * @brief Gets the name of this transformation.
   * @return String describing the transformation
   */
  virtual std::string getName() const = 0;

  /**
   * @brief Gets a detailed description of what this transformation does.
   * @return String with detailed description
   */
  virtual std::string getDescription() const = 0;

 protected:
  /**
   * @brief Validates that the grammar is in a suitable state for transformation.
   * @param grammar The grammar to validate
   * @return true if grammar is valid for this transformation, false otherwise
   */
  virtual bool validateGrammar(const model::Grammar& grammar) const;

  /**
   * @brief Logs transformation progress (can be overridden for custom logging).
   * @param message The message to log
   */
  virtual void logProgress(const std::string& message) const;
};

}  // namespace converter
}  // namespace grammar_cnf

#endif  // GRAMMAR_TRANSFORMER_H
