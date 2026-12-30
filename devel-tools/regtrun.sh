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
#     $Log: regtrun.sh,v $
#     Revision 1.4  2006/05/17 15:02:58  joel1234567
#     Point at the new CVS server
#
#     Revision 1.3  2006/02/22 19:31:13  joel1234567
#     Minor fixes
#
#     Revision 1.2  2006/02/08 02:59:06  joel1234567
#     *** empty log message ***
#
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

# Work on a copy of the input, so that the absolute include path used by the
# testcase can be pointed at wherever this source tree lives.
WORK=$(mktemp -d)
trap '\rm -rf "$WORK"' EXIT
cp -r $REGROOT/input $WORK/input
grep -rl '/local/stil/samples/' $WORK/input | xargs -r sed -i "s#/local/stil/samples/#$WORK/input/#g"
$DEBUG stilverify -I$WORK/input/$TEST.input.stil > $REGROOT/output/verify.log 2>&1
$DEBUG stileval   -I$WORK/input/$TEST.input.stil -O$REGROOT/output/evalout > $REGROOT/output/eval.log 2>&1

# For the logs, replace any specific directory names with "(dir)"so that we
#  can execute anywhere without differences.
# In the future, this may also need to take into account things like runtime,
#  date, version#, etc.
sed "s/\/.*\//(dir)/g"  $REGROOT/output/verify.log >  $REGROOT/output/verify.log.mod
sed "s/\/.*\//(dir)/g"  $REGROOT/output/eval.log >  $REGROOT/output/eval.log.mod
\mv -f $REGROOT/output/verify.log.mod $REGROOT/output/verify.log
\mv -f $REGROOT/output/eval.log.mod $REGROOT/output/eval.log

\rm -f $REGROOT/diffs
MAXRC=0

if [[ ! -d $REGROOT/gold ]]; then
  echo "WARNING: GOLD directory does not exist!! No files were be compared." >> $REGROOT/diffs
  MAXRC=1
fi

FILES_GOLD=$(ls -1 $REGROOT/gold)
let FILE_COUNT="$(ls -1 $REGROOT/gold | wc -l)"
if [[ $FILE_COUNT -eq 0 ]]; then
  echo "WARNING: GOLD directory is empty!! No files were be compared." >> $REGROOT/diffs
  MAXRC=1
fi


for FILE in $FILES_GOLD; do

  echo "-----------------------------------------------------" >> $REGROOT/diffs
  echo "FILE=$FILE" >> $REGROOT/diffs

  # Get the filesizes
  FILESIZE_GOLD=$(stat -c %s $REGROOT/gold/$FILE 2>/dev/null)
  FILESIZE_OUT=$(stat -c %s $REGROOT/output/$FILE 2>/dev/null)

  # Protect running diff against files > 50M - can use a lot of memory...
  if [[ $FILESIZE_GOLD -gt 50000000 || $FILESIZE_OUT -gt 50000000 ]]; then
    # If files are large, use cksum instead of diff
    CKSUM_GOLD=$(cksum $REGROOT/gold/$FILE | cut -f1 -d' ')
    CKSUM_OUT=$(cksum $REGROOT/output/$FILE | cut -f1 -d' ')
    if [[ $CKSUM_GOLD -ne $CKSUM_OUT ]]; then
      echo "cksum shows differences exist. Check output (files are too large to show here)" >> $REGROOT/diffs
      RC=16
    fi
  else
    # If files are small, just do a diff
    diff $REGROOT/output/$FILE $REGROOT/gold/$FILE >> $REGROOT/diffs
    RC=$?
  fi

  if [[ $RC -eq 0 ]]; then
    echo "Files match." >> $REGROOT/diffs
  fi
  # Save the maxrc
  if [[ $RC -gt $MAXRC ]]; then
    MAXRC=$RC
  fi

done

echo "Diff RC=$MAXRC"
if [[ $MAXRC -gt 0 ]]; then
  echo "Test failed. There are diffs. Check file $REGROOT/diffs"
else
  echo "Test passed. No diffs exist."
fi
exit $MAXRC

