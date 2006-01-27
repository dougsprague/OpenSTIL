#!/bin/sh

# This is setup for me (Joel), but the defaults can be overridden at the
#  env level for another user.

# User's PATH should include a path to the 'tools' dir in order for these
#  scripts to work correctly.

if [[ -z $STILROOT ]]; then
  export STILROOT=/local/stil
  echo "STILROOT is undefined. Defaulting to $STILROOT."
fi

if [[ -z $STILUSER ]]; then
  export STILUSER=joel1234567
  echo "STILUSER is undefined. Defaulting to joel1234567."
fi

export CVS_RSH=ssh

