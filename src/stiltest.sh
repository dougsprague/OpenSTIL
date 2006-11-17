# *******************************************************************************
#  Copyright (c) 2006 International Business Machines Corporation
#  All rights reserved. This program and the accompanying materials
#  are made available under the terms of the Common Public License v1.0
#  which accompanies this distribution, and is available at
#  http://www.opensource.org/licenses/cpl1.0.php
#
#  Contributors:
#     Douglas Sprague - initial implementation
#
# *****************************************************************************/

############################################################################
# Test that the sample OpenSTIL apps were correctly built
############################################################################

export LD_LIBRARY_PATH=./

echo "Running stilverify..."
./stilverify -I../testcases/samples/simple.stil

echo ""
echo "Running stileval"
./stileval   -I../testcases/samples/simple.stil

exit

