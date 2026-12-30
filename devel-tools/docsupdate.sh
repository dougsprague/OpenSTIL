#!/bin/bash
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation
#
# Copyright (c) 2006 International Business Machines Corporation
# All rights reserved. This program and the accompanying materials
# are made available under the terms of the Common Public License v1.0
# which accompanies this distribution, and is available at
# http://www.opensource.org/licenses/cpl1.0.php
#
################################################################################# Copyright (c) 2006 International Business Machines Corporation


# *****************************************************************************
# Syntax:
#   doxupdate.sh
#
# Purpose:
#   This script will update the doxygen HTML on the server.
#   It will go to $STILROOT/docs dir and then run doxygen on the src files.
#   It will then compress/tar up the doxygen output and ship it back up
#   to the SF homepage server, and finally uncompress it at the server.
# *****************************************************************************

set -x

. ./varcheck.sh
if [ -z "$STILUSER" ]; then
  echo "STILUSER is undefined. Aborting."
  exit 16
fi

# Run the script to execute doxygen for OpenSTIL
cd $STILROOT/docs/Tools
./doxgen.sh
./stilumlgen.sh

tar -hcvf- -C $STILROOT docs \
  | gzip > /tmp/openstil-html.tar.gz

# Remove the old documentation
ssh $STILUSER@shell.sourceforge.net rm -rf /home/groups/o/op/openstil/htdocs/docs

# Now ship the docs up to the server and uncompress
# ** NOTE: In 'htdocs' (the base openstil web directory) on the server,
#          the 'index.html' file is really a symbolic link to 'docs/index.html'.
#          That way, we can keep updating the web info without effecting the
#          contents of the base directory.
FTPBATCH=/tmp/ftpbatch
echo "cd /home/groups/o/op/openstil/htdocs" > $FTPBATCH
echo "lcd /tmp" >> $FTPBATCH
echo "put openstil-html.tar.gz" >> $FTPBATCH

sftp -b $FTPBATCH $STILUSER@shell.sourceforge.net

ssh $STILUSER@shell.sourceforge.net "cd /home/groups/o/op/openstil/htdocs; tar -xzvf openstil-html.tar.gz"


