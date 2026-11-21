#include "ExampleHists.h"

#include "nsbsw/histograms/Access.h"
#include "nsbsw/histograms/Sparse.h"

using namespace nsbsw;

ExampleHists::ExampleHists() {
  hsEvents.reset(
      histograms::MakeTHnSparse("hsEvents", ";;events", {{1, 0.0, 1.0}}));
}

void ExampleHists::Write(TDirectory *dir) const {
  dir->cd();
  hsEvents->Write();
}

void ExampleHists::Read(TDirectory *dir) {
  hsEvents = histograms::Require<THnSparseD>(dir, "hsEvents");
}
