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

