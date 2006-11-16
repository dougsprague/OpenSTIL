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
 *     Revision 1.2  2006/01/12 22:30:25  dsprague
 *     *** empty log message ***
 *
 *     Revision 1.1  2006/01/12 21:12:45  dsprague
 *     Rename stilverifymain.cpp to stilverify.cpp
 *
 *     Revision 1.1.1.1  2006/01/10 18:53:41  joel1234567
 *     Initial checkin
 *
 *
 *****************************************************************************/

//-----------------------------------------------------------------------
// Sample file to verify a STIL file to check out the STIL read/write APIs
//-----------------------------------------------------------------------

#include "stilcom.h"
#include "stil.h"

#include "stilcomstr.h"


int   main(LONG  argc, char *argv[]) {

  TRACEID("stilverify",SEV_2);

  LONG            i;
  sstring          stil_infile;
  STIL            stil_in;           // STIL file to read in
  LONG            buf_pat_stmts_size = -1;  // Unspecified

  //! Process all of the input parameters except the "function name"
  for (i=1; i<argc; i++) {

    // all arguments are of the form: -#x...x
    //   where: -     : delimiter
    //          #     : parameter type designator
    //          x...x : parameter value
    switch (argv[i][1]) { // key on the parameter type designator
      case 'a' : com_abortrc(argv[i]);          // set abort RC
                 break;
      case 'd' : com_debuglevel(argv[i]);       // set debug level
                 break;
      case 'b' : buf_pat_stmts_size =           // set # of patterns stmts
                     atol(argv[i]+2);           // to be buffered (0=nobuf)
                 break;
      case 'I' : stil_infile = &argv[i][2];     // drop "-I"
                 break;
      default  : MSG(SEV_E,("Invalid parameter for STIL Format : %s",argv[i]));
    } // switch

//  } // end else '-' argument

  } // for all arguments

  //! Open the stil file (with or without command line buffer size)
  if (buf_pat_stmts_size == -1) {
    stil_in.open (stil_infile,STIL::OPEN_READ);
  }
  else {
    stil_in.open (stil_infile,STIL::OPEN_READ,buf_pat_stmts_size);
  }

  //! Call "verify()" method to iterate through entire STIL file checking
  //! for syntax & semantics errors.
  stil_in.verify();


} // end main

