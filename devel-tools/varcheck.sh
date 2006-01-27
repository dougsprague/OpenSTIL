#!/bin/sh
#
# $Revision$
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation
# All rights reserved. This program and the accompanying materials
# are made available under the terms of the Common Public License v1.0
# which accompanies this distribution, and is available at
# http://www.opensource.org/licenses/cpl1.0.php
#
#
# Modification Log:
#     $Log$
#     Revision 1.2  2006/01/27 17:13:48  joel1234567
#     Add CVS header
#
#
#
# *****************************************************************************/


# This is setup for me (Joel), but the defaults can be overridden at the
#  env level for another user.

# User's PATH should include a path to the 'tools' dir in order for these
#  scripts to work correctly.

if [[ -z $STILROOT ]]; then
  export STILROOT=/local/stil
  echo "STILROOT is undefined. Defaulting to $STILROOT."
fi

if [[ -z $STILUSER ]]; then
  export STILUSER=joel1234567
  echo "STILUSER is undefined. Defaulting to joel1234567."
fi

export CVS_RSH=ssh

