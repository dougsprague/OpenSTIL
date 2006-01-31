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
 *     Revision 1.3  2006/01/31 04:27:04  dsprague
 *     Update support for Hex pattern data
 *
 *     Revision 1.2  2006/01/30 19:25:30  dsprague
 *     Partial fix for Hex pattern data support ... more coming
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include "stilcom.h"               // Common macros, typedefs
#include "stilsignalblock.h"   // STIL SignalBlock Interface
#include "math.h"

#include "stilcomstr.h"

using std::ofstream;

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSignalBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalBlock::STILSignalBlock() :
               STILBlock    (UndefinedEntity),
               m_termination  (UndefinedTermination),
               m_defaultState (UndefinedDefaultState),
               m_base         (UndefinedBase),
               m_alignment    (UndefinedAlignment),
               m_scanin       (-1),
               m_scanout      (-1),
               m_databitcount (0),
               m_numbits      (0),
               m_WFCSTransVec()
{
  TRACEID("STILSignalBlock::STILSignalBlock",SEV_4);

  m_baseWFCS.setValue("");
} // end STILSignalBlock::STILSignalBlock


//--------------------------------------------------------------------------
//!
//!\brief   Construct a STILSignalBlock object given a STILEntity::Type
//!
//!\param   t STILEntity::Type
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalBlock::STILSignalBlock(Type t) :
               STILBlock    (t),
               m_termination  (UndefinedTermination),
               m_defaultState (UndefinedDefaultState),
               m_base         (UndefinedBase),
               m_alignment    (UndefinedAlignment),
               m_scanin       (-1),
               m_scanout      (-1),
               m_databitcount (0),
               m_numbits      (0),
               m_WFCSTransVec()
{
  TRACEID("STILSignalBlock::STILSignalBlock(Type)",SEV_4);

  m_baseWFCS.setValue("");
} // end STILSignalBlock::STILSignalBlock(Type)


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSignalBlock object from another STILSignalBlock
//!
//!\param   st STILSignalBlock object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalBlock::STILSignalBlock(const STILSignalBlock & st) :
               STILBlock    (st),
               m_termination  (st.m_termination),
               m_defaultState (st.m_defaultState),
               m_base         (st.m_base),
               m_baseWFCS     (st.m_baseWFCS),
               m_alignment    (st.m_alignment),
               m_scanin       (st.m_scanin),
               m_scanout      (st.m_scanout),
               m_databitcount (st.m_databitcount),
               m_numbits      (st.m_numbits)
{

  TRACEID("STILSignalBlock::STILSignalBlock",SEV_4);
  WFCSTranslator wt;

  for (LONG i = 0; i < st.m_WFCSTransVec.size(); ++i)  {
    wt.binstr = new char[m_numbits + 1];
    strcpy(wt.binstr,st.m_WFCSTransVec[i].binstr);
    wt.wfc = st.m_WFCSTransVec[i].wfc;
    m_WFCSTransVec.push_back(wt);
  }

} // end STILSignalBlock::STILSignalBlock


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSignalBlock object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSignalBlock::~STILSignalBlock() {

  TRACEID("STILSignalBlock::~STILSignalBlock",SEV_4);

  LONG i;

  //! Delete all of the binary representations for WFCS
  for (i = 0; i < m_WFCSTransVec.size(); ++i)  {
    delete[] m_WFCSTransVec[i].binstr;
  }

} // end STILSignalBlock::~STILSignalBlock


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   st Source object to assign this object from
//!
//!\return  (STILSignalBlock&)
//!
//--------------------------------------------------------------------------
STILSignalBlock &  STILSignalBlock::operator=(const STILSignalBlock & st) {

  TRACEID("STILSignalBlock::operator=",SEV_4);

  //! Copy the base class
  STILBlock::operator=(st);

  //! Copy data members
  m_termination  = st.m_termination;
  m_defaultState = st.m_defaultState;
  m_base         = st.m_base;
  m_baseWFCS     = st.m_baseWFCS;
  m_alignment    = st.m_alignment;
  m_scanin       = st.m_scanin;
  m_scanout      = st.m_scanout;
  m_databitcount = st.m_databitcount;
  m_numbits      = st.m_numbits;

  WFCSTranslator wt;
  //! Renew space for translation sstring and copy struct data members
  for (LONG i = 0; i < st.m_WFCSTransVec.size(); ++i)  {
    wt.binstr = new char[m_numbits + 1];
    strcpy(wt.binstr,st.m_WFCSTransVec[i].binstr);
    wt.wfc = st.m_WFCSTransVec[i].wfc;
    m_WFCSTransVec.push_back(wt);
  }

  return *this;

} // end STILSignalBlock::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSignalBlock object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalBlock::init() {

  TRACEID("STILSignalBlock::init()",SEV_4);

  //! Initialize the base class
  STILBlock::init(m_type);

  //! Initialize members
  m_termination  = UndefinedTermination;
  m_defaultState = UndefinedDefaultState;
  m_base         = UndefinedBase;
  m_baseWFCS.setValue("");
  m_alignment    = UndefinedAlignment;
  m_scanin       = -1;
  m_scanout      = -1;
  m_databitcount = 0;
  m_numbits      = 0;

  m_WFCSTransVec.clear();

} // end STILSignalBlock::init


//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSignalBlock object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSignalBlock::write(FILE * p_fout) {

  TRACEID("STILSignalBlock::write()",SEV_4);

  Iterator            entity_iter;
  entity_iter = iterator();  // get an entity iterator for this block

  BOOLEAN printed_first_entry(FALSE);

  //! Write common Signal/SignalGroup block data
  while (entity_iter.isValid()) {
    if (!printed_first_entry) {
      fprintf(p_fout," {\n");
      printed_first_entry = TRUE;
    }
    if ((*entity_iter).isSimple()) { (*entity_iter).write(p_fout,4); }
    else {
      MSG(SEV_S,("Invalid entry (%d) for this block type",(*entity_iter).getType()));
    } // end else

    entity_iter++;   // iterate to next entry

  } // end while loop over all entities

  if (printed_first_entry) { fprintf(p_fout,"  }\n"); }
  else                     { fprintf(p_fout,";\n"); }

} // end STILSignalBlock::write


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Termination enumeration to a sstring equivilant
//!
//!\param   t Termination enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalBlock::convertTermination(STILTermination t) {

  TRACEID("STILSignalBlock::convertTermination()",SEV_4);

  static sstring s("??");

  switch (t) {
    case TerminateHigh     :  s = "TerminateHigh";      break;
    case TerminateLow      :  s = "TerminateLow";       break;
    case TerminateOff      :  s = "TerminateOff";       break;
    case TerminateUnknown  :  s = "TerminateUnknown";   break;
  }
  return s;


} // end STILSignalBlock::convertTermination


//--------------------------------------------------------------------------
//!
//!\brief   Convert a DefaultState enumeration to a sstring equivilant
//!
//!\param   df DefaultState enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalBlock::convertDefaultState(STILDefaultState ds) {

  TRACEID("STILSignalBlock::convertDefaultState()",SEV_4);

  static sstring s("??");

  switch (ds) {
    case ForceUp   :  s = "ForceUp";       break;
    case ForceDown :  s = "ForceDown";      break;
    case ForceOff  :  s = "ForceOff";      break;
  }
  return s;


} // end STILSignalBlock::convertDefaultState


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Base enumeration to a sstring equivilant
//!
//!\param   b Base enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalBlock::convertBase(STILBase b) {

  TRACEID("STILSignalBlock::convertBase()",SEV_4);

  static sstring s("??");

  switch (b) {
    case Hex    :  s = "Hex";    break;
    case Dec    :  s = "Dec";    break;
    case UndefinedBase : s = "UndefinedBase";    break;
  }
  return s;


} // end STILSignalBlock::convertBase


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Alignment enumeration to a sstring equivilant
//!
//!\param   u Alignment enumeration
//!
//!\return  (const sstring &)
//!
//--------------------------------------------------------------------------
const sstring &  STILSignalBlock::convertAlignment(STILAlignment u) {

  TRACEID("STILSignalBlock::convertAlignment()",SEV_4);

  static sstring s("??");

  switch (u) {
    case MSB    :  s = "MSB";       break;
    case LSB    :  s = "LSB";       break;
  }
  return s;


} // end STILSignalBlock::convertAlignment

//--------------------------------------------------------------------------
//!
//!\brief   Set the SignalBlock base (WFCS, Hex, or Dec) and calculate the
//!         number of bits used to represent the WFCs, and come up with a
//!         list of possible Decimal-based WFC's.
//!
//!\param   b    base
//!\param   wfcs WFCSobject
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILSignalBlock::setBase(STILBase b, const STILWFCS & wfcs) {

  TRACEID("STILSignalBlock::setBase",SEV_4);

  LONG num;
  int i;
  //STR hexSTR = "";
  LONG idx;
  WFCSTranslator trans;
  char * binstr;

  sstring wfcs_copy = wfcs.getValue();
  LONG len = wfcs_copy.size();

  m_base     = b;
  m_baseWFCS = wfcs;
  if (m_base != UndefinedBase)
    addEntity(Base,"Base",convertBase(b) + " " + wfcs_copy );
  else return; //if undefined base, we can return

  //! Calculate the number of bits for the wfc representation
  for (i = 1; len > pow(2.0,i); ++i) {}

  if (i > 9) MSG(SEV_T,("Too many bits, buddy")); // shouldnt ever need more than 9 bits (2^9 WFCs)
  m_numbits = i;
  binstr = new char[m_numbits+1];
  binstr[m_numbits] = '\0';

  for (i = 0; i < pow(2.0,m_numbits); ++i)  {
    num = i;
    idx = m_numbits-1;
    while (num > 0)  {
      if ( num % 2 )  {
        binstr[idx] = '1';
      }
      else {
        binstr[idx] = '0';
      }
      --idx;
      num = num / 2;
    }
    while (idx >= 0)  {
      binstr[idx--] = '0';
    }

    if (i < wfcs_copy.size())  trans.wfc = wfcs_copy[i];
    else                  trans.wfc = '?';  //undefined
    trans.binstr = new char[m_numbits+1];
    strcpy(trans.binstr, binstr );

    m_WFCSTransVec.push_back(trans);
  }

//print_vectortrans();

  delete[] binstr;
}


//--------------------------------------------------------------------------
//!
//!\brief   Convert a Hex/Dec based WFC into a binary
//!
//!\param    wfc The WFC to convert from
//!
//!\return  (const sstring) - the resultant binary
//!
//--------------------------------------------------------------------------
const sstring STILSignalBlock::WFC2Bin(const char wfc) const  {

  TRACEID("STILSignalBlock::WFC2Bin",SEV_4);

  sstring hex_expand;

  switch (wfc)  {
    case '0'  :  hex_expand = "0000";
                 break;
    case '1'  :  hex_expand = "0001";
                 break;
    case '2'  :  hex_expand = "0010";
                 break;
    case '3'  :  hex_expand = "0011";
                 break;
    case '4'  :  hex_expand = "0100";
                 break;
    case '5'  :  hex_expand = "0101";
                 break;
    case '6'  :  hex_expand = "0110";
                 break;
    case '7'  :  hex_expand = "0111";
                 break;
    case '8'  :  hex_expand = "1000";
                 break;
    case '9'  :  hex_expand = "1001";
                 break;
    case 'A'  :  hex_expand = "1010";
                 break;
    case 'B'  :  hex_expand = "1011";
                 break;
    case 'C'  :  hex_expand = "1100";
                 break;
    case 'D'  :  hex_expand = "1101";
                 break;
    case 'E'  :  hex_expand = "1110";
                 break;
    case 'F'  :  hex_expand = "1111";
                 break;
    default   :  MSG(SEV_E,("Found invalid character '%c': returning '?'", wfc));
                 break;
  }   // end switch

  return hex_expand;

}

/****************************************************************************
 *  Following code commented as we no longer convert back to integer values.
 *  We now keep any binary strings around and tack them on the front of the
 *  current WFCS string
 ****************************************************************************
//--------------------------------------------------------------------------
//!
//!\brief   Convert binary sstring into a Hex/Dec based WFC
//!
//!\param   bs sstring - the binary sstring to convert from
//!
//!\return  (const sstring)
//!
//--------------------------------------------------------------------------
const sstring STILSignalBlock::Bin2WFC(const sstring bs) const  {

  TRACEID("STILSignalBlock::Bin2WFC",SEV_4);

  LONG i = bs.size()-1;
  int  power = 0;
  LONG curr_val = 0;
  sstring  binSTR;
  sstring binstr = "";

  if (bs.size())  {
    while (i >= 0)  {
      if (bs[i] == '1')  {
        curr_val += (LONG)pow(2.0, power);
      }
      power++;
      i--;
    }

    binSTR += curr_val;
    //binSTR = binSTR.d2x();
    char buff[1024];
    sprintf(buff, "%x", atoi(binSTR.c_str()));

    //! Need to retain leading 0's (as bit/placeholders)
    i = 0;
    while ( (i < (bs.length()-1) ) && (bs[i] == '0') )  {
      binstr += "0";
      i++;
    }

    binstr += binSTR;
  }

  return binstr;
}
***************************** above function obsolete **********************/

//--------------------------------------------------------------------------
//!
//!\brief   If the base is DEC or HEX, pass in a sstring and return the
//!             WFC that it translates into
//!
//!\param   tstr The string to evaluate (** I/O parameter). Will be modified/
//!
//!\return  (char) - the resultant WFC
//!
//--------------------------------------------------------------------------
char STILSignalBlock::evalTrans(sstring& tstr, LONG linenum) const {

  TRACEID("STILSignalBlock::evalTrans",SEV_4);

  sstring cmp_str = "";
  sstring rem_str = "";
  sstring hex_expand = "";
  sstring temp_str;
  char c;
  LONG idx, i;
  BOOLEAN found;
  LONG  esc_idx;
  LONG  rbracket_idx;

  //! Ensure that the incoming sstring has at least one character
  if (tstr.length() == 0) {
    MSG(SEV_S,("Empty WFC sstring encountered."));
    return '!';
  }

  //the '\' character is not preserved from the parser, so this wont work:
  while ( (esc_idx = tstr.find('\\')) != -1)  {
    MSG(SEV_I,("STUBBED: Escape characters ( \\ ) stripped (line %d)",linenum));
    temp_str = tstr.substr(0,esc_idx);
    tstr = temp_str + tstr.substr(esc_idx+2);
  }

  //! If base is UndefinedBase (WFC), then just return the current character
  if (m_base == UndefinedBase) {
    c = tstr[0];
    //! Remove the WFC
    tstr = tstr.substr(1);
    return c;
  }    // end base wfc


  else if ( (m_base == Dec) || (m_base == Hex) ) {
    idx = 0;
    //! Expand the WFCs until we have enough bits to evaluate the
    while (hex_expand.size() < m_numbits)  {
      //! If there is some left over bits from a previous eval, grab them
      if (tstr[0] == '[') {
        if ( (rbracket_idx = tstr.find(']')) != -1) {
          hex_expand = tstr.substr(1,rbracket_idx-1);
          tstr = tstr.substr(rbracket_idx+1);
        }
        else {
          MSG(SEV_T,("Unexpected mismatched closing right bracket ']'"));
        }
      }
      else {
        c = tstr[idx];
        //! Make sure that a hex char is not used for a decimal based signal
        if ( (!isdigit(c)) && (m_base == Dec) )  {
          MSG(SEV_E,("Evaluation of Decimal based Signal/SignalGroup '%s' does not\n"  
                 "     allow WFC '%c' to be evaluated.", getName().c_str(), c ));
        }

        hex_expand += WFC2Bin(c);
        ++idx;
      }
    }

    //! The sstring to translate is m_numbits long
    cmp_str = hex_expand.substr(0, m_numbits);
    //! The remaining sstring is the rest of the sstring (after m_numbits)
    rem_str = hex_expand.substr(m_numbits);

    //! Go through all of the translations
    for (i = 0; i < m_WFCSTransVec.size(); ++i)  {
      //! If a match is found:
      if (m_WFCSTransVec[i].binstr == cmp_str)  {
        //! Remove the WFCs that were evaluated, & tack remaining bits onto
        //! front of the rest of the WFCS
        //! NOTE: Wrap the binary string with brackets "[<bin-string>]" so
        //! to easily bring them back in as straight binary on next call.
        if (rem_str.size()) { temp_str = "[" + rem_str + "]"; }
        else                { temp_str = "";                  }
        tstr = temp_str + tstr.substr(idx);

        //! Return the translation
        return m_WFCSTransVec[i].wfc;
      }
    }
  }    // end base dec/hex

  //! To make AIX happy: (check to make sure that a character has been returned)
  MSG(SEV_W,("No WFC translation was possible. Returning '?'"));
  return ('?');

}

//--------------------------------------------------------------------------
//!
//!\brief   Print the array of WFCS and the binary sstring that they
//!             translate to.
//!                  (For debugging use)
//!
//--------------------------------------------------------------------------
void STILSignalBlock::print_vectortrans() const {

  TRACEID("STILSignalBlock::print_vectortrans",SEV_4);

  for (LONG i = 0; i < m_WFCSTransVec.size(); ++i)  {
    MSG(SEV_I,("WFC[%c]-->binstr[%s] ",m_WFCSTransVec[i].wfc, m_WFCSTransVec[i].binstr ));
  }

}

//--------------------------------------------------------------------------
//!
//!\brief   Print the array of WFCS and the binary sstring that they
//!             translate to.
//!                  (For debugging use)
//!
//--------------------------------------------------------------------
void STILSignalBlock::print_vectortrans(ofstream& ttofs) const {

  TRACEID("STILSignalBlock::print_vectortrans",SEV_4);

  for (LONG i = 0; i < m_WFCSTransVec.size(); ++i)  {
    ttofs << "     WFC["<<m_WFCSTransVec[i].wfc<<"]-->binstr["<< m_WFCSTransVec[i].binstr<<"]\n";
  }

}
