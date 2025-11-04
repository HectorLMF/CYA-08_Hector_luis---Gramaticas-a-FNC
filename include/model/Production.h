#ifndef PRODUCTION_H
#define PRODUCTION_H

#include <string>
#include <vector>

namespace grammar_cnf {
namespace model {

/**
 * @brief Represents a production rule in a context-free grammar.
 *
 * A production rule has the form A -> α, where A is a non-terminal symbol
 * (left-hand side) and α is a sequence of symbols (right-hand side).
 */
class Production {
 public:
  /**
   * @brief Default constructor for Production.
   */
  Production() = default;

  /**
   * @brief Constructs a production with given left and right sides.
   * @param left The left-hand side (non-terminal) of the production
   * @param right The right-hand side (sequence of symbols) of the production
   */
  Production(const std::string& left, const std::vector<std::string>& right);

  /**
   * @brief Gets the left-hand side of the production.
   * @return The left-hand side non-terminal symbol
   */
  const std::string& getLeft() const { return left_; }

  /**
   * @brief Gets the right-hand side of the production.
   * @return The right-hand side symbol sequence
   */
  const std::vector<std::string>& getRight() const { return right_; }

  /**
   * @brief Sets the left-hand side of the production.
   * @param left The new left-hand side symbol
   */
  void setLeft(const std::string& left) { left_ = left; }

  /**
   * @brief Sets the right-hand side of the production.
   * @param right The new right-hand side symbol sequence
   */
  void setRight(const std::vector<std::string>& right) { right_ = right; }

  /**
   * @brief Checks if this is an epsilon production (empty right-hand side).
   * @return true if the production produces epsilon, false otherwise
   */
  bool isEpsilonProduction() const;

  /**
   * @brief Checks if this is a unit production (single non-terminal on right).
   * @param nonTerminals Set of all non-terminal symbols in the grammar
   * @return true if this is a unit production, false otherwise
   */
  bool isUnitProduction(const std::vector<std::string>& nonTerminals) const;

  /**
   * @brief Checks if this production is in Chomsky Normal Form.
   * @param terminals Set of all terminal symbols in the grammar
   * @param nonTerminals Set of all non-terminal symbols in the grammar
   * @return true if the production is in CNF, false otherwise
   */
  bool isInCNF(const std::vector<char>& terminals,
               const std::vector<std::string>& nonTerminals) const;

  /**
   * @brief Gets the string representation of the production.
   * @return String in the format "A -> α"
   */
  std::string toString() const;

  /**
   * @brief Equality operator for productions.
   * @param other The other production to compare with
   * @return true if productions are equal, false otherwise
   */
  bool operator==(const Production& other) const;

  /**
   * @brief Less than operator for production ordering.
   * @param other The other production to compare with
   * @return true if this production is less than other, false otherwise
   */
  bool operator<(const Production& other) const;

 private:
  std::string left_;                    ///< Left-hand side of the production
  std::vector<std::string> right_;      ///< Right-hand side of the production
};

}  // namespace model
}  // namespace grammar_cnf

#endif  // PRODUCTION_H
