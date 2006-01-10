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
 *     Revision 1.1  2006/01/10 18:53:41  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#ifndef STILWaveformEval_H
#define STILWaveformEval_H

#include "stilcomstr.h"
#include "stilvectorevent.h"
#include "stilwaveform.h"

#include <map>

//--------------------------------------------------------------------------
//!\brief STILWaveform Store/Evaluator Class Interface
//!
//! <pre>
//! This class stores up Waveform information that had to be created every time
//!  that evalWFCS was called. It translates WFC's into VectorEvents for
//!  a corresponding SignalID.
//!
//! Object view:
//!+---------------------+             +-------------------------+
//!| class:STILEvalEngine|             |STILWaveformEval:        |
//!+-variable: wfe_map---+-------------|STIL_VEM* m_VEMArray, N=#elements=#Signals=m_VEMArraySize
//!| type:map<char,   STILWaveformEval>|(array of maps)          |
//!|                                   |                         |
//!|                                   | char  (WFCs)----+       |
//!|                        +----------+-ID+map--+----+-\|/+     |
//!|                        |          | 0 | 'L' | P' |'H' |     |
//!|                        |          +---+-----+----+----+     |
//!|                sstring--> "wft1"  | 1 |     | D/ |          |
//!|                        |          +---+     | U/ |          |
//!|                        |          | 2 |     | D  |          |
//!|                        |          +---+     +-VectorEvent   |
//!|                        |          |...|                     |
//!|                        |          +---+                     |
//!|                        |          | N |                     |
//!|                        +----------+---+                     |
//!|                        |  "wft2"  |                         |
//!|                        +----------+                         |
//!|                        |  "wft3"  |                         |
//!|                        +----------+                         |
//!|                                   |                         |
//!+---------------------------------- +-------------------------+
//! VEM=vector event map
//!
//!</pre>
//!
//---------------------------------------------------------------------------
class STILWaveformEval  {

 public:
  STILWaveformEval();

  // - Construct a WaveformEvaluator from an array of SignalIDs and their
  // -  corresponding Waveform's
  STILWaveformEval(const LONG, const STILWaveform*);

  // copy ctor
  STILWaveformEval(const STILWaveformEval&);

  // - Destructor
  ~STILWaveformEval();

  // - The assignment operator
  STILWaveformEval & operator=(const STILWaveformEval&);

  // - Return a VectorEvent for a given SignalID and WFC
  const STILVectorEvent& getVectorEvent(const LONG id, const char wfc, bool audit = true);

  // - Print out the map (debug purposes)
  void print();

 private:


  // Iterator for the map
  // VEM=vector event map
  typedef std::map<char, STILVectorEvent> STIL_VEM;
  typedef std::map<char, STILVectorEvent>::const_iterator VEMIterator;

  STIL_VEM* m_VEMArray;
  LONG m_VEMArraySize;

};

#endif
