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
#     $Log$
#     Revision 1.1  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   regtrun.sh <testname>
#
# Purpose:
#   This script will run a single regression testcase from the
#   $STILROOT/testcases/<testname> directory, and diff the output to
#   the 'golden' results.
# *****************************************************************************

varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi

if [[ -z $1 ]]; then
  echo "Must specify test number as input."
  echo "Syntax:"
  echo "   regtrun.sh <testnum>"
  echo "aborting."
  exit 16
fi

TEST=test${1}
REGROOT=$STILROOT/testcases/$TEST

echo "Executing testcase '$TEST'"
cat $REGROOT/desc 2>/dev/null

rm    -rf $REGROOT/output
mkdir -p  $REGROOT/output
stilverify -I$REGROOT/input/$TEST.input.stil > $REGROOT/output/verify.log 2>&1
stileval   -I$REGROOT/input/$TEST.input.stil -O$REGROOT/output/evalout > $REGROOT/output/eval.log 2>&1

# For the logs, replace any specific directory names with "(dir)"so that we
#  can execute anywhere without differences.
# In the future, this may also need to take into account things like runtime,
#  date, version#, etc.
sed "s/\/.*\//(dir)/g"  $REGROOT/output/verify.log >  $REGROOT/output/verify.log.mod
sed "s/\/.*\//(dir)/g"  $REGROOT/output/eval.log >  $REGROOT/output/eval.log.mod
\mv -f $REGROOT/output/verify.log.mod $REGROOT/output/verify.log
\mv -f $REGROOT/output/eval.log.mod $REGROOT/output/eval.log

diff $REGROOT/output $REGROOT/gold > $REGROOT/diffs 2>&1
RC=$?
echo "Diff RC=$RC"
if [[ $RC -gt 0 ]]; then
  echo "Test failed. There are diffs. Check file $REGROOT/diffs"
else
  echo "Test passed. No diffs exist."
fi
exit $RC

