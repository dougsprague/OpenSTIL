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
#     $Log: regtupdate.sh,v $
#     Revision 1.4  2006/05/17 15:02:58  joel1234567
#     Point at the new CVS server
#
#     Revision 1.3  2006/02/22 20:04:28  joel1234567
#     Added auto-download of testcases
#
#     Revision 1.2  2006/02/07 20:39:24  joel1234567
#     *** empty log message ***
#
#     Revision 1.1  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   regtupdate.sh
#
# Purpose:
#   This script will
#   - pull the openstil files from the SF SVN tree into temp space,
#   - run make on the source files,
#   - download & run all regressions,
#   - create html for the build/regress results and ship to SF/Openstil homepage.
#   It is run with a nightly cronjob, or can also be executed at the command line.
# *****************************************************************************

# Reset STILROOT to some temp value here...
export STILROOT=/tmp/stil/trunk
mkdir -p $STILROOT

if [ -z "$STILUSER" ]; then
  echo "STILUSER is undefined. Aborting."
  exit 16
fi

varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi

. regtvars.sh
export CVS_RSH=ssh

# This assumes auto-authentication has been setup for ssh.

# Comment out to skip the download (for testing):
#DOWNLOAD=TRUE
if [[ "$DOWNLOAD" = "TRUE" ]]; then
  # Always grab everything to the last possible date (if todays date is used, it
  #  will not pick up the changes made today- so run to end of the year)
  rm -rf $STILROOT
  mkdir -p $STILROOT
  cd $STILROOT
  #cvs -z3 -d:ext:joel1234567@openstil.cvs.sourceforge.net:/cvsroot/openstil export -D $(date +%Y-12-31) openstil
  svn export https://svn.sourceforge.net/svnroot/openstil/trunk
else
  echo "Skipping download."
fi

cd $STILROOT/src
echo "Executing gmake..."
MAKELOG=$RESULTSDIR/make.log
HTMLPAGE=$HTMLDIR/results.summary.html
gmake > $MAKELOG 2>&1
RC=$?
echo RC=$RC

echo "<html><body><center>" > $HTMLPAGE
echo "<a href=\"http://sourceforge.net\"><img src=\"http://sflogo.sourceforge.net/sflogo.php?group_id=155779&amp;type=1\" width=\"88\" height=\"31\" border=\"0\" alt=\"SourceForge.net Logo\" /></a>" >> $HTMLPAGE
echo "</center><hr>" >> $HTMLPAGE
if [[ $RC -gt 0 ]]; then
  echo "<font color=red>Compile failed. </font> RC=$RC" >> $HTMLPAGE
  echo "<br>Regressions will not be executed." >> $HTMLPAGE
else
  echo "<font color=green>Compile was successful.</font> RC=$RC" >> $HTMLPAGE

fi

echo "<br>View the <a href=../out/make.log>build log</a><br>" >> $HTMLPAGE

# If successful,
if [[ $RC -eq 0 ]]; then
  # download all of the regression tests from CVS
  #cd $STILROOT && cvs -f -d :ext:joel1234567@openstil.cvs.sourceforge.net:/cvsroot/openstil export -D $(date +%Y-12-31) testcases
  cd $STILROOT && svn export https://svn.sourceforge.net/svnroot/openstil/trunk/testcases testcases

  # and then run all the regression tests
  regtrunall.sh
  echo "<br><a href=results.regressions.html>Regression results</a><br>" >> $HTMLPAGE
fi

# Add link to regress.sh page
echo "</body></html>" >> $HTMLPAGE

echo "Summary of all results in $HTMLPAGE"

tar -hcvf- -C $STILROOT/regress $DATE  | gzip > $STILROOT/regress.tar.gz

FTPBATCH=$STILROOT/regress/ftpbatch
echo "cd /home/groups/o/op/openstil/htdocs/regress" > $FTPBATCH
echo "lcd $STILROOT" >> $FTPBATCH
echo "put regress.tar.gz" >> $FTPBATCH

sftp -b $FTPBATCH $STILUSER@shell.sourceforge.net

ssh $STILUSER@shell.sourceforge.net "cd /home/groups/o/op/openstil/htdocs/regress; tar -xzvf regress.tar.gz"
ssh $STILUSER@shell.sourceforge.net rm /home/groups/o/op/openstil/htdocs/regress/regress.tar.gz

# remove regress which are 14 days old
ssh $STILUSER@shell.sourceforge.net "find /home/groups/o/op/openstil/htdocs/regress  -name '??????' -atime +14 -exec \rm -rf {} \;"

HTMLCONTENTS=$STILROOT/regress/contents.html
echo "<html><body><center>" > $HTMLCONTENTS
echo "<a href=\"http://sourceforge.net\"><img src=\"http://sflogo.sourceforge.net/sflogo.php?group_id=155779&amp;type=1\" width=\"88\" height=\"31\" border=\"0\" alt=\"SourceForge.net Logo\" /></a>" >> $HTMLCONTENTS
echo "</center><hr>" >> $HTMLCONTENTS
echo "Results for $SYS:<br>" >> $HTMLCONTENTS

echo "Getting remote list of entries..."
DIRS=$(ssh joel1234567@shell.sourceforge.net "ls -1d /home/groups/o/op/openstil/htdocs/regress/??????")
echo "Dirs=$DIRS"
for DIR in $DIRS; do
  echo "<a href=${DIR##/*/}/$SYS/html/results.summary.html>${DIR##/*/}</a><br>" >> $HTMLCONTENTS
done
echo "</body></html>" >> $HTMLCONTENTS

echo "cd /home/groups/o/op/openstil/htdocs/regress" > $FTPBATCH
echo "lcd $STILROOT/regress" >> $FTPBATCH
echo "put contents.html" >> $FTPBATCH
sftp -b $FTPBATCH $STILUSER@shell.sourceforge.net

