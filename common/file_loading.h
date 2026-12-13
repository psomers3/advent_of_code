#pragma once

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>

/// Returns the input file path to use, taken from the command-line arguments.
///
/// Uses the last argument, so `bazel run //2026:day_3 -- other.txt` overrides the default
/// input. Under `bazel run`, a relative override is resolved from the folder you ran it in.
/// Prints a message and exits if no argument was given.
std::string get_file(int argc, char *argv[]);

/// Reads the whole file at `filename` into a string.
///
/// Throws std::invalid_argument if the file can't be opened.
std::string get_file_as_string(std::string filename);