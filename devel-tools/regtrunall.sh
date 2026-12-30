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
#     $Log: regtrunall.sh,v $
#     Revision 1.1  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   regtrunall.sh
#
# Purpose:
#   This script will run all of the regression tests that can be found in the
#   $STILROOT/testcases directory.
#   It will create a $STILROOT/regress/<date> directory with the results of
#   the regression comparisons in HTML.
#
# *NOTE:
#   A public testcases directory exists for download from SVN.
#   In the case that testcases must be run from a private area (for sample
#   STIL files that can't be released to the public), you should just be able
#   to create your own <private-dir>/testcases directory, with sample tests in
#   it, and the execute:
#      STILROOT=<private-dir> regtrunall.sh
#
# *****************************************************************************

varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi

. regtvars.sh

# This makes the assumption that the 'testcases' dir is at the same root as the
#  rest of the modules. That may not be the case... For now, run with it.
TESTCASEDIR=$STILROOT/testcases
cd $TESTCASEDIR

HTMLPAGE=$HTMLDIR/results.regressions.html
echo "<html><body>" > $HTMLPAGE
echo "<center>" >> $HTMLPAGE
echo "<a href=\"http://sourceforge.net\"><img src=\"http://sflogo.sourceforge.net/sflogo.php?group_id=155779&amp;type=1\" width=\"88\" height=\"31\" border=\"0\" alt=\"SourceForge.net Logo\" /></a>" >> $HTMLPAGE
echo "</center><hr>" >> $HTMLPAGE

TESTS=$(ls -1d test* | grep -v sh)
for TEST in $TESTS; do
  TESTNUM=${TEST##test}
  echo "Running testcase #${TESTNUM} ($TESTCASEDIR/$TEST) ..."
  regtrun.sh ${TESTNUM}
  RC=$?
  if [[ $RC -gt 0 ]]; then
    echo "Test failed."
    echo "<font color=red>Test #${TESTNUM} failed.</font>" >> $HTMLPAGE
    echo "<a href=../out/$TEST.diffs> View Diffs </a><br>" >> $HTMLPAGE
    cp $STILROOT/testcases/$TEST/diffs $RESULTSDIR/$TEST.diffs
  else
    echo "Test passed."
    echo "<font color=green>Test #${TESTNUM} passed</font><br>" >> $HTMLPAGE
  fi
  echo

done

echo "</body></html>" >> $HTMLPAGE

echo "Regression results in $HTMLPAGE"


