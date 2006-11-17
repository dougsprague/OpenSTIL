#!/bin/sh

# This will update the users UML doc directory.

# The STIL-UML files are stored on the SF server in the
# 'htdocs/stiluml' as a "repository",
#  but they are viewed in the gen/stiluml dir.
# The thought is that at
#  some point they will be automatically generated from the src files
#  (like what is currently done for the doxygen output)
#  into the 'gen/stiluml' dir.
# If this never happens, maybe at some point we should put the uml into
#  the SVN repository instead of just storing them on some
#  remote server directory...

echo "Updating the OpenSTIL UML files..."

FTPBATCH=/tmp/ftpbatch
echo "cd /home/groups/o/op/openstil/htdocs/stiluml" > $FTPBATCH
echo "lcd $STILROOT/docs/gen/stiluml" >> $FTPBATCH
echo "mget *" >> $FTPBATCH

sftp -b $FTPBATCH $STILUSER@shell.sourceforge.net

echo RC=$?

