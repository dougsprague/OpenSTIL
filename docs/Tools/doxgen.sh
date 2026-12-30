#!/bin/bash
if [[ -z $STILROOT ]]; then
  echo "Environment variable STILROOT must be set prior to execution."
  echo "It needs to be set to the directory in which the 'openstil' directory exists."
  echo "For example, if openstil is in /tmp/mystil/openstil, then you can execute"
  echo "   STILROOT=/tmp/mystil doxit.sh"
  exit 16
fi

DOX=$STILROOT/docs/gen/dox
LOG=$STILROOT/logs/stildox.log
CONFIG=$STILROOT/docs/Tools/stildox.config

echo "Running doxygen..."
doxygen $CONFIG > $LOG 2>&1
echo "Doxygen complete. RC=$?. Log in $LOG"


# Add links to the STILEval code example
sed "s/<p>/<p>\n\n<b>Programming example:<\/b> <a href=..\/..\/..\/stilevaldoc\/stilevaldoc.html>STILEval<\/a>\n/g" \
  $DOX/html/index.html \
   > $DOX/html/index.html.new
mv $DOX/html/index.html.new $DOX/html/index.html

echo "Output at $DOX/html/index.html"



