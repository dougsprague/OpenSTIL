/*******************************************************************************
 * Copyright (c) 2026 Douglas Sprague
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 *****************************************************************************/

#ifndef STILPARSERTHREAD_H
#define STILPARSERTHREAD_H

// Runs the parser in its own thread, so that long patterns can be read a piece
// at a time. The parser and the reader (the thread using the API) take turns:
// only one of them runs at any time, so they can safely share the STIL object.
//
// The parser uses global variables, so there can only be one of these at a time.

// Called by the reader. The first two pass on any exception from the parser.
void stil_parser_start();      // Start parsing, return at the first pause or end
void stil_parser_resume();     // Continue parsing, return at the next pause or end
void stil_parser_stop();       // Give up on the rest of the file, end the thread
bool stil_parser_paused();     // Is there a file that is only partly parsed?

// Called by the parser
void stil_parser_pause();      // Let the reader run until it calls resume

#endif
