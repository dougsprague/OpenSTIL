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


#include "stilcom.h"             // Common macros, typedefs
#include "stilsigrefexpr.h"  // STIL SigRefExpr Interface
#include "stilsignalgroup.h" // STIL SignalGroup interface
#include "stilevalengine.h"

#include "stilcomstr.h"

using std::cout;
using std::endl;

//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILSigRefExpr object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSigRefExpr::STILSigRefExpr() :
                STILEntity(),
                m_exprTree(NULL),
                m_exprText(""),
                m_parenStack(),
                m_errInEval(false)
             {

  TRACEID("STILSigRefExpr::STILSigRefExpr",SEV_4);

} // end STILSigRefExpr::STILSigRefExpr


//--------------------------------------------------------------------------
//!
//!\brief   Constructor a STILSigRefExpr object from another STILSigRefExpr
//!
//!\param   s  STILSigRefExpr object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSigRefExpr::STILSigRefExpr(const STILSigRefExpr & s) :
                                   STILEntity(s),
                                   m_exprTree(NULL),
                                   m_exprText(s.m_exprText),
                                   m_parenStack(s.m_parenStack),
                                   m_errInEval(s.m_errInEval)
                               {

  TRACEID("STILSigRefExpr::STILSigRefExpr",SEV_4);

  //! Copy the expression tree
  copyTree(m_exprTree,s.m_exprTree);

} // end STILSigRefExpr::STILSigRefExpr


//--------------------------------------------------------------------------
//!
//!\brief   Destructor for a STILSigRefExpr object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILSigRefExpr::~STILSigRefExpr() {

  TRACEID("STILSigRefExpr::~STILSigRefExpr",SEV_4);

  clearTree();  // deallocate all storage for the expression tree

} // end STILSigRefExpr::~STILSigRefExpr


//--------------------------------------------------------------------------
//!
//!\brief   Assignment operator.
//!
//!\param   s  Source object to assign this object from
//!
//!\return  (STILSigRefExpr &)
//!
//--------------------------------------------------------------------------
STILSigRefExpr &  STILSigRefExpr::operator=(const STILSigRefExpr & s) {

  TRACEID("STILSigRefExpr::operator=",SEV_4);

  //! Copy the base class
  STILEntity::operator=(s);

  //! Copy the class members
  m_exprTree   = NULL;
  m_exprText   = s.m_exprText;
  //expr_eval   = s.expr_eval;
  m_parenStack = s.m_parenStack;
  m_errInEval = s.m_errInEval;

  //! Copy the expression tree
  copyTree(m_exprTree,s.m_exprTree);

  return *this;

} // end STILSigRefExpr::operator=


//--------------------------------------------------------------------------
//!
//!\brief   Initialize the STILSigRefExpr object
//!
//!\param
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::init() {

  TRACEID("STILSigRefExpr::init()",SEV_4);

  clearTree();       // deallocate all storage for the expression tree
  m_exprText = "";
  //expr_eval.clear();
  // should be a clear() member function that is not available in our
  // current STL implementation so use while loop on pop().  This should
  // be changed when we get a newer implemetation of STL...

  // m_parenStack.clear();
  while (m_parenStack.size()) { m_parenStack.pop(); }

} // end STILSigRefExpr::init


//--------------------------------------------------------------------------
//!
//!\brief   Add an operator to this expression
//!
//!\param   op  Operator to be added
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::addOp(Operator op) {

  TRACEID("STILSigRefExpr::addOp()",SEV_4);

  STILSigRefExpr_Node * p_newnode;

  //! Determine what to do based on operator
  switch (op) {
    case Plus       :
      m_exprText += "+";
      p_newnode = new STILSigRefExpr_Node;
      p_newnode->data.type = Op;
      p_newnode->data.identifier = strdup("");
      p_newnode->data.idx1 = -1;
      p_newnode->data.idx2 = -1;
      p_newnode->data.op = Plus;
      p_newnode->l_tree = m_exprTree;
      p_newnode->r_tree = NULL;
      m_exprTree = p_newnode;
      break;
    case Minus      :
      m_exprText += "-";
      p_newnode = new STILSigRefExpr_Node;
      p_newnode->data.type = Op;
      p_newnode->data.identifier = strdup("");
      p_newnode->data.idx1 = -1;
      p_newnode->data.idx2 = -1;
      p_newnode->data.op = Minus;
      p_newnode->l_tree = m_exprTree;
      p_newnode->r_tree = NULL;
      m_exprTree = p_newnode;
      break;
    case LeftParen  :
      m_exprText += "(";
      m_parenStack.push(m_exprTree);    // push parent on stack
      m_exprTree = NULL;
      break;
    case RightParen :
      m_exprText += ")";
      //! Ensure there is a matching left paren
      if (m_parenStack.size() == 0)  {
        MSG(SEV_S,("Error processing expression: %s : %s",m_exprText.c_str(),
                   this->getParseInfo().c_str()));
        MSG(SEV_T,("Unmatched right parenthesis"));
      }
      //! If the parent of this subtree is NULL
      if (m_parenStack.top() == NULL) {
        //! Just let it get popped off (below) and the current subtree will
        //! become the top of the expression tree
      }
      //! Else...valid parent for this subtree
      else {
       //! Add this subtree to the right of the current expression
       ((STILSigRefExpr_Node *)m_parenStack.top())->r_tree = m_exprTree;
       m_exprTree = (STILSigRefExpr_Node *) m_parenStack.top();
      }
      m_parenStack.pop();  // pop the parent node off the stack
      break;
    default :
      MSG(SEV_S,("Error processing expression: %s : %s",m_exprText.c_str(),
                 this->getParseInfo().c_str()));
      MSG(SEV_T,("Invalid operator specified."));
      break;
  }

} // end STILSigRefExpr::addOp


//--------------------------------------------------------------------------
//!
//!\brief   Add an identifier (with optional indexing) to this expression
//!
//!\param     id    Identifier name to be added
//!\param     idx1  First index (-1 if not specified)
//!\param     idx2  Second index (-1 if not specified)
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::addId(const sstring & id, LONG idx1, LONG idx2) {

  TRACEID("STILSigRefExpr::addId()",SEV_4);

  static char tmp_str[64];

  STILSigRefExpr_Node * p_newnode;

  //! Add the identifier to the expression text
  m_exprText += id;

  //! Add any indexing if this is an array
  if (idx1 != -1) {
    if (idx2 != -1) {
      sprintf(tmp_str,"[%d..%d]",idx1,idx2);
    }
    else {
      sprintf(tmp_str,"[%d]",idx1);
    }
    m_exprText += tmp_str;
  }

  //! Allocate and initialize the new node for this identifier
  p_newnode = new STILSigRefExpr_Node;
  p_newnode->data.type = Id;
  p_newnode->data.identifier = strdup(id.c_str());
  p_newnode->data.idx1 = idx1;
  p_newnode->data.idx2 = idx2;
  p_newnode->data.op = STILSigRefExpr::UndefinedOperator;
  p_newnode->l_tree = NULL;
  p_newnode->r_tree = NULL;
  if (m_exprTree == NULL) {
    m_exprTree = p_newnode;
  }
  else {
    if (m_exprTree->r_tree != NULL) {
      MSG(SEV_S,("Error processing expression: %s : %s",m_exprText.c_str(),
                 this->getParseInfo().c_str()));
      MSG(SEV_T,("Internal error processing signal expression."))
    }
    m_exprTree->r_tree = p_newnode;
  }

} // end STILSigRefExpr::addId


//--------------------------------------------------------------------------
//!
//!\brief   Print the underlying expression tree (used for debug)
//!
//!\param   p_tree Pointer to tree to be printed
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::printTree(const STILSigRefExpr_Node * p_tree) const {

  TRACEID("STILSigRefExpr::printTree()",SEV_4);

  static char tmp_str[64];
  static LONG level;

  //! If we are at the top of the tree then setup to print the tree
  if (p_tree == NULL) {
    p_tree = m_exprTree;
    level = 0;
    cout << "TREE FOR {" << m_exprText.c_str() << "} IS:";
  }
  else { level++; }

  //! If top of the tree in NULL then tree is empty so don't continue
  if (p_tree != NULL) {

    //! print left subtree
    if (p_tree->l_tree != NULL) { printTree(p_tree->l_tree); }

    //! print level of this node in the tree
    cout << "@" << level << ":";

    //! print current node
    if (p_tree->data.type == Id) {

      cout << "<";
      cout << p_tree->data.identifier;

      if (p_tree->data.idx1 != -1) {
        if (p_tree->data.idx2 != -1) {
          sprintf(tmp_str,"[%d..%d]",p_tree->data.idx1,p_tree->data.idx2);
        }
        else {
          sprintf(tmp_str,"[%d]",p_tree->data.idx1);
        }
        cout << tmp_str;
      }
      cout << "> ";
    }
    else if (p_tree->data.type == Op) {
      cout << "<";
      if      (p_tree->data.op == Plus)  { cout << "+"; }
      else if (p_tree->data.op == Minus) { cout << "-"; }
      else                                  { cout << "?"; }
      cout << "> ";
    }
    else {
      MSG(SEV_S,("Error processing expression: %s : %s",m_exprText.c_str(),
                 this->getParseInfo().c_str()));
      MSG(SEV_T,("Invalid node type: %d",p_tree->data.type))
    }

    //! print right subtree
    if (p_tree->r_tree != NULL) { printTree(p_tree->r_tree); }

    //! If we are at the top of the tree then print out a newline
    if (p_tree == m_exprTree) {
      cout << endl;
    }
    else { level--; }
  }
} // end STILSigRefExpr::printTree


//--------------------------------------------------------------------------
//!
//!\brief   Clear out all storage associated with this expression
//!
//!\param    p_tree Pointer to tree to be cleared
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::clearTree(STILSigRefExpr_Node * p_tree) {

  TRACEID("STILSigRefExpr::clearTree()",SEV_4);

  //! If we are at the top of the tree then setup to print the tree
  if (p_tree == NULL) {
    p_tree = m_exprTree;
  }

  //! If top of the tree in NULL then tree is empty so don't continue
  if (p_tree != NULL) {

    //! clear/delete left subtree
    if (p_tree->l_tree != NULL) { clearTree(p_tree->l_tree); delete p_tree->l_tree; }

    //! clear the current node
    //if (p_tree->data.type == Id) {
      delete p_tree->data.identifier;
    //}

    //! print right subtree
    if (p_tree->r_tree != NULL) { clearTree(p_tree->r_tree); delete p_tree->r_tree;}

    //! If we are at the top of the tree then print out a newline
    if (p_tree == m_exprTree) {
      delete m_exprTree; m_exprTree = NULL;
    }
  }

} // end STILSigRefExpr::clearTree


//--------------------------------------------------------------------------
//!
//!\brief   Copy (recursivly) the expression tree
//!
//!\param   p_target  Pointer to target node
//!\param   p_source  Pointer to source node
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::copyTree(STILSigRefExpr_Node *& p_target,
                               const STILSigRefExpr_Node * p_source ) {

  TRACEID("STILSigRefExpr::copyTree()",SEV_4);

  if (p_source != NULL) {
    p_target = new STILSigRefExpr_Node;
    *p_target = *p_source;
    //if (p_source->data.type == Id) {
      p_target->data.identifier = strdup(p_source->data.identifier);
      p_target->data.type = p_source->data.type;
      p_target->data.idx1 = p_source->data.idx1;
      p_target->data.idx2 = p_source->data.idx2;
      p_target->data.op   = p_source->data.op;
    //}
    if (p_source->l_tree != NULL) {
      copyTree(p_target->l_tree,p_source->l_tree);
    }
    if (p_source->r_tree != NULL) {
      copyTree(p_target->r_tree,p_source->r_tree);
    }
  }
  else {
    p_target = NULL;
  }

} // end STILSigRefExpr::copyTree

//--------------------------------------------------------------------------
//!
//!\brief   Write the STILSigRefExpr object to a FILE
//!
//!\param   p_fout       FILE * of output file
//!
//!\return  (void)
//!
//--------------------------------------------------------------------------
void  STILSigRefExpr::write(FILE * p_fout) const {

  TRACEID("STILSigRefExpr::write()",SEV_4);

  //! If an expression exists
  if (m_exprTree) {
    //! If this is just a single signal or group name
    if (   m_exprTree->data.type == Id
        && m_exprTree->l_tree == NULL
        && m_exprTree->r_tree == NULL) {

      fprintf(p_fout,"%s",m_exprText.c_str());
    }
    //! Else a real signal expression so add single quotes
    else {
      fprintf(p_fout,"'%s'",m_exprText.c_str());
    }
  }

} // end STILSigRefExpr::write

//--------------------------------------------------------------------------
//!
//!\brief   Evaluate the SigRefExpr into it's component signals
//!
//!\param   eval_engine The loaded evaluation engine
//!\param   p_tree      Pointer to sre node in tree
//!
//!\return  STILSignalList
//------------------------------------------------------------------------
STILSignalList STILSigRefExpr::eval(const STILEvalEngine * eval_eng,
                                    const STILSigRefExpr_Node * p_tree)  {

  TRACEID("STILSigRefExpr::eval",SEV_4);
                                                // function:
  STILSignalList sl;                            // Holds the local value to be returned by eval
  STILSignalList sl_right, sl_left;
  STILSigRefExpr* embedded_sre;
  STILSignalGroup* p_sg;
  STILSignal sig;                             // for adding indexed signals
//  bool needs_eval = true;                   // This seems to be a remnant of
               // when the evaluated SignalList was stored with this object, so
               // that re-evaluation wasnt necessary.This is no longer the case;
               // needs_eval could probably be removed now- keep for a bit just
               //  in case jjw092601
  char indexed_signame[1024];                  // holds Signal name and index
  sstring tmpSymName;                         // convert char*'s to sstrings

  BOOLEAN index_fnd, dots_found;
  sstring fi, li, copy_sym_name;

  LONG i;
  LONG idx;                         // The signal symbol table stack reference
  LONG first_index, last_index, curr_index;
  BOOLEAN all_added, increasing;

  //! If we are at the top of the tree then setup to recurse the tree
  if (p_tree == NULL) {
    //needs_eval = !getReferenced();
    p_tree = m_exprTree;
  }

//  if (needs_eval)  {
    //! If top of the tree is NULL then tree is empty so don't continue
    if (p_tree != NULL) {

      //! Current node is an Operator *****************************
      if (p_tree->data.type == Op) {
        if (p_tree->l_tree != NULL)  { sl_left = eval(eval_eng, p_tree->l_tree); }
        if (p_tree->r_tree != NULL)  { sl_right = eval(eval_eng, p_tree->r_tree); }

        if      (p_tree->data.op == Plus)  {
          //! If plus,append results of evaluating right tree to eval of left tree
          sl = sl_left + sl_right;
        }
        else if (p_tree->data.op == Minus) {
          sl = sl_left - sl_right;
        }
        else {
           MSG(SEV_S,("Found some type of strange operator in the SigRefExpr!"));
        }
        //! If at an Op, then the current SignalList could be the evaluated
        //! SignalList for this SigRefExpr- store this list as the
        //! evaluated signal list, and set the evaluated flag to true
        //! Set referenced to true, even though processing may not be complete
        //setReferenced(true);
      } // end data.type == Op

      //! Current node is an Identifier *****************************
      else if (p_tree->data.type == Id) {
        //! Get the first and last indexes for this SRE
        first_index = p_tree->data.idx1;
        last_index  = p_tree->data.idx2;
        //! If a single signal, set the indexes to the same value
        if (last_index == -1) last_index = first_index;
        increasing = (p_tree->data.idx1 < p_tree->data.idx2);    //determine if increasing or decreasing
        all_added = FALSE;
        sl.init();
        //! For all of the Signals in the index range:
        while (!all_added)  {
          tmpSymName = p_tree->data.identifier;

          if (first_index != -1)  { // assume:last_index also != -1, must be an indexed Signal
            if (increasing) curr_index = first_index;
            else            curr_index = last_index;
            //! Create a symbol name with index if the SRE is indexed
            sprintf(indexed_signame,"%s[%d]",tmpSymName.c_str(), curr_index);
            tmpSymName = indexed_signame;
          }

          //! Get the existing SignalList for this peice of the SRE
          if ( (idx = eval_eng->getSymtabStackIdx(tmpSymName)) == -1)  {
            //! If there is no existing signal list then this peice of SRE is undefined
            MSG(SEV_E,("The symbol [%s] cannot be evaluated- it is never defined:\n      (Returning empty SignalList) %s",tmpSymName.c_str(), this->getParseInfo().c_str() ));
            sl.init();
            return sl;
          }

          //! Get a pointer to the SignalList
          //if (p_sym = eval_eng->m_signalSymtabs[idx].locateSymbol(tmpSymName))  {
          std::map<sstring, STILSignalList*>::const_iterator slIter = eval_eng->m_signalSymtabs[idx].find(tmpSymName);
          std::map<sstring, STILSignalList*>::const_iterator slIterEnd = eval_eng->m_signalSymtabs[idx].end();
          if (slIter != slIterEnd) {
            //sl = sl + (*((STILSignalList*)(p_sym->p_val)));
            sl = sl + *((*slIter).second);
          }
          else  {
            //! Clear the SignalList so that an error can be detected in the calling code
            m_errInEval = true;
            MSG(SEV_S,("Signal or SignalGroup %s is referenced in a Signal Refence expression but is never defined.",p_tree->data.identifier));
            //** The above error should get caught by getSymtabStackIdx above **//
          }

          //! If the indexes are now at the same point, we're done
          if (first_index == last_index) all_added = TRUE;
          //! Else change the indexes
          else {
            if (increasing) ++first_index;
            else            --first_index;
          }
        } // end while (!all indexes added)

      } // end node==Id

      else  {
        MSG(SEV_S,("Error processing expression: %s : %s",m_exprText.c_str(),
                   this->getParseInfo().c_str()));
        MSG(SEV_T,("Invalid node type: %d",p_tree->data.type))
      }
    }  // end if p_tree != NULL
//  }  // end if needs_eval
  if (m_errInEval) {
    sl.init();
  }

  //! Save the original sigref expression text with the resulting siglist
  if (p_tree == m_exprTree) {
    sl.setSigRefText(this->getText());
  }
  return sl;
}
