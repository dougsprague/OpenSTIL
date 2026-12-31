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

#ifndef STIL_H
#define STIL_H

#include <pthread.h>       // POSIX thread lib, run parser in separate thread

//#ifdef __xxx__
#ifdef __xlC__
  // nothing
#else
  #include <semaphore.h>     // Semaphore library
  #undef open
  #define open open
#endif



#include "stilcom.h"               // Common library

#include "stilblock.h"         // STIL Block class interface
#include "stilheader.h"        // STIL Header class interface
#include "stilsignals.h"       // STIL Signals class interface
#include "stilsignalgroups.h"  // STIL Signals class interface
#include "stilpattern.h"       // STIL Pattern class interface
#include "stilpatternburst.h"  // STIL PatternBurst class interface
#include "stilpatternexec.h"   // STIL PatternExec class interface
#include "stilcategory.h"      // STIL Category class interface
#include "stilselector.h"      // STIL Selector class interface
#include "stiltiming.h"        // STIL Timing class interface
#include "stilscanstructures.h"// STIL ScanStructures class interface
#include "stilspec.h"          // STIL Spec class interface
#include "stilloop.h"          // STIL Loop class interface
#include "stilshift.h"         // STIL Shift class interface
#include "stilprocedures.h"    // STIL Procedures class interface
#include "stilmacrodefs.h"     // STIL Macrodefs class interface
#include "stilevalengine.h"    // STIL pattern environment interface
#include "stilscanchain.h"
#include "stilextension.h"

#include <list>
#include <vector>

// The default # of buffered pattern statements (0 = no buffer)
//   NOTE: For STIL objects opened in READ mode then specifying a non-zero
//         buffer size also  implies threads will be used in the parser
#define  STIL_DEFAULT_PAT_BUF_SIZE   20   // default thread size of 20

//---------------------------------------------------------------------------
//!\brief STIL (Standard Test Interface Language) Class Interface
//!
//! The STIL Class is the  high-level interface for reading & writing
//! STIL files.
//!
//! Note that this class is derived from a STILBlock class to allow it
//! all the normal block capabilities of handling annotations and user
//! keywords and iteration.
//!
//!
//!
//---------------------------------------------------------------------------
class STIL : public STILBlock {

  // - Make a friend of the STILEvalEngine so that the lists of blocks may be accessed
  friend class STILEvalEngine;

  // - Public members
  public:

    // - Type of STIL open mode
    enum OPENMODE { OPEN_READ = 1,
                    OPEN_WRITE = 2,
                    OPEN_NONE = 0};

    // - Default Constructor
    STIL();

    // - Copy Constructor
    STIL(const STIL &);

    // - Constructor a STIL object given a starting STIL filename
    STIL(const sstring &fname,
         OPENMODE openmode  = OPEN_READ,
         ULONG pat_buf_size = STIL_DEFAULT_PAT_BUF_SIZE);
         // optionally specify # of pattern statements to
         // buffer up in a sliding window
         // 0 - implies no buffering


    // - Destructor
    ~STIL();

    // - Assignment Operator
    STIL & operator=(const STIL &);

    // - Initialize this STIL object.
    void                init();

    // - Open a STIL file for either READ or WRITE
    //   Throws STILError if it fails. This object is then empty, and can be
    //   used again. If the patterns are buffered, an error in a part that is
    //   read later is thrown by the iterator that gets there.
    void                open(const sstring &,
                             OPENMODE openmode = OPEN_READ,
                             ULONG pat_buf_size = STIL_DEFAULT_PAT_BUF_SIZE);
                             // optionally specify # of pattern statements to
                             // buffer up in a sliding window
                             // 0 - implies no buffering

    // - Close a STIL file (if opened for WRITE then complete write to file)
    void                close();

    // - Verify STIL file's syntax/semantics. (Only for files opened for READ)
    void                verify();

    // - Get the pattern buffer size this STIL file was opened with (0=no buffer)
    ULONG               getPatternBufferSize() const;

    // - Get/Set the current STIL Version
    const sstring &      getVersion() const;
    void                setVersion(const sstring &);

    // - Get number of STIL extensions
    LONG                getNumExtensions() const;
    // - Query whether a certain extension exists
    BOOLEAN             hasExtension(const sstring &);
    // - Add/Get a STIL language extension specifier
    const STILExtension &  getExtension(LONG) const;
    void                   addExtension(const STILExtension &);

    // - Get/Set the current STIL Filename
//    const sstring &      getFileName() const;
//    void                setFileName(const sstring &);

    // - Get/Set the Header block (new used for writing)
    const STILHeader *  getHeader() const;
    void                setHeader(const STILHeader &) ;

    // - Get/Set the Signals block
    const STILSignals * getSignals() const;
    void                setSignals(const STILSignals &) ;

    // - Audit and add a new SignalGroups block
    void                addSignalGroups(const STILSignalGroups &);

    // - Audit and add a new PatternBurst block
    void                addPatternBurst(const STILPatternBurst &);

    // - Audit and add a new PatternExec block
    void                addPatternExec(const STILPatternExec &);

    // - Audit and add a new Spec block
    void                addSpec(const STILSpec &);

    // - Audit and add a new Category block
    void                addCategory(const STILCategory &);

    // - Audit and add a new Selector block
    void                addSelector(const STILSelector &);

    // - Audit and add a new Timing block
    void                addTiming(const STILTiming &);

    // - Audit and add a new ScanStructures block
    void                addScanStructures(const STILScanStructures &);

    // - Audit and add a new Procedures block
    void                addProcedures(const STILProcedures &);

    // - Audit and add a new MacroDefs block
    void                addMacroDefs(const STILMacroDefs &);

    // - Allocate a new Pattern block
    STILPattern *       newPattern();

    // - Get a Pattern's reference count. This is how many times the
    //   given pattern is uniquely referenced for this STIL object within
    //   a PatList or PatternBurst
    LONG               getPatternRefCount(const sstring& pat);

    // - Get an Evaluation Engine for a given Pattern and it's n'th reference
    //   If n'th reference not specified then use first reference.
    //   This Evaluation Engine will be properly setup to evaluate signals
    //   and WFCS's for the Pattern given it's presence within the PatternExec,
    //   PatternBurst, & PatList where it was referenced.
    STILEvalEngine*    getEvalEngine(const sstring& pat, LONG nth_reference=1);
    void                destroyEvalEngine(const STILEvalEngine *);

  // Private members
  private:

    //----------------------- private member functions -----------------------

    // - Determine all of the setup paths possible for a single Pattern based
    //    on the combinations of PatternExecs and PatternBursts. Be able to
    //    print all possible paths, and to setup for a specific path.
    void                buildPatternPaths(const sstring& patname);
    void                printPatternPaths(FILE * pOutFile);

    // - Verify the references inside a PatternBurst block (for the block and
    //    its patlist_items)
    // Was validatePatternBurst_ref, still refers to PatternBurstRef
    bool                validatePatternBurst(const STILEntity &) const;

    // - The work of open(), without cleaning up after errors
    void                openFile();

    // - Stop reading and close the file, without writing anything
    void                closeFile();

    // - Write out the STIL object to the specified file
    void                write(FILE *) const;

    // - Update all complex entries in a newly copied object
    void                updateEntityList();

    //----------------------- private members --------------------------------

    // duplicate of stilentity value:
    //sstring                 m_filename;          // Name of STIL file
    OPENMODE               m_openmode;          // Open mode for the fstream
    FILE                  *m_pFile;            // File stream ptr for STIL file.
    static STIL           *m_pThreaded;        // The object using the parser thread, if any
    ULONG                  m_patternBufferSize;  // Pattern block buffer size

    sstring            m_version;           // STIL Version (from STIL <version>)

    STILHeader             m_header;            // STIL Header
    STILSignals            m_signals;           // STIL Signals block

    std::list<STILSignalGroups> m_signalGroupsList; // STIL List of SignalGroups blocks
    std::list<STILPattern>      m_patternList;      // STIL List of Pattern blocks
    std::list<STILPatternBurst> m_patternBurstList; // STIL List of PatternBurst blocks
    std::list<STILPatternExec>  m_patternExecList;  // STIL List of PatternExec blocks
    std::list<STILSpec>         m_specList;         // STIL List of Spec blocks
    std::list<STILCategory>     m_categoryList;     // STIL List of Category blocks
    std::list<STILSelector>     m_selectorList;     // STIL List of Selector blocks
    std::list<STILTiming>       m_timingList;       // STIL List of Timing blocks
    std::list<STILScanStructures> m_scanStructuresList;  // STIL List of ScanStructures blocks
    std::list<STILProcedures>   m_proceduresList;   // STIL List of Procedures blocks
    std::list<STILMacroDefs>    m_macroDefsList;    // STIL List of Macrodefs blocks

    // - A Linked list of all of the PatternBurst/Pattern paths
    std::list< std::list<STILEntity*> >  m_paths;

    std::vector<STILExtension>  m_stilExts;

}; // end STIL class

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
inline ULONG STIL::getPatternBufferSize() const { return m_patternBufferSize; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring & STIL::getVersion() const { return m_version; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
inline void STIL::setVersion(const sstring & v) { m_version = v; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILHeader * STIL::getHeader() const { return &m_header; }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const STILSignals * STIL::getSignals() const { return &m_signals; }


//inline const sstring & STIL::getFileName() const { return m_filename; }
//inline void STIL::setFileName(const sstring & f) { m_filename = f; }

#endif
