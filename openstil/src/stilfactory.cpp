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

#include "stilfactory.h"

// The types of objects that can be created by this factory:
#include "stilwfcs.h"

//--------------------------------------------------------------------------
// This could be used more to help to cut down on the number of header file
//  dependencies in STIL source files if used.
// Initially just used by the entitytable object.
//--------------------------------------------------------------------------


//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity* STILFactory::createEntity(const STILEntity::Type & t)
{
  TRACEID("STILFactory::createEntity",SEV_4);

  STILEntity * pEnt;

  switch (t) {
    case STILEntity::WFCS :
      //! Create a new WFCS
      pEnt = new STILWFCS();
      break;

    default:
      MSG(SEV_S,("Internal error: unsupported entity type '%d'", t ));
      break;
  } // end type switch

  return pEnt;
}

//--------------------------------------------------------------------------
//!
//!\brief
//!
//!\param
//!
//!\return
//!
//--------------------------------------------------------------------------
STILEntity* STILFactory::cloneEntity(const STILEntity * pSrcEnt)
{
  TRACEID("STILFactory::cloneEntity",SEV_4);

  STILEntity * pDestEnt;

  switch (pSrcEnt->getType()) {
    case STILEntity::WFCS :
      STILWFCS* p_wfcs;
      //! Create a new WFCS and copy the entity contents to the new WFCS
      pDestEnt = new STILWFCS((STILWFCS&)(*pSrcEnt));
      break;

    default:
      MSG(SEV_S,("Internal error: unsupported entity type '%s'", pSrcEnt->getTypeAsString().c_str() ));
      break;
  } // end type switch

  return pDestEnt;
}

