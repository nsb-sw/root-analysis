#include "ExampleHists.h"
#include "RunExample.h"

#include "TFile.h"
#include "TH1D.h"
#include "TTree.h"

#include <cstdio>
#include <iostream>
#include <memory>
#include <stdexcept>

// assert() vanishes in Release builds, this doesn't
#define CHECK(cond)                                                            \
  if (!(cond)) {                                                               \
    throw std::runtime_error("CHECK failed: " #cond);                          \
  }

namespace {
double ReadCount(const char *path) {
  TFile f(path, "read");
  ExampleHists hists;
  hists.Read(&f);
  std::unique_ptr<TH1D> h(hists.hsEvents->Projection(0));
  return h->GetBinContent(1);
}
} // namespace

int main() {
  const char *input = "test_example_input.root";
  const char *list = "test_example_input.txt";
  const char *output = "test_example_output.root";

  // 5 events, one outside |vz| < 15
  {
    TFile fIn(input, "recreate");
    TTree t("Events", "Events");
    float vz = 0;
    t.Branch("vz", &vz, "vz/F");
    for (float v : {0.f, 5.f, -10.f, 20.f, 14.f}) {
      vz = v;
      t.Fill();
    }
    t.Write();
  }
  {
    FILE *f = std::fopen(list, "w");
    std::fprintf(f, "%s\n%s\n", input, input);
    std::fclose(f);
  }

  try {
    runExample(input, output);
    CHECK(ReadCount(output) == 4);

    // two-file list, first 7 of 10 entries
    runExample(list, output, "Events", 7);
    CHECK(ReadCount(output) == 6);

    bool threw = false;
    try {
      runExample(input, output, "NoSuchTree");
    } catch (const std::exception &) {
      threw = true;
    }
    CHECK(threw);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  std::remove(input);
  std::remove(list);
  std::remove(output);
  return 0;
}
