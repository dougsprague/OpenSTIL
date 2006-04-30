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

export LD_LIBRARY_PATH=./

echo "Running stilverify..."
./stilverify -I../testSuite/simple.stil

echo ""
echo "Running stileval"
./stileval   -I../testSuite/simple.stil

exit

