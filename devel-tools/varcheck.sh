#!/bin/sh
#
# $Revision$
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation
# Copyright (c) 2006 International Business Machines Corporation
# All rights reserved. This program and the accompanying materials
# are made available under the terms of the Common Public License v1.0
# which accompanies this distribution, and is available at
# http://www.opensource.org/licenses/cpl1.0.php
#
#
# Modification Log:
#     $Log: varcheck.sh,v $
#     Revision 1.3  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#     Revision 1.2  2006/01/27 17:13:48  joel1234567
#     Add CVS header
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   varcheck.sh
#
# Purpose:
#   This script does a quick check to make sure that the env is setup to run
#   the tools in the devel-tools directory. It could be enhanced to also
#   check the users PATH and LD_LIBRARY_PATH variables.
#   See 'README' file in devel-tools for info on what needs to be setup prior
#   to successfully running openstil tools.
#
# Returns:
#  0  on success
#  16 on error
# *****************************************************************************

if [[ -z $STILROOT ]]; then
  echo "STILROOT is undefined. Aborting."
  exit 16
fi

if [[ -z $STILUSER ]]; then
  echo "STILUSER is undefined. Aborting."
  exit 16
fi

exit 0

