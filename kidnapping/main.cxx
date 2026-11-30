///
/// main.cxx
///
/// Main program - Programa principal
///
/// MIT License
/// Copyright (r) Lakebolt Research
///
/// Este trabajo está principalmente dirigido a la enseñanza
/// Se ofrece a la Universidad Simón Bolívar con ese propósito
///

/// Los comentarios en el código estan en Inglés
/// Usen https://translate.google.com/?sl=en&tl=es&op=translate para entender

#include "crypter.h"

#include <cstdlib>
#include <stdexcept>
#include <string>

using std::string;

bool debug = true;

// Only called when the use is ... abused
// No value returned: the type 'bool' is meant to fake a non-binary possibility
bool usage(const string& program) {
  fprintf(stderr, "%s <mode> <layers> <key> <input file>\n", program.c_str());
  fprintf(stderr, "where:\n");
  fprintf(stderr, "\t <mode> is -e to encrypt\n");
  fprintf(stderr, "\t <mode> is -d to decrypt\n");
  fprintf(stderr, "\t <layers> is the number of layers (rows) of the scramble matrix. Max is 128 layers\n");
  fprintf(stderr, "\t <key> is the key used to encrypt ... and possibly decrypt. Must be less than 32768\n");
  fprintf(stderr, "\t <file> is the input file\n\n");
  fprintf(stderr, "The result goes straight to the standard output\n");
  fprintf(stderr, "To generate an output file, redirect the output as usual: <command> > <filename>\n");
  throw std::runtime_error("Bad usage!\n");
}

// To encrypt: argv[0] -e <layers> <key> <input file>
// To decrypt: argv[0] -d <layers> <key> <input file>
int main(int argc, const char *argv[]) {

  if (argc != 5) {
    usage(argv[0]);
  }

  int status = EXIT_SUCCESS;
  try {
    string mode = argv[1];
    bool direction = mode == "-e" ? true : mode == "-d" ? false : usage(argv[0]);

    number layers = atoi(argv[2]);
    if (128 < layers) usage(argv[0]);

    number key = atoi(argv[3]);
    if (32768 < key) usage(argv[0]);

    const char *filename = argv[4];

    // Ready for the "Tales from the Crypt" ...
    status = crypt(direction, layers, key, filename);
  } catch (std::runtime_error say) {
    fprintf(stderr, "Program aborted! Runtime error: %s\n", say.what());
    status = EXIT_FAILURE;
  }
  return status;
}
