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


#include "stilcom.h"
#include "stilincludefile.h"
#include <sys/stat.h>  // For stat function-to check for existence of .gz file
#include <unistd.h>    // For stat function

#include "stilcomstr.h"



//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILIncludeFile object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILIncludeFile::STILIncludeFile() :
               m_lineNumber(0),
               m_filename(""),
               m_pFile(NULL),
               m_basepath("")
             {

  TRACEID("STILIncludeFile::STILIncludeFile",SEV_4);
#ifdef __GNUC__
  m_pPrevFileBuff = NULL;
#endif

}

//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILIncludeFile object from another STILIncludeFile
//!
//!\param   incf STILIncludeFile object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILIncludeFile::STILIncludeFile(const STILIncludeFile & incf) :
                                   m_lineNumber(incf.m_lineNumber),
                                   m_filename(incf.m_filename),
                                   m_pFile(incf.m_pFile),
                                   m_basepath(incf.m_basepath)
                               {

  TRACEID("STILIncludeFile::STILIncludeFile",SEV_4);
#ifdef __GNUC__
  m_pPrevFileBuff = incf.m_pPrevFileBuff;
#endif

}

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILIncludeFile object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILIncludeFile::~STILIncludeFile() {

  TRACEID("STILIncludeFile::~STILIncludeFile",SEV_4);

} // end STILIncludeFile::~STILIncludeFile

//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   incf Source object to assign this object from
//!
//!\return  (STILIncludeFile &)
//!
//--------------------------------------------------------------------------
STILIncludeFile &  STILIncludeFile::operator=(const STILIncludeFile & incf) {

  TRACEID("STILIncludeFile::operator=",SEV_4);

  //! Copy data members
  m_lineNumber         = incf.m_lineNumber;
  m_filename           = incf.m_filename;
  m_pFile                 = incf.m_pFile;
  m_basepath           = incf.m_basepath;
#ifdef __GNUC__
  m_pPrevFileBuff     = incf.m_pPrevFileBuff;
#endif

  return *this;

} // end STILIncludeFile::operator=

//--------------------------------------------------------------------------
//!
//!\brief   Equality operator
//!
//!\param   incf Right hand side of == operator
//!
//!\return  (bool)
//!
//--------------------------------------------------------------------------
bool STILIncludeFile::operator==(const STILIncludeFile &incf) const {

  TRACEID("STILIncludeFile::operator==(const STILIncludeFile &)",SEV_4);

  return (   (m_lineNumber    == incf.m_lineNumber)
          && (m_filename      == incf.m_filename)
          && (m_pFile            == incf.m_pFile)
          && (m_basepath      == incf.m_basepath) );

} // end STILEntity::operator==

//--------------------------------------------------------------------------
//!
//!\brief   Less Than operator
//!
//!\param   incf Right hand side of < operator
//!
//!\return  (bool)
//!
//--------------------------------------------------------------------------
bool STILIncludeFile::operator<(const STILIncludeFile &incf) const {

  TRACEID("STILIncludeFile::operator<(const STILIncludeFile &)",SEV_4);

  return m_filename < incf.m_filename;

} // end STILIncludeFile::operator<

//--------------------------------------------------------------------------
//!
//!\brief   Set the filename and file ptr attributes for this include file.
//!
//!\param   fn filename of file to open
//!
//!\return  (void)
//!
//----------------------------------------------------------------------
void STILIncludeFile::setFile (const sstring &fn) {

  TRACEID("STILIncludeFile::setFile",SEV_4);

  char buffer[256];
  sstring complete_fn;

  //! Check to see if the relative or absolute file path is used
  if ( fn[0] == '/' )  {
    complete_fn = fn;
  }
  else {
    complete_fn = m_basepath+fn;
  }

  //! Check to see if the file exists in text format
  if (!(m_pFile = fopen(complete_fn.c_str(), "r")))  {
    //! See if gzip file exists
    complete_fn = complete_fn+".gz";
    if (!(m_pFile = fopen(complete_fn.c_str(), "r")))  {
      MSG(SEV_S,("Included file does not exist:"));
      MSG(SEV_T,("Unable to open %s or %s",complete_fn.c_str(), fn.c_str()))
    }
    else {
#ifdef __xlC__
      sprintf(buffer,"/usr/prod/contrib/bin/gunzip -c %s",complete_fn.c_str());
#else
      sprintf(buffer,"/bin/gunzip -c %s",complete_fn.c_str());
#endif
      m_pFile = popen(buffer,"r");
      MSG(SEV_I,("Opened compressed file %s\n",complete_fn.c_str()));
    }
  }

  m_filename = complete_fn;

#ifdef __GNUC__
  m_pPrevFileBuff = stiltok_get_current_file_buffer();
#endif

  stiltok_set_file(m_pFile);

#ifdef __GNUC__
  stiltok_parse_new_file(); // switch to the new buffer for the new yyin
#endif

}



