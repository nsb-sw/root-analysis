#include "RunExample.h"

#include "ExampleEvent.h"
#include "ExampleHists.h"

#include "nsbsw/io/Chain.h"
#include "nsbsw/io/ProgressBar.h"

#include "TFile.h"
#include "TTreeReader.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace nsbsw;

void runExample(TString input, TString output, TString treeName,
                Long64_t maxEvents) {
  auto chain = io::OpenChain(treeName, input);
  TTreeReader reader(chain.get());
  ExampleEvent ev(reader);
  ExampleHists hists;

  Long64_t nEvents = chain->GetEntries();
  if (maxEvents >= 0) {
    nEvents = std::min(nEvents, maxEvents);
    reader.SetEntriesRange(0, nEvents);
  }

  io::ProgressBar pb("events", nEvents);
  while (reader.Next()) {
    pb.Update();
    // event-level logic
    if (std::abs(*ev.vz) > 15) {
      continue;
    }
    const Double_t weight = 1.0;
    const Double_t x[1] = {0.5};
    hists.hsEvents->Fill(x, weight);
  }
  pb.Finish();
  // Next() also stops on a missing branch or bad file, not only the end
  if (reader.GetEntryStatus() != TTreeReader::kEntryBeyondEnd &&
      reader.GetEntryStatus() != TTreeReader::kEntryNotFound) {
    throw std::runtime_error(Form("reading %s stopped early, status %d",
                                  input.Data(), (int)reader.GetEntryStatus()));
  }

  TFile fOut(output, "recreate");
  hists.Write(&fOut);
  fOut.Close();
}
