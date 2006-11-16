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
 *     Revision 1.3  2006/04/10 13:09:14  joel1234567
 *     Removed duplicate m_filename variable
 *
 *     Revision 1.2  2006/02/02 01:45:58  dsprague
 *     Fix segmentation faults related to no PatternExec in the STIL stream
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:39  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include <pthread.h>       // POSIX thread lib, run parser in separate thread


//This block is to enable the use of semaphores
//#ifdef __xxx__
#ifdef __xlC__
 #define _MULTI_THREADED
 #include <sys/ipc.h>
 #include <sys/sem.h>
 #include <sys/stat.h>
#else
 #include <semaphore.h>     // Semaphore library
 #undef open
 #define open open
#endif

#include "stilcom.h"           // Common macros, typedefs
#include "stil.h"          // STIL interface

#include "stilcomstr.h"
#include <list>

using std::list;


#ifdef __xlC__
extern "C" int stil_yyparse();          // yyparse function built by YACC
#else
extern     int stil_yyparse();          // yyparse function built by YACC
#endif
extern void stiltok_parse_new_file();

extern void stilgmr_set_stil(STIL *, const sstring); // function to pass "STIL *" & base filename to YACC
extern void stiltok_set_file(FILE *); // function to pass STIL "FILE *" to LEX
extern void stiltok_setbase_path(sstring); // function to pass STIL base path to LEX

bool STIL::m_openedThreaded = FALSE;   // Init to no threaded STIL's open yet

extern FILE *    p_orig_file;

//! For now make these semaphores global since we cannot have more than on
//! parser going at a time AFAIK. Eventually these semaphores should become
//! part of the class as we extend the STIL API's to support multiple parsers
//! going in multiple threads all at once.  Maybe this can be done with
//! Flex/Bison or ANTLR??
//#ifdef __xxx__
#ifdef __xlC__
 int       semaphoreId  = -1;
 struct    sembuf  lockProducer = { 0,-1,0};
 struct    sembuf  unlockProducer = {0,1,0};
 struct    sembuf  lockConsumer  = {1,-1,0};
 struct    sembuf  unlockConsumer = {1,1,0};
#else
 sem_t  stil_producer_semaphore; // Semaphore to enable producer (parser)
 sem_t  stil_consumer_semaphore; // Semaphore to enable consumer (API client)
 //Define functions used to enable and disable the two semaphores
#endif

//--------------------------------------------------------------------------
//!
//!\brief  Default Constructor for a STIL object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STIL::STIL() :
               STILBlock(Main),
               m_openmode(OPEN_NONE),
               m_pFile(NULL),
               m_patternBufferSize(0),
               m_version(""),
               m_header(),
               m_signals(),
               m_signalGroupsList(),
               m_patternList(),
               m_patternBurstList(),
               m_patternExecList(),
               m_categoryList(),
               m_selectorList(),
               m_timingList(),
               m_scanStructuresList(),
               m_proceduresList(),
               m_macroDefsList(),
               m_stilExts()
{

  TRACEID("STIL::STIL",SEV_4);

} // end STIL::STIL


//--------------------------------------------------------------------------
//!
//!\brief  Copy Constructor for a STIL object.
//!
//!\param  stil   Source object to construct this object from
//!
//!\return
//!
//--------------------------------------------------------------------------
STIL::STIL(const STIL & stil) :
               STILBlock(stil),
               m_openmode(OPEN_WRITE),
               m_pFile(NULL),
               m_patternBufferSize(stil.m_patternBufferSize),
               m_version(stil.m_version),
               m_header(stil.m_header),
               m_signals(stil.m_signals),
               m_signalGroupsList(stil.m_signalGroupsList),
               m_patternList(stil.m_patternList),
               m_patternBurstList(stil.m_patternBurstList),
               m_patternExecList(stil.m_patternExecList),
               m_categoryList(stil.m_categoryList),
               m_selectorList(stil.m_selectorList),
               m_timingList(stil.m_timingList),
               m_scanStructuresList(stil.m_scanStructuresList),
               m_proceduresList(stil.m_proceduresList),
               m_macroDefsList(stil.m_macroDefsList),
               m_stilExts(stil.m_stilExts)
{

  TRACEID("STIL::STIL(const STIL &)",SEV_4);

  //setFileName(getFileName() + "_copy");
  m_filename = m_filename + "_copy";

  //! Update all complex entries in the entity list
  updateEntityList();

  //! Call the "open" member function to open the STIL file
  open(m_filename,m_openmode,m_patternBufferSize);

} // end STIL::STIL(const STIL &)


//--------------------------------------------------------------------------
//!
//!\brief  Constructor a STIL object from a STIL filename.
//!
//!\param  filename_arg Filename
//!\param  omode        Open mode (to open fstream)
//!\param  pbsize       Pattern buffer size (0 = no buffer). Sets # of pattern statements to keep loaded in memory at one time.
//!
//!\return
//!
//--------------------------------------------------------------------------
STIL::STIL(const sstring &filename_arg,
           OPENMODE omode,
           ULONG pbsize) :
                                   STILBlock(Main),
                                   m_openmode(omode),
                                   m_patternBufferSize(pbsize),
                                   m_pFile(NULL),
                                   m_version(""),
                                   m_header(),
                                   m_signals(),
                                   m_signalGroupsList(),
                                   m_patternList(),
                                   m_patternBurstList(),
                                   m_patternExecList(),
                                   m_categoryList(),
                                   m_selectorList(),
                                   m_timingList(),
                                   m_scanStructuresList(),
                                   m_proceduresList(),
                                   m_macroDefsList(),
                                   m_stilExts()
                               {

  TRACEID("STIL::STIL",SEV_4);

  //! Call the "open" member function to open the STIL file
  open(m_filename,m_openmode,m_patternBufferSize);

} // end STIL::STIL


//--------------------------------------------------------------------------
//!
//!\brief  Destructor for a STIL object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STIL::~STIL() {

  TRACEID("STIL::~STIL",SEV_4);

} // end STIL::~STIL


//--------------------------------------------------------------------------
//!
//!\brief  Assignment operator.
//!
//!\param  stil Source object to assign this object from
//!
//!\return  (STIL&)
//!
//--------------------------------------------------------------------------
STIL &  STIL::operator=(const STIL & stil) {

  TRACEID("STIL::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(stil);

  //! Copy all members
  m_filename            = stil.m_filename + "_operator=";
  m_openmode            = OPEN_WRITE;
  m_patternBufferSize = stil.m_patternBufferSize;
  m_pFile              = NULL;
  m_version             = stil.m_version;
  m_header              = stil.m_header;
  m_signals             = stil.m_signals;
  m_signalGroupsList   = stil.m_signalGroupsList;
  m_patternList        = stil.m_patternList;
  m_patternBurstList   = stil.m_patternBurstList;
  m_patternExecList    = stil.m_patternExecList;
  m_categoryList       = stil.m_categoryList;
  m_selectorList       = stil.m_selectorList;
  m_timingList         = stil.m_timingList;
  m_scanStructuresList = stil.m_scanStructuresList;
  m_proceduresList     = stil.m_proceduresList;
  m_macroDefsList      = stil.m_macroDefsList;
  m_stilExts            = stil.m_stilExts;

  //! Update all complex entries in the entity list
  updateEntityList();

  //! Call the "open" member function to open the STIL file
  open(m_filename,m_openmode);

  return *this;

} // end STIL::operator=


//--------------------------------------------------------------------------
//!
//!\brief  Initialize the STIL object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STIL::init() {

  TRACEID("STIL::init()",SEV_4);

  // Initialize the base class
  STILBlock::init(Main);

  m_filename = "";
  m_openmode = OPEN_NONE;
  m_pFile   = NULL;
  m_version  = "";
  m_header.init();
  m_signals.init();
  m_signalGroupsList.clear();
  m_patternList.clear();
  m_patternBurstList.clear();
  m_patternExecList.clear();
  m_categoryList.clear();
  m_selectorList.clear();
  m_timingList.clear();
  m_scanStructuresList.clear();
  m_proceduresList.clear();
  m_macroDefsList.clear();
  m_stilExts.clear();

} // end STIL::init

//--------------------------------------------------------------------------
//!
//!\brief  Open a STIL file as either READ or WRITE
//!
//!\param  fname STIL filename to use for open
//!\param  omode Mode for opening the file stream
//!\param  pbsize Pattern buffer size (0 = no buffer)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STIL::open(const sstring & fname, OPENMODE omode, ULONG pbsize) {

  // Need to rename as "sopen" because one of the included files #defines open()
  //  to open64 on AIX (yeah, thats smart...). Get link errors unless renamed.

  TRACEID("STIL::open",SEV_4);

  bool threaded = false;      // Is threads required for this open

  pthread_t parser_thread;    // run yyparse in separate thread
  p_orig_file = NULL;


  //! Save in the filename and open mode parameters
  m_filename            = fname;
  m_openmode            = omode;
  m_patternBufferSize = pbsize;

  //! If this STIL object is opened as READ and has a buffer size then
  //! threads and controlling semaphores are required
  if (   (m_openmode == OPEN_READ)
      && m_patternBufferSize) {

    //! Ensure no other STIL object has been opened as threaded
    if (m_openedThreaded) {
      // NOTE: If we really want to support this then we will need to
      //       have a fully object-oriented parser such that the parser
      //       and it's state is all contained as an object with each
      //       STIL file.  May be do-able with new versions of Bison or
      //       with newer technology parsers like ANTLR
      MSG(SEV_T,("Attempted to open multiple STIL files as threaded."));

    }


//#ifdef __xxx__
#ifdef __xlC__

    //! Create the two semaphores
    semaphoreId = semget(IPC_PRIVATE, 2, S_IRUSR | S_IWUSR);
    if(semaphoreId <= 0){
      MSG(SEV_T,("SemaphoreId could not be initialized"));
    }
    //! Initialization of producer semaphore to 1
    if(semctl(semaphoreId, 0, SETVAL, (int)1) != 0){
      MSG(SEV_T,("The producer semaphore could not be initialized"));
    }
    //! Initialization of consumer semaphore to 1
    if(semctl(semaphoreId, 1, SETVAL, (int)1) != 0){
      MSG(SEV_T,("The consumer semaphore could not be initialized"));
    }
    //! Disable consumer semaphore
    semop(semaphoreId, &lockConsumer,1);

#else

    //! Initialize the producer/consumer semaphores
    sem_init(&stil_producer_semaphore,0,1);
    sem_init(&stil_consumer_semaphore,0,1);

    //! Disable consumer semaphore
    sem_wait(&stil_consumer_semaphore);

#endif


    //! Indicate that we've opened a threaded STIL object
    m_openedThreaded = true;
    threaded        = true;
  }

  //! Ensure the FILE is not already open
  if (m_pFile) {
    MSG(SEV_T,("File already in use. Open of STIL file failed."));
  }

  //! Ensure the FILE is not already open
  if (m_pFile) {
    MSG(SEV_T,("File already in use. Open of STIL file failed."));
  }

  //! Don't allow bufered option for files opened as OPEN_WRITE yet!!
  if ( (m_openmode == OPEN_WRITE) && m_patternBufferSize) {
    MSG(SEV_S,("STIL file opened as WRITE as well as buffered is unsupported."));
  }

  //! Open the file based on the requested open mode
  switch (m_openmode) {
    case  OPEN_READ:
      //! Open the STIL file for input
      if (m_filename == "") {
        MSG(SEV_I,("Reading STIL File from stdin"));
        m_pFile = stdin;
      }
      else {
        MSG(SEV_I,("Opening (input)  STIL File: %s",m_filename.c_str()));

        BOOLEAN open_compressed = FALSE;
        char buffer[256];

        //! If the file has been gzipped and this name is used, get ready to
        //!   open a compressed file
        if (m_filename.find(".gz") == (m_filename.size()-3) ) {
          open_compressed = TRUE;
        }
        //! If the user specified the unzipped filename, try and open the file:
        else if (!(m_pFile = fopen(m_filename.c_str(),"r"))) {
          //! If the file was opened, all is good. If it wasnt opened, see
          //!  if a zipped version of the file exists -
          if (m_pFile = fopen( ((sstring)(m_filename+".gz")).c_str(), "r"))
          {
            open_compressed = TRUE;
            m_filename += ".gz";
            MSG(SEV_I,("Reading compressed version of the file (%s).", m_filename.c_str() ));
            fclose(m_pFile);
          }
        }

        if (open_compressed)  {
#ifdef __xlC__
          sprintf(buffer,"/usr/prod/contrib/bin/gunzip -c %s",m_filename.c_str());
#else
          sprintf(buffer,"/bin/gunzip -c %s",m_filename.c_str());
#endif
          m_pFile = popen(buffer,"r");
        }
      }
      break;
    case  OPEN_WRITE:
      //! Open the STIL file for output
      if (m_filename == "") {
        MSG(SEV_I,("Writing STIL File to stdout"));
        m_pFile = stdout;
      }
      else {
        MSG(SEV_I,("Opening (output) STIL File: %s",m_filename.c_str()));
        m_pFile = fopen(m_filename.c_str(),"w");
      }
      break;
    default:
      MSG(SEV_T,("Invalid Type of open mode specified."));
      break;
  } // end switch

  //! Ensure open was successful
  if (!m_pFile) {
    MSG(SEV_T,("Unable to open STIL '%s'",m_filename.c_str()));
  }

  //! If this file was opened for read
  if (m_openmode == OPEN_READ) {
    char *pathname = new char[255];
    char *pathname_back;
    // If filename does not start with a '/' it is a relative pathname
    if ( strncmp (m_filename.c_str(),"/",1) != 0 )  {
      FILE * fp;
      //! Make system calls to get current pathname information
      // (Not really sure how portable this may be)
      system("pwd>DIRECTORYNAME");
      if ( (fp = fopen("DIRECTORYNAME","r")) == NULL) MSG(SEV_T,("Can't open temp file DIRECTORYNAME where absolute path is stored.\n"));
      if ( (fgets(pathname, 255, fp)) == NULL) MSG(SEV_T,("Can't get any info from temp file DIRECTORYNAME.\n"));
      system("rm DIRECTORYNAME");

      //Remove newline character from pathname
      pathname_back = pathname + (strlen(pathname) - 1);
      *pathname_back = '\0';
      //! Combine name of file being parsed with the current directory to get base
      //! directory (for use with relative Include file locations)
      strcat(pathname,"/");
      //If there is a '/' in the filename, then the pathname is not the base
      if ( strchr((char *)m_filename.c_str(), '/') ) {
        strcat(pathname,m_filename.c_str());
        pathname_back = strrchr(pathname,'/');
        *(pathname_back + 1) = '\0';
      }
    } // end if
    else  { // Otherwise it is an absolute pathname
      strcpy(pathname,m_filename.c_str());
      pathname_back = strrchr(pathname,'/');
      *(pathname_back + 1) = '\0';
    }

    //! Tell LEX about the base path of the file being parsed
    stiltok_setbase_path(pathname);

    //! Tell LEX about the file to use for input
    stiltok_set_file(m_pFile);

#ifdef __GNUC__
    // This is necessary if serially opening multiple STIL files
    stiltok_parse_new_file();
#endif

    //! Tell YACC to use "this" stil object for parsing
    stilgmr_set_stil(this, m_filename);

    //! Kick off the parser
    //! NOTE: For theaded STIL files the parser runs it it's own thread
    if (threaded) {


//#ifdef __xxx__
#ifdef __xlC__
    //! Initialize the producer/consumer semaphores to both be inactive
    if(semctl(semaphoreId, 0, SETVAL, (int)0) != 0){
      MSG(SEV_T,("The producer semaphore could not be initialized"));
    }
    if(semctl(semaphoreId, 1, SETVAL, (int)0) != 0){
      MSG(SEV_T,("The consumer semaphore could not be initialized"));
    }

      pthread_create(&parser_thread,
                     NULL,
                     (void*(*)(void*)) &stil_yyparse,
                     NULL);

      //! Block waiting for producer to enable consumer
      //! NOTE: This blocks here before returning from the "open()"
      //!       to prevent the client of the API's from trying to
      //!       consume before the producer (parser) has produced
      //!       up to the first pattern block's buffer size
      MSG(SEV_1,("ZZZ-Semaphore: block on consumer..."));
      semop(semaphoreId, &lockConsumer, 1);
      MSG(SEV_1,("ZZZ-Semaphore: consumer free..."));


#else
      //! Initialize the producer/consumer semaphores to both be inactive
      sem_init(&stil_producer_semaphore,0,0);
      sem_init(&stil_consumer_semaphore,0,0);

      pthread_create(&parser_thread,
                     NULL,
                     (void*(*)(void*)) &stil_yyparse,
                     NULL);

      //! Block waiting for producer to enable consumer
      //! NOTE: This blocks here before returning from the "open()"
      //!       to prevent the client of the API's from trying to
      //!       consume before the producer (parser) has produced
      //!       up to the first pattern block's buffer size
      MSG(SEV_1,("ZZZ-Semaphore: block on consumer..."));
      sem_wait(&stil_consumer_semaphore);
      MSG(SEV_1,("ZZZ-Semaphore: consumer free..."));

#endif

    }
    else {
      stil_yyparse();
    }

    delete pathname;
  }

} // end STIL::open

//--------------------------------------------------------------------------
//!
//!\brief  Close the STIL object and do any cleanup processing
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::close() {

  TRACEID("STIL::close",SEV_4);

  //! If this file was opened for WRITE
  if (m_openmode == OPEN_WRITE) {

    //! Write out STIL object
    write(m_pFile);

  }

  //! Close the associated FILE
  if (   (m_pFile != NULL)
      && (m_pFile != stdin)       // Let OS close stdin
      && (m_pFile != stdout)      // Let OS close stdout
     ) {
    MSG(SEV_I,("Closing STIL file: %s",m_filename.c_str()));
    fclose(m_pFile);
    m_pFile = NULL;

    // We can open one threaded file at a time, but not more than one at a
    //  time. If we just had one threaded file open, then right now we're
    //  closing it- so set the "opened & threaded" file back to false.
    // That way, we are able to "serially" open one threaded file after
    //  another.
    if (m_openedThreaded) {
//#ifdef __xxx__
#ifdef __xlC__
     // nada
#else
      sem_destroy(&stil_producer_semaphore);
      sem_destroy(&stil_consumer_semaphore);
#endif
      m_openedThreaded = false;
    }
  }


} // end STIL::close


//--------------------------------------------------------------------------
//!
//!\brief  Verify the STIL object for syntax & semantics
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::verify() {

  TRACEID("STIL::verify",SEV_4);

  STIL::ConstIterator     iter;

  //! Ensure this file was opened for READ
  if (m_openmode == OPEN_WRITE) {
    MSG(SEV_T,("Cannot Verify a STIL object opened for WRITE."));
  }

  //! Get an iterator to iterate over entire STIL object
  iter = constIterator();

  while (iter.isValid()) {
    MSG(SEV_I,("Verify: Type: %03d  Name: '%s'", (*iter).getType(),
                                                 (*iter).getName().c_str()))

    // Temp fix to test low-level iteration of pattern data with thread support
    // Remove once tested to ensure higher-level iteration at the STIL level
    STIL::ConstIterator     pat_iter;
    if ((*iter).getType() == STIL::Pattern) {
      pat_iter = ((STILBlock*)&*iter)->constIterator();
      while (pat_iter.isValid()) {
        pat_iter++;
      }
    }
    // ... end temp fix

    iter++;
  }

} // end STIL::verify


//--------------------------------------------------------------------------
//!
//!\brief  Write out the object to a given file
//!
//!\param  p_fout FILE* to write to
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::write(FILE * p_fout) const {

  TRACEID("STIL::write",SEV_4);

  //! Ensure this STIL object was opened for WRITE
  if (m_openmode != OPEN_WRITE) {
    MSG(SEV_T,("Write failed for STIL file: %s",m_filename.c_str()));
  }

  if (m_pFile != stdout) {
    MSG(SEV_I,("Writing STIL file: %s",m_filename.c_str()));
  }

  //! Write STIL <version> statement
  fprintf(p_fout,"STIL %s\n",m_version.c_str());

  if (m_stilExts.size() > 0) {
    fprintf(p_fout, "{\n");
    for (LONG extIdx = 0; extIdx < m_stilExts.size(); ++extIdx) {
      fprintf(p_fout, "  %s %s;\n", m_stilExts[extIdx].extName.c_str(), m_stilExts[extIdx].extVersion.c_str() );
    }
    fprintf(p_fout, "}\n");
  }
  else {
    fprintf(p_fout,";\n\n");
  }


  //STILHeader         * p_header;
  //STILSignals        * p_signals;
  //STILSignalGroups   * p_signalgroups;
  //STILPattern        * p_pattern;
  //STILPatternBurst   * p_patternburst;
  //STILPatternExec    * p_patternexec;
  //STILCategory       * p_category;
  //STILSelector       * p_selector;
  //STILTiming         * p_timing;
  //STILScanStructures * p_scanstructures;
  //STILProcedures     * p_procedures;
  //STILMacroDefs      * p_macrodefs;
  //
  ConstIterator            entity_iter;

  entity_iter = constIterator();  // get an entity iterator for this block

  // MSG(SEV_I,("Count: %d",m_entityList.size()));

  //! While entities remain to be written
  while (entity_iter.isValid()) {

    //if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,0); }
    //else {
    //  //! Determine the entity type and process accordingly
    //  switch ((*entity_iter).getType()) {
    //    case Header        :
    //      p_header = (STILHeader *)(&(*entity_iter));
    //      p_header -> write(p_fout);
    //      break;
    //    case Signals       :
    //      p_signals = (STILSignals *)(&(*entity_iter));
    //      p_signals -> write(p_fout);
    //      break;
    //    case SignalGroups  :
    //      p_signalgroups = (STILSignalGroups *)(&(*entity_iter));
    //      p_signalgroups -> write(p_fout);
    //      break;
    //    case Pattern       :
    //      p_pattern = (STILPattern *)(&(*entity_iter));
    //      p_pattern -> write(p_fout);
    //      break;
    //    case PatternBurst  :
    //      p_patternburst = (STILPatternBurst *)(&(*entity_iter));
    //      p_patternburst -> write(p_fout);
    //      break;
    //    case PatternExec   :
    //      p_patternexec = (STILPatternExec *)(&(*entity_iter));
    //      p_patternexec -> write(p_fout);
    //      break;
    //    case Category      :
    //      p_category = (STILCategory *)(&(*entity_iter));
    //      p_category -> write(p_fout);
    //      break;
    //    case Selector      :
    //      p_selector = (STILSelector *)(&(*entity_iter));
    //      p_selector -> write(p_fout);
    //      break;
    //    case Timing        :
    //      p_timing = (STILTiming *)(&(*entity_iter));
    //      p_timing -> write(p_fout);
    //      break;
    //    case ScanStructures:
    //      p_scanstructures = (STILScanStructures *)(&(*entity_iter));
    //      p_scanstructures -> write(p_fout);
    //      break;
    //    case Procedures    :
    //      p_procedures = (STILProcedures *)(&(*entity_iter));
    //      p_procedures -> write(p_fout);
    //      break;
    //    case MacroDefs     :
    //      p_macrodefs = (STILMacroDefs *)(&(*entity_iter));
    //      p_macrodefs -> write(p_fout);
    //      break;
    //    default:
    //      MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
    //      break;
    //
    //  } // end switch
    //
    //} // end else

    (*entity_iter).write(p_fout);

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

} // end STIL::write


//--------------------------------------------------------------------------
//!
//!\brief  Update all complex entries in the entity list
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::updateEntityList() {

  TRACEID("STIL::updateEntityList",SEV_4);

  list<STILEntity *>::iterator        el_begin(m_entityList.begin());
  list<STILEntity *>::iterator        el_end(m_entityList.end());

  list<STILSignalGroups>::iterator    sg_begin(m_signalGroupsList.begin());
  list<STILSignalGroups>::iterator    sg_end(m_signalGroupsList.end());

  list<STILPattern>::iterator         pat_begin(m_patternList.begin());
  list<STILPattern>::iterator         pat_end(m_patternList.end());

  list<STILPatternBurst>::iterator    pb_begin(m_patternBurstList.begin());
  list<STILPatternBurst>::iterator    pb_end(m_patternBurstList.end());

  list<STILPatternExec>::iterator     pe_begin(m_patternExecList.begin());
  list<STILPatternExec>::iterator     pe_end(m_patternExecList.end());

  list<STILCategory>::iterator        cat_begin(m_categoryList.begin());
  list<STILCategory>::iterator        cat_end(m_categoryList.end());

  list<STILSelector>::iterator        sel_begin(m_selectorList.begin());
  list<STILSelector>::iterator        sel_end(m_selectorList.end());

  list<STILTiming>::iterator          tim_begin(m_timingList.begin());
  list<STILTiming>::iterator          tim_end(m_timingList.end());

  list<STILScanStructures>::iterator  ss_begin(m_scanStructuresList.begin());
  list<STILScanStructures>::iterator  ss_end(m_scanStructuresList.end());

  list<STILProcedures>::iterator      pro_begin(m_proceduresList.begin());
  list<STILProcedures>::iterator      pro_end(m_proceduresList.end());

  list<STILMacroDefs>::iterator       mac_begin(m_macroDefsList.begin());
  list<STILMacroDefs>::iterator       mac_end(m_macroDefsList.end());

  //! Base class (STILBlock) has taken care of copying all simple entries
  //! in the entity list.  Now this class must take care of updating all
  //! non-simple entry pointers

  //! loop through all entities
  while (el_begin != el_end) {
    //! if this entity is complex entry allocate then adjust it's pointer
    //! to point to the correct copy of the entity.
    if ((*el_begin)->getType() > __COMPLEX__STIL__ENTITIES) {
      //! Determine the entity type and process accordingly
      switch ((**el_begin).getType()) {
        case Header        :
          *el_begin = &m_header;     // Point to copied header block
          break;
        case Signals       :
          *el_begin = &m_signals;    // Point to copied signals block
          break;
        case SignalGroups  :
          //! Ensure we still have a valid signalgroups block left
          if (sg_begin == sg_end) {
            MSG(SEV_T,("Internal error...too few SignalGroups blocks available."));
          }
          *el_begin = &(*sg_begin);    // Point to copied signalgroups block
          sg_begin++;                  // Move to next signalgroups block
          break;
        case Pattern       :
          //! Ensure we still have a valid pattern block left
          if (pat_begin == pat_end) {
            MSG(SEV_T,("Internal error...too few Pattern blocks available."));
          }
          *el_begin = &(*pat_begin);   // Point to copied pattern block
          pat_begin++;                 // Move to next pattern block
          break;
        case PatternBurst  :
          //! Ensure we still have a valid patternburst block left
          if (pb_begin == pb_end) {
            MSG(SEV_T,("Internal error...too few PatternBurst blocks available."));
          }
          *el_begin = &(*pb_begin);    // Point to copied patternburst block
          pb_begin++;                  // Move to next patternburst block
          break;
        case PatternExec   :
          //! Ensure we still have a valid patternexec block left
          if (pe_begin == pe_end) {
            MSG(SEV_T,("Internal error...too few PatternExec blocks available."));
          }
          *el_begin = &(*pe_begin);    // Point to copied patternexec block
          pe_begin++;                  // Move to next patternexec block
          break;
        case Category      :
          //! Ensure we still have a valid category block left
          if (cat_begin == cat_end) {
            MSG(SEV_T,("Internal error...too few Category blocks available."));
          }
          *el_begin = &(*cat_begin);   // Point to copied category block
          cat_begin++;                 // Move to next category block
          break;
        case Selector      :
          //! Ensure we still have a valid selector block left
          if (sel_begin == sel_end) {
            MSG(SEV_T,("Internal error...too few Selector blocks available."));
          }
          *el_begin = &(*sel_begin);   // Point to copied selector block
          sel_begin++;                 // Move to next selector block
          break;
        case Timing        :
          //! Ensure we still have a valid timing block left
          if (tim_begin == tim_end) {
            MSG(SEV_T,("Internal error...too few Timing blocks available."));
          }
          *el_begin = &(*tim_begin);   // Point to copied pattern block
          tim_begin++;                 // Move to next pattern block
          break;
        case ScanStructures :
          //! Ensure we still have a valid scanstructure block left
          if (ss_begin == ss_end) {
            MSG(SEV_T,("Internal error...too few ScanStructures blocks available."));
          }
          *el_begin = &(*ss_begin);    // Point to copied scanstructures block
          ss_begin++;                  // Move to next scanstructures block
          break;
        case Procedures     :
          //! Ensure we still have a valid macrodefs block left
          if (pro_begin == pro_end) {
            MSG(SEV_T,("Internal error...too few Procedures blocks available."));
          }
          *el_begin = &(*pro_begin);    // Point to copied procedures block
          pro_begin++;                  // Move to next procedures block
          break;
        case MacroDefs      :
          //! Ensure we still have a valid macrodefs block left
          if (mac_begin == mac_end) {
            MSG(SEV_T,("Internal error...too few MacroDefs blocks available."));
          }
          *el_begin = &(*mac_begin);    // Point to copied macrodefs block
          mac_begin++;                  // Move to next macrodefs block
          break;
        default:
          MSG(SEV_S,("Invalid entry (%d) for this block type",(**el_begin).getType()));
          break;

      } // end switch
    } // end if
    el_begin++;
  }

  //! Ensure there were not any extra signalgroups blocks left over
  if (sg_begin != sg_end) {
    MSG(SEV_T,("Internal error...too many SignalGroups blocks available."));
  }

  //! Ensure there were not any extra pattern blocks left over
  if (pat_begin != pat_end) {
    MSG(SEV_T,("Internal error...too many Pattern blocks available."));
  }

  //! Ensure there were not any extra patternburst blocks left over
  if (pb_begin != pb_end) {
    MSG(SEV_T,("Internal error...too many PatternBurst blocks available."));
  }

  //! Ensure there were not any extra patternexec blocks left over
  if (pe_begin != pe_end) {
    MSG(SEV_T,("Internal error...too many PatternExec blocks available."));
  }

  //! Ensure there were not any extra category blocks left over
  if (cat_begin != cat_end) {
    MSG(SEV_T,("Internal error...too many Category blocks available."));
  }

  //! Ensure there were not any extra selector blocks left over
  if (sel_begin != sel_end) {
    MSG(SEV_T,("Internal error...too many Selector blocks available."));
  }

  //! Ensure there were not any extra timing blocks left over
  if (tim_begin != tim_end) {
    MSG(SEV_T,("Internal error...too many Timing blocks available."));
  }

  //! Ensure there were not any extra scanstructures blocks left over
  if (ss_begin != ss_end) {
    MSG(SEV_T,("Internal error...too many ScanStructures blocks available."));
  }

  //! Ensure there were not any extra procedures blocks left over
  if (pro_begin != pro_end) {
    MSG(SEV_T,("Internal error...too many Procedures blocks available."));
  }

  //! Ensure there were not any extra macrodefs blocks left over
  if (mac_begin != mac_end) {
    MSG(SEV_T,("Internal error...too many MacroDefs blocks available."));
  }


} // end STIL::updateEntityList


//--------------------------------------------------------------------------
//!
//!\brief  Set the Header block for this STIL object
//!
//!\param  header_arg New Header object to set
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::setHeader(const STILHeader &header_arg) {

  TRACEID("STIL::setHeader()",SEV_4);

  //! Copy the Header
  m_header = header_arg;

  //! Add the Header to the entity list
  addEntity(m_header);

}

//--------------------------------------------------------------------------
//!
//!\brief  Set the Signals block for this STIL object
//!
//!\param  signals_arg New Signals block to set
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STIL::setSignals(const STILSignals & signals_arg) {

  TRACEID("STIL::setSignals()",SEV_4);

  //! As per the spec, only the first Signals block defined gets processed
  //! Further declarations are ignored.
  if (m_signals.getCount() == 0)  {
    //! Copy the Signals
    m_signals = signals_arg;

    //! Add the Signals to the entity list
    addEntity(m_signals);
  } else {
    MSG(SEV_W,("Multiple Signal blocks have been defined. Only the first is being processed."));
  }
}


//--------------------------------------------------------------------------
//!
//!\brief  Add a SignalGroups block to this STIL object
//!
//!\param  sg ignalGroups block to add
//!
//!\return  void
//!
//--------------------------------------------------------------------------
void STIL::addSignalGroups(const STILSignalGroups & sg) {

  TRACEID("STIL::addSignalGroups",SEV_4);

  //! Add the new STILSignalGroups object to the end of the list
  m_signalGroupsList.push_back(sg);

  //! Add a pointer to this new signalgroups object in the entity list
  addEntity(m_signalGroupsList.back());

} // end STIL::addSignalGroups

//--------------------------------------------------------------------------
//!
//!\brief  Allocate a new Pattern block within this STIL object
//!
//!\param
//!
//!\return  (STILPattern *) ptr to newly allocated Pattern block
//!
//--------------------------------------------------------------------------
STILPattern * STIL::newPattern() {

  TRACEID("STIL::newPattern",SEV_4);

  //! Add a default STILPattern object to the end of the list
  m_patternList.resize(m_patternList.size() + 1);

  //! Add a pointer to this new pattern object in the entity list
  addEntity(m_patternList.back());

  //MSG(SEV_I,("Pattern Count: %d",m_patternList.size()));

  //! Return a pointer to this new STILPattern object
  return &(m_patternList.back());

} // end STIL::newPattern


//--------------------------------------------------------------------------
//!
//!\brief  Search all Pattern bursts to see if a Pattern is referenced,
//!             creating a list of all paths (lists of STILEntities)
//!
//!\param  patname The pattern name to locate
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::buildPatternPaths(const sstring& patname) {

  TRACEID("STIL::buildPatternPaths",SEV_4);

  // Put an example in here...

  list<STILEntity*>                          find_list;
  list<STILEntity*>::const_iterator          find_iter;

  list<STILEntity*>                          path;
  list<STILEntity*>::const_iterator          path_iter;

  list< list<STILEntity*> >::iterator        paths_iter;
  list< list<STILEntity*> >::iterator        paths_end;

  list<STILPatternBurst>::const_iterator     bursts_iter;
  list<STILPatternExec>::const_iterator      execs_iter;
  LONG                                       i=0;
  LONG                                       j=0;
  LONG                                       k=0;
  bool                                       found_exec;

  sstring                                     searchname    = patname;
  LONG                                       searchnamepos = 0;

  // Clear all paths for a previous pattern
  m_paths.clear();
  paths_end=m_paths.end();   // keep track of what the current end point is
  paths_iter=m_paths.end();  // default iter to end incase no paths exist

  // while we have a Pattern or PatternBurst name to find
  while (searchname.size()) {

     // Do for all bursts
     for ( i=0, bursts_iter=m_patternBurstList.begin();
           i<m_patternBurstList.size();
           i++, bursts_iter++) {

        // search for the selected pattern name
        find_list.clear();
        (*bursts_iter).findPattern(searchname, find_list);

        // if we are searching for a Pattern reference
        if (searchname == patname) {

           // for each pattern reference found in the burst, create a path (burst/
           //  pattern) pair.
           for (j=0, find_iter=find_list.begin();
                j<find_list.size();
                j++, find_iter++) {
              path.clear();
              path.push_back((STILEntity*)&(*bursts_iter));  // PatternBurst
              path.push_back(*find_iter);                    // Pattern
              m_paths.push_back(path); // add the path to the list of paths
           }
           // Set the paths iterator at the beginning, to cause the found
           //  PatternBurst names to used in nested search calls
           paths_iter = m_paths.begin();

        } else {
           // we just looked for a nested PatternBurst name.
             if (!find_list.empty()) {
              paths_iter=m_paths.begin();   // start with the first path
              for (k=0; k<searchnamepos; k++) paths_iter++; // jump to path using the new PatternBurst name
              // while the current path begins with the current searchname
              while ((*(*paths_iter).begin())->getName() == searchname) {
                 for (j=0, find_iter=find_list.begin();
                      j<find_list.size();
                      j++, find_iter++) {
                    path=*paths_iter;
                    path.push_front(*find_iter);   // Pattern_or_PatternBurst
                    path.push_front((STILEntity*)&(*bursts_iter));  // PatternBurst
                    m_paths.push_back(path);   // add path to list of paths
                 }
                 paths_iter++;
                 searchnamepos++;
              }
             } // list not empty
        } // searching for a nested PatternBurst name

     } // for all bursts

     // Advance the paths iterator over entries which have the same searchname.
     while ((paths_iter != paths_end) &&
            (searchname == (*(*paths_iter).begin())->getName())) paths_iter++;

     // Determine what the next search name should be
     if (paths_iter == paths_end)
        searchname = "";
     else
        searchname = (*(*paths_iter).begin())->getName();

  } //  while searching for a Pattern or nested PatternBurst names

  // For every PatternBurst/Pattern path, see if there is a PatternExec to
  //  run them.
  for ( i=m_paths.size(), paths_iter=m_paths.end();
        i>0;
        i--) {

     paths_iter--;  // get the previous node

     // get the initial PatternBurst name of the path
     searchname = (*(*paths_iter).begin())->getName();

     // Do for all PatternExecs
     found_exec = false;
     for ( j=0, execs_iter=m_patternExecList.begin();
           j<m_patternExecList.size();
           j++, execs_iter++) {

        if ((*execs_iter).referencesPatternBurst(searchname)) {
           found_exec = true;
           (*paths_iter).push_front((STILEntity*)&(*execs_iter));  // PatternExec
        }
     } // for all PatternExecs

     // If no PatternExec was found for the PatternBurst path then remove the
     //  path
     if (!found_exec) {
     m_paths.erase(paths_iter);
     }

  } // for all PatternBurst paths


  if (m_paths.empty()) {
     MSG(SEV_W,("Pattern \"%s\" was not found in any of the PatternBursts",patname.c_str()));
  }

} // end STIL::buildPatternPaths


//--------------------------------------------------------------------------
//!
//!\brief  Print all the PatternExec/PatternBurst paths which could be
//!              setup to execute a Pattern
//!
//!\param  p_fout Output file to print to
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::printPatternPaths(FILE * p_fout) {

  TRACEID("STIL::printPatternPaths",SEV_4);

  list<STILEntity*>::const_iterator          path_iter;
  list< list<STILEntity*> >::const_iterator  paths_iter;
  LONG                                       i=0;
  LONG                                       j=0;
  LONG                                       indentation;
  static char                                whitespace[] = "";

  for ( i=0, paths_iter=m_paths.begin();
        i<m_paths.size();
        i++, paths_iter++) {

    fprintf(p_fout,"\n");
    fprintf(p_fout,"Path %d :\n",i+1);
    for ( j=0, path_iter=(*paths_iter).begin();
          j<(*paths_iter).size();
          j++, path_iter++) {
       indentation = (j+1)*3;
      switch ((*path_iter)->getType()) {
        case STILEntity::PatternExec :
                ((STILPatternExec*)*path_iter)->write(p_fout);
          break;
        case STILEntity::PatternBurst  :
          fprintf(p_fout,"%*s--> PatternBurst:\n",indentation-3,whitespace);
               ((STILPatternBurstBlock*)*path_iter)->write(p_fout, indentation);
          break;
        case STILEntity::Pattern_or_PatternBurst  :
          fprintf(p_fout,"%*s--> Pattern_or_PatternBurst:\n",indentation-3,whitespace);
               ((STILPatternBurstBlock*)*path_iter)->write(p_fout, indentation);
          break;
        default:;
      } // switch
    } // for all entities in the path
  } // for all paths

} // end STIL::printPatternPaths


//--------------------------------------------------------------------------
//!
//!\brief   Audit a add a new PatternExec to the list
//!
//!\param  patexec The PatternExec to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void     STIL::addPatternExec(const STILPatternExec & patexec) {

  TRACEID("STIL::addPatternExec",SEV_4);

  bool                 valid         = true;    // assume good
  bool                 need_timing   = true;
  bool                 need_burst    = true;
  bool                 need_category;
  bool                 need_selector;
  bool                 has_patternburst = false; // PatternBurst is a req'd
                                                 //statement- check to see if it
                                                 //is defined.
  sstring               refname;
  ULONG                i;

  // Ensure that the PatternExec's domain name is unique
  list<STILPatternExec>::const_iterator begin(m_patternExecList.begin());
  list<STILPatternExec>::const_iterator end(m_patternExecList.end());
  while (begin != end) {
     if (patexec.getName() == (*begin).getName()) {
        MSG(SEV_S,("PatternExec \"%s\" has already been defined.",
                    patexec.getName().c_str()))
        valid = false;
     }
     begin++;
  } // while

  // Validate the content of the new PatternExec
  ConstIterator  entity_iter = patexec.constIterator();
  while (entity_iter.isValid()) {

    refname = (*entity_iter).getValue(); // Reference names stored in Entity's value
    switch ((*entity_iter).getType()) {
      case STILEntity::TimingRef  :
        { // required to scope internal declarations
          if (!need_timing) {
             MSG(SEV_S,("Multiple Timing references defined in PatternExec"));
             valid = false;
          } else {
             list<STILTiming>::const_iterator iter;
             for ( i=0, iter=m_timingList.begin();
                   i<m_timingList.size() && need_timing;
                   i++, iter++) {
                if ((*iter).getName() == refname) need_timing=false;
             } // for all timings
             if (need_timing) {
                MSG(SEV_S,("The Timing reference '%s' is undefined.",refname.c_str() ));
                valid = false;
             }
          }
        } // required to scope internal declarations
        break;
      case STILEntity::PatternBurstRef :
        { // required to scope internal declarations
          has_patternburst = true;
          if (!need_burst) {
             MSG(SEV_S,("Multiple PatternBurst references defined in PatternExec"));
             valid = false;
          } else {
            list<STILPatternBurst>::const_iterator iter;
            for ( i=0, iter=m_patternBurstList.begin();
                  i<m_patternBurstList.size() && need_burst;
                  i++, iter++) {
               if ((*iter).getName() == refname) need_burst=false;
            } // for all bursts
            if (need_burst) {
               MSG(SEV_S,("The PatternBurst reference '%s' is undefined.",refname.c_str() ));
               valid = false;
            }
          }
        } // required to scope internal declarations
        break;
      case STILEntity::CategoryRef :
        { // required to scope internal declarations
          need_category = true;
          list<STILCategory>::const_iterator iter;
          for ( i=0, iter=m_categoryList.begin();
                i<m_categoryList.size() && need_category;
                i++, iter++) {
             MSG(SEV_I,("Category List Item: %s",((*iter).getName()).c_str() ));
             if ((*iter).getName() == refname) need_category=false;
          } // for all categories
          if (need_category) {
             MSG(SEV_S,("The Category reference '%s' is undefined.",refname.c_str() ));
             valid = false;
          }
        } // required to scope internal declarations
      break;
      case STILEntity::SelectorRef :
        { // required to scope internal declarations
          need_selector = true;
          list<STILSelector>::const_iterator iter;
          for ( i=0, iter=m_selectorList.begin();
                i<m_selectorList.size() && need_selector;
                i++, iter++) {
             if ((*iter).getName() == refname) need_selector=false;
          } // for all selectors
          if (need_selector) {
             MSG(SEV_S,("The Selector reference '%s' is undefined.",refname.c_str() ));
             valid = false;
          }
        } // required to scope internal declarations
        break;
      case STILEntity::Ann           : break;
      case STILEntity::UserStatement : break;
      case STILEntity::UserBlock     : break;
      default:
        MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
        break;

      } // end switch
    entity_iter++;   // iterate to next entry
  } // end while loop over all entities

  //! If the STILPatternExec block has no STILPatternBurst reference,
  //! there is a grammatical error-> must terminate.
  if (!has_patternburst)  {
     MSG(NOID,("Current  STILstmt : %s", patexec.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     patexec.write(stdout);  // Dump the PatternExec
     MSG(NOID,(""));
     MSG(SEV_T,("The PatternExec block %s is missing required PatternBurst reference.",patexec.getName().c_str()))
  }

  //! Add the new STILPatternExec object to the end of the list
  m_patternExecList.push_back(patexec);

  //! Add a pointer to this new PatternExec object in the entity list
  addEntity(m_patternExecList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", patexec.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     patexec.write(stdout);  // Dump the PatternExec
     m_patternExecList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // end STIL:addPatternExec


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new PatternBurst to the list
//!
//!\param  patburst The PatternBurst to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addPatternBurst(const STILPatternBurst& patburst) {

  TRACEID("STIL::addPatternBurst",SEV_4);

  bool     valid        = true;
  sstring   patburstname = patburst.getName();

  // Iterate over all currently stored PatternBursts
  list<STILPatternBurst>::const_iterator begin(m_patternBurstList.begin());
  list<STILPatternBurst>::const_iterator end(m_patternBurstList.end());
  while (begin != end) {

     // Verify that the current PatternBurst name is not a duplicate
     if (patburstname == (*begin).getName()) {
        MSG(SEV_S,("PatternBurst \"%s\" has already been defined."
                   " The new definition is ignored.",
                    patburstname.c_str() ));
        valid=false;
     }

     // Verify that the current PatternBurst name is not already used in any
     //  previous PatList (recursive definition)
     if ((*begin).locateInPatLists(patburstname)) {
        MSG(SEV_S,("PatternBurst \"%s\" has already been defined in a PatList "
                   "for PatternBurst \"%s\"."
                   "\n   This is a recursive definition. The new definition is ignored.",
                   patburstname.c_str(), (*begin).getName().c_str() ));
        valid=false;
     }

     begin++;
  } // while

  // Now, verify the definitions within the PatternBurst:
  //   All SignalGroup references must be predefined
  //   All ScanStructure references must be predefined
  //   Note: Procedures and MacroDefs may be forward referencing
  //   Only one Start/Stop statement is allowed for a specific Pattern and
  //    only one Start/Stop statement is allowed outside of a specific
  //    Pattern (within the PatternBurst hierarchy). Therefore, all
  //    Start/Stop checks will be performed at runtime.

  // Iterate on the PatternBurst's STILBlock entities
  ConstIterator  pb_iter = patburst.constIterator();
  while (pb_iter.isValid()) {
     if ((*pb_iter).getType() == PatList) {
        // Iterate on the PatList's STILBlock entities
        ConstIterator  pl_iter = ((STILPatList&)*pb_iter).constIterator();
        while (pl_iter.isValid()) {
           // Iterate on the PatternBurstBlock's STILBlock entitites
           ConstIterator iter = ((STILPatternBurstBlock&)*pl_iter).constIterator();
           while (iter.isValid()) {
              valid &= validatePatternBurst(*iter);
              iter++;
           } // iterate on PatternBurstBlock
           pl_iter++;
        } // iterate on PatList
     } else {
        valid &= validatePatternBurst(*pb_iter);
     }
     pb_iter++;
  } // iterate on PatternBurst


  //! Add the new STILPatternBurst object to the end of the list
  m_patternBurstList.push_back(patburst);

  //! Add a pointer to this new PatternBurst object in the entity list
  addEntity(m_patternBurstList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", patburst.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     patburst.write(stdout);  // Dump the PatternBurst
     m_patternBurstList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addPatternBurst


//--------------------------------------------------------------------------
//!
//!\brief  Validate a PatternBurst reference (either from PatternBurst
//!              block, or one of its PatternBurstBlock blocks)
//!
//!\param  entity The entity to check
//!
//!\return  (bool) false if reference is not valid
//!
//--------------------------------------------------------------------------
bool   STIL::validatePatternBurst(const STILEntity& entity) const {

  TRACEID("STIL::validatePatternBurst",SEV_4);

  bool    valid   = true;
  sstring  refname = entity.getValue(); // reference names stored as Entity's value
  ULONG   i;

  switch (entity.getType()) {
    case SignalGroupsRef  :
      { // required to scope internal declarations
        bool need_sg = true;
        list<STILSignalGroups>::const_iterator iter;
        for ( i=0, iter=m_signalGroupsList.begin();
              i<m_signalGroupsList.size() && need_sg;
              i++, iter++) {
           if ((*iter).getName() == refname) need_sg=false;
        } // for all signalgroups
        if (need_sg) {
           MSG(SEV_S,("The SignalGroups reference %s is undefined.",refname.c_str() ));
           valid = false;
        }
      } // required to scope internal declarations
      break;

    case ScanStructuresRef  :
      { // required to scope internal declarations
        bool need_ss = true;
        list<STILScanStructures>::const_iterator iter;
        for ( i=0, iter=m_scanStructuresList.begin();
              i<m_scanStructuresList.size() && need_ss;
              i++, iter++) {
           if ((*iter).getName() == refname) need_ss=false;
        } // for all scanstructures
        if (need_ss) {
           MSG(SEV_S,("The ScanStructures reference %s is undefined.",refname.c_str() ));
           valid = false;
        }
      } // required to scope internal declarations
      break;

    case ProceduresRef :
    case MacroDefsRef  :
      break; // Procedures and MacroDefs may be forward referencing

    case Terminations :
    case Start :
    case Stop  :
      break; // Termination, Start and Stop will be run-time checked

    case Ann :
    case UserStatement:
    case UserBlock:
      break; // Ignore these

    default:
         MSG(SEV_S,("Invalid entry (%d) for this block type",entity.getType()));
         valid = false;
         break;

  } // end switch

  return(valid);

} // end STIL::validatePatternBurst


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new Timing block to the list
//!
//!\param  timing The timing object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addTiming(const STILTiming & timing) {

  TRACEID("STIL::addTiming",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored Timings
  list<STILTiming>::const_iterator begin(m_timingList.begin());
  list<STILTiming>::const_iterator end(m_timingList.end());

  while (begin != end) {
     // Verify that the current Timing name is not a duplicate
     if (timing.getName() == (*begin).getName()) {
        MSG(SEV_S,("Timing \"%s\" has already been defined."
                   " The new definition is ignored.",
                    timing.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILTiming object to the end of the list
  m_timingList.push_back(timing);

  //! Add a pointer to this new Timing object in the entity list
  addEntity(m_timingList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", timing.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     timing.write(stdout);  // Dump the Timing
     m_timingList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addTiming


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new Spec block to the list
//!
//!\param  spec The Spec object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addSpec(const STILSpec & spec) {

  TRACEID("STIL::addSpec",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored Specs
  list<STILSpec>::const_iterator begin(m_specList.begin());
  list<STILSpec>::const_iterator end(m_specList.end());

  while (begin != end) {
     // Verify that the current Spec name is not a duplicate
     if (spec.getName() == (*begin).getName()) {
        MSG(SEV_S,("Spec \"%s\" has already been defined."
                   " The new definition is ignored.",
                    spec.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILSpec object to the end of the list
  m_specList.push_back(spec);

  //! Add a pointer to this new Spec object in the entity list
  addEntity(m_specList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", spec.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     spec.write(stdout);  // Dump the Spec
     m_specList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addSpec


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new Category block to the list
//!
//!\param  category The Category object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addCategory(const STILCategory & category) {

  TRACEID("STIL::addCategory",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored Categorys
  list<STILCategory>::const_iterator begin(m_categoryList.begin());
  list<STILCategory>::const_iterator end(m_categoryList.end());

  while (begin != end) {
     // Verify that the current Category name is not a duplicate
     if (category.getName() == (*begin).getName()) {
        MSG(SEV_S,("Category \"%s\" has already been defined."
                   " The new definition is ignored.",
                    category.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILCategory object to the end of the list
  m_categoryList.push_back(category);

  //! Add a pointer to this new Category object in the entity list
  addEntity(m_categoryList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", category.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     category.write(stdout);  // Dump the Category
     m_categoryList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addCategory


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new Selector block to the list
//!
//!\param  selector The Selector object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addSelector(const STILSelector & selector) {

  TRACEID("STIL::addSelector",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored Selectors
  list<STILSelector>::const_iterator begin(m_selectorList.begin());
  list<STILSelector>::const_iterator end(m_selectorList.end());

  while (begin != end) {
     // Verify that the current Selector name is not a duplicate
     if (selector.getName() == (*begin).getName()) {
        MSG(SEV_S,("Selector \"%s\" has already been defined."
                   " The new definition is ignored.",
                    selector.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILSelector object to the end of the list
  m_selectorList.push_back(selector);

  //! Add a pointer to this new Selector object in the entity list
  addEntity(m_selectorList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", selector.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     selector.write(stdout);  // Dump the Selector
     m_selectorList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addSelector


//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new ScanStructures block to the list
//!
//!\param  scanstructures The ScanStructures object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addScanStructures(const STILScanStructures & scanstructures) {

  TRACEID("STIL::addScanStructures",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored ScanStructuress
  list<STILScanStructures>::const_iterator begin(m_scanStructuresList.begin());
  list<STILScanStructures>::const_iterator end(m_scanStructuresList.end());

  while (begin != end) {
     // Verify that the current ScanStructures name is not a duplicate
     if (scanstructures.getName() == (*begin).getName()) {
        MSG(SEV_S,("ScanStructures \"%s\" has already been defined."
                   " The new definition is ignored.",
                    scanstructures.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILScanStructures object to the end of the list
  m_scanStructuresList.push_back(scanstructures);

  //! Add a pointer to this new ScanStructures object in the entity list
  addEntity(m_scanStructuresList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", scanstructures.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     scanstructures.write(stdout);  // Dump the ScanStructures
     m_scanStructuresList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addScanStructures

//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new Procedures block to the list
//!
//!\param  procedures The Procedures object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addProcedures(const STILProcedures & procedures) {

  TRACEID("STIL::addProcedures",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored Proceduress
  list<STILProcedures>::const_iterator begin(m_proceduresList.begin());
  list<STILProcedures>::const_iterator end(m_proceduresList.end());

  MSG(SEV_I,("Adding procedures block: %s",procedures.getName().c_str()));

  while (begin != end) {
     // Verify that the current Procedures name is not a duplicate
     if (procedures.getName() == (*begin).getName()) {
        MSG(SEV_S,("Procedures \"%s\" has already been defined."
                   " The new definition is ignored.",
                    procedures.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILProcedures object to the end of the list
  m_proceduresList.push_back(procedures);

  //! Add a pointer to this new Procedures object in the entity list
  addEntity(m_proceduresList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", procedures.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     procedures.write(stdout);  // Dump the Procedures
     m_proceduresList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addProcedures

//--------------------------------------------------------------------------
//!
//!\brief  Audit and add a new MacroDefs block to the list
//!
//!\param  macrodefs The MacroDefs object to audit/add
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void    STIL::addMacroDefs(const STILMacroDefs & macrodefs) {

  TRACEID("STIL::addMacroDefs",SEV_4);

  bool     valid        = true;

  // Iterate over all currently stored MacroDefss
  list<STILMacroDefs>::const_iterator begin(m_macroDefsList.begin());
  list<STILMacroDefs>::const_iterator end(m_macroDefsList.end());

  MSG(SEV_I,("Adding macrodefs block: %s",macrodefs.getName().c_str()));

  while (begin != end) {
     // Verify that the current MacroDefs name is not a duplicate
     if (macrodefs.getName() == (*begin).getName()) {
        MSG(SEV_S,("MacroDefs \"%s\" has already been defined."
                   " The new definition is ignored.",
                    macrodefs.getName().c_str() ));
        valid = false;
     }
     begin++;
  } // while

  //! Add the new STILMacroDefs object to the end of the list
  m_macroDefsList.push_back(macrodefs);

  //! Add a pointer to this new MacroDefs object in the entity list
  addEntity(m_macroDefsList.back());

  // If semantic errors were detected
  if (!valid) {
     MSG(NOID,("Current  STILstmt : %s", macrodefs.getParseInfo().c_str()));
     MSG(FLUSH,(""));
     macrodefs.write(stdout);  // Dump the MacroDefs
     m_macroDefsList.back().setSemanticErrors(true);
     MSG(NOID,(""));
  }

} // STIL::addMacroDefs

//--------------------------------------------------------------------------
//!
//!\brief  Get # of references to this Pattern in PatList, PatternBurst,...
//!
//!\param  pname Pattern of interest
//!
//!\return  (LONG) - # of references to this Pattern
//!
//--------------------------------------------------------------------------
LONG STIL::getPatternRefCount(const sstring& pname)  {

  TRACEID("STIL::getPatternRefCount",SEV_4);

  //! Build a listing of all paths that reference pattern pname
  buildPatternPaths(pname);

  // NOTE: If the block has any semantic errors, the block is ignored.
  // Therefore if the block is needed for a Pattern path the path will not
  // be created.

  //! Return the # of paths found for this Pattern name
  return m_paths.size();

} // end STIL::getPatternRefCount

//--------------------------------------------------------------------------
//!
//!\brief  Get an evaluation engine for a pattern's n'th reference
//!             within this STIL file.
//!
//!\param  pname         Pattern of interest
//!\param  nth_reference N'th reference of Pattern (default 1)
//!
//!\return  (STILEvalEngine*) - NULL if it couldnt be created
//!
//--------------------------------------------------------------------------
STILEvalEngine* STIL::getEvalEngine(const sstring& pname, LONG nth_reference)
{

  TRACEID("STIL::getEvalEngine",SEV_4);

  STILEvalEngine* pEE = NULL;
  STILPatternBurst::ConstIterator patburstblock_iter;
  STILPatternExec::ConstIterator patexecblock_iter;

  list<STILEntity*>::const_iterator          path_iter;
  list< list<STILEntity*> >::const_iterator  paths_iter;
  LONG                                       reference;
  LONG                                       j=0;
  LONG                                       num_of_paths;

  list<STILEntity*> find_list;
  list<STILEntity*>::const_iterator findlist_iter;


  //! Build a listing of all paths that reference pattern pname
  buildPatternPaths(pname);
  // NOTE: If the block has any semantic errors, the block is ignored.
  // Therefore if the block is needed for a Pattern path the path will not
  // be created.

  if (nth_reference <= 0)  {
    //MSG(SEV_T,("Pattern reference # of %d is invalid. Must be 1 or higher. Pattern: %s",
    //           nth_reference,pname.c_str()));
    ; // do nothing
  }

  else if (m_paths.size() < nth_reference)  {
    //MSG(SEV_T,("Pattern referenced %d times but reference #%d requested. Pattern: %s",
    //           m_paths.size(),nth_reference,pname.c_str()));
    ; // do nothing
  }

  else {

    //! Initialize a STILEvalEngine for return with the global SignalGroups
    pEE = new STILEvalEngine();
    pEE->init(this);

    // Uncomment the following to output a listing of envir paths to file 'Paths':
    //FILE* fp = fopen("Paths","w");
    //printPatternPaths(fp);

    //! Iterate through each environment (list of paths)
    // This would return all environments- since we only want the first, set:
    // num_of_paths = 1. for all, set: num_of_paths=paths.size()
    // num_of_paths = paths.size(); (keep generic for the time being)

    //! Locate the path which has the specfied n'th reference
    for ( reference = 1, paths_iter=m_paths.begin();
          reference < nth_reference;
          reference++, paths_iter++) {
    }

    //! Now setup evaluation engine for this path

    //! Iterate through each of the component blocks of the environment
    for ( j=0, path_iter=(*paths_iter).begin();
            j<(*paths_iter).size();
            j++, path_iter++) {
      switch ((*path_iter)->getType()) {
////PROCESS A PATTERN_OR_PATTERNBURST BLOCK:
        case STILEntity::Pattern_or_PatternBurst :
        case STILEntity::PatternBurst  :
          //! Iterate through the PatternBurst and load SignalGroups,
          //! MacroDefs, Procedures, ScanStructures, Start, Stop and
          //! Termination references
          patburstblock_iter = ((STILPatternBurstBlock*)(*path_iter))->constIterator();
          while (patburstblock_iter.isValid() )  {

            // Uncomment to see whats getting loaded:
            //cout << (*patburstblock_iter).getName().c_str() << ":";
            //cout << (*patburstblock_iter).getValue().c_str() << "\n";

            //! Determine the entity type and process accordingly
            switch ((*patburstblock_iter).getType()) {
              case STIL::PatList          :
                break;
              case STIL::SignalGroupsRef  :
                pEE->loadSignalGroups((*patburstblock_iter).getValue());
                break;
              case STIL::MacroDefsRef     :
                pEE->loadMacroDefs((*patburstblock_iter).getValue());
                break;
              case STIL::ProceduresRef    :
                pEE->loadProcedures((*patburstblock_iter).getValue());
                break;
              case STIL::ScanStructuresRef:
                pEE->loadScanStructures((*patburstblock_iter).getValue());
                break;
              case STIL::Start            :
                //pEE->loadStart((*patburstblock_iter).getValue());
                break;
              case STIL::Stop             :
                //pEE->loadStop((*patburstblock_iter).getValue());
                break;
            } // end switch of patternburst block

            patburstblock_iter++;    // iterate to next entity
          }
          break; // case PatternBurst

    //PROCESS A PATTERN EXEC BLOCK:
        case STILEntity::PatternExec  :
          //! Iterate through the PatternExec and load Category, Selector,
          //!  and Timing references
          patexecblock_iter = ((STILPatternExec*)(*path_iter))->constIterator();
          while (patexecblock_iter.isValid() )  {
            //! Determine the entity type and process accordingly
            switch ((*patexecblock_iter).getType()) {
              case STIL::CategoryRef  :
                pEE->loadCategory((*patexecblock_iter).getValue());
                break;
              case STIL::SelectorRef     :
                pEE->loadSelector((*patexecblock_iter).getValue());
                break;
              case STIL::TimingRef:
                pEE->loadTiming((*patexecblock_iter).getValue());
                break;
            } // end switch

            // uncomment these to see what is being processed
            //cout << (*patexecblock_iter).getName().c_str() << ":";
            //cout << (*patexecblock_iter).getValue().c_str() << "\n";

            patexecblock_iter++;    // iterate to next entity
          }
          break; // case PatternExec
        default:;
      } // case for Block types
    } // for all entities in the path

  }

  //! Return ptr to evaluation engine
  return pEE;

} // end STIL::getEvalEngine

//--------------------------------------------------------------------------
//!
//!\brief  Clean up eval engine memory
//!
//!\param  pEE Ptr to the eval engine
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STIL::destroyEvalEngine(const STILEvalEngine * pEE)
{
  delete pEE;
}

//--------------------------------------------------------------------------
//!
//!\brief  Get number of STIL extensions
//!
//!\param
//!
//!\return  LONG - # STIL extensions loaded
//!
//--------------------------------------------------------------------------
LONG STIL::getNumExtensions() const
{
  return m_stilExts.size();
}

//--------------------------------------------------------------------------
//!
//!\brief  Get one of the currently loaded STIL extensions
//!
//!\param  e Which of the extensions to get
//!
//!\return  STILExtension
//!
//--------------------------------------------------------------------------
const STILExtension &  STIL::getExtension(LONG e) const
{
  return (m_stilExts[e]);
}

//--------------------------------------------------------------------------
//!
//!\brief  Add a STIL extensions to the list of used extensions
//!
//!\param  se The ext to add
//!
//!\return (void)
//!
//--------------------------------------------------------------------------
void STIL::addExtension(const STILExtension & se)
{
  m_stilExts.push_back(se);

}

//--------------------------------------------------------------------------
//!
//!\brief  See whether or not a certain extension exists in the STIL
//!
//!\param  ext The ext to check for
//!
//!\return  BOOLEAN - TRUE if matching extension is found
//!
//------------------------------------------------------------------------
BOOLEAN STIL::hasExtension(const sstring & ext)
{
  for (LONG extIdx = 0; extIdx < m_stilExts.size(); ++extIdx) {
    if (m_stilExts[extIdx].extName == ext) return TRUE;
  }
  return FALSE;
}
