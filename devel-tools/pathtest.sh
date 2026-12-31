#!/bin/bash
################################################################################
# Copyright (c) 2026 Douglas Sprague
# All rights reserved. This program and the accompanying materials
# are made available under the terms of the Common Public License v1.0
# which accompanies this distribution, and is available at
# http://www.opensource.org/licenses/cpl1.0.php
#
################################################################################
# Syntax:
#   pathtest.sh
#
# Purpose:
#   Check that the OpenSTIL programs cope with long paths and unusual file
#   names. Build the programs first. No environment setup is needed.
#
# Returns:
#  0  if all checks pass
#  1  if any fail
################################################################################

ROOT=$(cd "$(dirname "$0")/.." && pwd)
BIN=$ROOT/bin
export LD_LIBRARY_PATH=$ROOT/lib
FAILED=0

WORK=$(mktemp -d)
trap 'chmod 755 "$WORK/readonly"; rm -rf "$WORK"' EXIT

# check <name> <expected exit code> <directory to run in> <command...>
# A run that should succeed must also reach the end of the STIL file.
check() {
  local name=$1 want=$2 dir=$3 rc
  shift 3
  (cd "$dir" && timeout 60 "$@") > "$WORK/out" 2>&1
  rc=$?
  if [[ $rc -eq $want ]] && { [[ $want -ne 0 ]] || grep -q 'End of STIL File' "$WORK/out"; }; then
    echo "ok      $name"
  else
    echo "FAILED  $name (exit code $rc, expected $want)"
    tail -5 "$WORK/out" | cut -c1-200
    FAILED=1
  fi
}

# Make a directory whose path is over 400 characters, and fill it with STIL files
PART=$(printf 'd%.0s' {1..100})
LONG=$WORK/$PART/$PART/$PART/$PART
mkdir -p "$LONG" "$WORK/a b" "$WORK/readonly"
SAMPLE=$ROOT/testcases/samples/simple.stil
cp "$SAMPLE" "$LONG/simple.stil"
cp "$SAMPLE" "$WORK/simple.stil"
cp "$SAMPLE" "$WORK/ab"
cp "$SAMPLE" "$WORK/w x;y.stil"
gzip -c "$SAMPLE" > "$LONG/zipped.stil.gz"
gzip -c "$SAMPLE" > "$WORK/a b/it's; touch STRAY.stil.gz"

# test1 has include files, one of them by absolute path. Make a second copy with
# some of the include files compressed.
for DIR in input zipped; do
  cp -r "$ROOT/testcases/test1/input" "$LONG/$DIR"
  sed -i "s#/local/stil/samples/#$LONG/$DIR/#" "$LONG/$DIR"/includeDir/*.test
done
gzip "$LONG/zipped/stil.include4.test" "$LONG/zipped/includeDir/stil.include2.test"
chmod 555 "$WORK/readonly"

VERIFY=$BIN/stilverify
check "long absolute path"             0 "$WORK" $VERIFY "-I$LONG/simple.stil"
check "long current directory"         0 "$LONG" $VERIFY -Isimple.stil
check "includes, long current dir"     0 "$LONG/input" $VERIFY -Itest1.input.stil
check "includes, long relative path"   0 "$WORK" $VERIFY "-I${LONG#$WORK/}/input/test1.input.stil"
check "compressed, long path"          0 "$WORK" $VERIFY "-I$LONG/zipped.stil.gz"
check "compressed includes, long path" 0 "$WORK" $VERIFY "-I$LONG/zipped/test1.input.stil"
check "compressed, special characters" 0 "$WORK" $VERIFY "-I$WORK/a b/it's; touch STRAY.stil.gz"
check "two-character name"             0 "$WORK" $VERIFY -Iab
check "read-only current directory"    0 "$WORK/readonly" $VERIFY -I../simple.stil
check "stileval, long path"            0 "$WORK" $BIN/stileval "-I$LONG/simple.stil"
check "stil2wave, special characters"  0 "$WORK" $BIN/stil2wave "w x;y.stil"
check "missing file"                  16 "$WORK" $VERIFY -Imissing.stil
check "40000-character name"          16 "$WORK" $VERIFY "-I$(printf 'x%.0s' {1..40000})"

if [[ -n $(find "$WORK" -name 'STRAY*' -o -name DIRECTORYNAME) ]]; then
  echo "FAILED  files were left behind"
  FAILED=1
fi

if [[ $FAILED -eq 0 ]]; then echo "All path checks passed."; fi
exit $FAILED
