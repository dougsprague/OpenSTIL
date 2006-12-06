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
 *     Revision 1.1  2006/01/10 18:53:40  joel1234567
 *     Initial revision
 *
 *
 *****************************************************************************/

#ifndef STILSigRefExpr_H
#define STILSigRefExpr_H


#include "stilcom.h"           // Common include
#include "stilcomstr.h"
#include "stilsignal.h"        // STIL Signal class
#include "stilsignallist.h"    // STIL SignalList class

#include <list>                // ANSI STL list class
#include <stack>               // ANSI STL stack class

class STILEvalEngine;

//---------------------------------------------------------------------------
//!\brief STILSigRefExpr Class Interface
//!
//! The class to represent STIL Signal Reference Expressions
//!
//!
//---------------------------------------------------------------------------
class STILSigRefExpr : public STILEntity {

  // - Public members
  public:

    friend struct STILSigRefExpr_Data;

    // Allowed operators
    enum Operator {
      UndefinedOperator, //!< Never set
      Plus,              //!< +
      Minus,             //!< -
      LeftParen,         //!< (
      RightParen         //!< )
    };

    // - Default Constructor
    STILSigRefExpr();

    // - Copy Constructor
    STILSigRefExpr(const STILSigRefExpr &);

    // - Destructor
    virtual ~STILSigRefExpr();

    // - Assignment Operator
    STILSigRefExpr & operator=(const STILSigRefExpr &);

    // - Initialize this STILSigRefExpr object.
    void        init();

    // - Write out this object to a given FILE
    virtual void write(FILE * pOutFile, LONG indentation=0) const;


    // - Add an operator to this expression
    void           addOp(Operator op);

    // - Add an identifier to this expression (with optional indexing)
    void           addId(const sstring & id, LONG idx1=-1, LONG idx2=-1);

    // - Get the text sstring representation of this expression
    const sstring & getText() const;

    // enumeration for node type
    enum NodeType {
      UndefinedNodeType,  //!< Never set
      Id,                 //!< A text name identifier reference (signal, sigref, etc)
      Op                  //!< An operator (+,-,(,), etc)
    };

    //! Data to store in a SigRefeEpr tree node
    struct STILSigRefExpr_Data {
      NodeType type;      //!<  Type of node
      char *   identifier;//!<  Identifier name
      LONG     idx1;      //!<  First index for an indexed array (-1...no index)
      LONG     idx2;      //!<  Second index for an indexed array (-1...no index)
      Operator op;        //!<  Operator for an operator node
    };

    struct STILSigRefExpr_Node;       //!< required for recursive definition below
    //! SigRefExpr tree node definition
    struct STILSigRefExpr_Node {
      STILSigRefExpr_Data  data;      //!<  pointer to data in this node
      STILSigRefExpr_Node *l_tree;    //!<  pointer to left tree
      STILSigRefExpr_Node *r_tree;    //!<  pointer to right tree
    };

    // - Print underlying expression tree recursively (for debug purposes)
    void           printTree(const STILSigRefExpr_Node * p_tree = NULL) const;

    // - Clear out all storage associated with this expression
    void           clearTree(STILSigRefExpr_Node * p_tree = NULL);

    // - Clear out all storage associated with this expression
    void           copyTree(STILSigRefExpr_Node *&,const STILSigRefExpr_Node *);

    // - Evaluate the SigRefExpr
//    STILSignalList eval(const STILSymbolTable*, const STILSigRefExpr_Node *p_tree = NULL);
//    STILSignalList& eval(const STILEvalEngine*, const STILSigRefExpr_Node  *p_tree = NULL);
    STILSignalList eval(const STILEvalEngine*, const STILSigRefExpr_Node  *p_tree = NULL);

  // Private members
  private:

    //----------------------- private members --------------------------------

    STILSigRefExpr_Node *       m_exprTree;   // Pointer to top of expression tree
    sstring                      m_exprText;  // String representation of expression
    std::stack<void *,std::list<void *> > m_parenStack;// Stack of subtrees from parens
    bool                        m_errInEval;  //If the SigRefExpr references
                                              //an undefined Signal
}; // end STILSigRefExpr class

//----------------------------- inline functions -----------------------------
//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
inline const sstring & STILSigRefExpr::getText() const { return m_exprText; }


#endif
