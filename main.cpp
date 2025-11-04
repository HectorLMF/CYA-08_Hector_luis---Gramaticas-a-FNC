#include <iostream>
#include <string>
#include "include/model/Grammar.h"
#include "include/io/GraFileHandler.h"
#include "include/converter/GrammarCNFPipeline.h"

using namespace grammar_cnf;

/**
 * @brief Prints help information for the program.
 */
void printHelp() {
  std::cout << "Grammar to CNF Converter\n";
  std::cout << "========================\n\n";
  std::cout << "Usage: ./Grammar2CNF <input.gra> <output.gra> [options]\n\n";
  std::cout << "Parameters:\n";
  std::cout << "  input.gra   - Input grammar file in .gra format\n";
  std::cout << "  output.gra  - Output file for CNF grammar\n\n";
  std::cout << "Options:\n";
  std::cout << "  --help      - Show this help message\n";
  std::cout << "  --verbose   - Enable verbose output\n\n";
  std::cout << "Description:\n";
  std::cout << "  Converts a context-free grammar to Chomsky Normal Form (CNF)\n";
  std::cout << "  through a series of transformations:\n";
  std::cout << "  1. Remove unreachable symbols\n";
  std::cout << "  2. Remove epsilon productions\n";
  std::cout << "  3. Remove unit productions\n";
  std::cout << "  4. Convert to CNF format\n\n";
  std::cout << "File Format (.gra):\n";
  std::cout << "  Line 1: Number of terminals\n";
  std::cout << "  Lines 2-n: Terminal symbols (one per line)\n";
  std::cout << "  Line n+1: Number of non-terminals\n";
  std::cout << "  Lines n+2-m: Non-terminal symbols (one per line)\n";
  std::cout << "  Line m+1: Number of productions\n";
  std::cout << "  Lines m+2-end: Productions (format: LHS RHS1 RHS2 ...)\n";
}

/**
 * @brief Prints error message and usage information.
 * @param errorMessage The specific error message to display
 */
void printError(const std::string& errorMessage) {
  std::cerr << "Error: " << errorMessage << "\n\n";
  std::cout << "Use --help for usage information.\n";
}

/**
 * @brief Parses command line arguments.
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @param inputFile Output parameter for input file name
 * @param outputFile Output parameter for output file name
 * @param verbose Output parameter for verbose flag
 * @return true if parsing successful, false otherwise
 */
bool parseArguments(int argc, char* argv[],
                   std::string& inputFile,
                   std::string& outputFile,
                   bool& verbose) {
  if (argc == 2 && std::string(argv[1]) == "--help") {
    printHelp();
    return false;
  }

  if (argc < 3 || argc > 4) {
    printError("Invalid number of arguments");
    return false;
  }

  inputFile = argv[1];
  outputFile = argv[2];
  verbose = false;

  if (argc == 4) {
    if (std::string(argv[3]) == "--verbose") {
      verbose = true;
    } else {
      printError("Unknown option: " + std::string(argv[3]));
      return false;
    }
  }

  return true;
}

/**
 * @brief Main program entry point.
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @return 0 on success, non-zero on failure
 */
int main(int argc, char* argv[])
{
  std::string inputFile, outputFile;
  bool verbose = false;

  // Parse command line arguments
  if (!parseArguments(argc, argv, inputFile, outputFile, verbose)) {
    return (argc == 2 && std::string(argv[1]) == "--help") ? 0 : 1;
  }

  try {
    // Initialize components
    model::Grammar grammar;
    io::GraFileHandler fileHandler;
    converter::GrammarCNFPipeline pipeline(verbose);

    // Load input grammar
    if (verbose) {
      std::cout << "Loading grammar from: " << inputFile << std::endl;
    }

    if (!fileHandler.loadFromFile(inputFile, grammar)) {
      printError("Failed to load grammar from " + inputFile);
      return 1;
    }

    if (verbose) {
      std::cout << "Successfully loaded grammar with "
                << grammar.getProductions().size() << " productions\n" << std::endl;
      std::cout << "Original grammar:\n" << grammar.toString() << std::endl;
    }

    // Convert to CNF
    if (!pipeline.convertToCNF(grammar)) {
      printError("Failed to convert grammar to CNF");
      return 1;
    }

    // Save output grammar
    if (verbose) {
      std::cout << "\nSaving CNF grammar to: " << outputFile << std::endl;
    }

    if (!fileHandler.saveToFile(outputFile, grammar)) {
      printError("Failed to save grammar to " + outputFile);
      return 1;
    }

    // Success message
    std::cout << "Grammar successfully converted to CNF and saved to " << outputFile << std::endl;

    if (verbose) {
      std::cout << "\nFinal CNF grammar:\n" << grammar.toString() << std::endl;
    }

    return 0;

  } catch (const std::exception& e) {
    printError(std::string("Unexpected error: ") + e.what());
    return 1;
  } catch (...) {
    printError("Unknown error occurred");
    return 1;
  }
}
