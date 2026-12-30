#!/bin/bash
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
#     $Log: regtclean.sh,v $
#     Revision 1.1  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation

# *****************************************************************************/
# Syntax:
#   regtclean.sh
#
# Purpose:
#   This script will clean out the latest output results of any regressions
#   that were executed.
# *****************************************************************************/


varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi

cd $STILROOT/testcases
DIRS=$(ls -1d test* | grep -v sh)
for DIR in $DIRS; do
  echo "Cleaning $DIR..."
  rm -rf $DIR/output
  rm -f  $DIR/diffs
done

echo "Cleanup complete."

