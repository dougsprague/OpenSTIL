#!/usr/bin/perl

# file: runme.pl

# This file illustrates the low-level C++ interface
# created by SWIG.  In this case, all of our C++ classes
# get converted into function calls.

use OSWpl;

# ----- Object creation -----

print "Creating a STIL object:\n";
$s = new OSWpl::STIL();
print "    Created STIL $c\n";

# ----- Call some methods -----
$file="/local/stil/samples/stil.simplescan";
#$s->open($file, 1, 20); # OPEN_READ==1, STIL_DEFAULT_PAT_BUF_SIZE=20
#$s->open($file); # OPEN_READ==1, STIL_DEFAULT_PAT_BUF_SIZE=20
#$s->ropen($file);
OSWpl::ropen($file, $s);
$s->verify();
$s->close();

# ----- Delete everything -----

print "\nGuess I'll clean up now\n";

# Note: this invokes the virtual destructor

$s->DESTROY();

print "Goodbye\n";
