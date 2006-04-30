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
#     Revision 1.2  2006/01/27 16:53:23  joel1234567
#     Fixed CVS header
#
#
# *****************************************************************************/

if [[ -z $STILROOT ]]; then
  echo "Environment variable STILROOT must be set prior to execution."
  echo "It needs to be set to the directory in which the 'openstil' directory exists."
  echo "For example, if openstil is in /tmp/mystil/openstil, then you can execute"
  echo "   STILROOT=/tmp/mystil doxit.sh"
  exit 16
fi

DOX=$STILROOT/openstil/docs/dox
LOG=stildox.log
echo "Running doxygen..."
cd $DOX
doxygen stildox.config > $LOG 2>&1
echo "Doxygen complete. RC=$?. Log in $DOX/$LOG"

# Add links to the STILEval code example
sed "s/<p>/<p>\n\n<b>Programming example:<\/b> <a href=stilevaldoc.html>STILEval<\/a>\n/g" gen/html/index.html > gen/html/index.html.new
mv gen/html/index.html.new gen/html/index.html

cp -p stilevaldoc/* gen/html
echo "Output at $DOX/gen/html/index.html"



