///
/// crypter.h
///
/// MIT License
/// Copyright (r) Lakebolt Research
///
/// Este trabajo está principalmente dirigido a la enseñanza
/// Se ofrece a la Universidad Simón Bolívar con ese propósito
///

#pragma once

// provides the type 'uint16_t': 16 bit unsigned integer
#include <cinttypes>

typedef uint16_t number;

// crypt: used to encrypt and decrypt files
// - direction: true to encrypt, false to decrypt
// - layers: number of rows in the scramble matrix
// - key: number use to encrypt and decrypt
// - filename: name of the file to be processed
int crypt(bool direction, number layers, number key, const char *filename);
