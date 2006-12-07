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

#ifndef STILTermination_H
#define STILTermination_H

// - Termination attribute
enum STILTermination {
  UndefinedTermination,  //!< Never set
  TerminateHigh,         //!< high
  TerminateLow,          //!< low
  TerminateOff,          //!< off
  TerminateUnknown       //!< unknown (actual state, not an undefined)
};

#endif
