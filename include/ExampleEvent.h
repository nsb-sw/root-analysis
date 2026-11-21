#ifndef EXAMPLEEVENT_H
#define EXAMPLEEVENT_H

#include "TTreeReader.h"
#include "TTreeReaderArray.h"
#include "TTreeReaderValue.h"

// tree variables, one member per branch: TTreeReaderValue for one value per
// event, TTreeReaderArray for one per object (jets, tracks, ...)
struct ExampleEvent {
  TTreeReaderValue<Float_t> vz;

  explicit ExampleEvent(TTreeReader &reader) : vz(reader, "vz") {}
};

#endif
