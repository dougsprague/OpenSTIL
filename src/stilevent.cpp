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

#include "stilevent.h"

static char stileventTranslationTbl[] = {
  '-',
  'D',
  'U',
  'Z',
  'P',
  'L',
  'H',
  'X',
  'T',
  'V',
  'l',
  'h',
  't',
  'v',
  'R',
  'G',
  'Q',
  'M',
  'N',
  'A',
  'B',
  'F',
  '?'
};

char stilEventMapToChar(STILEvent e) {
  return stileventTranslationTbl[e];
}

