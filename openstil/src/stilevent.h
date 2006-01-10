/* $Revision$ */

/* $Id$ */

/*******************************************************************************
 * Copyright (c) 2006 International Business Machines Corporation
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 * Contributors:
 *    Douglas Sprague, Joel Wheeler - initial API and implementation
 *
 * Modification Log:
 *     $Log$
 *     Revision 1.1  2006/01/10 18:53:40  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/

#ifndef STILEvent_H
#define STILEvent_H

// - Define the STILEvent enumerated type
enum STILEvent  {
  UndefinedEvent,                  // Undefined STILEvent type
  ForceDown,                       // Same as "D"
  ForceUp,                         // Same as "U"
  ForceOff,                        // Same as "Z"
  ForcePrior,                      // Same as "P"
  CompareLow,                      // Same as "L"
  CompareHigh,                     // Same as "H"
  CompareUnknown,                  // Same as "X" or "x"
  CompareOff,                      // Same as "T"
  CompareValid,                    // Same as "V"
  CompareLowWindow,                // Same as "l"
  CompareHighWindow,               // Same as "h"
  CompareOffWindow,                // Same as "t"
  CompareValidWindow,              // Same as "v"
  ExpectLow,                       // Same as "R"
  ExpectHigh,                      // Same as "G"
  ExpectOff,                       // Same as "Q"
  Marker,                          // Same as "M"
  ForceUnknown,                    // Same as "N"
  LogicLow,                        // Same as "A"
  LogicHigh,                       // Same as "B"
  LogicZ,                          // Same as "F"
  Unknown                          // Same as "?"
};

// Following inline function will prevent errors when compiling the
// template code for the STL lists of the pointers to these types.
// This is needed because the compiler does not know how to ignore
// delete when called on pointers with one level of indirection too much
// (so says the STILBlock class, anyhow...)
inline void destroy(STILEvent*)         { }

// function to STIL events to their character representation
char stilEventMapToChar(STILEvent);

#endif
