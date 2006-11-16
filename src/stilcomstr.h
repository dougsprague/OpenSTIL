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

#ifndef COMSTR_H
#define COMSTR_H

#include "stilcom.h"    // Common defines, typedefs
#include <string>
#include <assert.h>     // Assertion interface


//---------------------------------------------------------------------------
//!\brief Some common string functionality
//!
//---------------------------------------------------------------------------
#define NUM_STR(l) num_str((l));

typedef std::string sstring;

sstring num_str(int l);

#endif

