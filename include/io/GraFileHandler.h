#ifndef GRA_FILE_HANDLER_H
#define GRA_FILE_HANDLER_H

#include "GrammarFileHandler.h"

namespace grammar_cnf {
namespace io {

/**
 * @brief File handler for .gra format grammars.
 *
 * This class implements the GrammarFileHandler interface for the specific
 * .gra file format used in this project. The format is:
 *
 * Line 1: Number of terminals
 * Lines 2 to n+1: Terminal symbols (one per line)
 * Line n+2: Number of non-terminals
 * Lines n+3 to m+2: Non-terminal symbols (one per line)
 * Line m+3: Number of productions
 * Lines m+4 to end: Productions in format "LHS RHS1 RHS2 ..."
 */
class GraFileHandler : public GrammarFileHandler {
 public:
  /**
   * @brief Loads a grammar from a .gra file.
   * @param filename Path to the .gra input file
   * @param grammar Reference to grammar object to populate
   * @return true if successful, false otherwise
   */
  bool loadFromFile(const std::string& filename,
                   model::Grammar& grammar) override;

  /**
   * @brief Saves a grammar to a .gra file.
   * @param filename Path to the .gra output file
   * @param grammar Reference to grammar object to save
   * @return true if successful, false otherwise
   */
  bool saveToFile(const std::string& filename,
                 const model::Grammar& grammar) override;

  /**
   * @brief Gets the file format description.
   * @return String describing the .gra file format
   */
  std::string getFormatDescription() const override;

 private:
  /**
   * @brief Validates the file format during loading.
   * @param filename The file being processed (for error messages)
   * @param lineNumber Current line number being processed
   * @param expectedItems Expected number of items to read
   * @param actualItems Actual number of items read
   * @return true if validation passes, false otherwise
   */
  bool validateFormat(const std::string& filename,
                     int lineNumber,
                     int expectedItems,
                     int actualItems) const;

  /**
   * @brief Parses a production line from the file.
   * @param line The line containing the production
   * @param leftSide Output parameter for the left-hand side
   * @param rightSide Output parameter for the right-hand side
   * @return true if parsing successful, false otherwise
   */
  bool parseProductionLine(const std::string& line,
                          std::string& leftSide,
                          std::vector<std::string>& rightSide) const;
};

}  // namespace io
}  // namespace grammar_cnf

#endif  // GRA_FILE_HANDLER_H
