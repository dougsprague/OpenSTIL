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
 *     Revision 1.1  2006/01/10 18:53:41  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/


#include "stilwaveformevent.h"

#include "stilcomstr.h"


//-----------------------------------------------------------------------------
//!
//!\brief  Default constructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveformEvent::STILWaveformEvent()
:          STILEntity(WaveformEvent),
           m_timeExpr(),
           m_eventNum(UNDEFD_VAL),
           m_repeat(UNDEFD_VAL),
           m_SWFNum(UNDEFD_VAL),
           m_SWFLabel(""),
           m_eventList()
{
  TRACEID("STILWaveformEvent::STILWaveformEvent(default)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Construct a STILWaveformEvent object from another WaveformEvent
//!
//!\param  wfe Source obj to construct from
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveformEvent::STILWaveformEvent(const STILWaveformEvent & wfe)
:          STILEntity(wfe),
           m_timeExpr(wfe.m_timeExpr),
           m_eventNum(wfe.m_eventNum),
           m_repeat(wfe.m_repeat),
           m_SWFNum(wfe.m_SWFNum),
           m_SWFLabel(wfe.m_SWFLabel),
           m_eventList(wfe.m_eventList)
{
  TRACEID("STILWaveformEvent::STILWaveformEvent(copy ctor)",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Destructor
//!
//!\param
//!
//!\return
//!
//-----------------------------------------------------------------------------
STILWaveformEvent::~STILWaveformEvent()
{
  TRACEID("STILWaveformEvent::~STILWaveformEvent",SEV_4);
}

//-----------------------------------------------------------------------------
//!
//!\brief  Equals operator
//!
//!\param  wfe (STILWaveformEvent)
//!
//!\return  (STILWaveformEvent &)
//!
//-----------------------------------------------------------------------------
STILWaveformEvent & STILWaveformEvent::operator=(const STILWaveformEvent& wfe)
{
  TRACEID("STILWaveformEvent::~STILWaveformEvent",SEV_4);

  //! Copy the base class
  STILEntity::operator=(wfe);

  //! Copy the members
  m_timeExpr        = wfe.m_timeExpr,
  m_eventNum = wfe.m_eventNum;
  m_repeat    = wfe.m_repeat;
  m_SWFNum   = wfe.m_SWFNum;
  m_SWFLabel = wfe.m_SWFLabel;
  m_eventList = wfe.m_eventList;

  return *this;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Initialize the object
//!
//!\param
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::init(void) {

  TRACEID("STILWaveformEvent::~STILWaveformEvent",SEV_4);

  STILEntity::init(m_type); //! Init base class

  //! Clear the label
  setLabel("");

  //! Init the members
  m_timeExpr.init();
  m_eventList.init();
  m_eventNum = UNDEFD_VAL;
  m_repeat    = UNDEFD_VAL;
  m_SWFNum   = UNDEFD_VAL;
  m_SWFLabel = "";

}

//-----------------------------------------------------------------------------
//!
//!\brief  Set  SUB_WF_LABEL
//!
//!\param  lab   The name of the label
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::setSubWaveformLabel(const sstring lab) {

  TRACEID("STILWaveformEvent::setSubwaveformLabel",SEV_4);

  //! Check for an event list or m_eventNum- if one exists, we cannot add a label
  //! (this would be grammatically incorrect)
  if ( ( (m_eventList.getCount()) || (m_eventNum != UNDEFD_VAL) ) &&
      (lab.size() ) ) {
    MSG(SEV_E,("Cannot add SubWaveformLabel %s to WaveformEvent %s - An event list or event number already exists- 'set' ignored.",
                 lab.c_str(),  getLabel().c_str() ));
  }
  //! If no event list exists we can add a label
  else
    m_SWFLabel = lab;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Set the number on the subwaveform label
//!
//!\param  n   The number to set
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::setSubWaveformNum(const LONG n) {

  TRACEID("STILWaveformEvent::setSubwaveformNum",SEV_4);

  //! Check for an event list or m_eventNum- if one exists, we cannot add a num
  //! (this would be grammatically incorrect)
  if ( ( (m_eventList.getCount()) || (m_eventNum != UNDEFD_VAL) ) &&
     (n > UNDEFD_VAL) ) {
    MSG(SEV_E,("Cannot add SubWaveformNum %d to WaveformEvent %s - An event list or event number already exists- 'set' ignored.",
                 n,  getLabel().c_str() ));
  }
  //! If no event list exists we can add a label
  else
    m_SWFNum = n;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Set the repeat count (\r)
//!
//!\param  rep   The repeat count to set
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::setSubWaveformRepeat(const LONG rep) {

  TRACEID("STILWaveformEvent::setSubwaveformRepeat",SEV_4);

  //! Check for an event list or m_eventNum- if one exists, we cannot add a repeat
  //! (this would be grammatically incorrect)
  if ( ( (m_eventList.getCount()) || (m_eventNum != UNDEFD_VAL) ) &&
    (rep > UNDEFD_VAL) ) {
    MSG(SEV_E,("Cannot add SubWaveformRepeat %d to WaveformEvent %s - An event list or event number already exists- 'set' ignored.",
                 rep,  getLabel().c_str() ));
  }
  //! If no event list exists we can add a label
  else
    m_repeat = rep;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Set the number on the event list
//!
//!\param  n   The number to set
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::setEventNum(const LONG n) {

  TRACEID("STILWaveformEvent::setEventNum",SEV_4);

  //! SWF = SubWaveform
  //! Check for a SWFlabel, SWFNumber or repeat count- if one exists, we cannot
  //! add an event num (this would be grammatically incorrect)
  if ( (m_SWFLabel.size()) || (m_SWFNum != UNDEFD_VAL) || (m_repeat != UNDEFD_VAL) ) {
    MSG(SEV_E,("Cannot set EventNum %d for WaveformEvent %s - A subwaveform label, number or repeat count already exists- 'set' ignored.",
                 n,  getLabel().c_str() ));
  }
  //! If no event list exists we can add a label
  else
    m_eventNum = n;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Set the event list
//!
//!\param  el    The EventList to set
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::setEventList(const STILEventList & el) {

  TRACEID("STILWaveformEvent::setEventList",SEV_4);

  //! SWF = SubWaveform
  //! Check for a SWFlabel, SWFNumber or repeat count- if one exists, we cannot
  //! add an event num (this would be grammatically incorrect)
  if ( ( (m_SWFLabel.size()) || (m_SWFNum != UNDEFD_VAL) || (m_repeat != UNDEFD_VAL) ) &&
     (el.getCount()) ) {
    MSG(SEV_E,("Cannot set EventList for WaveformEvent %s - A subwaveform label, number or repeat count already exists- 'set' ignored.",
                 getLabel().c_str() ));
  }
  //! If no event list exists we can add a label
  else
    m_eventList = el;
}

//-----------------------------------------------------------------------------
//!
//!\brief  Write out the object to filestream
//!
//!\param   pOutFile       FILE * of output file
//!
//!\return  (void)
//!
//-----------------------------------------------------------------------------
void STILWaveformEvent::write(FILE* pOutFile, LONG indentation) const
{

  TRACEID("STILWaveformEvent::write",SEV_4);

  LONG i, event_count(m_eventList.getCount());
  STILEvent event;

  //! Print the label
  if (getLabel().size()) fprintf(pOutFile,"%*s%s:",indentation," ",getLabel().c_str() );
  else fprintf(pOutFile,"%*s", indentation, " ");

  //! Print the TimeExpr if one exists
  // If length of TimeExpr == 2 then it does not exist (getText() returns '')
  if (m_timeExpr.getText().size() > 2)  {
    fprintf(pOutFile,"%s ",m_timeExpr.getText().c_str() );
  }

  //! Output the repeat count
  if (m_repeat != UNDEFD_VAL) fprintf (pOutFile," \\r%d ", m_repeat);

  //! If there is a sub waveform label, output the label and corresponding info
  if (m_SWFLabel.size() ) {
    fprintf (pOutFile, " %s", m_SWFLabel.c_str() );
    if (m_SWFNum == POUND_SIGN) fprintf(pOutFile,"[#]");
    else if (m_SWFNum != UNDEFD_VAL) fprintf(pOutFile,"[%d]",m_SWFNum);
  }

  //! If no sub waveform label, output the event list
  else {
    //! For all events in the event list,
    for (i = 0; i < event_count; ++i)  {
      //! Print event seperator "/"
      if (i > 0) fprintf(pOutFile,"/");
      //! Print the event
      event = m_eventList[i];
      switch(event)  {
        case ForceDown               :        // Same as "D"
          fprintf(pOutFile,"D");
          break;
        case ForceUp                 :        // Same as "U"
          fprintf(pOutFile,"U");
          break;
        case ForceOff                :        // Same as "Z"
          fprintf(pOutFile,"Z");
          break;
        case ForcePrior              :        // Same as "P"
          fprintf(pOutFile,"P");
          break;
        case CompareLow              :        // Same as "L"
          fprintf(pOutFile,"L");
          break;
        case CompareHigh             :        // Same as "H"
          fprintf(pOutFile,"H");
          break;
        case CompareUnknown          :        // Same as "X" or "x"
          fprintf(pOutFile,"X");
          break;
        case CompareOff              :        // Same as "T"
          fprintf(pOutFile,"T");
          break;
        case CompareValid            :        // Same as "V"
          fprintf(pOutFile,"V");
          break;
        case CompareLowWindow        :        // Same as "l"
          fprintf(pOutFile,"l");
          break;
        case CompareHighWindow       :        // Same as "h"
          fprintf(pOutFile,"h");
          break;
        case CompareOffWindow        :        // Same as "t"
          fprintf(pOutFile,"t");
          break;
        case CompareValidWindow      :        // Same as "v"
          fprintf(pOutFile,"v");
          break;
        case ExpectLow               :        // Same as "R"
          fprintf(pOutFile,"R");
          break;
        case ExpectHigh              :        // Same as "G"
          fprintf(pOutFile,"G");
          break;
        case ExpectOff               :        // Same as "Q"
          fprintf(pOutFile,"Q");
          break;
        case Marker                  :        // Same as "M"
          fprintf(pOutFile,"M");
          break;
        case ForceUnknown            :        // Same as "N"
          fprintf(pOutFile,"N");
          break;
        case LogicLow                :        // Same as "A"
          fprintf(pOutFile,"A");
          break;
        case LogicHigh               :        // Same as "B"
          fprintf(pOutFile,"B");
          break;
        case LogicZ                  :        // Same as "F"
          fprintf(pOutFile,"F");
          break;

        //! Undefined cases output error
        case UndefinedEvent          :        // Undefined STILEvent type
          break;
        case Unknown                 :        // Same as "?"
        default                      :
          MSG(SEV_E,("Undefined STILEvent type %d",event));
                    break;
      } //end switch
    } //end for
    //! If there is an event number for the event list write it
    if (m_eventNum != UNDEFD_VAL) fprintf(pOutFile, "[%d]",m_eventNum);
  } // end else

  fprintf(pOutFile,";");

}
