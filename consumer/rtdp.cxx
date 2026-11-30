///
/// rtdp.cxx
///
/// Macondian Real-Time Data Processor (rtdp)
///

#include <cstdlib>
#include <iostream>
#include <string>

using std::string;

// This is a stub - you must implement the data processing
int process(const string& line) {
  std::cout << line << std::endl;
  return 0;
}

int main() {
  std::cout << "Macondian Project" << std::endl;
  std::cout << "Real-Time Data Processor" << std::endl;

  string line;
  while (std::getline(std::cin, line)) {
    int status = process(line);
    if (status != 0) {
      std::cerr << "status: " << status << " - line: " << line << " processing failed" << std::endl;
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}
