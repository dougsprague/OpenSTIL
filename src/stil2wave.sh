#!/bin/sh

# Syntax:
#  stil2wave.sh <STIL Filename>

# Temporarily hardcode path to stil2wave and gtkwave:
export PATH=$PATH:/local/stil/openstil/src:/local/downloads/gtkwave-1.3.24/bin/

STILFILE=$1
if [[ -z $STILFILE ]]; then
  echo "Missing STIL filename! Aborting."
  exit 16
fi


echo "while [[ 1 ]]; do"         > /tmp/stil2wave.loop.sh
echo "  sleep 5"                 >> /tmp/stil2wave.loop.sh
echo "  tput clear"              >> /tmp/stil2wave.loop.sh
echo "  tail /tmp/stil2wave.log" >> /tmp/stil2wave.loop.sh
echo "done"                      >> /tmp/stil2wave.loop.sh
chmod 777 /tmp/stil2wave.loop.sh
xterm -e /tmp/stil2wave.loop.sh &
SUBPID=$!

# Assumes that stil2wave and gtkwave are in $PATH:
stil2wave $STILFILE 2>&1 >/tmp/stil2wave.log | gtkwave -vcd

kill -9 $SUBPID

