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
 *     Revision 1.4  2006/03/02 22:43:35  joel1234567
 *     Incorrectly formatted saved WFCS string value
 *
 *     Revision 1.3  2006/02/28 21:05:36  joel1234567
 *     Added stub for \j
 *
 *     Revision 1.2  2006/01/27 16:58:32  joel1234567
 *     Fixed some STIL grammar errors.
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


/*-------------------------------------------------------------------------*/
/* grammar specification (YACC) for STIL files                             */
/*-------------------------------------------------------------------------*/
%{

#include <stdio.h>
#include <stdlib.h>

//This block allows the implementation of semaphores
//#ifdef __xxx__
#ifdef __xlC__
 #include <pthread.h>
 #define _MULTI_THREADED
 #include <sys/ipc.h>
 #include <sys/sem.h>
 #include <sys/stat.h>
 extern struct    sembuf  lockProducer;
 extern struct    sembuf  unlockProducer;
 extern struct    sembuf  lockConsumer;
 extern struct    sembuf  unlockConsumer;
#else
 #include <semaphore.h>              // Semaphore library interface
 #undef open
 #define open open
#endif

#include "stilcom.h"
#include "stilcomstr.h"
#include "stilcomstr.h"
#include "stilcomyacc.h"

#include <string>
#include <list>

#include "stiltokentable.h"
#include "stil.h"
#include "stilsignals.h"
#include "stilsignalgroups.h"
#include "stilsigrefexpr.h"
#include "stilpatternexec.h"
#include "stilpatternburst.h"
#include "stilpatlist.h"
#include "stilpatternburstblock.h"
#include "stiltiming.h"
#include "stilcategory.h"
#include "stilselector.h"
#include "stilspec.h"
#include "stilterminations.h"
#include "stilterminationitem.h"
#include "stilwaveformtable.h"
#include "stiltimeexpr.h"
#include "stilnumber.h"
#include "stileventlist.h"
#include "stilprocedures.h"
#include "stilmacrodefs.h"
#include "stilwfcs.h"
#include "stilcondition.h"
#include "stilfixed.h"
#include "stilshift.h"
#include "stilwfcsitem.h"
#include "stilscanstructures.h"
#include "stilscanchain.h"
#include "stilnamelist.h"
#include "stilextension.h"
#include "stilcall.h"
#include "stilmacro.h"


using std::string;
using std::list;

extern  char yytext[];                  /* current token from lex */
extern  int yylineno;                   /* current input line number */


#ifdef __GNUC__
  extern  int yylex();                  /* required for Linux flex */
#endif

extern  STILTokenTable        stiltoktbl;
extern  const char*           stiltok_curr_filename();
extern  const char*           stil_rr_filename();

// Local prototypes
void stilgmr_new_pattern_stmt();
void stilgmr_done_pattern_block();
void stilgmr_done_parsing();
string stilgmr_curr_filename();

// Variable for implementing the parser running a separate thread with
// to allow buffering of pattern data inside "Pattern" blocks.
//#ifdef __xxx__
#ifdef __xlC__
 extern int                    semaphoreId;// See stil.cpp
#else
 extern  sem_t                 stil_producer_semaphore; // See stil.cpp
 extern  sem_t                 stil_consumer_semaphore; // See stil.cpp
#endif

static  LONG                  threaded_pattern_bufcount=  0; // # entries buffered

STIL             *p_stil   (NULL);      // Ptr to STIL object to store parsed info
STILExtension stilExt;            // A STIL standard extension
STILHeader        header;               // Local Header object
STILHistory       history;              // Local History object
STILSignals       signals;              // Local Signals object
STILSignalBlock  *p_sigblock(NULL);     // Ptr to current generic SignalBlock
STILBlock        *p_block  (NULL);      // Ptr to current generic STIL Block
STILBlock        *p_block_save(NULL);   // Ptr to current saved STIL Block
STILSignal        sig;                  // Local Signal object
STILSignalGroups  signalgroups;         // Local SignalGroups object
STILSignalGroup   signalgroup;          // Local SignalGroup object
STILSigRefExpr    sigrefexpr;           // Local SigRefExpr object
STILPatternBlock *p_patternblock(NULL); // Ptr to current generic PatternBlock
                                        //   object (i.e. Pattern, MacroDef,
                                        //                Procedure, Loop,...)
STILPattern      *p_pattern(NULL);      // Ptr to current Pattern object
STILVector        vec;                  // Local Vector object
STILCondition     condition;            // Local Condition object
STILFixed         fixed_obj;                // Local Fixed object
STILCall          call;                 // Local Call object
STILMacro         macro;                // Local Macro object
STILVectorBlock  *p_vectorblock(NULL);  // Ptr to VectorBlock base class
STILVectorItem    vectoritem;           // Local VectorItem object
STILPatternExec   patexec;              // Local PatternExec object
STILPatternBurst  patburst;             // Local PatternBurst object
STILPatList       patlist;              // Local PatList object
STILPatternBurstBlock  patlistblock;    // Local PatList_item object
STILTiming        timing;               // Local Timing object
STILCategory      category;             // Local Category object
STILSpec          spec;                 // Local Spec object
STILSelector      selector;             // Local Selector object
STILTerminationItem ti;                 // Local TerminationItem object
STILTerminations    termination;        // Local Terminations object
STILTermination   term_type;            // Local Termination Type
STILLoop         *p_loop;               // Local Loop object ptr
STILShift         shift;                // Local Shift object
STILWaveformTable waveformtable;        // Local WaveformTable object
STILSubWaveform   swf;                  // Local SubWaveform object
STILSubWaveforms  swfs;                 // Local SubWaveforms object
STILWaveforms     wfs;                  // Local Waveforms object
STILWaveform      wf;                   // Local Waveform object
STILWaveformItem  wf_item;              // Local WaveformItem object
STILTimingWaveformRef twfr;             // Local TimingWaveformRef object
STILTimeExpr      te;                   // Local TimeExpr
STILNumber        eng_num;              // Local Engineering number (expr/units)
STILWaveformEvent we;                   // Local STILWaveformEvent object
STILEventList     el;                   // Local EventList
STILProcedures    procedures;           // Local Procedures object
STILProcedure     procedure;            // Local Procedure object
STILMacroDefs     macrodefs;            // Local MacroDefs object
STILMacroDef      macrodef;             // Local MacroDefs object
STILWFCS          wfcs_obj;             // Local WFCS object
STILWFCSItem     wfcsItem;            // Surprisingly enough: Local WFCSItem object
STILScanStructures scan_structs;        // Local ScanStructures object
STILScanChain      scan_chain;          // Local ScanChain object
STILNameList       name_list;           // Local NameList object

list<STILPatternBlock*>   loops;        // Stack of block pointers (for loops)
string            wfcs;                 // WFCS string
string            curr_label;           // Current label for this statement
string            curr_timeunit;        // Current timeunit
string            curr_resource_tag = ""; // 1450.3 resource tag

BOOLEAN           wfs_block_found(FALSE);// Flag to check whether or not a
                                         //  a Waveforms block exists in a WFT(WaveformTable)

bool              parsing_vectoritems(false);

#define           MAXTOKLEN 65536

char          sprintfbuf[MAXTOKLEN];     // Temporary storage for string tokens
char          tmp_string1[MAXTOKLEN];    // Temporary storage for string tokens
char          tmp_string2[MAXTOKLEN];    // Temporary storage for string tokens
LONG          tmp_linenumber;        // For storing temporary line numbers
string        ids[4];                // for storing up tim.wft.wav.wfc info for
                                     // timingwaveformref's w/out making major
                                     // grammar modifications.
SHORT         id_cnt = 0;            // Current position in ids[]
string        filename = "";         // The base filename

// Declare global variables used by the MSG macro. This will allow the
//  MSGs to be used within YACC actions C++ code
char  *FUNCNAME = "stilgmr";
LONG   SRC      = 0;

%}

%union  {
  LONG    integer;
  STRING  string;
  struct  {
    STRING  name; // identifier's name
    LONG    idx1; // identifier's first index [idx1..*] or [idx1] (no idx = -1)
    LONG    idx2; // identifier's last  index [*..idx2]           (no idx = -1)
  }       identifier;
}

%token _STRING _IDENTIFIER _ANN_TEXT
%token _TAG
%token _SEMI _LCURLY _RCURLY _LPAREN _RPAREN
%token _EQ _DOT _PLUS _MINUS _SLASH _SPLAT
%token _AT_SIGN _EQ_EQ _LT_EQ _GT_EQ _LT _GT _NOT_EQ _QMARK _COLON _COMMA _EXCLAMATION
%token _SQUOTE _LBRACKET _RBRACKET _DOT_DOT _OTHER
%token _HEXDIGITS
%token _INTEGER _DECIMAL_DOT _DECIMAL_EXP _DECIMAL_DOT_EXP
%token _ENG_INTEGER _ENG_DOT _ENG_EXP _ENG_DOT_EXP
%token _WFCS
%token _POUND_SIGN
%token _BKSLASH_W _BKSLASH_H _BKSLASH_H_WFCS _BKSLASH_D _BKSLASH_D_WFCS _BKSLASH_J
%token _BKSLASH_R_INT _BKSLASH_L_INT

%token _STIL
%token _Header _Title _Date _Source _History
%token _Design _TRC
%token _Ann
%token _UserKeywords _UserFunctions
%token _USER_KEYWORD  _USER_TEXT

%token _Signals
%token _In _Out _InOut _Supply _Pseudo
%token _ScanIn _ScanOut
%token _Base _Alignment _DataBitCount
%token _Termination _TerminateHigh _TerminateLow _TerminateOff _TerminateUnknown
%token _DefaultState _U _ForceUp _D _ForceDown _Z _ForceOff
%token _Hex _Dec _LSB _MSB

%token _SignalGroups

%token _PatternExec

%token _PatternBurst
%token _Start _Stop _PatList

%token _Spec
%token _Category _Variable _Min _Typ _Max

%token _Selector
%token _Meas

%token _ScanStructures
%token _ScanChain _ScanLength _ScanOutLength _ScanCells
%token _ScanMasterClock _ScanSlaveClock _ScanInversion

%token _min _max

%token _Timing
%token _WaveformTable
%token _Period _Waveforms _InheritWaveformTable _SubWaveforms
%token _InheritWaveform
%token _Duration
%token _Cel _Hz _Ohm
%token _ForcePrior _CompareLow _CompareHigh _CompareUnknown _CompareOff
%token _CompareValid _CompareLowWindow _CompareHighWindow _CompareOffWindow
%token _CompareValidWindow _ForceUnknown _LogicLow _LogicHigh _LogicZ
%token _Unknown _ExpectHigh _ExpectLow _ExpectOff _Marker

%token _P _L _H _x _X _T
%token _V _l _h _t
%token _v _N _A _B _F
/* "?" token is _QMARK */
%token _G _R _Q _M

%token _Pattern
%token _Loop _MatchLoop _BreakPoint _Infinite _Call _Macro _Goto
%token _IddqTestPoint _TimeUnit _W _Vector _Condition _C _Fixed

%token _Procedures _Shift
%token _INCLUDE _Include


%token _MacroDefs


%type <integer>    integer
%type <string>     _INTEGER
%type <identifier> id id_opt indexing signal_name
%type <identifier> procedure_name macro_name
%type <string>     label opt_label pat_label wft wav chain_name engineering_val
%type <string>     _TAG
%type <string>     _STRING string _IDENTIFIER identifier
%type <string>     _ANN_TEXT annotation date_string
%type <string>     _DECIMAL_DOT stil_version_number
%type <string>     wfcs _WFCS hexdigits _HEXDIGITS
%type <string>     _BKSLASH_H_WFCS _BKSLASH_D_WFCS _BKSLASH_L_INT
%type <integer>    _BKSLASH_R_INT
%type <string>     _ENG_INTEGER _ENG_DOT _ENG_EXP
%type <string>     _ENG_DOT_EXP stil_keyword group_name
%type <string>     _USER_KEYWORD _USER_TEXT user_keyword user_text
%type <string>     _POUND_SIGN

/* Make all keywords string types */
%type <string>     _STIL _Header _Title _Date _Source _History _Ann
%type <string>     _UserKeywords _UserFunctions _Signals _In _Out _InOut
%type <string>     _Supply _Pseudo _ScanIn _ScanOut _Base _Alignment
%type <string>     _DataBitCount _Termination _TerminateHigh _TerminateLow
%type <string>     _TerminateOff _TerminateUnknown _DefaultState _U
%type <string>     _ForceUp _D _ForceDown _Z _ForceOff _Hex _Dec _LSB _MSB
%type <string>     _SignalGroups _PatternExec _PatternBurst _Start _Stop
%type <string>     _PatList _Spec _Category _Variable _Min _Typ _Max
%type <string>     _Selector _Meas _ScanStructures _ScanChain _ScanLength
%type <string>     _ScanOutLength _ScanCells _ScanMasterClock _ScanSlaveClock _ScanInversion _min _max
%type <string>     _Timing _WaveformTable _Period _Waveforms
%type <string>     _InheritWaveformTable _SubWaveforms _InheritWaveform
%type <string>     _Duration _Cel _Hz _Ohm _ForcePrior _CompareLow
%type <string>     _CompareHigh _CompareUnknown _CompareOff _CompareValid
%type <string>     _CompareLowWindow _CompareHighWindow _CompareOffWindow
%type <string>     _CompareValidWindow _ForceUnknown _LogicLow _LogicHigh
%type <string>     _LogicZ _Unknown _ExpectHigh _ExpectLow _ExpectOff
%type <string>     _Marker _P _L _H _x _X _T _V _l _h _t _v _N _A _B _F
%type <string>     _G _R _Q _M _Pattern _Loop _MatchLoop _BreakPoint
%type <string>     _Infinite _Call _Macro _Goto _IddqTestPoint _TimeUnit
%type <string>     _W _Vector _Condition _C _Procedures _Shift _MacroDefs




%left  _SLASH _SPLAT
%left  _PLUS _MINUS
%left  _LT_EQ _GT_EQ _GT _LT
%left  _EQ_EQ _NOT_EQ
%left  _QMARK _COLON
%left  _EQ
%right _AT_SIGN

%%
start                 : {
                          /* Reset in case the parser is reused for multiple files */
                          yylineno = 1;

                          /* Re-init the symbol table to remove any old UserKeywords (if parser is reused) */
                          stiltoktbl.init();
                        }
                        stil_session
                        {
                          /* if a threaded parser was required */
                          if (p_stil->getPatternBufferSize()) {
                            stilgmr_done_parsing();
                          }
                        }
                      ;

stil_session          :
                        stil
                        {

                          if (p_stil->hasExtension("Design")) {
                            // symbol already exists, for X state
                            // stiltoktbl.addToken("X", _X);
                          }
                          if (p_stil->hasExtension("TRC")) {
                          }
                        }
                        header session
                      ;

stil                  : _STIL stil_version_number _SEMI
                        {
                          p_stil->setVersion($2);
                        }
                      | _STIL stil_version_number _LCURLY stil_extensions_opt _RCURLY
                        {
                          p_stil->setVersion($2);
                        }
/*
                      | _STIL stil_version_number
                        _LCURLY _Design integer _SEMI _RCURLY
                        {
                          p_stil->setVersion($2);
                          stilExt.extName = "Design";
                          stilExt.extVersion = NUM_STR($5);
                          p_stil->addExtension(stilExt);
                        }
*/
                      ;

stil_extensions_opt   : /* EMPTY */
                      | stil_extensions
                      ;

stil_extensions       : stil_extension
                      | stil_extensions stil_extension
                      ;

stil_extension        : _Design integer _SEMI
                        {
                          stilExt.extName = "Design";
                          stilExt.extVersion = NUM_STR($2);
                          p_stil->addExtension(stilExt);
                        }
                      | _TRC identifier _SEMI
                        {
                          stilExt.extName = "TRC";
                          stilExt.extVersion = $2;
                          p_stil->addExtension(stilExt);
                        }
                      | annotation
                      ;


stil_version_number   : _DECIMAL_DOT
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      ;

header                : _Header
                        {
                          header.init();
                          header.setName("");
                          header.setLineNumber(yylineno);
                          header.setFileName(stilgmr_curr_filename());
                          p_block = &header; // handle annotations and userkwds
                        }
                        _LCURLY
                        header_list_opt  _RCURLY
                        {
                          p_stil->setHeader(header);
                          p_block = p_stil;
                        }
                      | /* No Header */
                      ;

header_list_opt       : /* EMPTY */
                      | header_list
                      ;

header_list           : header_item
                      | header_list header_item
                      ;

header_item           : _Title string _SEMI
                        { header.setTitle($2); }
                      | _Date date_string _SEMI
                        { header.setDate($2); }
                      | _Source string _SEMI
                        { header.setSource($2); }
                      | _History
                        {
                          history.init();
                          history.setName("");
                          history.setLineNumber(yylineno);
                          history.setFileName(stilgmr_curr_filename());
                          p_block = &history;
                        }
                        _LCURLY history_list _RCURLY
                        {
                          header.setHistory(history);
                          p_block = &header;
                        }
                      | include
                      | annotation
                      | udb
                      ;

date_string           : string  /* check syntax */
                      ;

history_list          : annotation
                      | history_list annotation
                      ;

session               : block
                      | session block
                      ;

block                 : user_keywords
                      | user_functions
                      | signals
                      | signal_groups
                      | pattern_exec
                      | pattern_burst
                      | scan_structures
                      | timing
                      | spec_
                      | selector
                      | pattern
                      | procedures
                      | macro_defs
                      | include
                      | annotation
                      | udb
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- UserKeywords -------------------------------*/
/*--------------------------------------------------------------------------*/
user_keywords         : _UserKeywords user_def_keywords _SEMI
                      ;

user_def_keywords     : id
                        {
                          stiltoktbl.addToken($1.name,_USER_KEYWORD);
                          p_block->addUserKeywords($1.name,"",yylineno);
                        }
                      | user_def_keywords id
                        {
                          stiltoktbl.addToken($2.name,_USER_KEYWORD);
                          p_block->addUserKeywords($2.name,"",yylineno);
                        }
                      ;

/*--------------------------------------------------------------------------*/
/*----------------------------- UserFunctions ------------------------------*/
/*--------------------------------------------------------------------------*/
user_functions        : _UserFunctions user_def_functions _SEMI
                      ;

user_def_functions    : id
                      | user_def_functions id
                      ;

/*--------------------------------------------------------------------------*/
/*----------------------------- Signals ------------------------------------*/
/*--------------------------------------------------------------------------*/
signals               : _Signals
                        {
                          signals.init();
                          signals.setName("");
                          signals.setLineNumber(yylineno);
                          signals.setFileName(stilgmr_curr_filename());
                          p_block = &signals;
                        }
                        _LCURLY
                        signals_list
                        _RCURLY
                        {
                          p_block = p_stil;
                          p_stil->setSignals(signals);
                        }
                      ;

signals_list          : signals_item
                      | signals_list signals_item
                      ;

signals_item          : signal_name
                        {
                          sig.init();
                          p_sigblock = &sig;
                          sig.init();
                          sig.setName($1.name);
                          sig.setType(STILEntity::Signal);
                          sig.setLineNumber(yylineno);
                          sig.setFileName(stilgmr_curr_filename());
                          if ($1.idx1 != -1) { sig.setFirstIndex($1.idx1); }
                          if ($1.idx2 != -1) { sig.setLastIndex($1.idx2); }
                        }
                        signal_type signal_attr
                      | include
                      | annotation
                      | udb
                      ;

signal_name           : id indexing
                        {
                          $$.name = $1.name;
                          $$.idx1 = $2.idx1;
                          $$.idx2 = $2.idx2;
                        }
                      ;

indexing              : _LBRACKET integer _DOT_DOT integer _RBRACKET
                        {
                          $$.idx1 = $2;
                          $$.idx2 = $4;
                        }
                      | _LBRACKET integer _RBRACKET
                        {
                          $$.idx1 = $2;
                          $$.idx2 = -1;
                        }
                      | /* no indexing */
                        {
                          $$.idx1 = -1;
                          $$.idx2 = -1;
                        }

                      ;

signal_type           : _In
                        { sig.setUsage(STILSignal::In); }
                      | _Out
                        { sig.setUsage(STILSignal::Out); }
                      | _InOut
                        { sig.setUsage(STILSignal::InOut); }
                      | _Supply
                        { sig.setUsage(STILSignal::Supply); }
                      | _Pseudo
                        { sig.setUsage(STILSignal::Pseudo); }
                      ;

signal_attr           : _SEMI
                        {
                          signals.addSignal(sig);
                        }
                      | _LCURLY
                        { p_block = p_sigblock; }
                        sig_statements _RCURLY
                        {
                          signals.addSignal(sig);
                          p_block = &signals;
                        }
                      ;

sig_statements        : sig_statement
                      | sig_statements sig_statement
                      ;

sig_statement         : _Termination termination_state _SEMI
                        {
                          p_sigblock->setTermination(term_type);
                        }
                      | _DefaultState default_state _SEMI
                      | _Base base_type _SEMI
                      | _Alignment orient_type _SEMI
                      | _ScanIn _SEMI
                        { p_sigblock->setScanIn(0); }
                      | _ScanIn integer _SEMI
                        { p_sigblock->setScanIn($2); }
                      | _ScanOut _SEMI
                        { p_sigblock->setScanOut(0); }
                      | _ScanOut integer _SEMI
                        { p_sigblock->setScanOut($2); }
                      | _DataBitCount integer _SEMI
                        { p_sigblock->setDataBitCount($2); }
                      | include
                      | annotation
                      | udb
                      ;

/*terminations          : _Termination termination_state _SEMI
 *                    ;
 * no longer needed */

/*termination_state     : _TerminateHigh   */
/*                        { p_sigblock->setTermination(STILSignal::TerminateHigh); }   */
/*                      | _TerminateLow                                                */
/*                        { p_sigblock->setTermination(STILSignal::TerminateLow); }    */
/*                      | _TerminateOff                                                */
/*                        { p_sigblock->setTermination(STILSignal::TerminateOff); }    */
/*                      | _TerminateUnknown                                            */
/*                        { p_sigblock->setTermination(STILSignal::TerminateUnknown); }*/
/*                      ;            */

termination_state     : _TerminateHigh
                         { term_type = TerminateHigh; }
                      | _TerminateLow
                        { term_type = TerminateLow; }
                      | _TerminateOff
                        { term_type = TerminateOff; }
                      | _TerminateUnknown
                        { term_type = TerminateUnknown; }
                      ;

/*default_state_stmt    : _DefaultState default_state
 *                     ;
 * no longer needed */

default_state         : _U
                        { p_sigblock->setDefaultState(STILSignal::ForceUp); }
                      | _ForceUp
                        { p_sigblock->setDefaultState(STILSignal::ForceUp); }
                      | _D
                        { p_sigblock->setDefaultState(STILSignal::ForceDown); }
                      | _ForceDown
                        { p_sigblock->setDefaultState(STILSignal::ForceDown); }
                      | _Z
                        { p_sigblock->setDefaultState(STILSignal::ForceOff); }
                      | _ForceOff
                        { p_sigblock->setDefaultState(STILSignal::ForceOff); }
                      ;

base_type             : _Hex wfcs
                       /* { p_sigblock->setBase(STILSignal::Hex, $2); } */
                       {
                         wfcs_obj.init();
                         wfcs_obj.setLineNumber(yylineno);
                         wfcs_obj.setFileName(stilgmr_curr_filename());
                         wfcs_obj.setValue($2);
                         p_sigblock->setBase(STILSignal::Hex, wfcs_obj);
                       }
              /*      | _Hex
  ** must have wfcs **  { p_sigblock->setBase(STILSignal::Hex, ""); }
               */
                      | _Dec wfcs
                       /* { p_sigblock->setBase(STILSignal::Dec, $2); } */
                       {
                         wfcs_obj.init();
                         wfcs_obj.setLineNumber(yylineno);
                         wfcs_obj.setFileName(stilgmr_curr_filename());
                         wfcs_obj.setValue($2);
                         p_sigblock->setBase(STILSignal::Dec, wfcs_obj);
                       }
              /*      | _Dec
  ** must have wfcs **  { p_sigblock->setBase(STILSignal::Dec, ""); }
               */
                      ;

orient_type           : _LSB
                        { p_sigblock->setAlignment(STILSignal::LSB); }
                      | _MSB
                        { p_sigblock->setAlignment(STILSignal::MSB); }
                      ;



/*--------------------------------------------------------------------------*/
/*----------------------------- SignalGroups -------------------------------*/
/*--------------------------------------------------------------------------*/
signal_groups         : _SignalGroups id _LCURLY
                        {
                          signalgroups.init();
                          signalgroups.setName($2.name);
                          signalgroups.setLineNumber(yylineno);
                          signalgroups.setFileName(stilgmr_curr_filename());
                          p_block = &signalgroups;
                        }
                        groups_list_opt _RCURLY
                        {
                          p_stil->addSignalGroups(signalgroups);
                          p_block = p_stil;
                        }
                      | _SignalGroups _LCURLY
                        {
                          signalgroups.init();
                          signalgroups.setName("");
                          signalgroups.setLineNumber(yylineno);
                          signalgroups.setFileName(stilgmr_curr_filename());
                          p_block = &signalgroups;
                        }
                        groups_list_opt _RCURLY
                        {
                          p_stil->addSignalGroups(signalgroups);
                          p_block = p_stil;
                        }
                      ;

groups_list_opt       : /* NONE  -- support empty blocks */
                      | groups_list
                      ;

groups_list           : groups_item
                      | groups_list groups_item
                      ;

groups_item           : group_name _EQ
                        {
                          signalgroup.init();
                          signalgroup.setName($1);
                          signalgroup.setLineNumber(yylineno);
                          signalgroup.setFileName(stilgmr_curr_filename());
                          p_sigblock = &signalgroup;
                        }
                        sigref_expr group_attr
                      | include
                      | annotation
                      | udb
                      ;

group_name            : id
                        { $$ = $1.name; }
  /* NOT ALLOWED      | id _LBRACKET integer _DOT_DOT integer _RBRACKET */
                      ;

group_attr            : _SEMI
                        {
                          signalgroup.setSigRefExpr(sigrefexpr);
                          signalgroups.addSignalGroup(signalgroup);
                        }
                      | _LCURLY
                        { p_block = p_sigblock;
                          signalgroup.setSigRefExpr(sigrefexpr);
                        }
                        sig_statements _RCURLY
                        {
                          signalgroups.addSignalGroup(signalgroup);
                          p_block = &signalgroups;
                        }
                      ;

sigref_expr           : signal_name
                        {
                          if (parsing_vectoritems) {
                            vectoritem.init();
                            vectoritem.setLineNumber(yylineno);
                            vectoritem.setFileName(stilgmr_curr_filename());
                          }

                          sigrefexpr.init();
                          sigrefexpr.setName($1.name);
                          sigrefexpr.setLineNumber(yylineno);
                          sigrefexpr.setFileName(stilgmr_curr_filename());
                          sigrefexpr.addId($1.name, $1.idx1, $1.idx2);
                        }
                      | _SQUOTE
                        {
                          if (parsing_vectoritems) {
                            vectoritem.init();
                            vectoritem.setLineNumber(yylineno);
                            vectoritem.setFileName(stilgmr_curr_filename());
                          }

                          sigrefexpr.init();
                          sigrefexpr.setName("");
                          sigrefexpr.setLineNumber(yylineno);
                          sigrefexpr.setFileName(stilgmr_curr_filename());
                        }
                        grp_name_exp_list _SQUOTE
                        {
                          //sigrefexpr.printTree();
                        }
                      ;

grp_name_exp_list     : signal_name
                        {
                          sigrefexpr.addId($1.name, $1.idx1, $1.idx2);
                        }
                      | _LPAREN
                        {
                          sigrefexpr.addOp(STILSigRefExpr::LeftParen);
                        }
                        grp_name_exp_list
                        _RPAREN
                        {
                          sigrefexpr.addOp(STILSigRefExpr::RightParen);
                        }
                      | grp_name_exp_list _PLUS
                        {
                          sigrefexpr.addOp(STILSigRefExpr::Plus);
                        }
                        grp_name_exp_list
                      | grp_name_exp_list _MINUS
                        {
                          sigrefexpr.addOp(STILSigRefExpr::Minus);
                        }
                        grp_name_exp_list
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- PatternExec --------------------------------*/
/*--------------------------------------------------------------------------*/
pattern_exec          : _PatternExec id _LCURLY
                        {
                          patexec.init();
                          patexec.setName($2.name);
                          patexec.setLineNumber(yylineno);
                          patexec.setFileName(stilgmr_curr_filename());
                          p_block = &patexec;
                        }
                        pat_exec_list_opt _RCURLY
                        {
                          p_stil->addPatternExec(patexec);
                          p_block = p_stil;
                        }
                      | _PatternExec    _LCURLY
                        {
                          patexec.init();
                          patexec.setLineNumber(yylineno);
                          patexec.setFileName(stilgmr_curr_filename());
                          p_block = &patexec;
                        }
                        pat_exec_list_opt _RCURLY
                        {
                          p_stil->addPatternExec(patexec);
                          p_block = p_stil;
                        }
                      ;

pat_exec_list_opt     : /* NONE  -- support empty blocks */
                       /*Cannot support empty blocks- must have a PatternBurst ref */
                      /*|*/ pat_exec_list_items
                      ;

pat_exec_list_items   : pat_exec_item
                      | pat_exec_list_items pat_exec_item
                      ;

pat_exec_item         : _Timing id _SEMI
                        {
                        patexec.setTiming($2.name);
                        }
                      | _PatternBurst id _SEMI
                        {
                        patexec.setPatternBurst($2.name);
                        }
                      | _Category id _SEMI
                        {
                        patexec.addCategory($2.name);
                        }
                      | _Selector id _SEMI
                        {
                        patexec.addSelector($2.name);
                        }
                      | include
                      | annotation
                      | udb
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- PatternBurst -------------------------------*/
/*--------------------------------------------------------------------------*/
pattern_burst         : _PatternBurst id _LCURLY
                        {
                          patburst.init();
                          patburst.setName($2.name);
                          patburst.setLineNumber(yylineno);
                          patburst.setFileName(stilgmr_curr_filename());
                          p_block = &patburst;
                        }
                        pat_burst_stmts_opt _RCURLY
                        {
                          p_stil->addPatternBurst(patburst);
                          p_block = p_stil;
                        }
                      ;

pat_burst_stmts_opt   : /* NONE  -- support empty blocks */
                      | pat_burst_stmts
                      ;

pat_burst_stmts       : pat_burst_stmt
                      | pat_burst_stmts pat_burst_stmt
                      ;

pat_burst_stmt        : _SignalGroups   id _SEMI
                        {
                        patburst.addSignalGroups($2.name);
                        }
                      | _MacroDefs      id _SEMI
                        {
                        patburst.addMacroDefs($2.name);
                        }
                      | _Procedures     id _SEMI
                        {
                        patburst.addProcedures($2.name);
                        }
                      | _ScanStructures id _SEMI
                        {
                        patburst.addScanStructures($2.name);
                        }
                      | _Start          id _SEMI
                        {
                        patburst.setStart($2.name);
                        }
                      | _Stop           id _SEMI
                        {
                        patburst.setStop($2.name);
                        }
                      | _Termination
                        {
                          termination.init();
                          termination.setLineNumber(yylineno);
                          termination.setFileName(stilgmr_curr_filename());
                        }
                        _LCURLY termination_stmts _RCURLY
                        {
                          patburst.addTermination(termination);
                        }
                      | _PatList        _LCURLY
                        {
                          patlist.init();
                          patlist.setLineNumber(yylineno);
                          patlist.setFileName(stilgmr_curr_filename());
                          p_block = &patlist;
                        }
                        pat_list_items
                        {
                          patburst.addPatList(patlist);
                          p_block = &patburst;
                        }
                        _RCURLY
                      | include
                      | annotation
                      | udb
                      ;

pat_list_items        : pat_list_item
                      | pat_list_items pat_list_item
                      ;

pat_list_item         : id _SEMI
                        {
                          patlistblock.init();
                          patlistblock.setName($1.name);
                          patlistblock.setLineNumber(yylineno);
                          patlistblock.setFileName(stilgmr_curr_filename());
                          patlist.addBlock(patlistblock);
                        }
                      | id _LCURLY
                        {
                          patlistblock.init();
                          patlistblock.setName($1.name);
                          patlistblock.setLineNumber(yylineno);
                          patlistblock.setFileName(stilgmr_curr_filename());
                          p_block = &patlistblock;
                        }
                        pat_list_stmts_opt _RCURLY
                        {
                          patlist.addBlock(patlistblock);
                          p_block = p_stil;
                        }
                      ;

pat_list_stmts_opt    : /* NONE  -- support empty blocks */
                      | pat_list_stmts
                      ;

pat_list_stmts        : pat_list_stmt
                      | pat_list_stmts pat_list_stmt
                      ;

pat_list_stmt         : _SignalGroups   id _SEMI
                        {
                        patlistblock.addSignalGroups($2.name);
                        }
                      | _MacroDefs      id _SEMI
                        {
                        patlistblock.addMacroDefs($2.name);
                        }
                      | _Procedures     id _SEMI
                        {
                        patlistblock.addProcedures($2.name);
                        }
                      | _ScanStructures id _SEMI
                        {
                        patlistblock.addScanStructures($2.name);
                        }
                      | _Start          id _SEMI
                        {
                        patlistblock.setStart($2.name);
                        }
                      | _Stop           id _SEMI
                        {
                        patlistblock.setStop($2.name);
                        }
                      | _Termination
                        {
                          termination.init();
                          termination.setLineNumber(yylineno);
                          termination.setFileName(stilgmr_curr_filename());
                        }
                        _LCURLY termination_stmts _RCURLY
                        {
                          patlistblock.addTermination(termination);
                        }
                      | include
                      | annotation
                      | udb
                      ;

termination_stmts     : termination_stmt
                      | termination_stmts termination_stmt
                      ;

termination_stmt      : sigref_expr termination_state _SEMI
                        {
                          ti.init();
                          ti.setTermination(term_type);
                          ti.setSigRefExpr(sigrefexpr);
                          termination.addTerminationItem(ti);
                        }
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- ScanStructures -----------------------------*/
/*--------------------------------------------------------------------------*/
scan_structures         : _ScanStructures id _LCURLY
                          {
                            scan_structs.init($2.name);
                            scan_structs.setLineNumber(yylineno);
                            scan_structs.setFileName(stilgmr_curr_filename());
                            p_block = &scan_structs;
                          }
                          scan_structs_stmts_opt _RCURLY
                          {
                            p_stil->addScanStructures(scan_structs);
                            p_block = p_stil;
                          }
                        | _ScanStructures _LCURLY
                          {
                            scan_structs.init();
                            scan_structs.setLineNumber(yylineno);
                            scan_structs.setFileName(stilgmr_curr_filename());
                            p_block = &scan_structs;
                          }
                          scan_structs_stmts_opt _RCURLY
                          {
                            p_stil->addScanStructures(scan_structs);
                            p_block = p_stil;
                          }
                      ;

scan_structs_stmts_opt   : /* NONE  -- support empty blocks */
                      | scan_structs_stmts
                      ;

scan_structs_stmts    : scan_structs_stmt
                      | scan_structs_stmts scan_structs_stmt
                      ;
scan_structs_stmt     : _ScanChain id _LCURLY
                        {
                          scan_chain.init($2.name);
                          scan_chain.setLineNumber(yylineno);
                          scan_chain.setFileName(stilgmr_curr_filename());
                          p_block = &scan_chain;
                        }
                        scan_chain_items _RCURLY
                        {
                          scan_structs.addScanChain(scan_chain);
                          p_block = &scan_structs;
                        }
                      | _ScanChain    _LCURLY
                        {
                          scan_chain.init();
                          scan_chain.setLineNumber(yylineno);
                          scan_chain.setFileName(stilgmr_curr_filename());
                          p_block = &scan_chain;
                        }
                        scan_chain_items _RCURLY
                        {
                          scan_structs.addScanChain(scan_chain);
                          p_block = &scan_structs;
                        }
                      | include
                      | annotation
                      | udb
                      ;

scan_chain_items      : scan_chain_stmts_opt _ScanLength integer _SEMI
                        {
                          scan_chain.setScanLength($3);
                        }
                        scan_chain_stmts_opt
                      ;

scan_chain_stmts_opt  : /* None */
                      | scan_chain_stmts
                      ;

scan_chain_stmts      : scan_chain_stmt
                      | scan_chain_stmts scan_chain_stmt
                      ;

scan_chain_stmt       : _ScanOutLength integer _SEMI
                        {
                          scan_chain.setScanOutLength($2);
                        }
                      | _ScanCells
                        {
                          name_list.init();
                        }
                        cellname_list exclaim_opt _SEMI
                        {
                          scan_chain.setScanCells(name_list);
                        }
                      /*| _ScanIn  id _SEMI*/
                      /* Updated, to allow bracketed signal names: */
                      | _ScanIn  signal_name _SEMI
                        {
                          /*scan_chain.setScanIn($2.name);*/
                          sstring tmpName = $2.name;
                          if ($2.idx1 != -1) {
                            tmpName = tmpName + "[" + NUM_STR($2.idx1);
                          }
                          if ($2.idx2 != -1) {
                            tmpName = tmpName + ".." + NUM_STR($2.idx2);
                          }
                          if ($2.idx1 != -1) {
                            tmpName = tmpName + "]";
                          }
                          scan_chain.setScanIn(tmpName);

                        }
                      /* | _ScanOut id _SEMI */
                      /* Updated, to allow bracketed signal names: */
                      | _ScanOut signal_name _SEMI
                        {
                          /*scan_chain.setScanOut($2.name);*/
                          sstring tmpName = $2.name;
                          if ($2.idx1 != -1) {
                            tmpName = tmpName + "[" + NUM_STR($2.idx1);
                          }
                          if ($2.idx2 != -1) {
                            tmpName = tmpName + ".." + NUM_STR($2.idx2);
                          }
                          if ($2.idx1 != -1) {
                            tmpName = tmpName + "]";
                          }
                          scan_chain.setScanOut(tmpName);
                        }
                      | _ScanMasterClock
                        {
                          name_list.init();
                        }
                        signalname_list _SEMI
                        {
                          scan_chain.setScanMasterClock(name_list);
                        }
                      | _ScanSlaveClock
                        {
                          name_list.init();
                        }
                        signalname_list _SEMI
                        {
                          scan_chain.setScanSlaveClock(name_list);
                        }
                      | _ScanInversion integer _SEMI
                        {
                          scan_chain.setScanInversion($2);
                        }
                      | include
                      | annotation
                      | udb
                      ;


cellname_list        : invertid_or_id
                     | cellname_list invertid_or_id
                     ;

invertid_or_id       : id
                       {
                         name_list.addName($1.name);
                       }
                     | _EXCLAMATION id
                       {
                         //This could be handled a little better...
                         //  (shouldnt setName as "!")
                         name_list.addName("!");
                         name_list.addName($2.name);
                       }
                     ;

exclaim_opt          : _EXCLAMATION
                       {
                         name_list.addName("!");
                       }
                     | /* No exclamation */
                     ;

signalname_list       : id
                        {
                          name_list.addName($1.name);
                        }
                      | signalname_list  id
                        {
                          name_list.addName($2.name);
                        }

/*--------------------------------------------------------------------------*/
/*----------------------------- Timing -------------------------------------*/
/*--------------------------------------------------------------------------*/
timing                : _Timing id _LCURLY
                        {
                          timing.init($2.name);
                          timing.setLineNumber(yylineno);
                          timing.setFileName(stilgmr_curr_filename());
                          p_block = &timing;
                        }
                        timing_list_opt _RCURLY
                        {
                          p_stil->addTiming(timing);
                          p_block = p_stil;
                        }
                      | _Timing    _LCURLY
                        {
                          timing.init();
                          timing.setLineNumber(yylineno);
                          timing.setFileName(stilgmr_curr_filename());
                          p_block = &timing;
                        }
                       timing_list_opt _RCURLY
                        {
                          p_stil->addTiming(timing);
                          p_block = p_stil;
                        }
                      ;

timing_list_opt       : /* NONE  -- support empty blocks */
                      | timing_list
                      ;

timing_list           : timing_item
                      | timing_list timing_item
                      ;

timing_item           : _WaveformTable wft _LCURLY
                        {
                          waveformtable.init($2);
                          waveformtable.setLineNumber(yylineno);
                          waveformtable.setFileName(stilgmr_curr_filename());
                          p_block = &waveformtable;
                          /* The block must contain a Waveforms block- set a */
                          /* flag to check for this. */
                          wfs_block_found = FALSE;
                        }
                        wft_list _RCURLY
                        {
                          if (wfs_block_found == FALSE)  {
                            MSG(SEV_T,("The WaveformTable block at line %d does not contain a Waveforms block: This is not optional."
                                     , waveformtable.getLineNumber() ));
                          }
                          timing.addWaveformTable(waveformtable);
                          p_block = &timing;
                        }
                      | _SignalGroups id _SEMI
                        {
                          timing.addSignalGroups($2.name);
                        }
                      | include
                      | annotation
                      | udb
                      ;

wft_list              : wft_item
                      | wft_list wft_item
                      ;

wft_item              : resource_tag_opt _Period _SQUOTE
                        {
                          te.init();
                        }
                        time_expr _SQUOTE _SEMI
                        {
                          if (curr_resource_tag != "") {
                            waveformtable.setPeriodResourceTag(curr_resource_tag);
                            curr_resource_tag = ""; // Reset after saving
                          }
                          waveformtable.setPeriod(te);
                        }
                      | _Waveforms
                        {
                          p_block = &wfs;
                          /* The block must contain a Waveforms block- set a */
                          /* flag to check for this. */
                          wfs_block_found = TRUE;
                          wfs.init();
                          wfs.setLineNumber(yylineno);
                          wfs.setFileName(stilgmr_curr_filename());
                        }
                        _LCURLY waveforms_list_opt _RCURLY
                        {
                          waveformtable.setWaveforms(wfs);
                          p_block = &waveformtable;
                        }
                      | _InheritWaveformTable
                        {
                          id_cnt = 1; /* Turn on save to ids[] */
                          twfr.init();
                          twfr.setLineNumber(yylineno);
                          twfr.setFileName(stilgmr_curr_filename());
                        }
                        wt_twfr_dots _SEMI
                        {
                          id_cnt = 0;
                          waveformtable.addInheritWaveformTable(twfr);
                        }
                      | _SubWaveforms _LCURLY
                        {
                          p_block = &swfs;
                          swfs.init();
                          swfs.setLineNumber(yylineno);
                          swfs.setFileName(stilgmr_curr_filename());
                        }
                        subwaveforms_list _RCURLY
                        {
                          waveformtable.setSubWaveforms(swfs);
                          p_block = &waveformtable;
                        }
                      | annotation
                      ;


/*
!! resource tags are part of 1450.3. Should we audit
   whether or not the "TRC D09" extension has been
   specified (that says we're using 1450.3 extensions,
   like resource tags)? For now, dont audit...
*/
resource_tag_opt     : resource_tag
                     | /* empty */
                     ;

resource_tag         : _TAG
                       {
                         curr_resource_tag = $1;
                       }
                     ;

wt_twfr_dots         : twfr_id
                        {
                          twfr.setWFT(ids[0]);
                        }
                      | twfr_id _DOT twfr_id
                        {
                          twfr.setWFT(ids[1]);
                          twfr.setTIM(ids[0]);
                        }
                      ;

waveforms_list_opt    : waveforms_list
                      | /* empty */
                      ;

waveforms_list        : waveforms_item
                      | waveforms_list waveforms_item
                      ;

waveforms_item        : sigref_expr wav _LCURLY
                        {
                          wf.init();
                          p_block = &wf;
                          wf.setLineNumber(yylineno);
                          wf.setFileName(stilgmr_curr_filename());
                          wf.setSigRefExpr(sigrefexpr);
                          wf.setLabel($2);
                          we.init();
                          twfr.init();
                        }
                        waveform_items_opt _RCURLY
                        {
                          wfs.addWaveform(wf);
                          p_block = &wfs;
                        }
                      | sigref_expr       _LCURLY
                        {
                          wf.init();
                          p_block = &wf;
                          wf.setLineNumber(yylineno);
                          wf.setFileName(stilgmr_curr_filename().c_str());
                          wf.setSigRefExpr(sigrefexpr);
                          we.init();
                          twfr.init();
                        }
                        waveform_items_opt _RCURLY
                        {
                          wfs.addWaveform(wf);
                          p_block = &wfs;
                        }
                      | annotation
                      ;

wav                   : id
                        {
                          strcpy($$,$1.name);
                        }
                      ;

wft                   : id
                        {
                          strcpy($$ , $1.name);
                        }
                      ;

/* Following production inserted to allow multiple inheritance as well
 * as multiple wfcs definitions.  The STIL document does not support
 * multiple inheritance but it does support multilpe wfcs definitions
 * although the BNF in the back of the STIL document does not indicate this
 * Also, in the waveforms_item production above a reference to the following
 * non-terminal "waveform_items" is made instead of the STIL BNF which
 * just refers to "waveform_item".
 *
 * NOTE: ask Brady if multiple inheritance should be supported
 */

waveform_items_opt    : waveform_items
                      | /* empty */
                      ;

waveform_items        : waveform_item
                      | waveform_items waveform_item

waveform_item         : _InheritWaveform
                        {
                          twfr.init();
                          twfr.setLineNumber(yylineno);
                          twfr.setFileName(stilgmr_curr_filename().c_str());
                          id_cnt = 1;   /* Turn on save to ids[] */
                        }
                        wi_twfr_dots _SEMI
                        {
                          id_cnt = 0;   /* Turn off save to ids[] */
                          wf.addInheritWaveform(twfr);
                        }
                /*    | wfc _LCURLY wfc_def_list _RCURLY
                 * above production not needed because satisfied by following
                 * production
                 */
                      | wfcs_block
                      | resource_tag wfcs_block
                      | include
                      | annotation
                      | udb
                      ;

wfcs_block :            wfcs
                        {
                          wf_item.init();
                          p_block = &wf_item;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::Undefined);
                          wfcsItem.setValue($1);

                          /*wf_item.setWFCList($1);*/
                          wfcs_obj.init();
                          wfcs_obj.setLineNumber(yylineno);
                          wfcs_obj.setFileName(stilgmr_curr_filename().c_str());
                          wfcs_obj.setValue($1); /* redundant with wfcsItem.setValue() ?? */
                          wfcs_obj.addWFCSItem(wfcsItem);

                          wf_item.setWFCList(wfcs_obj);
                          el.init();
                          te.init();
                        }
                        _LCURLY wfcs_def_list _RCURLY
                        {
                          if (curr_resource_tag != "") {
                            wf_item.setResourceTag(curr_resource_tag);
                            curr_resource_tag = ""; // reset after saving
                          }
                          wf.addWaveformItem(wf_item);
                          p_block = &wf;
                        }
                      ;

wi_twfr_dots         : twfr_id
                        {
                          twfr.setWAV(ids[0]);
                        }
                      | twfr_id _DOT twfr_id
                        {
                          twfr.setWAV(ids[1]);
                          twfr.setWFT(ids[0]);
                        }
                      | twfr_id _DOT twfr_id _DOT twfr_id
                        {
                          twfr.setWAV(ids[2]);
                          twfr.setWFT(ids[1]);
                          twfr.setTIM(ids[0]);
                        }
                      ;

subwaveforms_list     : subwaveforms_item
                      | subwaveforms_list subwaveforms_item
                      ;

subwaveforms_item     : opt_label _Duration _SQUOTE
                        {
                          te.init();
                          swf.init();
                          swf.setLineNumber(yylineno);
                          swf.setFileName(stilgmr_curr_filename().c_str());
                          swf.setLabel($1);
                        }
                        time_expr _SQUOTE
                        {
                          swf.setDuration(te);
                        }
                        _LCURLY sub_def_list _RCURLY
                        {
                          swfs.addSubWaveform(swf);
                        }
                      | include
                      | annotation
                      | udb
                      ;

/*wfc_def_list          : wfc_definition
 *                      | wfc_def_list wfc_definition
 *                      ;
 */

wfcs_def_list         : wfcs_definition
                      | wfcs_def_list wfcs_definition
                      ;

sub_def_list          : sub_definition
                      | sub_def_list sub_definition
                      ;

/*wfc_definition        : label _SQUOTE time_expr _SQUOTE event _SEMI
 *                      | label _SQUOTE time_expr _SQUOTE _SEMI
 *                      | label event _SEMI
 *                      | label opt_time_expr opt_escape_r id _SEMI
 *                      | label opt_time_expr opt_escape_r id _LBRACKET integer _RBRACKET _SEMI
 *                      | label opt_time_expr opt_escape_r id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
 *                      | _InheritWaveform id _DOT id _DOT id _DOT wfcs _SEMI
 *                      | _InheritWaveform id _DOT id _DOT wfcs _SEMI
 *                      | _InheritWaveform id _DOT wfcs _SEMI
 *                      | _InheritWaveform wfcs _SEMI
 *                      | include
 *                      | annotation
 *                      | udb
 *                      ;
 * don't need this definition because the following definition covers it
 */

wfcs_label_and_timeexpr    : label _SQUOTE
                        {
                          te.init();
                          we.init();
                          we.setLabel($1);
                        }
                        time_expr _SQUOTE
                        {
                          we.setTimeExpr(te);
                        }
                      ;

wfcs_timeexpr         : _SQUOTE
                        {
                          te.init();
                          we.init();
                        }
                        time_expr _SQUOTE
                        {
                          we.setTimeExpr(te);
                        }
                      ;

wfcs_label_and_events : label
                        {
                          we.init();
                          we.setLabel($1);
                        }
                        events
                        {
                          we.setEventList(el);
                        }
                      ;

/* These rules could DEFINITELY use a little reducing (instead of listing
 * every possible case below). For now its working, but could be cleaned up
 * a LOT with a little work. */
wfcs_definition       : wfcs_label_and_timeexpr events _SEMI
                        {
                          we.setEventList(el);
                          /* Normally we'd see the init previous to the 'set'. *
                           * However, el is init'd before the call to          *
                           * wfcs_defintion, and every time el is 'set' it is  *
                           * then re-init'd for the next 'set'. This is done   *
                           * because the parts of the grammar below which start*
                           * with 'events' have no way to initialize the event *
                           * list before the events are recognized.           */
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr events _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          we.setEventNum($4);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr _SEMI
                        {
                          we.setEventList(el);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_events _SEMI
                        {
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_events _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventNum($3);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr _BKSLASH_R_INT id _SEMI
                        {
                          we.setEventList(el);
                          //cant set the repeat count-no # returned by BKSLASH_R_INT
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          wf_item.addWaveformEvent(we);

                          el.init();
                        }
                      | wfcs_label_and_timeexpr _BKSLASH_R_INT id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          //cant set the repeat count-no # returned by BKSLASH_R_INT
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum($5);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr _BKSLASH_R_INT id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          //cant set the repeat count-no # returned by BKSLASH_R_INT
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum(POUND_SIGN); /* # = -2 */
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | label _BKSLASH_R_INT id _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          we.setSubWaveformLabel($3.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | label _BKSLASH_R_INT id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          //cant set the repeat count-no # returned by BKSLASH_R_INT
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum($5);
                          wf_item.addWaveformEvent(we);
                        }
                      | label _BKSLASH_R_INT id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          //cant set the repeat count-no # returned by BKSLASH_R_INT
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum(POUND_SIGN); /* # = -2 */
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_label_and_timeexpr id _SEMI
                        {
                          we.setEventList(el);
                          we.setSubWaveformLabel($2.name);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum($4);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_label_and_timeexpr id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | label id _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          we.setSubWaveformLabel($2.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | label id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum($4);
                          wf_item.addWaveformEvent(we);
                        }
                      | label id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.init();
                          we.setLabel($1);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr events _SEMI
                        {
                          we.setEventList(el);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_timeexpr events _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventList(el);
                          we.setSubWaveformNum($4);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_timeexpr _SEMI
                      | events _SEMI
                        {
                          we.init();
                          we.setEventList(el);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | events _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.init();
                          we.setEventList(el);
                          we.setSubWaveformNum($3);
                          wf_item.addWaveformEvent(we);
                          el.init();
                        }
                      | wfcs_timeexpr _BKSLASH_R_INT id _SEMI
                        {
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr _BKSLASH_R_INT id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum($5);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr _BKSLASH_R_INT id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setSubWaveformRepeat($2);
                          we.setSubWaveformLabel($3.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                        }
                      | _BKSLASH_R_INT id _SEMI
                        {
                          we.setSubWaveformRepeat($1);
                          we.setSubWaveformLabel($2.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | _BKSLASH_R_INT id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setSubWaveformRepeat($1);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum($4);
                          wf_item.addWaveformEvent(we);
                        }
                      | _BKSLASH_R_INT id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setSubWaveformRepeat($1);
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr id _SEMI
                        {
                          we.setSubWaveformLabel($2.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum($4);
                          wf_item.addWaveformEvent(we);
                        }
                      | wfcs_timeexpr id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setSubWaveformLabel($2.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                        }
                      | id _SEMI
                        {
                          we.setSubWaveformLabel($1.name);
                          wf_item.addWaveformEvent(we);
                        }
                      | id _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setSubWaveformLabel($1.name);
                          we.setSubWaveformNum($3);
                          wf_item.addWaveformEvent(we);
                        }
                      | id _LBRACKET _POUND_SIGN _RBRACKET _SEMI
                        {
                          we.setSubWaveformLabel($1.name);
                          we.setSubWaveformNum(POUND_SIGN);
                          wf_item.addWaveformEvent(we);
                        }
                    /*  | _InheritWaveform id _DOT id _DOT id _DOT wfcs _SEMI *
                     *  | _InheritWaveform id _DOT id _DOT wfcs _SEMI         *
                     *  | _InheritWaveform id _DOT wfcs _SEMI                 *
                     *  | _InheritWaveform wfcs _SEMI                         */
                      | _InheritWaveform
                        {
                          twfr.init();
                          twfr.setLineNumber(yylineno);
                          twfr.setFileName(stilgmr_curr_filename().c_str());
                          id_cnt = 1;   /* Turn on save to ids[] */
                        }
                        we_twfr_dots _SEMI
                        {
                          wf_item.addInheritWaveform(twfr);
                          id_cnt = 0;   /* Turn off save to ids[] */
                        }
                      | include
                      | annotation
                      | udb
                      ;

we_twfr_dots          : twfr_id
                        {
                          twfr.setWFC(ids[0]);
                        }
                      | twfr_id _DOT twfr_id
                        {
                          twfr.setWFC(ids[1]);
                          twfr.setWAV(ids[0]);
                        }
                      | twfr_id _DOT twfr_id _DOT twfr_id
                        {
                          twfr.setWFC(ids[2]);
                          twfr.setWAV(ids[1]);
                          twfr.setWFT(ids[0]);
                        }
                      | twfr_id _DOT twfr_id _DOT twfr_id _DOT twfr_id
                        {
                          twfr.setWFC(ids[3]);
                          twfr.setWAV(ids[2]);
                          twfr.setWFT(ids[1]);
                          twfr.setTIM(ids[0]);
                        }
                      ;


sub_definition        : sub_definition_time_and_events _SEMI
                        {
                          swf.addWaveformEvent(we);
                        }
                      | sub_definition_time_and_events _LBRACKET integer _RBRACKET _SEMI
                        {
                          we.setEventNum($3);
                          swf.addWaveformEvent(we);
                        }
                      | include
                      | annotation
                      | udb
                      ;

sub_definition_time_and_events  :
                        sub_definition_parts
                        {
                          el.init();
                        }
                        events
                        {
                          we.setEventList(el);
                        }
                        ;

sub_definition_parts   : opt_label
                         {
                           we.init();
                           we.setLineNumber(yylineno);
                           we.setFileName(stilgmr_curr_filename().c_str());
                           we.setLabel($1);
                         }
                         opt_time_expr
                       ;

opt_time_expr         : _SQUOTE
                        {
                          te.init();
                        }
                        time_expr _SQUOTE
                        {
                          we.setTimeExpr(te);
                        }
                      | /* empty */
                      ;


opt_label             : label
                        {
                          curr_label = $1;
                          $$ = $1;
                        }
                      | /* NULL */
                        { curr_label = "";
                          $$ = "";
                        }
                      ;

label                 : id _COLON
                        {
                          curr_label = $1.name;
                          strcpy ($$, $1.name);
                        }
                      ;

events                : event
                      | events _SLASH event
                      ;

event                 : force_down
                        {
                          el.addEvent(ForceDown);
                        }
                      | force_up
                        {
                          el.addEvent(ForceUp);
                        }
                      | force_off
                        {
                          el.addEvent(ForceOff);
                        }
                      | force_prior
                        {
                          el.addEvent(ForcePrior);
                        }
                      | compare_low
                        {
                          el.addEvent(CompareLow);
                        }
                      | compare_high
                        {
                          el.addEvent(CompareHigh);
                        }
                      | compare_unknown
                        {
                          el.addEvent(CompareUnknown);
                        }
                      | compare_off
                        {
                          el.addEvent(CompareOff);
                        }
                      | compare_valid
                        {
                          el.addEvent(CompareValid);
                        }
                      | compare_low_window
                        {
                          el.addEvent(CompareLowWindow);
                        }
                      | compare_high_window
                        {
                          el.addEvent(CompareHighWindow);
                        }
                      | compare_off_window
                        {
                          el.addEvent(CompareOffWindow);
                        }
                      | compare_valid_window
                        {
                          el.addEvent(CompareValidWindow);
                        }
                      | force_unknown
                        {
                          el.addEvent(ForceUnknown);
                        }
                      | logic_low
                        {
                          el.addEvent(LogicLow);
                        }
                      | logic_high
                        {
                          el.addEvent(LogicHigh);
                        }
                      | logic_z
                        {
                          el.addEvent(LogicZ);
                        }
                      | unknown
                        {
                          el.addEvent(Unknown);
                        }
                      | expect_high
                        {
                          el.addEvent(ExpectHigh);
                        }
                      | expect_low
                        {
                          el.addEvent(ExpectLow);
                        }
                      | expect_off
                        {
                          el.addEvent(ExpectOff);
                        }
                      | marker
                        {
                          el.addEvent(Marker);
                        }
                      ;


force_down            : _ForceDown
                      | _D
                      ;
force_up              : _ForceUp
                      | _U
                      ;
force_off             : _ForceOff
                      | _Z
                      ;
force_prior           : _ForcePrior
                      | _P
                      ;
force_unknown         : _ForceUnknown
                      | _N
                      ;

compare_low           : _CompareLow
                      | _L
                      ;
compare_high          : _CompareHigh
                      | _H
                      ;
compare_unknown       : _CompareUnknown
                      | _X
                      | _x
                      ;
compare_off           : _CompareOff
                      | _T
                      ;
compare_valid         : _CompareValid
                      | _V
                      ;
compare_low_window    : _CompareLowWindow
                      | _l
                      ;
compare_high_window   : _CompareHighWindow
                      | _h
                      ;
compare_off_window    : _CompareOffWindow
                      | _t
                      ;
compare_valid_window  : _CompareValidWindow
                      | _v
                      ;

logic_low             : _LogicLow
                      | _A
                      ;
logic_high            : _LogicHigh
                      | _B
                      ;
logic_z               : _LogicZ
                      | _F
                      ;

unknown               : _Unknown
                      | _QMARK
                      ;

expect_high           : _ExpectHigh
                      | _G
                      ;
expect_low            : _ExpectLow
                      | _R
                      ;
expect_off            : _ExpectOff
                      | _Q
                      ;

marker                : _Marker
                      | _M
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- Spec ---------------------------------------*/
/*--------------------------------------------------------------------------*/
spec_                 : _Spec id
                        {
                          spec.init();
                          spec.setName($2.name);
                          spec.setLineNumber(yylineno);
                          spec.setFileName(stilgmr_curr_filename().c_str());
                        }
                        _LCURLY spec_list _RCURLY
                        {
                          p_stil->addSpec(spec);
                          p_block = p_stil;
                        }
                      | _Spec
                        {
                          spec.init();
                          spec.setName("");
                          spec.setLineNumber(yylineno);
                          spec.setFileName(stilgmr_curr_filename().c_str());
                        }
                        _LCURLY spec_list _RCURLY
                        {
                          p_stil->addSpec(spec);
                          p_block = p_stil;
                        }
                      ;

spec_list             : spec_item
                      | spec_list spec_item
                      ;

spec_item             : _Category id _LCURLY
                        {
                          //category.init($2.name);
                          category.init();
                          category.setName($2.name);
                          category.setLineNumber(yylineno);
                          category.setFileName(stilgmr_curr_filename().c_str());
                          p_block = &category;
                        }
                        var_spec_info _RCURLY
                        {
                          p_stil->addCategory(category);
                          // for now set p_block back to p_stil but
                          // eventually set back to p_spec when implemented
                          //p_block = p_stil;
                          //dont use the above anymore- p_block should pt  ***
                          //back to spec& ***
                          p_block = &spec;
                        }

                      | _Variable id _LCURLY cat_spec_info _RCURLY
                      | include
                      | annotation
                      | udb
                      ;

cat_spec_info         : cat_spec_info_item
                      | cat_spec_info cat_spec_info_item
                      ;

cat_spec_info_item    : id _EQ _SQUOTE
                        {
                          te.init();
                        }
                        time_expr _SQUOTE _SEMI
                      | id _LCURLY spec_exprs_opt  _RCURLY
                      | include
                      | annotation
                      | udb
                      ;

var_spec_info         : var_spec_info_item
                      | var_spec_info var_spec_info_item
                      ;

var_spec_info_item    : id _EQ
                        {
                          /* We dont do anything with these timeexpr's yet,  *
                           * so these te's never get added to anything- they *
                           * are only initialized to get rid of errors when  *
                           * parsing because te.addNumber gets called multiple*
                           * times and we currently only allow 1 number to be *
                           * stored in a TimeExpr- this will change later.   *
                           * JJW - Apr14                                     */
                          te.init();
                        }
                        _SQUOTE time_expr _SQUOTE _SEMI
                      | id _LCURLY spec_exprs_opt _RCURLY
                      | include
                      | annotation
                      | udb
                      ;

spec_exprs_opt        : /* NONE  -- support empty blocks */
                      | spec_exprs
                      ;

spec_exprs            : spec_expr
                      | spec_exprs spec_expr
                      ;

spec_expr             : _Min _SQUOTE
                        {
                          te.init();
                        }
                         time_expr _SQUOTE _SEMI
                      | _Typ _SQUOTE
                        {
                          te.init();
                        }
                         time_expr _SQUOTE _SEMI
                      | _Max _SQUOTE
                        {
                          te.init();
                        }
                        time_expr _SQUOTE _SEMI
                      ;

time_expr             : time_expr _PLUS   time_expr
                        {
                          MSG(SEV_I,("\"time_expr+time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _MINUS  time_expr
                        {
                          MSG(SEV_I,("\"time_expr-time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _SPLAT  time_expr
                        {
                          MSG(SEV_I,("\"time_expr*time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _SLASH  time_expr
                        {
                          MSG(SEV_I,("\"time_expr/time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | _MINUS time_expr
                        {
                          /*
                           * This is a negated time expr.
                           * This is done in a bit of a "round-about" way here,
                           * but since these time expr's
                           * have a fairly limited support currently in our
                           * API's, and this will work, it should be
                           * acceptable for now. May want to make this a little
                           * more elegant as this functionailty is developed
                           * more in the future.
                           *
                           * At this point, the time expr (te) has already been
                           *  set (below, in engineering_val).
                           * Now we just need to grab the value that
                           *  has been set and then
                           *  negate it's value. (Yes, not so slick... but functional)
                           */
                          /*eng_num.init();*/                  /* unnecessary, with operator= following... */
                          eng_num = ("-" + eng_num.getText()); /* set stilnum to negated version of its current value */
                          te.init();                           /* re-init */
                          te.addNumber(eng_num);               /* add the negated value */
                        }
                      | _AT_SIGN time_expr
                        {
                          MSG(SEV_I,("\"@time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | function _LPAREN
                        {
                          te.init();
                        }
                        function_args _RPAREN
                      | time_expr _EQ_EQ  time_expr
                        {
                          MSG(SEV_I,("\"time_expr==time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _LT_EQ  time_expr
                        {
                          MSG(SEV_I,("\"time_expr<=time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _GT_EQ  time_expr
                        {
                          MSG(SEV_I,("\"time_expr>=time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _LT    time_expr
                        {
                          MSG(SEV_I,("\"time_expr<time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _GT    time_expr
                        {
                          MSG(SEV_I,("\"time_expr>time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _NOT_EQ time_expr
                        {
                          MSG(SEV_I,("\"time_expr!=time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | time_expr _QMARK time_expr _COLON time_expr
                        {
                          MSG(SEV_I,("\"time_expr?time_expr:time_expr\" not yet supported. (line %d)",yylineno));
                        }
                      | _LPAREN time_expr _RPAREN
                        {
                          MSG(SEV_I,("\"(time_expr)\" not yet supported. (line %d)",yylineno));
                        }
                      | decimal
                      | engineering_val
                        {
                          eng_num.init();
                          eng_num = $1;
                          te.addNumber(eng_num);
                        }
                      | ref_varname
                        {
                          MSG(SEV_I,("Variable names as time_expr not yet supported. (line %d)",yylineno));
                        }
                      ;

function              : _min
                      | _max
                      | id
                      ;

function_args         : time_expr
                      | function_args _COMMA time_expr
                      ;

ref_varname           : id
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- Selector -----------------------------------*/
/*--------------------------------------------------------------------------*/
selector              : _Selector id _LCURLY
                        {
                          selector.init($2.name);
                          selector.setLineNumber(yylineno);
                          selector.setFileName(stilgmr_curr_filename().c_str());
                          p_block = &selector;
                        }
                        selector_list_opt _RCURLY
                        {
                          p_stil->addSelector(selector);
                          p_block = p_stil;
                        }
                      ;

selector_list_opt     : /* NONE  -- support empty blocks */
                      | selector_list
                      ;

selector_list         : selector_item
                      | selector_list selector_item
                      ;

selector_item         : id selector_type _SEMI
                      ;

selector_type         : _Min
                      | _Typ
                      | _Max
                      | _Meas
                      ;


/*--------------------------------------------------------------------------*/
/*----------------------------- Pattern ------------------------------------*/
/*--------------------------------------------------------------------------*/
pattern               : _Pattern id_opt _LCURLY
                        {
                          p_pattern = p_stil->newPattern();
                          p_pattern->init();
                          p_pattern->setName($2.name);
                          p_pattern->setLineNumber(yylineno);
                          p_pattern->setFileName(stilgmr_curr_filename().c_str());
                          p_patternblock = p_pattern;
                          p_block        = p_pattern;

                          MSG(SEV_I,("Reading Pattern: %s",$2.name));

                        }
                        pattern_statements
                        _RCURLY
                        {
                          stilgmr_done_pattern_block();
                          p_patternblock = NULL;
                          p_pattern      = NULL;
                          p_block        = p_stil;
                        }
                      ;

pattern_statements    : pattern_stmt
                      | pattern_statements pattern_stmt
                      ;

pattern_stmt          : label
                        { curr_label = $1; }
                        pat_stmt
                        {
                          curr_label = "";
                          // If this is a "Pattern" block (i.e. not procedure)
                          // and threading was required for this STIL object
                          if (   (p_block->getType() == STIL::Pattern)
                               && p_stil->getPatternBufferSize()) {
                            stilgmr_new_pattern_stmt();
                          }
                        }
                      | pat_stmt
                        {
                          curr_label = "";
                          // If this is a "Pattern" block (i.e. not procedure)
                          // and threading was required for this STIL object
                          if (   (p_block->getType() == STIL::Pattern)
                               && p_stil->getPatternBufferSize()) {
                            stilgmr_new_pattern_stmt();
                          }
                        }
                      ;

pat_stmt              : waveform_table_kwd wft _SEMI
                        {
                          p_patternblock->addWaveformTable($2, curr_label, yylineno);
                        }
                      | _Loop integer
                        {
                          p_loop = new STILLoop;
                          p_loop->init();
                          p_loop->setCount ($2);
                          p_loop->setLineNumber(yylineno);
                          p_loop->setFileName(stilgmr_curr_filename().c_str());
                          p_loop->setLabel(curr_label);

                          // push current pattern block ptr onto stack to
                          // handle nested loops
                          loops.push_back(p_patternblock);

                          // setup generic block pointers
                          p_patternblock = p_loop;
                          p_block        = p_loop;

                        }
                        _LCURLY
                        {
                        }
                        pattern_statements _RCURLY
                        {
                          // Ensure we have not screwed up the stack of
                          // pointers used for implementing loops
                          if (p_loop == NULL) {
                            MSG(SEV_T,("Invalid Loop condition encountered."));
                          }

                          // pop pattern block pointer off of stack
                          // stack size >= 1 after pop indicates end of
                          // nested loop otherwise end of outermost loop
                          p_patternblock = loops.back();
                          p_block        = p_patternblock;
                          loops.pop_back();

                          // Add the loop to its parent pattern block
                          p_patternblock->addLoop(*p_loop);

                          // If no more loops
                          if (loops.size() == 0) {
                            // Set current loop pointer to NULL
                            p_loop = NULL;
                          }
                          else {
                            // Set current loop pointer to current pattern block
                            p_loop = (STILLoop*) p_patternblock;
                          }
                        }
                      | _MatchLoop integer _LCURLY pattern_statements
                          _BreakPoint _LCURLY pattern_statements _RCURLY _RCURLY
                      | _MatchLoop _Infinite _LCURLY pattern_statements
                          _BreakPoint _LCURLY pattern_statements _RCURLY _RCURLY
                      | _X id _SEMI
                        {
                          p_patternblock->addX($2.name, curr_label, yylineno);
                        }
                      | vector_stmt
                      | condition_stmt
                      | fixed_stmt
                      | call_stmt
                      | macro_stmt
                      | _Goto pat_label _SEMI
                        {
                          p_patternblock->addGoto($2, curr_label, yylineno);
                        }
                      | _Stop _SEMI
                        {
                          p_patternblock->addStop(curr_label, yylineno);
                        }
                      | _ScanChain chain_name _SEMI
                        {
                          p_patternblock->addScanChain($2, curr_label, yylineno);
                        }
                      | _BreakPoint _SEMI
                        {
                          p_patternblock->addBreakPoint(curr_label, yylineno);
                        }
                      | _BreakPoint _LCURLY pattern_statements _RCURLY
                      | _IddqTestPoint _SEMI
                        {
                          p_patternblock->addIddqTestPoint(curr_label, yylineno);
                        }
                      | _TimeUnit _SQUOTE time_def _SQUOTE _SEMI
                        {
                           /* For now TimeUnit can only be set at the outermost
                           * level of the pattern block
                           */
                           p_pattern->setTimeUnit (curr_timeunit);
                           curr_timeunit = "";
                        }
                      | include
                      | annotation
                      | udb
                      ;

procedure_name        : id
                      ;

macro_name            : id
                      ;

pat_label             : id
                        {
                          strcpy ($$, $1.name);
                        }
                      ;

chain_name            : id
                        {
                          strcpy ($$, $1.name);
                        }
                      ;

waveform_table_kwd    : _W | _WaveformTable ;

/*
*pat_list              : pat_item
*                      | pat_list pat_item
*                      ;
*
*pat_item              : sigref_expr _EQ vec_data _SEMI
*                      | non_cyclized_data
*                      | include
*                      | annotation
*                      | udb
*                      ;
* --- obsolete rules now with modified grammar DES - 7/8/98 */

vector_stmt           : vector _LCURLY
                        {
                          parsing_vectoritems = true;
                          p_vectorblock = &vec;
    // do we need these   sigrefexpr.init();
    // here??             sigrefexpr.setLineNumber(yylineno);
                          vec.init();
                          vec.setLineNumber(yylineno);
                          vec.setFileName(stilgmr_curr_filename().c_str());
                          vec.setLabel(curr_label);
                        }
                        vec_data_opt
                        _RCURLY
                        {
                          // MSG(SEV_I,("Got Vector: Line %d",vec.getLineNumber()));
                          p_patternblock->addVector(vec);
                          p_vectorblock = NULL;
                          parsing_vectoritems = false;
                        }
                      ;

vector                : _Vector | _V ;

condition_stmt        : condition  _LCURLY
                        {
                          parsing_vectoritems = true;
                          p_vectorblock = &condition;
    // do we need these   sigrefexpr.init();
    // here??             sigrefexpr.setLineNumber(yylineno);
                          condition.init();
                          condition.setLineNumber(yylineno);
                          condition.setFileName(stilgmr_curr_filename().c_str());
                          condition.setLabel(curr_label);
                        }
                        vec_data_opt
                        _RCURLY
                        {
                          p_patternblock->addCondition(condition);
                          p_vectorblock = NULL;
                          parsing_vectoritems = false;
                        }
                      ;

condition             : _C
                      | _Condition
                      ;

fixed_stmt            : fixed  _LCURLY
                        {
                          parsing_vectoritems = true;
                          p_vectorblock = &fixed_obj;
                          fixed_obj.init();
                          fixed_obj.setLineNumber(yylineno);
                          fixed_obj.setFileName(stilgmr_curr_filename().c_str());
                          fixed_obj.setLabel(curr_label);
                        }
                        vec_data_opt
                        _RCURLY
                        {
                          p_patternblock->addFixed(fixed_obj);
                          p_vectorblock = NULL;
                          parsing_vectoritems = false;
                        }
                      ;

fixed                 : _F
                      | _Fixed
                      ;

call_stmt             : _Call procedure_name _SEMI
                        {
                          call.init();
                          call.setLineNumber(yylineno);
                          call.setFileName(stilgmr_curr_filename().c_str());
                          call.setLabel(curr_label);
                          call.setName($2.name);
                          p_patternblock->addCall(call);
                        }
                      | _Call procedure_name _LCURLY
                        {
                          parsing_vectoritems = true;
                          p_vectorblock = &call;
                          call.init();
                          call.setLineNumber(yylineno);
                          call.setFileName(stilgmr_curr_filename().c_str());
                          call.setLabel(curr_label);
                          call.setName($2.name);
                        }
                        vec_data_opt _RCURLY
                        {
                          p_patternblock->addCall(call);
                          p_vectorblock = NULL;
                          parsing_vectoritems = false;
                        }

                      ;

macro_stmt            : _Macro macro_name _SEMI
                        {
                          macro.init();
                          macro.setLineNumber(yylineno);
                          macro.setFileName(stilgmr_curr_filename().c_str());
                          macro.setLabel(curr_label);
                          macro.setName($2.name);
                          p_patternblock->addMacro(macro);
                        }
                      | _Macro macro_name _LCURLY
                        {
                          parsing_vectoritems = true;
                          p_vectorblock = &macro;
                          macro.init();
                          macro.setLineNumber(yylineno);
                          macro.setFileName(stilgmr_curr_filename().c_str());
                          macro.setLabel(curr_label);
                          macro.setName($2.name);
                        }
                        vec_data_opt _RCURLY
                        {
                          p_patternblock->addMacro(macro);
                          p_vectorblock = NULL;
                          parsing_vectoritems = false;
                        }
                      ;

time_value            : integer ;

time_def              : decimal
                       | engineering_val
                        {
                          curr_timeunit = $1;
                        }
                      ;

vec_data_opt          : /* NONE */
                      | vec_data
                      ;

vec_data              : vec_data_block
                      | vec_data vec_data_block
                      ;

vec_data_block        : cyclized_data
                      | multibit_cyclized_data
                      | non_cyclized_data
                      | include
                      | annotation
                      | udb
                      ;

cyclized_data         : sigref_expr _EQ
                        {
                          wfcs = "";
                          wfcs_obj.init();
                          wfcs_obj.setLineNumber(yylineno);
                          wfcs_obj.setFileName(stilgmr_curr_filename().c_str());
                        }
                        vec_data_string _SEMI
                        {
                          vectoritem.setSigRefExpr(sigrefexpr);
                          /*vectoritem.setWFCS(wfcs);*/

                          wfcs_obj.setValue(string(wfcs));
                          vectoritem.setWFCS(wfcs_obj);

                          p_vectorblock->addVectorItem(vectoritem);
                        }
                      ;

multibit_cyclized_data: sigref_expr _LCURLY vec_data_strings _RCURLY
                      ;

non_cyclized_data     : _AT_SIGN time_value event_pair _SEMI
                      | _AT_SIGN time_value _LCURLY event_pair_list _RCURLY
                      ;

event_pair            : sigref_expr _EQ event
                      | include
                      | annotation
                      | udb
                      ;

event_pair_list       : event_pair
                      | event_pair_list _SEMI event_pair
                      ;


vec_data_strings      : vec_data_string _SEMI
                      | vec_data_strings  vec_data_string _SEMI
                      | include
                      | annotation
                      | udb
                      ;

vec_data_string       : vec_data_item
                      | vec_data_string vec_data_item
                      ;

vec_data_item         : wfcs   /* may be wfcs, hexdigits, or integer */
                        {
                          wfcs += $1;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::Undefined);
                          wfcsItem.setValue($1);
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_W wfcs
                        {
                          wfcs += "\\w";
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::WFC);
                          wfcsItem.setValue($2);
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_H hexdigits
                        {
                          wfcs += "\\h ";
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::Hex);
                          wfcsItem.setValue($2);
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_H_WFCS hexdigits
                        {
                          wfcs += $1;
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::HexLocal);
                          wfcsItem.setValue(string(wfcs)); /* this will need to be modified later with added wfcsItem functionality */
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_D integer
                        {
                          wfcs += "\\d ";
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::Dec);
                          // wfcsItem.setValue($2); wont work, no LONG->string
                          wfcsItem.setValue(string(wfcs.substr(2)));
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_J
                        {
                          MSG(SEV_E,("Unsupported STIL statement '\\j'"));
                        }
                      | _BKSLASH_D_WFCS integer
                        {
                          wfcs += $1;
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::DecLocal);
                          wfcsItem.setValue(string(wfcs)); /* this will need to be modified later with added wfcsItem functionality */
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_R_INT wfcs
                        {
                          wfcs += "\\r";
                          wfcs += NUM_STR($1);
                          wfcs += " ";
                          wfcs += $2;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::Repeat);
                          wfcsItem.setRepeatCount($1);
                          wfcsItem.setValue($2);
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }
                      | _BKSLASH_L_INT
                        {
                          wfcs += $1;

                          wfcsItem.init();
                          wfcsItem.setLineNumber(yylineno);
                          wfcsItem.setFileName(stilgmr_curr_filename().c_str());
                          wfcsItem.setEscapeType(STILWFCSItem::DBC);
                          wfcsItem.setValue($1);
                          wfcs_obj.addWFCSItem(wfcsItem);
                        }

/*--------------------------------------------------------------------------*/
/*----------------------------- Procedures ---------------------------------*/
/*--------------------------------------------------------------------------*/
procedures            : _Procedures id_opt _LCURLY
                        {

                          // following terminal error to prevent the case
                          // where the restore of p_block at the ending
                          // curly brace actually restores to p_stil but
                          // this is not the current block we are in.
                          // To support this we must use a stack for
                          // restoring the p_block pointer at the end
                          // of all blocks.
                          if (p_block->getType() != STIL::Main) {
                            MSG(SEV_T,("Non-Global Procedures ('%s' Line: %d) not supported!",
                                       $2.name,yylineno));
                          }

                          procedures.init();
                          p_block = &procedures;
                          p_block->setName($2.name);
                          p_block->setLineNumber(yylineno);
                          p_block->setFileName(stilgmr_curr_filename().c_str());

                        }

                        procedure_definitions

                        _RCURLY
                        {
                          p_block        = p_stil;

                          // add the Procedures block to the STIL block
                          p_stil->addProcedures(procedures);
                        }
                      ;

procedure_definitions : procedure
                      | procedure_definitions procedure
                      ;

procedure             : id _LCURLY
                        {
                          procedure.init();
                          p_patternblock = &procedure;
                          p_block = p_patternblock;
                          p_block->setName($1.name);
                          p_block->setLineNumber(yylineno);
                          p_block->setFileName(stilgmr_curr_filename().c_str());
                        }
                        procedure_statements _RCURLY
                        {
                          p_patternblock = NULL;
                          p_block        = &procedures;
                          procedures.addProcedure(procedure);
                        }
                      | include
                      | annotation
                      | udb
                      ;

procedure_statements  : proc_or_macro_item
                      | procedure_statements proc_or_macro_item
                      ;

proc_or_macro_item    : opt_label _Shift
                        {
                          shift.init();
                          shift.setCount(0);
                          shift.setLineNumber(yylineno);
                          shift.setFileName(stilgmr_curr_filename().c_str());
                          shift.setLabel(curr_label);

                          // save the current block pointers
                          p_block_save = p_block;

                          // setup generic block pointers
                          p_patternblock = &shift;
                          p_block        = &shift;

                        }
                        _LCURLY
                        {
                        }
                        pattern_statements _RCURLY
                        {

                          // restore the current block pointers
                          p_patternblock = (STILPatternBlock *)p_block_save;
                          p_block        = p_block_save;

                          // Add the shift to its parent pattern block
                          p_patternblock->addShift(shift);

                        }
                      | opt_label pat_stmt
                      ;

/*--------------------------------------------------------------------------*/
/*----------------------------- MacroDefs  ---------------------------------*/
/*--------------------------------------------------------------------------*/
macro_defs            : _MacroDefs id_opt _LCURLY
                        {
                          // following terminal error to prevent the case
                          // where the restore of p_block at the ending
                          // curly brace actually restores to p_stil but
                          // this is not the current block we are in.
                          // To support this we must use a stack for
                          // restoring the p_block pointer at the end
                          // of all blocks.
                          if (p_block->getType() != STIL::Main) {
                            MSG(SEV_T,("Non-Global MacroDefs ('%s' Line: %d) not supported!",
                                       $2.name,yylineno));
                          }

                          macrodefs.init();
                          p_block = &macrodefs;
                          p_block->setName($2.name);
                          p_block->setLineNumber(yylineno);
                          p_block->setFileName(stilgmr_curr_filename().c_str());

                        }

                        macro_definitions

                        _RCURLY
                        {
                          p_block        = p_stil;

                          // add the MacroDefs block to the STIL block
                          p_stil->addMacroDefs(macrodefs);
                        }
                      ;


macro_definitions     : macro
                      | macro_definitions macro
                      ;

macro                 : id _LCURLY
                        {
                          macrodef.init();
                          p_patternblock = &macrodef;
                          p_block = p_patternblock;
                          p_block->setName($1.name);
                          p_block->setLineNumber(yylineno);
                          p_block->setFileName(stilgmr_curr_filename().c_str());
                        }
                        macro_statements _RCURLY
                        {
                          p_patternblock = NULL;
                          p_block        = &macrodefs;
                          macrodefs.addMacroDef(macrodef);
                        }
                      | include
                      | annotation
                      | udb
                      ;

macro_statements      : proc_or_macro_item
                      | macro_statements proc_or_macro_item
                      ;

/*--------------------------------------------------------------------------*/
/*----------------------------- Include ------------------------------------*/
/*--------------------------------------------------------------------------*/
/* All spots where "include" is now used, just the _INCLUDE was used before. *
 * We must now make sure that STIL 1.x is included at the top of each       *
 * included file. Hence:                                                    */

include               : _INCLUDE stil

/*--------------------------------------------------------------------------*/
/*----------------------------- User Definition Block ----------------------*/
/*--------------------------------------------------------------------------*/
udb                   : user_keyword user_text _SEMI
                        { p_block->addUserStatement($1,$2,"",yylineno); }
                      | user_keyword _SEMI
                        { p_block->addUserStatement($1,"","",yylineno); }
                      | user_keyword _LCURLY user_text _RCURLY
                        { p_block->addUserBlock($1,$3,"",yylineno); }
                      ;

user_keyword          : _USER_KEYWORD
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      ;

user_text             : _USER_TEXT
                        {
                          strcpy(tmp_string2,$1);
                          $$ = tmp_string2;
                        }
                      ;
/*--------------------------------------------------------------------------*/
/*----------------------------- Ann ----------------------------------------*/
/*--------------------------------------------------------------------------*/
annotation            : _Ann _ANN_TEXT
                        { p_block->addAnn($2,yylineno); }
                      ;

/*--------------------------------------------------------------------------*/
/*----------------------------- Basic Tokens -------------------------------*/
/*--------------------------------------------------------------------------*/
decimal               : signed_integer
                      | _DECIMAL_DOT
                      | _DECIMAL_EXP
                      | _DECIMAL_DOT_EXP
                      ;

integer               : _INTEGER
                        { $$ = atol($1); }
                      ;

signed_integer        : _INTEGER   /* must deal with optional "-" sign */
                      ;

engineering_val       : _ENG_INTEGER
                        {
                          $$ = $1;
                        }
                      | _ENG_DOT
                        {
                          $$ = $1;
                        }
                      | _ENG_EXP
                        {
                          $$ = $1;
                        }
                      | _ENG_DOT_EXP
                        {
                          $$ = $1;
                        }
                      ;

id                    : identifier
                        {
                          $$.name = $1;
                          $$.idx1 = -1;
                          $$.idx2 = -1;
                        }
                      | string
                        {
                          $$.name = $1;
                          $$.idx1 = -1;
                          $$.idx2 = -1;
                        }
                      ;

twfr_id                 : identifier
                        {
                          if (id_cnt)  {
                            ids[id_cnt-1] = $1;
                            ++id_cnt;
                          }
                        }

id_opt                : /* Optionally No ID */
                        {
                          $$.name = "";
                          $$.idx1 = -1;
                          $$.idx2 = -1;
                        }
                      | id
                      ;

identifier            : _IDENTIFIER
                        {
                          strcpy(tmp_string1,$1);   //OK?? ***
                          $$ = tmp_string1;
                          //why not strcpy($$,$1)?? ***
                        }
                      ;

string                : _STRING
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      ;

hexdigits             : _HEXDIGITS
                      ;

wfcs                  : _WFCS
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      | _IDENTIFIER
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      | _INTEGER
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      | _HEXDIGITS
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      | _ENG_INTEGER
                      | _ENG_DOT
                      | _ENG_EXP
                      | _ENG_DOT_EXP
                      | _POUND_SIGN
                        {
                          strcpy(tmp_string1,$1);
                          $$ = tmp_string1;
                        }
                      | stil_keyword
                      ;

stil_keyword          : _STIL
                      | _Header | _Title | _Date | _Source | _History
                      | _Ann
                      | _UserKeywords | _UserFunctions
                  /*  | _USER_KEYWORD | _USER_TEXT  causes shift/reduce error */

                      | _Signals
                      | _In | _Out | _InOut | _Supply | _Pseudo
                      | _ScanIn | _ScanOut
                      | _Base | _Alignment | _DataBitCount
                      | _Termination | _TerminateHigh | _TerminateLow | _TerminateOff | _TerminateUnknown
                      | _DefaultState | _U | _ForceUp | _D | _ForceDown | _Z | _ForceOff
                      | _Hex | _Dec | _LSB | _MSB

                      | _SignalGroups

                      | _PatternExec

                      | _PatternBurst
                      | _Start | _Stop | _PatList

                      | _Spec
                      | _Category | _Variable | _Min | _Typ | _Max

                      | _Selector
                      | _Meas

                      | _ScanStructures
                      | _ScanChain | _ScanLength | _ScanOutLength | _ScanCells
                      | _ScanMasterClock | _ScanSlaveClock | _ScanInversion

                      | _min | _max

                      | _Timing
                      | _WaveformTable
                      | _Period | _Waveforms | _InheritWaveformTable | _SubWaveforms
                      | _InheritWaveform
                      | _Duration
                      | _Cel | _Hz | _Ohm
                      | _ForcePrior | _CompareLow | _CompareHigh | _CompareUnknown | _CompareOff
                      | _CompareValid | _CompareLowWindow | _CompareHighWindow | _CompareOffWindow
                      | _CompareValidWindow | _ForceUnknown | _LogicLow | _LogicHigh | _LogicZ
                      | _Unknown | _ExpectHigh | _ExpectLow | _ExpectOff | _Marker
                      | _P | _L | _H | _x | _X | _T
                      | _V | _l | _h | _t
                      | _v | _N | _A | _B | _F
                      | _G | _R | _Q | _M

                      | _Pattern
                      | _Loop | _MatchLoop | _BreakPoint | _Infinite | _Call | _Macro | _Goto
                      | _IddqTestPoint | _TimeUnit | _W | _Vector | _Condition | _C

                      | _Procedures | _Shift

                      | _MacroDefs

                      ;
%%

// function to manage new pattern statement with a threaded parser
void stilgmr_new_pattern_stmt() {

  //! If we are not flushing through this entire pattern block
  if (!p_pattern->getFlush()) {

    //! Increment the number of buffered pattern statements
    threaded_pattern_bufcount++; // incr # of buffered stmts

    if (threaded_pattern_bufcount >= p_stil->getPatternBufferSize()) {

        //! Indicate that this pattern block is blocked in the parser thread
        p_pattern->setParserBlocked(true);

//#ifdef __xxx__
#ifdef __xlC__
       //! Enable consumer semaphore
       MSG(SEV_1,("AAA-Semaphore: enabling consumer..."));
       semop(semaphoreId,&unlockConsumer,1);

        //! Block on the producer semaphore until consumer has consumed buffer
        //! and enabled producer.
        MSG(SEV_1,("AAA-Semaphore: block on producer..."));
        semop(semaphoreId,&lockProducer,1);
        MSG(SEV_1,("AAA-Semaphore: producer free..."));
#else
        //! Enable consumer semaphore
        MSG(SEV_1,("AAA-Semaphore: enabling consumer..."));
        sem_post(&stil_consumer_semaphore);

        //! Block on the producer semaphore until consumer has consumed buffer
        //! and enabled producer.
        MSG(SEV_1,("AAA-Semaphore: block on producer..."));
        sem_wait(&stil_producer_semaphore);
        MSG(SEV_1,("AAA-Semaphore: producer free..."));
#endif




        threaded_pattern_bufcount = 0;   // zero buffer count
    }
  }

}

// function to manage end of "Pattern" block for threaded STIL processing
void stilgmr_done_pattern_block() {


/**************************************************************************
 * Commented the following block of code because this was causing
 * the parser thread to segfault because it was blocked waiting for
 * the API thread to ask for more patterns but when we reached the
 * end of the patterns, the main executable exited and all the destructors
 * were called and then this code ended up being executed (only when
 * running in the debugger).  When this code executed it segfaulted
 * because shared data that it was accessing had already been distructed.
 * Now with this change, we will keep trying to fill the buffer area
 * with pattern statements from the next pattern block.  If there are no
 * more pattern blocks then the following function in this file
 * "stilgmr_done_parsing()" will cause this thread to exit using the
 * pthread_exit() system call to close things down properly.
 **************************************************************************
 * //! If we are not flushing through this entire pattern block
 * //!  & this stil file was opened with a buffer area (it's threaded)
 * if (   !p_pattern->getFlush()
 *     && (p_stil->getPatternBufferSize() > 0) ) {
 * #ifdef __GNUC__
 *   //! Enable consumer semaphore
 *   MSG(SEV_I,("End of Pattern Block: %s",C_STR(p_patternblock->getName())));
 *   MSG(SEV_1,("BBB-Semaphore: enabling consumer..."));
 *   sem_post(&stil_consumer_semaphore);
 *
 *   //! Block on the producer semaphore until consumer has remaining pattern data
 *   //! and enabled producer.
 *   MSG(SEV_1,("BBB-Semaphore: block on producer..."));
 *   sem_wait(&stil_producer_semaphore);
 *   MSG(SEV_1,("BBB-Semaphore: producer free..."));
 * #endif
 * }
 * //! Zero the buffer count
 * //threaded_pattern_bufcount = 0;
 *******************************************************************/
  //! Indicate the the parser is no longer blocked on this pattern block
  p_pattern->setParserBlocked(false);

}

// function to manage end of STIL parsing for threaded STIL processing
void stilgmr_done_parsing() {

//#ifdef __xxx__
#ifdef __xlC__
  //! if we opened this stil object as threaded (non-zero buffer size)
  if (p_stil->getPatternBufferSize() > 0) {

    //! Enable consumer semaphore
    MSG(SEV_I,("End of STIL File."));
    MSG(SEV_1,("CCC-Semaphore: enabling consumer..."));
    semop(semaphoreId,&unlockConsumer,1);

    MSG(SEV_1,("Exiting parser thread."));
    //! Exit this thread
    pthread_exit(0);
  }
#else
  //! if we opened this stil object as threaded (non-zero buffer size)
  if (p_stil->getPatternBufferSize() > 0) {

    //! Enable consumer semaphore
    MSG(SEV_I,("End of STIL File."));
    MSG(SEV_1,("CCC-Semaphore: enabling consumer..."));
    sem_post(&stil_consumer_semaphore);

    MSG(SEV_1,("Exiting parser thread."));
    //! Exit this thread
    pthread_exit(0);
  }
#endif

}

void stilgmr_set_stil(STIL * p_stilobj, const string fn) {

  // set the stil object to be used for storing all parsed information
  p_stil = p_stilobj;

  // setup generic block pointer for handling annotations and user keywords
  p_block = p_stil;

  // set the base filename
  filename = fn;

}


void yyerror(char *errmsg) {

  // call "comyacc_perror" to output a parser error using the MSG facility.
  stilcomyacc_perror(errmsg,yylineno,yytext,(STRING)(stilgmr_curr_filename().c_str()));

}

// Return the current filename
string stilgmr_curr_filename() {
  string tmp_filename = stiltok_curr_filename();
  if (tmp_filename == "") return filename; // return the base if none on include stack
  else return tmp_filename; // otherwise return the current included file being parsed
}

