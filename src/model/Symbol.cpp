#include "../../include/model/Symbol.h"

namespace grammar_cnf {
namespace model {

Symbol::Symbol(const std::string& value, Type type)
    : value_(value), type_(type) {}

bool Symbol::operator==(const Symbol& other) const {
  return value_ == other.value_ && type_ == other.type_;
}

bool Symbol::operator<(const Symbol& other) const {
  if (type_ != other.type_) {
    return type_ < other.type_;
  }
  return value_ < other.value_;
}

}  // namespace model
}  // namespace grammar_cnf
