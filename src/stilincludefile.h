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
 *     Revision 1.2  2006/01/18 19:58:12  joel1234567
 *     Fixed include file path & line comments issues
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

#ifndef STILINCLUDEFILE_H
#define STILINCLUDEFILE_H

#include "stilcom.h"               // Common library
#include "stilcomstr.h"


extern void stiltok_set_file(FILE *);

#ifdef __GNUC__
// For linux FLEX file buffering:
extern struct stil_yy_buffer_state* stiltok_get_current_file_buffer();
extern void stiltok_parse_new_file ();
#endif

// STILIncludeFile Class
//---------------------------------------------------------------------------
//!\brief STILIncludeFile Class Interface
//!
//! The STILIncludeFile Class is the interface for STIL Include's
//!
//!
//!
//---------------------------------------------------------------------------
class STILIncludeFile {

  // - Public members
  public:

    // - Default Constructor
    STILIncludeFile();

    // - Copy Constructor
    STILIncludeFile(const STILIncludeFile &);

    // - Destructor
    ~STILIncludeFile();

    // - Assignment operator
    STILIncludeFile & operator=(const STILIncludeFile &);

    // - Equality operator
    bool operator==(const STILIncludeFile &) const;

    // - Less Than Operator
    bool operator<(const STILIncludeFile &) const;

    // - Get/Set the current file
    void           setFile(const sstring& fn);

    // - Get the current pointer to FILE
    FILE *         getFilePtr();

#ifdef __GNUC__
    struct stil_yy_buffer_state * getFileBuffPtr() { return m_pPrevFileBuff; }
#endif

    // - Get the current file name
    const sstring & getFileName();

    // - Get/Set the current line number
    void           setLastLineNumber(const unsigned int);
    const unsigned int getLastLineNumber();

    // - Get/Set the base path
    void            setBasePath (sstring &);
    const sstring & getBasePath ();

  // Private members
  private:

    unsigned int            m_lineNumber;     // line # last read from in file
    sstring                 m_basepath;       // basepath of filename
    sstring                 m_filename;       // name of file
    FILE *                  m_pFile;          // ptr to file
#ifdef __GNUC__
    struct stil_yy_buffer_state*  m_pPrevFileBuff; // Buffer ptr for Linux FLEX file buffering, pt's to prev file buffer
#endif

}; // end STILIncludeFile class

// Inline functions
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring& STILIncludeFile::getFileName() { return m_filename; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline FILE *   STILIncludeFile::getFilePtr() { return m_pFile; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const unsigned int STILIncludeFile::getLastLineNumber() { return m_lineNumber; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILIncludeFile::setLastLineNumber(const unsigned int ln) { m_lineNumber = ln; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline void STILIncludeFile::setBasePath(sstring & bp) { m_basepath = bp; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
inline const sstring & STILIncludeFile::getBasePath() { return m_basepath; }

#endif
