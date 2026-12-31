/*******************************************************************************
 * Copyright (c) 2026 Douglas Sprague
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 *****************************************************************************/

#include "stilparserthread.h"

#include "stilcom.h"           // Common macros, typedefs

#include <condition_variable>
#include <exception>
#include <mutex>
#include <thread>

#ifdef __xlC__
extern "C" int stil_yyparse();          // yyparse function built by YACC
#else
extern     int stil_yyparse();          // yyparse function built by YACC
#endif

namespace {

// Thrown inside the parser thread to end it early
struct ParserStopped {};

struct ParserThread {
  std::mutex              mutex;
  std::condition_variable turn_changed;
  bool                    parsers_turn;
  bool                    stopping;     // The reader wants the thread to end
  bool                    finished;     // The parser will not run again
  std::exception_ptr      error;        // What the parser threw, if anything
  std::thread             thread;

  ParserThread() : parsers_turn(true), stopping(false), finished(false) {}
};

// Allocated, so that a program can exit while the parser is paused. Destroying
// the members would wait for the parser forever.
ParserThread * p_parser = NULL;

// The body of the parser thread
void run(ParserThread * p) {

  std::exception_ptr error;

  try {
    stil_yyparse();
  }
  catch (const ParserStopped &) {
  }
  catch (...) {
    error = std::current_exception();
  }

  std::lock_guard<std::mutex> lock(p->mutex);
  p->error        = error;
  p->finished     = true;
  p->parsers_turn = false;
  p->turn_changed.notify_all();

}

// Wait for the parser to pause or end, and pass on its error
void wait_for_parser(std::unique_lock<std::mutex> & lock) {
  p_parser->turn_changed.wait(lock, [] { return !p_parser->parsers_turn; });
  if (p_parser->error) { std::rethrow_exception(p_parser->error); }
}

} // end namespace


//--------------------------------------------------------------------------
//!
//!\brief   Start parsing the current input file in a new thread. Returns when
//!         the parser pauses or reaches the end of the file.
//!
//--------------------------------------------------------------------------
void stil_parser_start() {

  stil_parser_stop();

  p_parser = new ParserThread;
  p_parser->thread = std::thread(run, p_parser);

  std::unique_lock<std::mutex> lock(p_parser->mutex);
  wait_for_parser(lock);

} // end stil_parser_start


//--------------------------------------------------------------------------
//!
//!\brief   Let the parser continue. Returns when it pauses again or reaches the
//!         end of the file. If the parser has failed, throws its error again.
//!
//--------------------------------------------------------------------------
void stil_parser_resume() {

  TRACEID("stil_parser_resume",SEV_4);

  if (p_parser == NULL) {
    MSG(SEV_T,("The STIL file was closed before all of its patterns were read."));
  }

  std::unique_lock<std::mutex> lock(p_parser->mutex);
  if (!p_parser->finished) {
    p_parser->parsers_turn = true;
    p_parser->turn_changed.notify_all();
  }
  wait_for_parser(lock);

} // end stil_parser_resume


//--------------------------------------------------------------------------
//!
//!\brief   End the parser thread, if there is one
//!
//--------------------------------------------------------------------------
void stil_parser_stop() {

  if (p_parser == NULL) { return; }

  {
    std::lock_guard<std::mutex> lock(p_parser->mutex);
    p_parser->stopping     = true;
    p_parser->parsers_turn = true;
    p_parser->turn_changed.notify_all();
  }
  if (p_parser->thread.joinable()) { p_parser->thread.join(); }

  delete p_parser;
  p_parser = NULL;

} // end stil_parser_stop


//--------------------------------------------------------------------------
//!
//!\brief   Is the parser waiting to read the rest of a file?
//!
//--------------------------------------------------------------------------
bool stil_parser_paused() {

  if (p_parser == NULL) { return false; }

  std::lock_guard<std::mutex> lock(p_parser->mutex);
  return !p_parser->finished;

} // end stil_parser_paused


//--------------------------------------------------------------------------
//!
//!\brief   Called in the parser thread: let the reader run until it wants more
//!
//--------------------------------------------------------------------------
void stil_parser_pause() {

  std::unique_lock<std::mutex> lock(p_parser->mutex);
  p_parser->parsers_turn = false;
  p_parser->turn_changed.notify_all();
  p_parser->turn_changed.wait(lock, [] { return p_parser->parsers_turn; });
  if (p_parser->stopping) { throw ParserStopped(); }

} // end stil_parser_pause
