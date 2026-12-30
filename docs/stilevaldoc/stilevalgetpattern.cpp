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

///////////////////////////////////////////////////////////////////////////////
// Iterate thru high-level STIL blocks to locate the desired STIL Pattern block
///////////////////////////////////////////////////////////////////////////////
STILPattern* stilevalGetPattern(const sstring & patternName, STIL & stilobj)
{
  // Setup an overall iterator for the entire STIL file
  STIL::Iterator stilIter;

  // Get an instance
  stilIter = stilobj.iterator();

  // Iterate through top-level STIL blocks in STIL object until named block
  //   is located
  while (stilIter.isValid()) {
    if ( ((*stilIter).getType() == STIL::Pattern) &&
         ((*stilIter).getName() == patternName) )
    {
      return ((STILPattern*)(&(*stilIter)));
    }
    stilIter++;   // iterate to next STIL block entry
  }

  return NULL;

}

