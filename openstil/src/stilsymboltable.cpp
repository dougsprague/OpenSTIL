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


#include "stilcom.h"              // Common macros, typedefs
#include "stilsymboltable.h"  // STIL Symbol Table Interface

#include "stilwfcs.h"

#include "stilcomstr.h"

using std::ostream;


//-------------------------------------------------------------------------
// Member functions for STILSymbolTable class
//-------------------------------------------------------------------------

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSymbolTable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSymbolTable::STILSymbolTable()
: m_symtbl(),
  m_tt(UNDEFINED_ST)
{

}

//--------------------------------------------------------------------------
//!
//!\brief   Construct a STILSymbolTable object, initializing it with
//!              the necessary initial symbols
//!
//!\param   table_type Descriptor for the contents of the underlying table
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSymbolTable::STILSymbolTable(STILSymbolTableType table_type)
:m_symtbl()
{
  init(table_type);
}


//--------------------------------------------------------------------------
//!
//!\brief   Copy constructor for a STILSymbolTable object.
//!
//!\param   st   (const STILSymbolTable&)
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSymbolTable::STILSymbolTable(const STILSymbolTable& st)
: m_tt (st.m_tt)
{

  TRACEID("STILSymbolTable::copy ctor",SEV_4);

  operator=(st);

} // end STILSymbolTable::STILSymbolTable

//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSymbolTable object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSymbolTable::~STILSymbolTable() {

  TRACEID("STILSymbolTable::destructor",SEV_4);

  clearTable();

} // end STILSymbolTable::~STILSymbolTable

//--------------------------------------------------------------------------
//!
//!\brief   Reallocate a table's memory and clear it
//!
//!\param
//!
//!\return  (void)
//!
//!
//--------------------------------------------------------------------------
void STILSymbolTable::clearTable() {

  TRACEID("STILSymbolTable::clearTable",SEV_4);

  //! ** NOTE: Changing class destructors to 'virtual' will remove the need to
  //!           do type checking and casting below, and remove potential memory
  //!           leaks when destructing pointers to derived classes.

  //STILSignalList       * p_sl;
  //STILVectorEventList  * p_vel;
  STILWFCS             * p_wfcs;

  //! If we've got an eval engine symbol table, we need to delete each of the
  //!  pointers (that point to new'd SignalLists or VectorEventLists)
  //if ( (m_tt != PARSER) && (m_tt != UNDEFINED_ST) )  {
  if (m_tt != UNDEFINED_ST)  {

    STILSymbolTable::Iterator sti;

    // Each i represents a pair-
    //  (*i).first is the  name (the key)
    //  (*i).second is the what the key references (in this case, the STILSymbol)
    for (sti = m_symtbl.begin(); sti != m_symtbl.end(); sti++)  {

      //! If it's a SignalList(type = UndefinedEntity), delete it
      if ( (*sti).second.p_val != NULL) {
        switch (m_tt) {
          //case SL:
            //! Must cast as a SignalList*, otherwise a delete will just
            //!  delete the size of an entity (memory leak)
            //p_sl = (STILSignalList*)(((*sti).second).p_val);
            //delete p_sl;
            //break;

          //case VEL:
            //! Must cast as a VectorEventList*, otherwise a delete will just
            //!  delete the size of an entity (memory leak)
            //p_vel = (STILVectorEventList*)(((*sti).second).p_val);
            //delete p_vel;
            //break;

          case WFCS:
            //! Must cast as a WFCS*, otherwise a delete will just
            //!  delete the size of an entity (memory leak)
            //! (AT SOME POINT, SET ALL DESTRUCTORS IN STIL AS VIRTUAL DTORS,
            //!  AND THEN THIS WONT BE A PROBLEM ANYMORE!!!)
            p_wfcs = (STILWFCS*)(((*sti).second).p_val);
            delete p_wfcs;
            break;

          default:
            MSG(SEV_E,("(Symbol [%s] NOT deleted)", (*sti).first.c_str() ));
            break;
        } // end switch
      }
    }
  }
  m_symtbl.clear();

} // end STILSymbolTable::~STILSymbolTable

//--------------------------------------------------------------------------
//!
//!\brief   Initializer for a STILSymbolTable object.
//!
//!\param   table_type Can be one of the folowing:
//!                 PARSER - for parsing the STIL, init'd with all tokens
//!                 UNDEFINED_ST - empty(generic), for use with any STIL object references
//!                 SL - empty, for use with SignalLists with the EvalEngine
//!                 VEL - empty, for use with VectorEventLists with the EvalEngine
//!                 WFCS - empty, for use with WFCS with the EvalEngine
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILSymbolTable::init(STILSymbolTableType table_type)  {

  TRACEID("STILSymbolTable::init",SEV_4);

  //! Set the table_type
  m_tt = table_type;

  // Clear out any old entries in the symbol table
  clearTable();

  if (table_type == WFCS)  { ; }
  else if (table_type == UNDEFINED_ST) { ; }
  else { MSG(SEV_S,("Symbol Table initialized with invalid table_type parameter."
                   " It is initialized to be an empty table."));
  }


} // end STILSymbolTable::init

// set for .1 standard:
//    if (table_type == PARSER_DOT_1) {
//      // STIL 1450.1 tokens (incomplete):
//      //addSymbol("X"    , token(_X)        ); // This already exists, since there
//                                               //  is a token for the state 'X' (CompareUnknown)
//      // Others????
//    }

//--------------------------------------------------------------------------
//!
//!\brief   Equals operator for a STILSymbolTable object.
//!
//!\param   st  STILSymbolTable&
//!
//!\return  (STILSymbolTable&) The new STILSymbolTable reference
//!
//--------------------------------------------------------------------------
STILSymbolTable &  STILSymbolTable::operator=(const STILSymbolTable &st)  {

  TRACEID("STILSymbolTable::operator=",SEV_4);

  // Clear out any old entries in the symbol table
  clearTable();

  //! Copy the table type
  m_tt = st.m_tt;

  //! If it's not a symbol table for an eval engine, the p_val ptrs just
  //! point to pre-existing entities (just copy the pointer values)
  //if ( (m_tt == STILSymbolTable::PARSER) ||
  //     (m_tt == STILSymbolTable::UNDEFINED_ST) ) { m_symtbl = st.m_symtbl; }
  if (m_tt == STILSymbolTable::UNDEFINED_ST) { m_symtbl = st.m_symtbl; }

  //! If it is an eval engine symbol table, all of the pointers point to 'new'd
  //!  entities. These entities need to be re-new'd for a new symbol table
  //!  (not just copied):
  else {
    STILSymbolTable::Iterator sti;
    //STILSignalList      * p_sl;
    //STILVectorEventList * p_vel;
    STILWFCS            * p_wfcs;

    //! For each of the SignalLists in the SymbolTable
    for (sti = st.m_symtbl.begin(); sti != st.m_symtbl.end(); sti++)  {
      //if (m_tt == STILSymbolTable::SL)  {
        //! Create a new signal list
        //p_sl = new STILSignalList;
        //! Copy the entity contents to the new signallist
        //(*p_sl) = *( (STILSignalList*)(&(*(*sti).second.p_val)) );
        //! And assign the new pointer
        //addSymbol( (*sti).first, p_sl);
      //}
      //else if (m_tt == STILSymbolTable::VEL)  {
        //! Create a new signal list
        //p_vel = new STILVectorEventList;
        //! Copy the entity contents to the new signallist
        //(*p_vel) = *( (STILVectorEventList*)(&(*(*sti).second.p_val)) );
        //! And assign the new pointer
        //addSymbol( (*sti).first, p_vel);
      //}
      //else if (m_tt == STILSymbolTable::WFCS)  {
      if (m_tt == STILSymbolTable::WFCS)  {
        //! Create a new WFCS
        p_wfcs = new STILWFCS;
        //! Copy the entity contents to the new signallist
        (*p_wfcs) = *( (STILWFCS*)(&(*(*sti).second.p_val)) );
        //! And assign the new pointer
        addSymbol( (*sti).first, p_wfcs);
      }
      else {
        MSG(SEV_T,("Unsupported type, [%d]", m_tt));
      }
    }
  }

  return *this;

}

//--------------------------------------------------------------------------
//!
//!\brief   Print the current symbol table entries
//!
//!\param   ostr   Output stream
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILSymbolTable::print(ostream & ostr) const {

  TRACEID("STILSymbolTable::print",SEV_4);
  STILSymbolTable::Iterator sti;

  ostr << "-------------------- Symbol Table --------------------\n";
  ostr << "Size: " << m_symtbl.size() << "\n";
  // Each i represents a pair-
  //  (*i).first is the  name (the key)
  //  (*i).second is the what the key references (in this case, the STILSymbol)
  for (sti = m_symtbl.begin(); sti != m_symtbl.end(); sti++)  {
    ostr << " Symbol: " << (*sti).first.c_str() << "    Type: ";
    // Print if the symbol is a token-
    if ( ((*sti).second.p_val == NULL) && ((*sti).second.type > -1) )  {
      ostr << "TOKEN " << (*sti).second.type << "\n";
    // or a STILEntity*
    } else if ( ((*sti).second.p_val != NULL) && ((*sti).second.type == -1) ){
      ostr << "PTR TO ENTITY TYPE " << (*sti).second.p_val->getType() << "\n";
    // otherwise something unusual has happened...
    } else  { ostr << "Bad Symbol on symbol table" << "\n"; }
  }
  ostr << "------------------------------------------------------\n";
  ostr << std::endl;

} // end STILSymbolTable::print

//--------------------------------------------------------------------------
//!
//!\brief   Add a new symbol entry to the table which maps to a STILEntity
//!
//!\param   sym_name  Symbol name to be added
//!\parm    p_val     Ptr to named STILEntity
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void STILSymbolTable::addSymbol (const sstring& sym_name, STILEntity* p_val)
{
  TRACEID("STILSymbolTable::addSymbol",SEV_4);

  //! Define the new symbol to be added
  STILSymbolTable::STILSymbol symbol;
  symbol.name = sym_name;
  symbol.p_val = p_val;
  symbol.type = -1;

  //! See if the symbol is already on the table-
  // *** See note in addSymbol (name, LONG)
  if (locateSymbol(symbol.name))  {
      MSG(SEV_S,("Symbol %s is previously defined. Redefinition is ignored.",(symbol.name).c_str()));
  }
  else {
    if ((m_symtbl.size() + 1) >= m_symtbl.max_size())  {
      MSG(SEV_T,("Symbol Table Overflow!!."))
    }
    //! Add the new symbol
    m_symtbl[symbol.name] = symbol;

  }

} // end STILSymbolTable::addSymbol

////--------------------------------------------------------------------------
////!
////!\brief   Add a new symbol entry to the table which maps to a token
////!
////!\param   sym_name Symbol name to be added
////!\param   type     Symbol token value
////!
////!\return  (void)
////!
////--------------------------------------------------------------------------
//void STILSymbolTable::addSymbol (const sstring& sym_name, LONG type) {
//
//  TRACEID("STILSymbolTable::addSymbol_tok",SEV_4);
//
//  //! Define the new symbol to be added
//  STILSymbolTable::STILSymbol symbol;
//  symbol.name = sym_name;
//  symbol.p_val = NULL;
//  symbol.type = type;
//
//
//  //! Determine if symbol name is already on the table
//  // - NOTE: This doesn't get called that I know of. If the symbol is already
//  //   on the table the parser will return a syntax error because the symbol
//  //   is defined as a _USER_KEYWORD and not an _IDENTIFIER. Keep just in case...
//  if (locateSymbol(symbol.name))  {
//      MSG(SEV_S,("Symbol %s is previously defined. Redefinition is ignored.",(symbol.name).c_str()));
//  }
//  else {
//    if ((m_symtbl.size() +1) >= m_symtbl.max_size()) {
//      MSG(SEV_T,("Symbol Table Overflow!!."))
//    }
//    //! Add the new symbol
//    m_symtbl[symbol.name] = symbol;
//  }
//
//} // end STILSymbolTable::addSymbol

//--------------------------------------------------------------------------
//!
//!\brief   Locate a symbol in the table
//!
//!\param   symbol_name Symbol name
//!
//!\return  (const Symbol *) Pointer to symbol entry found (NULL if not)
//!
//------------------------------------------------------------------------
const STILSymbolTable::STILSymbol * STILSymbolTable::locateSymbol(const sstring& symbol_name) const {

  TRACEID("STILSymbolTable::locateSymbol",SEV_4);

  STILSymbolTable::Iterator i;
  //! See if the key sym_name already exists.
  // This looks for an address equivalent to sym_name, not the
  //  which sym_name points to.
  i = m_symtbl.find(symbol_name);
  //! If the key exists, return the reference
  if ( i != m_symtbl.end()) {
    return (&((*i).second));
  }
  //! Otherwise return NULL
  else { return (NULL); }

} // end STILSymbolTable::locateSymbol

