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
 *****************************************************************************/

#ifndef STILEVAL_H
#define STILEVAL_H

#include "stilcomstr.h"

class STILEvalEngine;

typedef struct {
  sstring          fnameTT;
  sstring          fnameSTIL;
  sstring          patName;
  bool             createTTFile; // if false, just do semantic checks (no output)
                                 // if true, output evaluated vectors & do semantic checking
} STILEvalGlobalOpts;

typedef struct {
  STILEvalGlobalOpts options;
  FILE           * pTTFile;
  STILEvalEngine * pSTILEE;
  LONG             indentation;
} STILEvalGlobals;

void  stilevalMain();
void stilevalProcessPattern(STIL & stilobj);
void stilevalProcessPatternBlock(const STILPatternBlock * pPatternBlock);
void stilevalProcessVectorBlock(const STILVectorBlock *pVecBlock);
void stilevalProcessVectorItem(const STILVectorItem *pVecItem);


#endif
