#include "../../include/converter/GrammarCNFPipeline.h"
#include "../../include/converter/UnreachableSymbolRemover.h"
#include "../../include/converter/EpsilonProductionRemover.h"
#include "../../include/converter/UnitProductionRemover.h"
#include "../../include/converter/CNFConverter.h"
#include <iostream>

namespace grammar_cnf {
namespace converter {

GrammarCNFPipeline::GrammarCNFPipeline(bool verbose) : verbose_(verbose) {
  initializePipeline();
}

bool GrammarCNFPipeline::convertToCNF(model::Grammar& grammar) {
  if (!validateInputGrammar(grammar)) {
    logProgress("Error: Input grammar is not valid for CNF conversion");
    return false;
  }

  logProgress("Starting CNF conversion pipeline...");
  logProgress("Original grammar has " + std::to_string(grammar.getProductions().size()) + " productions");

  // Apply each transformation in sequence
  for (size_t i = 0; i < transformers_.size(); ++i) {
    logProgress("\nStep " + std::to_string(i + 1) + "/" + std::to_string(transformers_.size()) +
               ": " + transformers_[i]->getName());

    if (!transformers_[i]->transform(grammar)) {
      logProgress("Error: Transformation failed at step " + std::to_string(i + 1));
      return false;
    }

    logProgress("After step " + std::to_string(i + 1) + ": " +
               std::to_string(grammar.getProductions().size()) + " productions");
  }

  // Validate the result
  if (!validateOutputGrammar(grammar)) {
    logProgress("Warning: Output grammar may not be in proper CNF");
    return false;
  }

  logProgress("\nCNF conversion completed successfully!");
  logProgress("Final grammar has " + std::to_string(grammar.getProductions().size()) + " productions");
  return true;
}

std::string GrammarCNFPipeline::getStepName(size_t stepIndex) const {
  if (stepIndex < transformers_.size()) {
    return transformers_[stepIndex]->getName();
  }
  return "";
}

void GrammarCNFPipeline::setVerbose(bool verbose) {
  verbose_ = verbose;
  // Note: Individual transformer verbosity would need to be set separately
  // if they supported runtime verbosity changes
}

bool GrammarCNFPipeline::validateInputGrammar(const model::Grammar& grammar) const {
  // Basic validation
  if (!grammar.isValid()) {
    return false;
  }

  // Check if grammar has productions
  if (grammar.getProductions().empty()) {
    logProgress("Error: Grammar has no productions");
    return false;
  }

  // Check if start symbol has productions
  bool startSymbolHasProductions = false;
  for (const auto& production : grammar.getProductions()) {
    if (production.getLeft() == grammar.getStartSymbol()) {
      startSymbolHasProductions = true;
      break;
    }
  }

  if (!startSymbolHasProductions) {
    logProgress("Error: Start symbol has no productions");
    return false;
  }

  return true;
}

bool GrammarCNFPipeline::validateOutputGrammar(const model::Grammar& grammar) const {
  return grammar.isInCNF();
}

void GrammarCNFPipeline::initializePipeline() {
  // Create transformation pipeline in correct order
  transformers_.push_back(std::make_unique<UnreachableSymbolRemover>(verbose_));
  transformers_.push_back(std::make_unique<EpsilonProductionRemover>(verbose_));
  transformers_.push_back(std::make_unique<UnitProductionRemover>(verbose_));
  transformers_.push_back(std::make_unique<CNFConverter>(verbose_));
}

void GrammarCNFPipeline::logProgress(const std::string& message) const {
  if (verbose_) {
    std::cout << "[CNF Pipeline] " << message << std::endl;
  }
}

}  // namespace converter
}  // namespace grammar_cnf
