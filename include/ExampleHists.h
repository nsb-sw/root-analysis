#ifndef EXAMPLEHISTS_H
#define EXAMPLEHISTS_H

#include "TDirectory.h"
#include "THnSparse.h"

#include <memory>

// output hists: book in the constructor, add each one to Write and Read
struct ExampleHists {
  // weighted event count, 1 bin
  std::unique_ptr<THnSparseD> hsEvents;

  ExampleHists();
  void Write(TDirectory *dir) const;
  void Read(TDirectory *dir);
};

#endif
