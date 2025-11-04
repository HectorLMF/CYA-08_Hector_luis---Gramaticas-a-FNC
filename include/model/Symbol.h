#ifndef SYMBOL_H
#define SYMBOL_H

#include <string>

namespace grammar_cnf {
namespace model {

/**
 * @brief Represents a symbol in a context-free grammar.
 *
 * A symbol can be either terminal or non-terminal. This class provides
 * type safety and clear distinction between different symbol types.
 */
class Symbol {
 public:
  /**
   * @brief Enumeration for symbol types.
   */
  enum class Type { TERMINAL, NON_TERMINAL };

  /**
   * @brief Constructs a symbol with given value and type.
   * @param value The string representation of the symbol
   * @param type The type of the symbol (terminal or non-terminal)
   */
  Symbol(const std::string& value, Type type);

  /**
   * @brief Gets the string value of the symbol.
   * @return The symbol's string representation
   */
  const std::string& getValue() const { return value_; }

  /**
   * @brief Gets the type of the symbol.
   * @return The symbol type (terminal or non-terminal)
   */
  Type getType() const { return type_; }

  /**
   * @brief Checks if the symbol is terminal.
   * @return true if the symbol is terminal, false otherwise
   */
  bool isTerminal() const { return type_ == Type::TERMINAL; }

  /**
   * @brief Checks if the symbol is non-terminal.
   * @return true if the symbol is non-terminal, false otherwise
   */
  bool isNonTerminal() const { return type_ == Type::NON_TERMINAL; }

  /**
   * @brief Equality operator for symbols.
   * @param other The other symbol to compare with
   * @return true if symbols are equal, false otherwise
   */
  bool operator==(const Symbol& other) const;

  /**
   * @brief Less than operator for symbol ordering.
   * @param other The other symbol to compare with
   * @return true if this symbol is less than other, false otherwise
   */
  bool operator<(const Symbol& other) const;

 private:
  std::string value_;  ///< String representation of the symbol
  Type type_;          ///< Type of the symbol (terminal or non-terminal)
};

}  // namespace model
}  // namespace grammar_cnf

#endif  // SYMBOL_H
