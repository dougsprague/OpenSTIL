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
 *     Revision 1.2  2006/01/27 16:58:32  joel1234567
 *     Fixed some STIL grammar errors.
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:40  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/


#include "stilnumber.h"
#include "stilcomstr.h"


//----------------------------------------------------------------------------
//!
//!\brief    Default Constructor
//!
//!\param
//!
//!\return
//!
//----------------------------------------------------------------------------
STILNumber::STILNumber(void)
:                 m_value(0),
                  m_unit(""),
                  m_modifier(0),
                  m_text("")
{

  TRACEID("STILNumber::STILNumber ",SEV_5);


} // end STILNumber::STILNumber

//----------------------------------------------------------------------------
//!
//!\brief    Constructor with character string
//!
//!\param    defs char* defs
//!
//!\return
//!
//----------------------------------------------------------------------------
STILNumber::STILNumber (const char* defs)
:                 m_value(0),
                  m_unit(""),
                  m_modifier(0),
                  m_text("")
{
  TRACEID("STILNumber::STILNumber ",SEV_5);

  *this = defs;

}
//----------------------------------------------------------------------------
//!
//!\brief    Constructor with a sstring object
//!
//!\param    defs sstring &
//!
//!\return
//!
//----------------------------------------------------------------------------
STILNumber::STILNumber (const sstring &defs)
:                 m_value(0),
                  m_unit(""),
                  m_modifier(0),
                  m_text("")
{

  TRACEID("STILNumber::STILNumber ",SEV_5);

  *this = defs;

}
//----------------------------------------------------------------------------
//!
//!\brief    Copy Constructor
//!
//!\param    STILNumber &
//!
//!\return
//!
//----------------------------------------------------------------------------
STILNumber::STILNumber (const STILNumber & source)
:                 m_value(source.m_value),
                  m_unit(source.m_unit),
                  m_modifier(source.m_modifier),
                  m_text(source.m_text)
{

  TRACEID("STILNumber::STILNumber",SEV_5);

}

//----------------------------------------------------------------------------
//!
//!\brief    Equality operator
//!
//!\param    arg (STILNumber&)
//!
//!\return   (BOOLEAN) - TRUE if ==, FALSE if !=
//!
//----------------------------------------------------------------------------
BOOLEAN STILNumber::operator==(const STILNumber & arg) const {

  TRACEID("STILNumber::operator==",SEV_5);

  return (m_value == arg.m_value);

} // end STILNumber ::operator==

//----------------------------------------------------------------------------
//!
//!\brief    Overload the assignment operator with another STILNumber
//!
//!\param    arg The number to assign from
//!
//!\return   (STILNumber&)
//!
//----------------------------------------------------------------------------
STILNumber& STILNumber::operator=(const STILNumber & arg) {

  TRACEID("STILNumber::operator=(STILNumber)",SEV_5);

  m_value = arg.m_value;
  m_unit  = arg.m_unit;
  m_text  = arg.m_text;
  m_modifier = arg.m_modifier;

  return (*this);
} // end STILNumber ::operator=

//----------------------------------------------------------------------------
//!
//!\brief    Overload the assignment operator with a character
//!
//!\param    defs char*
//!
//!\return   (STILNumber&)
//!
//----------------------------------------------------------------------------
STILNumber& STILNumber::operator=(const char * defs) {

   TRACEID("STILNumber::operator=(char*))",SEV_5);

   *this = sstring(defs);
   return (*this);
} // end STILNumber ::operator=

//----------------------------------------------------------------------------
//!
//!\brief    Overload the assignment operator of a sstring object
//!
//!\param    defs_string const sstring &
//!
//!\return   (STILNumber &)
//!
//----------------------------------------------------------------------------
STILNumber & STILNumber::operator=(const sstring &defs_string) {

  TRACEID("STILNumber::operator=(string))",SEV_5);

  //STR str_value;
  sstring strValue;
  sstring exp;
  sstring defs;
  USHORT i;
  BOOLEAN needs_prefix = TRUE;

  //! Remove all spaces
  i = 0;
  while (i != defs_string.size())  {
    if (defs_string[i] != ' ') defs += defs_string[i];
   ++i;
  }

  //! Set the text member of the STILNumber
  m_text = defs.c_str();

  // Check for an integer (no easy way to do this)
  i = 0;
  while ( (isdigit(defs[i])) || (defs[i] == '.') || (defs[i] == '-') ) {
    strValue += defs[i];
    ++i;
  }

  // Copy the number part of the sstring into 'value' member
  if (strValue.size())  {
    m_value = atof(strValue.c_str());
  } else { MSG(SEV_T,("Invalid value for STILNumber %s",defs.c_str() )); }


  //! Get the value of the prefix (if one exists) and/or an exponent
  //! value if scientific notation (eq e-6)
  while (needs_prefix)  {
    switch(defs[i])  {
      // PREFIXES :
        // The new modifier value is added to the previous modifier value.
        // This is for the case that a prefix is used with scientific notation,
        // eg : 5.7e9us = 5.7*(10^9)*(10^-6)s = 5.7*(10^3)s
      case 'a' : m_modifier = m_modifier +(-18);  // atto
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'f' : m_modifier =  m_modifier +(-15); // femto
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'p' : m_modifier =  m_modifier +(-12); // pico
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'n' : m_modifier =  m_modifier +(-9);  // nano
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'u' : m_modifier =  m_modifier +(-6);  // micro
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'm' : m_modifier =  m_modifier +(-3);  // milli
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'k' : m_modifier =  m_modifier + 3;    // kilo
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'M' : m_modifier =  m_modifier + 6;    // mega
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'G' : m_modifier =  m_modifier + 9;    // giga
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'T' : m_modifier =  m_modifier + 12;   // tera
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'P' : m_modifier =  m_modifier + 15;   // peta
                 needs_prefix = FALSE;
                 ++i;
                 break;
      case 'E' : m_modifier =  m_modifier + 18;   // exa
                 needs_prefix = FALSE;
                 ++i;
                 break;

      // SCIENTIFIC NOTATION :
      case 'e' : ++i;
                 exp = "";
                 while ( (isdigit(defs[i])) || (defs[i] == '-') )  {
                   exp += defs[i];
                   ++i;
                 }
                 //m_modifier = exp.asInt();
                 m_modifier = atoi(exp.c_str());
                 // Could still have a prefix. (needs_prefix == TRUE)
                 break;

      // UNITS :
      case 'A' :  // Amperes
      case 'C' :  // Degrees Celsius
      case 'F' :  // Farads
      case 'H' :  // Henrys (inductance) or Hz
      //case 'm' ://meter - also seen as 'milli' above in prefixes (dont need this anyway)
      case 'O' :  // Ohms
      case 's' :  // Seconds
      case 'W' :  // Watts
      case 'V' :  // Volts
                 // No prefix specified :
                 needs_prefix = FALSE;
                 break;

      // BAD VALUE :
      default  : MSG(SEV_T,("Invalid STILNumber %s",m_text.c_str()));
                 break;
    } //end switch

  } //end while

  //! Get the units
  m_unit = defs.substr(i);

  if ( (m_unit != "A") && (m_unit != "Cel") && (m_unit != "F") && (m_unit != "H")
     &&(m_unit != "Hz") && (m_unit != "m") && (m_unit != "Ohm") && (m_unit != "s")
     &&(m_unit != "W") && (m_unit != "V") )  {
    MSG(SEV_T,("Invalid unit type %s", m_unit.c_str()));
  }

  return(*this);

} // end ENG ::operator=


//----------------------------------------------------------------------------
//!
//!\brief    Initialize this object
//!
//!\param
//!
//!\return   (void)
//!
//----------------------------------------------------------------------------
void STILNumber::init(void) {

  TRACEID("STILNumber::init",SEV_5);

  m_value    = 0;
  m_unit     = "";
  m_modifier = 0;
  m_text     = "";
}

//----------------------------------------------------------------------------
//!
//!\brief    print out a STILNumber object and it's attributes (for debug now)
//!
//!\param
//!
//!\return   (void)
//!
//----------------------------------------------------------------------------
void STILNumber::print(void) {

  TRACEID("STILNumber::print",SEV_5);

  MSG(SEV_I,("-------STILNUMBER %s-------", m_text.c_str()));
  MSG(NOID, ("value[%f]", m_value));
  MSG(NOID, ("unit[%s]", m_unit.c_str()));
  MSG(NOID, ("modifier[%d]", m_modifier));
  MSG(NOID, ("text[%s]", m_text.c_str()));
  MSG(NOID, ("asDouble[%f]", asDouble()));
  MSG(NOID, ("isDefined[%d]", isDefined()));
  MSG(NOID, ("getText[%s]", getText().c_str()));
}

