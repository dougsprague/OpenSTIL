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
#     $Log: regtvars.sh,v $
#     Revision 1.1  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation

# *****************************************************************************
# Syntax:
#   regtvars.sh
#
# Purpose:
#   This script will setup some variables used for regression tests and
#   setup the dirs necessary to run them.
# *****************************************************************************



DATE=$(date +%m%d%y)
REGRESSDIR=$STILROOT/regress/$DATE
SYS=$(uname -s)
if [[ $SYS = Linux ]]; then
  SYS=${SYS}$(uname -r)
elif [[ $SYS = AIX ]]; then
  SYS=${SYS}$(uname -v)$(uname -r)
else
  SYS=${SYS}unknown
fi

HTMLDIR=$REGRESSDIR/$SYS/html
RESULTSDIR=$REGRESSDIR/$SYS/out

mkdir -p $HTMLDIR
mkdir -p $RESULTSDIR

