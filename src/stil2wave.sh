#!/bin/sh

# Syntax:
#  stil2wave.sh <STIL Filename>

# Use deafults for STILROOT, GTKWAVEROOT unless explicitly set in user's env.
STILROOT=${STILROOT:-"/local/stil/trunk"}
GTKWAVEROOT=${GTKWAVEROOT:-"/usr/local/bin"}

# Temporarily hardcode path to stil2wave and gtkwave:
export PATH=$PATH:$STILROOT/src:$STILROOT/bin:$GTKWAVEROOT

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

