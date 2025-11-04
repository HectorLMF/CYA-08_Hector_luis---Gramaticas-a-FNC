#ifndef GRAMMAR_CNF_PIPELINE_H
#define GRAMMAR_CNF_PIPELINE_H

#include "../model/Grammar.h"
#include "GrammarTransformer.h"
#include <memory>
#include <vector>

namespace grammar_cnf {
namespace converter {

/**
 * @brief Pipeline for converting a grammar to Chomsky Normal Form.
 *
 * This class orchestrates the complete CNF conversion process by applying
 * a series of transformations in the correct order:
 * 1. Remove unreachable symbols
 * 2. Remove epsilon productions
 * 3. Remove unit productions
 * 4. Convert to CNF format
 */
class GrammarCNFPipeline {
 public:
  /**
   * @brief Constructs a CNF conversion pipeline.
   * @param verbose If true, prints detailed information about each step
   */
  explicit GrammarCNFPipeline(bool verbose = false);

  /**
   * @brief Destructor.
   */
  ~GrammarCNFPipeline() = default;

  /**
   * @brief Converts the given grammar to Chomsky Normal Form.
   * @param grammar Reference to the grammar to convert
   * @return true if conversion was successful, false otherwise
   */
  bool convertToCNF(model::Grammar& grammar);

  /**
   * @brief Gets the number of transformation steps in the pipeline.
   * @return Number of transformation steps
   */
  size_t getStepCount() const { return transformers_.size(); }

  /**
   * @brief Gets the name of a specific transformation step.
   * @param stepIndex Index of the step (0-based)
   * @return Name of the transformation, or empty string if index is invalid
   */
  std::string getStepName(size_t stepIndex) const;

  /**
   * @brief Enables or disables verbose output for all transformers.
   * @param verbose If true, enables verbose output
   */
  void setVerbose(bool verbose);

  /**
   * @brief Validates that the input grammar is suitable for CNF conversion.
   * @param grammar The grammar to validate
   * @return true if grammar is valid for conversion, false otherwise
   */
  bool validateInputGrammar(const model::Grammar& grammar) const;

  /**
   * @brief Validates that the output grammar is in proper CNF.
   * @param grammar The grammar to validate
   * @return true if grammar is in CNF, false otherwise
   */
  bool validateOutputGrammar(const model::Grammar& grammar) const;

 private:
  bool verbose_;  ///< Whether to print verbose output
  std::vector<std::unique_ptr<GrammarTransformer>> transformers_;  ///< Transformation pipeline

  /**
   * @brief Initializes the transformation pipeline.
   */
  void initializePipeline();

  /**
   * @brief Logs pipeline progress messages.
   * @param message The message to log
   */
  void logProgress(const std::string& message) const;
};

}  // namespace converter
}  // namespace grammar_cnf

#endif  // GRAMMAR_CNF_PIPELINE_H
