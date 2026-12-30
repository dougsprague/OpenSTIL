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
// Process a vector (V {...}) statement
///////////////////////////////////////////////////////////////////////////////
void stilevalProcessVectorBlock(const STILVectorBlock *pVecBlock)
{
  TRACEID("stilevalProcessVectorBlock",SEV_2);

  if (globals.options.createTTFile) {
    fprintf(globals.pTTFile, "%*svec {\n", globals.indentation, " ");
  }

  STILVector::ConstIterator vectorIter = pVecBlock->constIterator();

  // Iterate thru all of the Vector block contents
  while (vectorIter.isValid()) {

    //! Determine the entity type and process accordingly
    switch ((*vectorIter).getType()) {
      case STIL::Ann           :
      case STIL::UserKeywords  :
      case STIL::UserStatement :
      case STIL::UserBlock     :
        // ignore these blocks in this example
        break;

      case STIL::VectorItem    : stilevalProcessVectorItem((const STILVectorItem*)(&(*vectorIter)));
                                 break;

    } // end switch

    vectorIter++;    // iterate to next entity

  } // end while loop through vector block

  if (globals.options.createTTFile) {
    fprintf(globals.pTTFile, "%*s} // end vec\n", globals.indentation, " ");
  }

}
