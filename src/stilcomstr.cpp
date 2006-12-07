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


#include "stilcom.h"
#include "stilcomstr.h"

sstring num_str(int l)
{
  TRACEID("STILStr::num_str ", SEV_5);

  static char buff[1024];
  sprintf(buff, "%d", l);
  sstring temp(buff);
  return temp;
}


