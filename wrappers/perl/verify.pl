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
$file="test.stil";
#$file="incfile";
$s->open(OSWpl::chars2STR($file), $OSWpl::STIL::OPEN_READ);
$s->verify();
$s->close();

# ----- Delete everything -----

print "\nGuess I'll clean up now\n";

# Note: this invokes the virtual destructor

$s->DESTROY();

print "Goodbye\n";
