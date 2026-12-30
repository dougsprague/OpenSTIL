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

// Shell command that writes the uncompressed contents of a .gz file to stdout
sstring gunzip_cmd(const sstring & filename);

#endif

