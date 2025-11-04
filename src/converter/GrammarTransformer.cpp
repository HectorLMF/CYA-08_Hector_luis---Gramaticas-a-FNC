#include "../../include/converter/GrammarTransformer.h"
#include <iostream>

namespace grammar_cnf {
namespace converter {

bool GrammarTransformer::validateGrammar(const model::Grammar& grammar) const {
  return grammar.isValid();
}

void GrammarTransformer::logProgress(const std::string& message) const {
  std::cout << "[" << getName() << "] " << message << std::endl;
}

}  // namespace converter
}  // namespace grammar_cnf
