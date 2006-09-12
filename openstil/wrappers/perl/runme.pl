#!/usr/bin/perl

## file: runme.pl
#
#use OSWpl;
#use strict;
#
## This file illustrates the C++ interface created by SWIG.
#stilExample();

print "hi\n";

######################################################################
sub stilExample
{

  #my $file="/local/stil/svn/openstil/testSuite/simple.stil";
  #my $pattName = "\"testpat1\"";

  my $file="Z:/v1/stil/testcases/test24pr/input/test24pr.input.stil";
  my $pattName = "scan_loads";

  #my $file="/local/stil/samples/perf/tilperf1stilgz";
  #my $pattName = "\"__pattern__\"";


  # ----- Object creation -----
  my $stil = new OSWpl::STIL();

  # ----- Call some methods -----
  $stil->open(string($file), $OSWpl::STIL::OPEN_READ);

  # ----- Example of how to iterate thru a block (in this case, Signals)
  my $maxid = processSignals($stil);

  # ------- create an eval engine to load the context of the named pattern
  my $evaleng = getEvalEngine($stil, $pattName);

  # ------- get the named Pattern block
  my $pattern = getPattern($stil, $pattName);

  # ------- evaluate the vectors in the Pattern block, in the current context
  if (!defined($pattern)) { terminate("No pattern found."); }
  processPattern($evaleng, $pattern, $maxid);

  # ----- Delete everything -----
  msg("");
  info("Guess I'll clean up now");
  $evaleng->DESTROY();
  $stil->close();
  $stil->DESTROY();

  msg("Goodbye");

}

######################################################################
sub processSignals
{
  my ($stil) = @_;

  my $maxid = 0;
  my $signals = $stil->getSignals();
  my $sigcnt = long($signals->getCount());

  info("There are $sigcnt signals that have been loaded.");
  info("They are on line ".long($signals->getLineNumber()));
  msg(chars($signals->getParseInfo()));;

  my $sigiter = $signals->iterator();
  my $ent;
  my $type;
  my $currcnt = 0;
  while ($sigiter->isValid()) {

    $ent = $sigiter->asEntity();
    $type = $ent->getType();

    if ($type == $OSWpl::STILEntity::Signal) {
      my $name = $ent->getName();

      my $signal = OSWpl::STIL_SIGNAL($ent);
      my $id = long($signal->getID());
      if ($id > $maxid) { $maxid = $id; }
      msg("  type=Signal, sig[".$currcnt."] = ".chars($name).", ID=$id");
      $currcnt += 1;
    }
    else {
      msg("  type=??");
    }
    $sigiter->next();
  }

  return $maxid;
}

######################################################################
sub getEvalEngine
{
  my ($stil, $pattName) = @_;

  my $evaleng = new OSWpl::STILEvalEngine();
  info("Loading up an eval engine for $pattName ...");
  $evaleng = $stil->getEvalEngine(string($pattName), LONG(1));
  if (! defined $evaleng) {
    terminate("Error loading evalengine!!!");
  }
  return $evaleng;
}


######################################################################
sub getPattern
{
  my ($stil, $pattName) = @_;

  my $ent;
  my $type;
  my $pattern;

  my $stiliter = $stil->iterator();
  while ($stiliter->isValid()) {

    $ent = $stiliter->asEntity();
    $type = $ent->getType();

    if (($type == $OSWpl::STILEntity::Pattern) &&
        (chars($ent->getName()) eq $pattName))
    {
      my $pattern = OSWpl::STIL_PATTERN($ent);
      info("Pattern $pattName was found: ".chars($pattern->getParseInfo()) );
      return $pattern;
    }

    $stiliter->next();
  }

}

######################################################################
sub processPattern
{
  my ($evaleng, $pattern, $maxid) = @_;

  my $ent;
  my $type;
  my $typeStr;

  my $outFileName = "pattern.out";
  open(OUTPUT, ">$outFileName") or terminal("Can't open output file ".$outFileName);

  my @states;
  for (my $i = 0; $i < $maxid; $i += 1) {
    push(@states, ' ');

    if ($i == 0)             { print OUTPUT "--states--"; }
    elsif ($i == ($maxid-6)) { print OUTPUT "--line--"; }
    else                     { print OUTPUT " "; }
  }
  print OUTPUT "\n";

  my $pattiter = $pattern->iterator();
  while ($pattiter->isValid()) {
    $ent = $pattiter->asEntity();
    $type = $ent->getType();

    if ($type == $OSWpl::STILEntity::WaveformTableRef) {
      msg("Loading WaveformTable '".chars($ent->getValue())."'");
      $evaleng->loadWaveformTable($ent->getValue());
    }
    elsif ($type == $OSWpl::STILEntity::Vector) {

      my $vector = OSWpl::STIL_VECTOR($ent);

      my $veciter = $vector->iterator();
      my $veciterType;
      while ($veciter->isValid()) {
        my $vecitem = OSWpl::STIL_VECTOR_ITEM($veciter->asEntity());
        if ($vecitem->getType() == $OSWpl::STILEntity::VectorItem) {
          my $sigList = $evaleng->evalSigRefExpr($vecitem->getSigRefExpr());
          my $vecEventList = $evaleng->evalWFCS($vecitem->getWFCS(), $sigList);
          if (long($sigList->getCount()) != long($vecEventList->getCount())) {
            error("Mismatch in # sigref signals and WFCS:".chars($vecitem->getParseInfo()));
          }
          else {
            my $cnt = long($sigList->getCount());
            for (my $i = 0; $i < $cnt; $i += 1) {
              #my $sigIdx = long(OSWpl::indexSignalList($sigList, $i)->getID());
              #my $wfc    = OSWpl::indexVectorEventList($vecEventList, $i)->getWFC();
              my $sigIdx = long($sigList->getSignal(LONG($i))->getID());
              my $wfc    = $vecEventList->getVectorEvent(LONG($i))->getWFC();
              $states[$sigIdx] = $wfc;
            }
          }
        }
        $veciter->next();
      }

      my $stateStr = "";
      for (my $i = 0; $i < $maxid; $i +=1) {
        $stateStr = $stateStr.$states[$i];
      }
      #msg("STATES=[".$stateStr."], line ". long($vector->getLineNumber()));
      print OUTPUT $stateStr." : ".long($vector->getLineNumber())."\n";

    }
    else {
      $typeStr = chars($ent->getTypeAsString());
      msg("Ignoring STIL object '".$typeStr."' on line ".long($ent->getLineNumber()));
    }

    $pattiter->next();
  }

  close(OUTPUT);

}


######################################################################
# Some shortcut functions, for converting between perl data structs and
#  OpenSTIL data structs.
# This can get confusing, mainly because perl doesnt understand the 'LONG'
#  is really just a basic builtin data type. It sees it as some
#  complex data type, and passes everything around as LONG*'s. Meanwhile,
#  the 'long' data is passed around as a base type (not a ptr).
# Anyway, it's much easier to use these shortcuts, and
# type "LONG(5)" rather than typing "OSWpl::long2LONG(5)" over & over...
######################################################################

sub LONG
{
  # Convert a perl 'int' to an OpenSTIL 'LONG'
  my ($l) = @_;
  return OSWpl::long2LONG($l);
}

sub long
{
  # Convert an OpenSTIL 'LONG' to a perl 'int'
  my ($l) = @_;
  return OSWpl::LONG2long($l);
}

sub string
{
  # Convert a perl char* to an OpenSTIL 'sstring'
  my ($s) = @_;
  return OSWpl::chars2STR($s);
}

sub chars
{
  # Convert a an OpenSTIL 'sstring' to perl char*
  my ($s) = @_;
  return OSWpl::STR2chars($s);
}

sub info
{
  OSWpl::msgInfo((@_)[0]);
}

sub msg
{
  OSWpl::msgGeneric((@_)[0]);
}

sub terminate
{
  OSWpl::msgTerminal((@_)[0]);
}

sub error
{
  OSWpl::msgError((@_)[0]);
}

sub severe
{
  OSWpl::msgSevere((@_)[0]);
}

