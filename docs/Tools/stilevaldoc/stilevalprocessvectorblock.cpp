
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
