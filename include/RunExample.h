#ifndef RUNEXAMPLE_H
#define RUNEXAMPLE_H

#include "Rtypes.h"
#include "TString.h"

// starter trio: this header, src/RunExample.cxx, macros/runExample.C
void runExample(TString input, TString output, TString treeName = "Events",
                Long64_t maxEvents = -1);

#endif
