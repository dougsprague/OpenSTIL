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
 *     Revision 1.1  2006/01/10 18:53:39  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilcom.h"           // Common header file
#include "stilentity.h"    // Interface to STILEntity class

#include "stilcomstr.h"


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILEntity object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity::STILEntity() :
               m_name(""),
               m_value(""),
               m_type(UndefinedEntity),
               m_label(""),
               m_filename(""),
               m_linenumber(0),
               m_semanticErrors(FALSE)
             {

  TRACEID("STILEntity::STILEntity",SEV_4);

} // end STILEntity::STILEntity


//--------------------------------------------------------------------------
//!
//!\brief   Construct given a Type.
//!
//!\param   t Type of entity
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity::STILEntity(Type t) :
               m_name(""),
               m_value(""),
               m_type(t),
               m_label(""),
               m_filename(""),
               m_linenumber(0),
               m_semanticErrors(FALSE)
             {

  TRACEID("STILEntity::STILEntity(Type)",SEV_4);

} // end STILEntity::STILEntity(Type)


//--------------------------------------------------------------------------
//!
//!\brief   Copy Constructor for a STILEntity object.
//!
//!\param   e Source object to copy into this target object
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity::STILEntity(const STILEntity &e) :
               m_name(e.m_name),
               m_value(e.m_value),
               m_type(e.m_type),
               m_label(e.m_label),
               m_filename(e.m_filename),
               m_linenumber(e.m_linenumber),
               m_semanticErrors(e.m_semanticErrors)
             {

  TRACEID("STILEntity::STILEntity(const STILEntity &)",SEV_4);

} // end STILEntity::STILEntity


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILEntity object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity::~STILEntity() {

  TRACEID("STILEntity::~STILEntity",SEV_4);

} // end STILEntity::~STILEntity


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator for a STILEntity object.
//!
//!\param   e  Source object to assign into this target object
//!
//!\return  (STILEntity&)
//!
//--------------------------------------------------------------------------
STILEntity &  STILEntity::operator=(const STILEntity &e) {

  TRACEID("STILEntity::operator=(const STILEntity &)",SEV_4);

  m_name            = e.m_name;
  m_value           = e.m_value;
  m_type            = e.m_type;
  m_label           = e.m_label;
  m_filename        = e.m_filename;
  m_linenumber      = e.m_linenumber;
  m_semanticErrors  = e.m_semanticErrors;

  return *this;

} // end STILEntity::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Equality operator
//!
//!\param   e  Right hand side of == operator
//!
//!\return  (bool)
//!
//--------------------------------------------------------------------------
bool STILEntity::operator==(const STILEntity &e) const {

  TRACEID("STILEntity::operator==(const STILEntity &)",SEV_4);

  return (   (m_name       == e.m_name)
          && (m_value      == e.m_value)
          && (m_type       == e.m_type)
          && (m_label      == e.m_label)
          && (m_filename   == e.m_filename)
          && (m_linenumber == e.m_linenumber)
         );
  // dont compare "referenced" or "semantic errors" attributes

} // end STILEntity::operator==


//--------------------------------------------------------------------------
//!
//!\brief   Less Than operator
//!
//!\param   e Right hand side of < operator
//!
//!\return  (bool)
//!
//--------------------------------------------------------------------------
bool STILEntity::operator<(const STILEntity &e) const {

  TRACEID("STILEntity::operator<(const STILEntity &)",SEV_4);

  return m_name < e.m_name;

} // end STILEntity::operator<


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILEntity object
//!
//!\param   t STILType
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILEntity::init(Type t) {

  TRACEID("STILEntity::init()",SEV_4);

  m_name            = "";
  m_value           = "";
  m_type            = t;
  m_label           = "";
  m_filename        = "";
  m_linenumber      = 0;
  m_semanticErrors  = FALSE;


} // end STILEntity::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILEntity object to a FILE
//!
//!\param   p_fout File to write out to
//!\param   indentation To use when writing the block
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILEntity::write(FILE * p_fout, LONG indentation) const {

  TRACEID("STILEntity::write()",SEV_4);

  static char whitespace[] = "";
  fprintf(p_fout,"%*s",indentation,whitespace);
  if (getLabel().size())  {
    fprintf(p_fout,"%s: ", m_label.c_str() );
  }

  //! Determine the entity type and process accordingly
  switch (m_type) {
    //case Ann:
    //  fprintf(p_fout,"%*sAnn %s\n",indentation,whitespace,m_value.c_str());
    //  break;
    //case ResourceTag:
    //  fprintf(p_fout,"%*s%s ",indentation,whitespace,m_value.c_str());
    //  break;
    //case UserStatement:
    //  fprintf(p_fout,"%*s%s %s;",indentation,whitespace,m_name.c_str(),
    //                               m_value.c_str());
    //  break;
    case ScanOut:
    case ScanIn:
      if (atoi(m_value.c_str()) > 0) {
        fprintf(p_fout,"%s %s;\n",m_name.c_str(), m_value.c_str());
      }
      else {
        fprintf(p_fout,"%s;\n",m_name.c_str());
      }
      break;

    default:
      fprintf(p_fout,"%s %s;\n", m_name.c_str(), m_value.c_str());
      break;

  } // end switch

  // uncomment following line when trying to debug output of STIL
  //fflush(p_fout);

} // end STILEntity::write

//--------------------------------------------------------------------------
//!
//!\brief   Convert the 'type' enumerated value to a
//!
//!\param
//!
//!\return  (const sstring) The type as a
//!
//----------------------------------------------------------------------
const sstring STILEntity::getTypeAsString() const {

  TRACEID("STILEntity::getTypeAsString()",SEV_4);

  sstring retval("??????");

  switch (m_type)  {
    case UndefinedEntity            : retval = "UndefinedEntity"; break;
    case __SIMPLE__STIL__ENTITIES   : retval = "__SIMPLE__STIL__ENTITIES"; break;
    case Alignment                  : retval = "Alignment"; break;
    case Ann                        : retval = "Ann"; break;
    case Base                       : retval = "Base"; break;
    case BreakPoint                 : retval = "BreakPoint"; break;
    case CategoryRef                : retval = "CategoryRef"; break;
    case DataBitCount               : retval = "DataBitCount"; break;
    case Date                       : retval = "Date"; break;
    case DefaultState               : retval = "DefaultState"; break;
    case ScanIn                     : retval = "ScanIn"; break;
    case ScanOut                    : retval = "ScanOut"; break;
    case Source                     : retval = "Source"; break;
    case Start                      : retval = "Start"; break;
    case Goto                       : retval = "Goto"; break;
    case X                          : retval = "X"; break;
    case Stop                       : retval = "Stop"; break;
    case IddqTestPoint              : retval = "IddqTestPoint"; break;
    case Title                      : retval = "Title"; break;
    case Termination                : retval = "Termination"; break;
    case UserKeywords               : retval = "UserKeywords"; break;
    case UserStatement              : retval = "UserStatement"; break;
    case UserBlock                  : retval = "UserBlock"; break;
    case MacroDefsRef               : retval = "MacroDefsRef"; break;
    case PatternBurstRef            : retval = "PatternBurstRef"; break;
    case ProceduresRef              : retval = "ProceduresRef"; break;
    case ScanStructuresRef          : retval = "ScanStructuresRef"; break;
    case SelectorRef                : retval = "SelectorRef"; break;
    case SignalGroupsRef            : retval = "SignalGroupsRef"; break;
    case TimingRef                  : retval = "TimingRef"; break;
    case WaveformTableRef           : retval = "WaveformTableRef"; break;
    case ScanChain                  : retval = "ScanChain"; break;

    case TimeUnit                   : retval = "TimeUnit"; break;
    case ResourceTag                : retval = "ResourceTag"; break;

         // Complex entities
    case __COMPLEX__STIL__ENTITIES  : retval = "__COMPLEX__STIL__ENTITIES"; break;

    case Main                       : retval = "Main"; break;

    case Terminations               : retval = "Terminations"; break;
    case Breakpoint                 : retval = "Breakpoint"; break;
    case Call                       : retval = "Call"; break;
    case Category                   : retval = "Category"; break;
    case Condition                  : retval = "Condition"; break;
    case Fixed                      : retval = "Fixed"; break;
    case Header                     : retval = "Header"; break;
    case History                    : retval = "History"; break;
    case Infinite                   : retval = "Infinite"; break;
    case Loop                       : retval = "Loop"; break;
    case Macro                      : retval = "Macro"; break;
    case MacroDefs                  : retval = "MacroDefs"; break;
    case MacroDef                   : retval = "MacroDef"; break;
    case MatchLoop                  : retval = "MatchLoop"; break;
    case PatList                    : retval = "PatList"; break;
    case Pattern                    : retval = "Pattern"; break;
    case PatternBurst               : retval = "PatternBurst"; break;
    case PatternExec                : retval = "PatternExec"; break;
    case Pattern_or_PatternBurst    : retval = "Pattern_or_PatternBurst"; break;
    case Procedures                 : retval = "Procedures"; break;
    case Procedure                  : retval = "Procedure"; break;
    case Selector                   : retval = "Selector"; break;
    case Shift                      : retval = "Shift"; break;
    case Signals                    : retval = "Signals"; break;
    case Signal                     : retval = "Signal"; break;
    case SignalGroups               : retval = "SignalGroups"; break;
    case SignalGroup                : retval = "SignalGroup"; break;
    case ScanStructures             : retval = "ScanStructures"; break;
    case Timing                     : retval = "Timing"; break;
    case Variable                   : retval = "Variable"; break;
    case Vector                     : retval = "Vector"; break;
    case VectorItem                 : retval = "VectorItem"; break;
    case Spec                       : retval = "Spec"; break;

    case WaveformTable              : retval = "WaveformTable"; break;
    case SubWaveforms               : retval = "SubWaveforms"; break;
    case SubWaveform                : retval = "SubWaveform"; break;
    case WaveformEvent              : retval = "WaveformEvent"; break;
    case TimingWaveformRef          : retval = "TimingWaveformRef"; break;
    case Waveforms                  : retval = "Waveforms"; break;
    case Waveform                   : retval = "Waveform"; break;
    case WaveformItem               : retval = "WaveformItem"; break;
    case WFCS                       : retval = "WFCS"; break;
    case WFCSItem                  : retval = "WFCSItem"; break;

    case __END__STIL__ENTITIES      : retval = "__END__STIL__ENTITIES"; break;
  }
  return retval;
}

