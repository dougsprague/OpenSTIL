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
 *     Revision 1.1  2006/01/12 14:24:16  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

//------------------------------- #includes ----------------------------------
#include "stilcom.h"                // global common definitions
#include "stilcomyacc.h"           // This cpp's external interface

//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : comyacc_perror                                                ³
//!³                                                                          ³
//!³ Purpose  : Output a parse error using the MSG facility.                  ³
//!³                                                                          ³
//!³ Parms    : (STRING)  Error message associated with the error.            ³
//!³            (LONG )   Line number where the error occured.                ³
//!³            (STRING)  Parsed text where the error occured.                ³
//!³            (STRING)  Optional - file name in which error occurred.       ³
//!³                                                                          ³
//!³ Returns  : (LONG ) SRC.                                                  ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
LONG  stilcomyacc_perror(const char * errmsg, LONG  errlineno, const char * errtext, const char * errfile) {

  TRACEID("stilcomyacc_perror",SEV_1); // Write trace MSG, Define local SRC = 0

  if (!strcmp(errmsg,"syntax error")) {
    if (errfile) {
      MSG(SEV_S,("Parsing error detected in file: %s",errfile));
    }
    MSG(SEV_T,("Syntax Error [Line: %d] : Found unexpected token '%s'",
              errlineno,errtext));
  }
  else {
    MSG(SEV_T,("%s [Line: %d] : '%s'",errmsg,errlineno,errtext));
  }

  return(SRC);

} // end comyacc_perror

