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

#ifndef STILSymbolTable_H
#define STILSymbolTable_H

#include "stilcom.h"
#include "stilentity.h"
//#include "stilsignalblock.h"
#include "stilcomstr.h"

#include <map>


//---------------------------------------------------------------------------
//!\brief  STILSymbolTable Class Interface
//!
//! This class represents the interface for a STIL symbol table
//!
//!
//---------------------------------------------------------------------------
class STILSymbolTable {

  public:

    //! Represents each "symbol" stored in the symbol table
    typedef struct STILSymbolType {
      sstring name;
      LONG   type;           // Defined in stilentity.h
      STILEntity * p_val;    // Ptr to entity
      bool operator==(const struct STILSymbolTable::STILSymbolType) const;
      bool operator<(const struct STILSymbolTable::STILSymbolType) const;
    } STILSymbol;

    // Description:
    // ** This needs to change. Shouldnt need to set the symbol type. Also,
    //     when deleting, use virtual destructors rather than casting all
    //     objects when calling delete operator.
    typedef enum {
      UNDEFINED_ST, //!< generic, used for storing references/pointers to
                    //!<  variables defined elsewhere
      //PARSER,       //!< holds defined parser tokens
      //VEL,          //!< holds vector event lists, created for the sole
                    //!<  purpose of this symbol table (not referencing their
                    //!<  definition elsewhere- therefore we must "delete" them,
                    //!<  and re-"new" for copies)
      //SL,           //!< holds signal lists, created for the sole
                    //!<  purpose of this symbol table (not referencing their
                    //!<  definition elsewhere- therefore we must "delete" them,
                    //!<  and re-"new" for copies)
      WFCS          //!< holds WFCS objects lists, created for the sole
                    //!<  purpose of this symbol table (not referencing their
                    //!<  definition elsewhere- therefore we must "delete" them,
                    //!<  and re-"new" for copies)
    } STILSymbolTableType;

    // - Default Constructor to create and initialize a STILSymbolTable object
    STILSymbolTable();

    // - Constructor to create table with necessary initial symbols
    STILSymbolTable(STILSymbolTableType);

    // - Copy Constructor
    STILSymbolTable(const STILSymbolTable &);

    // - Destructor which frees storage associated with the STILSymbolTable
    ~STILSymbolTable();

    // - The assignment operator -- Not Implemented! Link error if used
    STILSymbolTable &  operator=(const STILSymbolTable &);

    // - Print the state of the compiler
    void print(std::ostream & os = std::cout) const;

//add clone(), clearMem() funcs... (as private)

    // - Initialize a generic object with what it should initially contain
    void init(STILSymbolTableType table_type = UNDEFINED_ST);

    // - Add a new symbol and it's associated type to the symbol table
    //void addSymbol (const sstring&, LONG);
    void addSymbol (const sstring&, STILEntity *);

    // - Locate a symbol in the symbol table  (returns NULL if not found)
    const STILSymbol * locateSymbol(const char *) const;
    const STILSymbol * locateSymbol(const sstring&) const;

    // - Get the count of of entries in the symbol table
    LONG getCount() const;

    // Iterator for the symbol table map
    typedef std::map<sstring, STILSymbolTable::STILSymbol>::const_iterator Iterator;

    const Iterator iterator();
    const Iterator end();

  private:

  // - Reallocate a table's space
  void clearTable();

    // Map used to store symbols
    std::map<sstring, STILSymbolTable::STILSymbol> m_symtbl;

    STILSymbolTableType m_tt;

}; // end STILSymbolTable class

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    const STILSymbolTable::Iterator STILSymbolTable::iterator()    { return m_symtbl.begin(); }

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline    const STILSymbolTable::Iterator STILSymbolTable::end()         { return m_symtbl.end();   }

// - Operators for the STILSymbol struct (needed for map template class)
inline bool STILSymbolTable::STILSymbol::operator==(const STILSymbolTable::STILSymbol sym) const { return ( (name == sym.name) && (type == sym.type) && (p_val == sym.p_val) ); }
inline bool STILSymbolTable::STILSymbol::operator<(const struct STILSymbolTable::STILSymbolType sym) const { return (type < sym.type); }
inline LONG STILSymbolTable::getCount() const { return (m_symtbl.size()); }

#endif
