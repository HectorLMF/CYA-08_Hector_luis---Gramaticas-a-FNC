#ifndef GRAMMAR_FILE_HANDLER_H
#define GRAMMAR_FILE_HANDLER_H

#include <string>
#include "../model/Grammar.h"

namespace grammar_cnf {
namespace io {

/**
 * @brief Interface for grammar file operations.
 *
 * This interface defines the contract for loading and saving grammars
 * from/to files. Different implementations can support different file formats.
 */
class GrammarFileHandler {
 public:
  /**
   * @brief Virtual destructor for proper inheritance.
   */
  virtual ~GrammarFileHandler() = default;

  /**
   * @brief Loads a grammar from a file.
   * @param filename Path to the input file
   * @param grammar Reference to grammar object to populate
   * @return true if successful, false otherwise
   */
  virtual bool loadFromFile(const std::string& filename,
                           model::Grammar& grammar) = 0;

  /**
   * @brief Saves a grammar to a file.
   * @param filename Path to the output file
   * @param grammar Reference to grammar object to save
   * @return true if successful, false otherwise
   */
  virtual bool saveToFile(const std::string& filename,
                         const model::Grammar& grammar) = 0;

  /**
   * @brief Gets the file format description.
   * @return String describing the supported file format
   */
  virtual std::string getFormatDescription() const = 0;
};

}  // namespace io
}  // namespace grammar_cnf

#endif  // GRAMMAR_FILE_HANDLER_H
