#include "../../include/model/Production.h"
#include <algorithm>
#include <sstream>

namespace grammar_cnf {
namespace model {

Production::Production(const std::string& left, const std::vector<std::string>& right)
    : left_(left), right_(right) {}

bool Production::isEpsilonProduction() const {
  return right_.size() == 1 && right_[0] == "&";
}

bool Production::isUnitProduction(const std::vector<std::string>& nonTerminals) const {
  return right_.size() == 1 &&
         std::find(nonTerminals.begin(), nonTerminals.end(), right_[0]) != nonTerminals.end();
}

bool Production::isInCNF(const std::vector<char>& terminals,
                        const std::vector<std::string>& nonTerminals) const {
  // CNF: A -> BC (two non-terminals) or A -> a (single terminal)
  if (right_.size() == 1) {
    // Check if it's a single terminal
    const std::string& symbol = right_[0];
    return symbol.size() == 1 &&
           std::find(terminals.begin(), terminals.end(), symbol[0]) != terminals.end();
  } else if (right_.size() == 2) {
    // Check if both are non-terminals
    return std::find(nonTerminals.begin(), nonTerminals.end(), right_[0]) != nonTerminals.end() &&
           std::find(nonTerminals.begin(), nonTerminals.end(), right_[1]) != nonTerminals.end();
  }
  return false;
}

std::string Production::toString() const {
  std::ostringstream oss;
  oss << left_ << " -> ";
  for (size_t i = 0; i < right_.size(); ++i) {
    if (i > 0) oss << " ";
    oss << right_[i];
  }
  return oss.str();
}

bool Production::operator==(const Production& other) const {
  return left_ == other.left_ && right_ == other.right_;
}

bool Production::operator<(const Production& other) const {
  if (left_ != other.left_) {
    return left_ < other.left_;
  }
  return right_ < other.right_;
}

}  // namespace model
}  // namespace grammar_cnf
