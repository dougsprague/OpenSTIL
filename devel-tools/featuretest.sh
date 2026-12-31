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
#   featuretest.sh [-update]
#
# Purpose:
#   Run the small STIL files in testcases/features:
#     *.stil      must evaluate to exactly the output saved in gold/. They must
#                 also give that output after being copied and written back out.
#     bad_*.stil  must stop with the expected message, not crash.
#   Normally run by "make test". No environment setup is needed.
#
#   -update replaces the saved output. Read the differences before committing.
#
# Returns:
#  0  if all checks pass
#  1  if any fail
################################################################################

ROOT=$(cd "$(dirname "$0")/.." && pwd)
BIN=$ROOT/bin
DIR=$ROOT/testcases/features
export LD_LIBRARY_PATH=$ROOT/lib
FAILED=0

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
cp "$DIR"/*.stil "$ROOT/testcases/samples/simple.stil" "$WORK"
cd "$WORK" || exit 1

ok()   { echo "ok      $1"; }
fail() { echo "FAILED  $1"; tail -5 log | cut -c1-200; FAILED=1; }

# run <expected exit code> <command...>    (a memory error or leak also gives
# the wrong exit code, when built with memory checks)
run() {
  local want=$1 rc
  shift
  timeout 60 "$@" > log 2>&1
  rc=$?
  [[ $rc -eq $want ]] || { echo "exit code $rc, expected $want" >> log; return 1; }
}

# --- Files that must evaluate correctly
for GOLD in procedure macro loops loop_in_shift call_in_loop; do
  if ! run 0 "$BIN/stileval" -I$GOLD.stil -O$GOLD; then fail "$GOLD"; continue; fi
  if [[ $1 == -update ]]; then cp $GOLD.pat1.env1 "$DIR/gold/$GOLD.out"; fi
  if diff "$DIR/gold/$GOLD.out" $GOLD.pat1.env1 >> log; then ok "$GOLD"; else fail "$GOLD"; fi

  if run 0 "$BIN/stilcopytest" $GOLD.stil &&
     run 0 "$BIN/stileval" -I$GOLD.stil_copy -Ocopy.$GOLD &&
     diff "$DIR/gold/$GOLD.out" copy.$GOLD.pat1.env1 >> log
  then ok "$GOLD, copied and written"; else fail "$GOLD, copied and written"; fi
done

# The contents of Spec and Selector blocks are not stored yet, so the written
# file is incomplete. Only check that copying works.
if run 0 "$BIN/stilcopytest" simple.stil; then ok "copy with Spec block"; else fail "copy with Spec block"; fi

# --- A pattern much longer than the pattern buffer, so that it is read in pieces
{
  sed '/^  Stop;/,$d' loops.stil
  for ((i = 0; i < 3000; i++)); do
    echo "  V { AIN=1; }"
    echo "  Loop 2 { V { AIN=0; } }"
  done
  echo "  Stop; }"
} > long.stil
if run 0 "$BIN/stileval" -Ilong.stil -Olong &&
   WANT=$(($(grep -c 'vec {' "$DIR/gold/loops.out") + 6000)) &&
   GOT=$(grep -c 'vec {' long.pat1.env1) &&
   echo "$GOT vectors, expected $WANT" >> log && [[ $GOT -eq $WANT ]]
then ok "long pattern"; else fail "long pattern"; fi

# --- Files that must be rejected with a clear message
bad() {
  if run "$2" "$BIN/stileval" -I$1.stil -Obad && grep -qF "$3" log; then ok "$1"; else fail "$1"; fi
}
bad bad_missing_procedure 16 'Failed to locate Procedure: "missing"'
bad bad_missing_macro     16 'Failed to locate MacroDef: "missing"'
bad bad_no_padding        16 'No pad WFC specified'
bad bad_syntax_in_loop    16 'Syntax Error [Line: 30]'
bad bad_unfinished        16 'Syntax Error'
bad bad_signal            16 'The symbol [NOSUCH] cannot be evaluated'
# Reported, but the exit code is still 0. It should not be.
bad bad_waveform           0 'WFC "Q" is not defined'

if [[ $FAILED -eq 0 ]]; then echo "All feature checks passed."; fi
exit $FAILED
