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

#include "stilblockconstiterator.h"

#include "stilentity.h"
#include "stilblock.h"
#include "stilpattern.h"

// This block allows the implementation of semaphores
//#ifdef __xxx__
#ifdef __xlC__
 #define _MULTI_THREADED
 #include <sys/ipc.h>
 #include <sys/sem.h>
 #include <sys/stat.h>
 extern int               semaphoreId;   // See stil.cpp
 extern struct    sembuf  lockProducer;  // See stil.cpp
 extern struct    sembuf  unlockProducer;// See stil.cpp
 extern struct    sembuf  lockConsumer;  // See stil.cpp
 extern struct    sembuf  unlockConsumer;// See stil.cpp
#else
 #include <semaphore.h>   // Semaphore library interface
 #undef open
 #define open open

 // Global Semaphores for implementing multi-threaded API's
 extern  sem_t                 stil_producer_semaphore; // See stil.cpp
 extern  sem_t                 stil_consumer_semaphore; // See stil.cpp
#endif





//--------------------------------------------------------------------------
//!
//!\brief   Get a const iterator which will iterate over items in this object
//!
//!\param
//!
//!\return  (STILBlockConstIterator) A const iterator for this block
//!
//--------------------------------------------------------------------------
STILBlockConstIterator STILBlock::constIterator() const {

  TRACEID("STILBlock::constIterator()",SEV_4);

  const ConstIterator iter(*this);
  return iter;

} // end STILBlockConstIterator::const_iterator


//--------------------------------------------------------------------------
//!
//!\brief   Default Constructor for a STILBlockConstIterator object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlockConstIterator::STILBlockConstIterator() :
                                           m_pBlock(NULL),
                                           m_pList(NULL),
                                           m_listIterator(),
                                           m_isValid(false)
                                           {

  TRACEID("STILBlockConstIterator::STILBlockConstIterator",SEV_4);

} // end STILBlockConstIterator::STILBlockConstIterator


//--------------------------------------------------------------------------
//!
//!\brief  Constructor a STILBlockConstIterator object from another STILBlockConstIterator
//!
//!\param  iter  STILBlockConstIterator object to construct from
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlockConstIterator::STILBlockConstIterator(const STILBlockConstIterator & iter_arg)
                               :
                               m_pBlock      (iter_arg.m_pBlock),
                               m_pList       (iter_arg.m_pList),
                               m_listIterator(iter_arg.m_listIterator),
                               m_isValid     (iter_arg.m_isValid)
                               {

  TRACEID("STILBlockConstIterator::STILBlockConstIterator",SEV_4);

} // end STILBlockConstIterator::STILBlockConstIterator


//--------------------------------------------------------------------------
//!
//!\brief  Construct given a STILBlock on which to iterate
//!
//!\param  obj STILBlock object to iterate over
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlockConstIterator::STILBlockConstIterator(const STILBlock & obj)
                               :
                               m_pBlock      (&obj),
                               m_pList       (&obj.m_entityList),
                               m_listIterator(m_pList->begin()),
                               m_isValid     (!m_pList->empty())
                               {

  TRACEID("STILBlockConstIterator::STILBlockConstIterator",SEV_4);

} // end STILBlockConstIterator::STILBlockConstIterator


//--------------------------------------------------------------------------
//!
//!\brief  Destructor for a STILBlockConstIterator object.
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILBlockConstIterator::~STILBlockConstIterator() {

  TRACEID("STILBlockConstIterator::~STILBlockConstIterator",SEV_4);

} // end STILBlockConstIterator::~STILBlockConstIterator


//--------------------------------------------------------------------------
//!
//!\brief    Const iter Assignment operator
//!
//!\param   iter Source object
//!
//!\return  (const STILBlockConstIterator&) New const iter
//!
//--------------------------------------------------------------------------
const STILBlockConstIterator & STILBlockConstIterator::operator=(const STILBlockConstIterator & iter) {

  TRACEID("STILBlockConstIterator::operator=()",SEV_4);

  m_pBlock       = iter.m_pBlock;
  m_pList        = iter.m_pList;
  m_listIterator = iter.m_listIterator;
  m_isValid      = iter.m_isValid;

  return *this;

} // end STILBlockConstIterator::operator=


//--------------------------------------------------------------------------
//!
//!\brief  Iterate to next entry in block
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILBlockConstIterator::operator++(int) {

  STILEntity  * p_prev_entity = NULL;
  STILPattern * p_pattern;
  sstring        fname;
  ULONG         thread_rc;
  ULONG         prev_list_count;

  TRACEID("STILBlockConstIterator::operator++()",SEV_4);
  //! If this iterator is still valid
  if (   (m_isValid)
      && (m_listIterator != m_pList->end()) ) {

    //! Save pointer to the current entity which will now become the previous
    //! entity
    p_prev_entity = *m_listIterator;

    //! Iterate
    m_listIterator++;

    //! If this is the end of the list
    if (m_listIterator == m_pList->end()) {

      //! If this is a "Pattern" block
      if (m_pBlock->getType() == STILBlock::Pattern) {

        //! Setup pointer to the pattern block
        p_pattern = (STILPattern *) m_pBlock;

        //! Clear the buffer area for this pattern block
        p_pattern->clear();

        //! If this pattern block still has unparsed patterns
        if (p_pattern->getParserBlocked()) {
//#ifdef __xxx__
#ifdef __xlC__
          //! Enable producer semaphore
          MSG(SEV_1,("XXX-Semaphore: enabling producer..."));
          semop(semaphoreId, &unlockProducer,1);

          //! Block on the consumer semaphore until producer has filled buffer
          //! and enabled consumer.
          MSG(SEV_1,("XXX-Semaphore: block on consumer..."));
          semop(semaphoreId, &lockConsumer, 1);

          MSG(SEV_1,("XXX-Semaphore: consumer free..."));
#else
          //! Enable producer semaphore
          MSG(SEV_1,("XXX-Semaphore: enabling producer..."));
          sem_post(&stil_producer_semaphore);

          //! Block on the consumer semaphore until producer has filled buffer
          //! and enabled consumer.
          MSG(SEV_1,("XXX-Semaphore: block on consumer..."));
          sem_wait(&stil_consumer_semaphore);

          MSG(SEV_1,("XXX-Semaphore: consumer free..."));
#endif
          //! Now re-initialize the iterator back to the beginning of the
          //! newly parsed pattern data buffer
          m_listIterator = m_pList->begin();

          //! If we still don't have any patterns entries left then
          //! we are done with this pattern block
          if (m_listIterator == m_pList->end()) {
            //! Mark this block as done
            m_isValid = false;
          }


        }
        //! Else (processed all patterns for this block)
        else {
            //! Mark this block as done
            m_isValid = false;
        }

      }
      //! Else if this is the highest-level "Main" STIL block
      //!   &     the last entry was a "Pattern" block
      else if (   (m_pBlock->getType() == STILBlock::Main)
               && (p_prev_entity->getType() == STILBlock::Pattern) ) {

        //! Setup pointer to the previous pattern block
        p_pattern = (STILPattern *) p_prev_entity;

        //! Clear the buffer area for this pattern block
        p_pattern->clear();

        //! If this pattern block still has unparsed patterns
        if (p_pattern->getParserBlocked()) {

          //! Mark this pattern to be flushed through by the parser
          p_pattern->setFlush(true);

          //! Save the # of entries in the underlying list
          prev_list_count = m_pList->size();
//#ifdef __xxx__
#ifdef __xlC__
          //! Enable producer semaphore
          MSG(SEV_1,("YYY-Semaphore: enabling producer..."));
          semop(semaphoreId, &unlockProducer,1);

          //! Block on the consumer semaphore until producer flushed through
          //! this pattern block and fills the buffer of the next pattern
          //! block.
          MSG(SEV_1,("YYY-Semaphore: block on consumer..."));
          semop(semaphoreId, &lockConsumer,1);
          MSG(SEV_1,("YYY-Semaphore: consumer free..."));
#else
          //! Enable producer semaphore
          MSG(SEV_1,("YYY-Semaphore: enabling producer..."));
          sem_post(&stil_producer_semaphore);

          //! Block on the consumer semaphore until producer flushed through
          //! this pattern block and fills the buffer of the next pattern
          //! block.
          MSG(SEV_1,("YYY-Semaphore: block on consumer..."));
          sem_wait(&stil_consumer_semaphore);
          MSG(SEV_1,("YYY-Semaphore: consumer free..."));
#endif
          //! If we now have more entries in the underlying list than we
          //! had before then we must have parsed additional entries
          //! that we must now deal with
          if (m_pList->size() > prev_list_count) {

            //! Update the underlying iterator to point to the next
            //! entry in the list
            m_listIterator = m_pList->begin();
            while (prev_list_count--) { m_listIterator++; }

          }
          //! Else not more entries left
          else {
            //! Mark this block as done
            m_isValid = false;
          }

        }
        //! Else no patterns remaining to be parse so we must be
        //! at the end of the STIL pattern blocks
        else {
          //! Mark this block as done
          m_isValid = false;
        }
      }
      //! Else (not a pattern block)
      else {
        //! Mark this block as done
        m_isValid = false;
      }
    }
  }
  //! Else Terminal error indicating invalid ++ operation
  else {
    MSG(SEV_T,("Invalid ++ operation."));
  }

} // end STILBlockConstIterator::operator++

//--------------------------------------------------------------------------
//!
//!\brief  Same as operator++ (Iterate to next entry in block)
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
void  STILBlockConstIterator::next() {
  int tmp;
  operator++(tmp);
}


//--------------------------------------------------------------------------
//!
//!\brief  Get a reference to the object the iterator is pointing to
//!
//!\param
//!
//!\return  (STILEntity&) The object referenced by the iterator
//!
//--------------------------------------------------------------------------
const STILEntity &  STILBlockConstIterator::operator*() const {

  TRACEID("STILBlockConstIterator::operator*()",SEV_4);

  if (!m_isValid) {
    MSG(SEV_T,("Invalid * operation."));
  }

  //! Ensure this STILEntity object has been copied correctly
  if ((*m_listIterator)->getLineNumber() == STILBLOCK_BAD_COPY) {
    MSG(SEV_T,("Internal Error...Bad copy of object type %d",
              (*m_listIterator)->getType()));
  }

  return **m_listIterator;

} // end STILBlockConstIterator::operator*

//--------------------------------------------------------------------------
//!
//!\brief  Same functionality as operator* (get a reference to the object the iterator is pointing to)
//!
//!\param
//!
//!\return  (STILEntity&) The object referenced by the iterator
//!
//--------------------------------------------------------------------------
const STILEntity &  STILBlockConstIterator::asEntity() const {
  return (operator*());
}


//--------------------------------------------------------------------------
//!
//!brief Initialize the STILBlockConstIterator object
//!
//!\param
//!
//!\return
//!
//-------------------------------------------------------------------------
void  STILBlockConstIterator::init() {

  TRACEID("STILBlockConstIterator::init()",SEV_4);

  m_listIterator = m_pList->begin();
  if (m_listIterator == m_pList->end()) {
    m_isValid = false;
  }
  else {
    m_isValid = true;
  }

} // end STILBlockConstIterator::init

