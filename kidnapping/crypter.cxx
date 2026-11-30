///
/// crypter.cxx
///
/// Works as an encrypter and a decrypter!
/// Funciona para encriptar y desencriptar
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

#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

using std::string;
using std::vector;

typedef uint16_t number;

string valid_characters() {
  string first = "";
  for (char c = ' '; c <= '`'; ++c) {
    first += c;
  }
  string final = "";
  for (char c = '{'; c < '~'; ++c) {
    final += c;
  }
  return first + final;
}

// Alphabet of valid characters
static const string alphabet = valid_characters();
// Alphabet size
static const number M = alphabet.size();

static number seed = 42;

static void seed_prng(number key) {
  seed = key;
}

static number prng(number M) {
  static const number m = 13;
  static const number q =  3;
  seed = m * seed + q;
  return seed % M;
}

static number random_index(number lb, number ub) {
  return lb + prng(1 + ub - lb);
}

string shuffled(const string& other) {
  string result = other;
  const number N = static_cast<number>(result.size());
  for (number i = 0; i < N-1; ++i) {
    const number j = random_index(i, N-1);
    std::swap(result[i], result[j]);
  }
  return result;
}

vector<string> scrambler(number NL, const string& start) {
  assert(NL < 128);
  vector<string> result;
  result.reserve(NL);
  string row = start;
  for (number i = 0; i < NL; ++i) {
    row = shuffled(row);
    result.push_back(row);
  }
  return result;
}

static int find(char c, string s) {
  for (int index = 0; s[index] != 0; ++index) {
    if (c == s[index]) return index;
  }
  return -1;
}

// To reduce the size of the alphabet and  ...
// stay within the portable 7-bit ASCII territory!
// Note how doing this causes a loss of information.
static int transpile(int c) {
  int t = c;
  if ('a' <= c && c <= 'z') {
    t = c - 32;
  } else {
    switch (c) {
    case 161: t = 'A'; break;
    case 169: t = 'E'; break;
    case 173: t = 'I'; break;
    case 179: t = 'O'; break;
    case 186: t = 'U'; break;
    case 177: t = 'N'; break;
    case 145: t = 'N'; break;
    default:
      if ('~' < c) {
        t = '~'; // Just in case: likely redundant with encode
      }
    }
  }
  return t;
}

static int encode(const vector<string>& mixer, number NL, size_t offset, int c) {
  int pos = find(c, alphabet);
  if (pos != -1) {
    char t = mixer[offset % NL][pos];
    return t;
  }
  if (c < ' ') {
    // More loss of information ...
    return (c == '\n' || c == '\r' || c == '\t') ? c : '~';
  }
  return '~';
}

// decoding is as easy as 1-2-3, after you understand how the encrypting works
static int decode(const vector<string>& mixer, number NL, size_t offset, int c) {
  return c; // Para que compile: queremos decodificar a 'c', no copiarlo tal cual.
}

// encrypter / decrypter
static string xcrypt(bool direction, const vector<string>& mixer, const char *filename) {
  string result;
  result.reserve(1024);
  const int MAGIC_HISPANIC_CODE = 195;

  FILE *file = fopen(filename, "r");
  if (file == nullptr) {
    throw std::runtime_error("file not found");
  }

  number NL = mixer.size();
  for (size_t offset = 0; !feof(file); ++offset) {
    int c = fgetc(file);
    if (c == MAGIC_HISPANIC_CODE) {
      // Skip and get the next character
      c = fgetc(file);
    }
    result += direction ?
      // Crypto Law III:
      /* Where there is an encoder, */ encode(mixer, NL, offset, transpile(c)) :
      /* there shall be a decoder!  */ decode(mixer, NL, offset, c);
  }

  fclose(file);
  return result;
}

// show alphabet | mixer row
static void show(string row) {
  fprintf(stdout, "%s\n", row.c_str());
}

// show the mixer ... it's all 'bout the mixah!
void show(const vector<string>& mixer) {
  const number NL = static_cast<number>(mixer.size());
  assert(NL < 128);
  fprintf(stdout, "%s\n", "======================");
  fprintf(stdout, "%s\n", "¡Mo Mixah es mi Mixah!");
  fprintf(stdout, "%s\n", "======================");
  for (number i = 0; i < NL; ++i) {
    show(mixer[i]);
  }
}

// show histogram
static void show(const vector<number>& h) {
  const size_t N = h.size();
  for (size_t i = 0; i < N; ++i) {
    char c = alphabet[i];
    fprintf(stdout, "%2zu: (%3u) '%c' =>  %6u\n", i, c, c, h[i]);
  }
}

// PRNG test
static void prng_test(size_t N) {
  static vector<number> histogram(M);
  for (size_t i = 0; i < N; ++i) {
    number k = prng(M);
    ++histogram[k];
    // small sample, for fine grained testing
    if (N <= 32) {
      char c = alphabet[k];
      fprintf(stdout, "%7zu: %2u '%c' (%3u)\n", i, k, c, c);
    }
  }
  show(histogram);
}

int crypt(bool direction, number layers, number key, const char *filename) {

  seed_prng(key);

  // prng_test(6900); // test to avoid statistical paranoia

  // show(alphabet); // just in case: only the paranoid survive

  vector<string> mixer = scrambler(layers, alphabet);

  // show(mixer); // meamt to admire the convoluted scrambling matrix

  string crypted = xcrypt(direction, mixer, filename);

  show(crypted); // Sent to stdout: time to celebrate, if we get here unscated!

  // Optional: tip implement a histogram showing the frequencies of the characters
  // It's a trivial function you can use to automate the trial and horror of brute force decryption
  // Or you can just waste your life looking at all the outputs ...

  return EXIT_SUCCESS;
}
