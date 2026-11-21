// runExample through the interpreter, no build: ctest runs
// root -l -b -q tests/interpretedExample.C from the repo root

#include "../macros/runExample.C"

#include "TFile.h"
#include "TSystem.h"
#include "TTree.h"

#include <cstdio>
#include <iostream>
#include <memory>

void interpretedExample() {
  const char *input = "test_interpreted_input.root";
  const char *output = "test_interpreted_output.root";
  {
    TFile fIn(input, "recreate");
    TTree t("Events", "Events");
    float vz = 0;
    t.Branch("vz", &vz, "vz/F");
    for (float v : {0.f, 3.f, 20.f}) {
      vz = v;
      t.Fill();
    }
    t.Write();
  }

  runExample(input, output);

  double n = -1;
  {
    TFile fOut(output, "read");
    ExampleHists hists;
    hists.Read(&fOut);
    std::unique_ptr<TH1D> h(hists.hsEvents->Projection(0));
    n = h->GetBinContent(1);
  }
  std::remove(input);
  std::remove(output);
  if (n != 2) {
    std::cerr << "interpretedExample: expected 2 events, got " << n << "\n";
    gSystem->Exit(1);
  }
}
