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


#ifndef STILFACTORY_H
#define STILFACTORY_H

#include "stilentity.h"

//---------------------------------------------------------------------------
//!\brief  STILFactory Class Interface
//!
//! This class can be used to create new stilentities and clone existing
//!  entities as pointers. This can help to remove 'switch' statements where
//!  objects are allocated (via 'new', based on STIL::Type) and can also help
//!  to potentially remove some file dependencies in other files by keeping
//!  all of the different include'd files isolated here in the factory's file
//!  dependencies.
//---------------------------------------------------------------------------
class STILFactory {

  public:

    // - Create a new entity of the named type
    static STILEntity* createEntity(const STILEntity::Type & t);

    // - Create a new entity of the parameter type and (deep) copy the contents
    static STILEntity* cloneEntity(const STILEntity *);

};


#endif
