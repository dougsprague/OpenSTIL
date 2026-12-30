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
#     $Log: srcpkgit.sh,v $
#     Revision 1.4  2006/05/17 15:02:58  joel1234567
#     Point at the new CVS server
#
#     Revision 1.3  2006/02/07 20:35:46  joel1234567
#     Tool updates, added initial regressions
#
#     Revision 1.2  2006/01/27 17:13:48  joel1234567
#     Add CVS header
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation

# *****************************************************************************
# Syntax:
#   srcpkgit.sh <tag> <release>
#
# Purpose:
#   This script package up a tar.gz of the 'openstil' module for distribution
#   on the openstil SF page.
#   (*) See Usage below
#
# *****************************************************************************


TAG=$1
RELEASE=$2

# (*) Usage:
if [[ -z $TAG || -z $RELEASE ]]; then
  echo "Need TAG and RELEASE values on the command line!!"
  echo
  echo "Syntax:"
  echo "   srcpkgit.sh <tag> <release>"
  echo
  echo " where <tag> is the CVS tag to retrieve files from, and"
  echo "       <release> is the name given to the created package."
  echo " Ex:  srcpkgit.sh v1_0_1 1.01-1"
  echo "       This pulls all files with the CVS tag 'v1_0_1',"
  echo "        and creates an output source package named openstil-1.01-1.tar.gz"
  exit 16
fi

varcheck.sh
if [[ $? -gt 0 ]]; then
  exit 16
fi


# This creates a new branch
svn copy \
  https://svn.sourceforge.net/svnroot/openstil/trunk \
  https://svn.sourceforge.net/svnroot/openstil/branches/$TAG \
  -m "Creating branch $TAG"


####### THIS NEEDS TO BE MODIFIED TO USE A NEW CONFIG FILE FOR PKGING, WHICH
####### CAN SPECIFY ONLY THE DIRECTORIES TO RELEASE IN THE PKG, NOW THAT THERE
####### IS A NEW DIRECTORY STRUCTURE (WITHOUT EVERYTHING UNDER 'OPENSTIL' SUBDIR)

PKG=$(date +%m%d%y)
mkdir -p $STILROOT/pkgs
rm -rf $STILROOT/pkgs/srcpkg_${PKG}
mkdir -p $STILROOT/pkgs/srcpkg_${PKG}
cd $STILROOT/pkgs/srcpkg_${PKG}
svn export -r HEAD https://svn.sourceforge.net/svnroot/openstil/trunk
ln -sf trunk openstil
if [[ $? -gt 0 ]]; then
  echo "Error getting files from CVS. Maybe you used the wrong tag? Aborting."
  exit 16
fi

cd ..
tar -hcvf- -C $STILROOT/pkgs/srcpkg_${PKG} openstil  | gzip > $STILROOT/pkgs/srcpkg_${PKG}/openstil-${RELEASE}.tar.gz

# clean up the exported version now that its been tarred up
rm -rf srcpkg_${PKG}/openstil

echo "anonymous" > /tmp/ftp.cmds
echo "" >> /tmp/ftp.cmds
echo "cd /incoming" >> /tmp/ftp.cmds
echo "bin" >> /tmp/ftp.cmds
echo "put $STILROOT/pkgs/srcpkg_${PKG}/openstil-${RELEASE}.tar.gz openstil-${RELEASE}.tar.gz" >> /tmp/ftp.cmds
echo "When prompted for your password, just hit enter (or enter your email address)"

ftp upload.sourceforge.net < /tmp/ftp.cmds

echo "Now you need to update the pkg on the SF site."
echo "Go to Admin->FileReleases on the OpenSTIL webpage to release the new pkg."

echo
echo "Be sure to update ChangeLog and any RELEASE_NOTES as well!!"
