// USAGE
//
// Binary:
//
// ./build/bin/runExample -input in.root -output out.root
//   # -input can be a file list, one .root per line
//   # -tree Events  -maxevents n
//
// Interpreted:
//
// root -l -b -q 'macros/runExample.C("in.root", "out.root")'
//   # from the repo root, no build needed

#ifdef __CLING__
// interpreted: no build needed, list every src/ file this macro uses
// clang-format off
R__ADD_INCLUDE_PATH(include)
R__ADD_INCLUDE_PATH(external)
R__ADD_INCLUDE_PATH(src)
// clang-format on
// CMake sets ANALYSIS_DIR to the repo root; interpreted runs from there
#define ANALYSIS_DIR "."
#include "ExampleHists.cxx"
#include "RunExample.cxx"
#endif

#include "RunExample.h"

#ifndef __CLING__
#include <exception>
#include <iostream>
#include <string>

namespace {
std::string getFlag(int argc, char *argv[], const std::string &flag,
                    const std::string &fallback = "") {
  for (int i = 1; i < argc - 1; i++) {
    if (flag == argv[i]) {
      return argv[i + 1];
    }
  }
  return fallback;
}
} // namespace

int main(int argc, char *argv[]) {
  static const char *const kUsage =
      "Usage: runExample -input <in.root|list.txt> -output out.root\n"
      "  [-tree Events] [-maxevents n]\n";

  std::string input = getFlag(argc, argv, "-input");
  std::string output = getFlag(argc, argv, "-output");
  std::string tree = getFlag(argc, argv, "-tree", "Events");
  long long maxEvents = std::stoll(getFlag(argc, argv, "-maxevents", "-1"));

  if (input.empty() || output.empty()) {
    std::cerr << kUsage;
    return 1;
  }

  try {
    runExample(input, output, tree, (Long64_t)maxEvents);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}
#endif
