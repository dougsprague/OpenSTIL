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

#ifndef STILEVAL_H
#define STILEVAL_H

#include "stilcomstr.h"
#include <vector>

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

  std::vector<FILE*> pTTFileArr;
  FILE           * pCurrTTFile;

  std::vector<STILEvalEngine*> pSTILEEArr;
  STILEvalEngine* pCurrEE;
  LONG             indentation;
} STILEvalGlobals;

void  stilevalMain();
void stilevalProcessPatterns(STIL & stilobj);
void stilevalProcessPatternBlock(const STILPatternBlock * pPatternBlock, LONG maxEnvIdx);
void stilevalProcessVectorBlock(const STILVectorBlock *pVecBlock);
void stilevalProcessVectorItem(const STILVectorItem *pVecItem);


#endif
