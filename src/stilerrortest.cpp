/*******************************************************************************
 * Copyright (c) 2026 Douglas Sprague
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 *****************************************************************************/

// Test program: checks that a program can catch an error in a STIL file and then
// carry on with other files. Run by ../devel-tools/featuretest.sh.
//
//   stilerrortest good <file>... bad <file>...
//
// The first good file must have a pattern of more than 100 statements.

#include "stilcom.h"
#include "stil.h"

#include <string>
#include <vector>

using std::string;
using std::vector;

static LONG failures = 0;

static void check(bool passed, const string & name) {
  std::cout << (passed ? "ok      " : "FAILED  ") << name << std::endl;
  if (!passed) { failures++; }
}

// Count the statements in all patterns
static LONG countStatements(STIL & stil) {
  LONG count = 0;
  for (STIL::ConstIterator iter = stil.constIterator(); iter.isValid(); iter++) {
    if ((*iter).getType() == STIL::Pattern) {
      STIL::ConstIterator statement = ((const STILBlock &)*iter).constIterator();
      for ( ; statement.isValid(); statement++) { count++; }
    }
  }
  return count;
}

// Read a whole file with the given buffer size
static LONG read(STIL & stil, const string & file, ULONG buffer) {
  stil.open(file,STIL::OPEN_READ,buffer);
  LONG count = countStatements(stil);
  stil.close();
  return count;
}

// Reading a file must fail with a proper error
static bool fails(STIL & stil, const string & file, ULONG buffer) {
  try { read(stil,file,buffer); }
  catch (const STILError & error) {
    return error.getCode() == 16 && string(error.what()) != "";
  }
  return false;
}

static void run(LONG argc, char *argv[]) {

  TRACEID("stilerrortest",SEV_2);

  vector<string> good, bad;
  vector<string> * p_list = &good;
  for (LONG i = 2; i < argc; i++) {
    if (string(argv[i]) == "bad") { p_list = &bad; }
    else                          { p_list->push_back(argv[i]); }
  }

  vector<LONG> expected;
  for (size_t g = 0; g < good.size(); g++) {
    STIL stil;
    expected.push_back(read(stil,good[g],0));
  }

  //! After every bad file, each good file must still be read correctly.
  //! 0 = no buffer and no parser thread. 1 and 3 make it stop very often.
  const ULONG buffers[] = {0, 1, 3, STIL_DEFAULT_PAT_BUF_SIZE};
  for (size_t b = 0; b < bad.size(); b++) {
    bool all_fail = true, all_recover = true;
    for (size_t n = 0; n < 4; n++) {
      for (size_t g = 0; g < good.size(); g++) {
        STIL stil;
        if (!fails(stil,bad[b],buffers[n]))                 { all_fail    = false; }
        STIL other;
        stil.close();
        if (read(other,good[g],buffers[n]) != expected[g])  { all_recover = false; }
      }
    }
    string name = bad[b].substr(bad[b].rfind('/') + 1);
    check(all_fail,   name + " gives an error");
    check(all_recover,name + ", then other files");
  }

  //! The same object can be used again after a failed open
  if (!bad.empty()) {
    STIL stil;
    bool failed = false;
    try { stil.open(bad[0],STIL::OPEN_READ,0); }
    catch (const STILError &) { failed = true; }
    check(failed && read(stil,good[0],3) == expected[0], "same object after an error");
  }

  //! A file can be closed, or its object destroyed, when only partly read
  {
    STIL stil;
    stil.open(good[0],STIL::OPEN_READ,3);
    stil.close();
    { STIL unused; unused.open(good[0],STIL::OPEN_READ,3); }
    STIL other;
    check(read(other,good[0],3) == expected[0], "stop reading early");
  }

  //! Opening a second file halfway through the first is an error, but does not
  //! disturb the first one
  {
    STIL first, second;
    first.open(good[0],STIL::OPEN_READ,3);
    bool refused = fails(second,good[0],3) && fails(second,good[0],0);
    check(refused && countStatements(first) == expected[0], "second file while reading");
    first.close();
  }

  //! Reading on after closing is an error, not a hang
  {
    STIL stil;
    stil.open(good[0],STIL::OPEN_READ,3);
    stil.close();
    bool failed = false;
    try { countStatements(stil); }
    catch (const STILError &) { failed = true; }
    check(failed, "read on after closing");
  }

  //! An error that was caught does not turn later messages into errors
  bool quiet = true;
  try { MSG(SEV_W,("Only a warning")); }
  catch (const STILError &) { quiet = false; }
  check(quiet, "warning after an error");

  // All errors above were expected
  COM_RC = failures ? 16 : 0;

} // end run

int main(int argc, char *argv[]) {
  return com_run_program(run,argc,argv);
} // end main
