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
#     $Log: doxupdate.sh,v $
#     Revision 1.6  2006/05/17 15:02:58  joel1234567
#     Point at the new CVS server
#
#     Revision 1.5  2006/02/22 20:04:42  joel1234567
#     Added comment
#
#     Revision 1.4  2006/02/08 02:59:06  joel1234567
#     *** empty log message ***
#
#     Revision 1.3  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   doxupdate.sh
#
# Purpose:
#   This script will pull the openstil files from the SF CVS tree into temp space,
#   re-run doxygen on the files, tar up the doxygen output and ship it back up
#   to the SF homepage server, and finally uncompress it.
#   It could be added to a nightly cronjob, or for now I run it manually.
# *****************************************************************************

set -x


# Reset STILROOT to some temp value here...
export STILROOT=/tmp/stil
mkdir -p $STILROOT

varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi

# This assumes auto-authentication has been setup for ssh.
# This can be done by running
#    ssh-keygen -t dsa -C "USERNAME@shell.sourceforge.net"
# Leave the passphrase blank when prompted.
# This will generate a public key in
#   /afs/btv.ibm.com/u4/jwheeler/.ssh/id_dsa.pub (the default)
# This key contained in this file must be entered on the "Account" page within
#  the sourceforge.net website. It will be uploaded to the CVS & Shell servers
#  at sourceforge within 10-30 minutes.
#
# (note: an alternate file could be created instead of the default, if
#   necessary, but ssh will need to be invoked with the -i flag, as
#   "ssh -i <alternate_file>)
#

# Always grab everything to the last possible date (if todays date is used, it
#  will not pick up the changes made today- so run to end of the year)
cd $STILROOT
rm -rf $STILROOT/openstil
#CVS_RSH=ssh cvs -z3 -d:ext:joel1234567@openstil.cvs.sourceforge.net:/cvsroot/openstil export -D $(date +%Y-12-31) openstil
svn export https://svn.sourceforge.net/svnroot/openstil/trunk/openstil openstil
if [[ $? -gt 0 ]]; then
  echo "Error grabbing openstil module. Aborting."
  exit 16
fi

# Run the script to execute doxygen for OpenSTIL
$STILROOT/openstil/docs/dox/doxit.sh

tar -hcvf- -C $STILROOT/openstil/docs/dox/gen html  | gzip > $STILROOT/openstil-html.tar.gz

# Remove the old documentation
ssh $STILUSER@shell.sourceforge.net rm -rf /home/groups/o/op/openstil/htdocs/dox/*
ssh $STILUSER@shell.sourceforge.net mkdir /home/groups/o/op/openstil/htdocs/dox/gen

# We've just downloaded the latest index.html file from SNV, now we want to
#  upload it to the SF-OpenSTIL homepage (in case it's changed).
# !! Actually, this should do a 'find' of all .html files under the 'docs' dir,
#  and update all of them !! Or, maybe just upload all new files that are
#  updated in SVN under 'docs' (as long as they're in SVN, it might be OK?)
FTPBATCH=$STILROOT/ftpbatch
echo "cd /home/groups/o/op/openstil/htdocs/dox/gen" > $FTPBATCH
echo "lcd $STILROOT" >> $FTPBATCH
echo "put openstil-html.tar.gz" >> $FTPBATCH
echo "cd /home/groups/o/op/openstil/htdocs" >> $FTPBATCH
echo "lcd $STILROOT/openstil/docs" >> $FTPBATCH
echo "put index.html" >> $FTPBATCH

sftp -b $FTPBATCH $STILUSER@shell.sourceforge.net

ssh $STILUSER@shell.sourceforge.net "cd /home/groups/o/op/openstil/htdocs/dox/gen; tar -xzvf openstil-html.tar.gz"


