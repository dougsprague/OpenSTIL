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

#ifndef COMYACC_H
#define COMYACC_H


/*------------------------------- function prototypes -----------------------*/
LONG   stilcomyacc_perror(const char * errmsg, LONG  errlineno, const char * errtext, const char * errfile=NULL);

#endif /* COMYACC_H */
