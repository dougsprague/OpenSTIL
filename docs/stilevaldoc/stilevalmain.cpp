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
// Open the output file (if specified),
// Read the STIL file,
// Process the Pattern block
// Close STIL file (& output file, if specified)
///////////////////////////////////////////////////////////////////////////////
void  stilevalMain()
{

  TRACEID("stilevalMain",SEV_2);

  STIL                          stilIn;

  //! If output filename specified
  if (globals.options.createTTFile) {
    //! Open the output truth table file
    globals.pTTFile = fopen(globals.options.fnameTT.c_str(), "w");
    if (!globals.pTTFile) {
      MSG(SEV_T,("Failed to open output file: %s",globals.options.fnameTT.c_str()));
    }
  }

  //! Open the stil file for reading
  stilIn.open(globals.options.fnameSTIL, STIL::OPEN_READ, STIL_DEFAULT_PAT_BUF_SIZE);

  //! Process the Pattern block
  stilevalProcessPattern(stilIn);

  //! Close the input STIL file
  stilIn.close();
  //! Close the output file
  if (globals.options.createTTFile) {
    //! Close the output tt file
    fclose(globals.pTTFile);
  }

}
