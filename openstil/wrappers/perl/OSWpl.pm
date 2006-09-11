# This file was created automatically by SWIG 1.3.29.
# Don't modify this file, modify the SWIG interface instead.
package OSWpl;
require Exporter;
require DynaLoader;
@ISA = qw(Exporter DynaLoader);
package OSWplc;
bootstrap OSWpl;
package OSWpl;
@EXPORT = qw( );

# ---------- BASE METHODS -------------

package OSWpl;

sub TIEHASH {
    my ($classname,$obj) = @_;
    return bless $obj, $classname;
}

sub CLEAR { }

sub FIRSTKEY { }

sub NEXTKEY { }

sub FETCH {
    my ($self,$field) = @_;
    my $member_func = "swig_${field}_get";
    $self->$member_func();
}

sub STORE {
    my ($self,$field,$newval) = @_;
    my $member_func = "swig_${field}_set";
    $self->$member_func($newval);
}

sub this {
    my $ptr = shift;
    return tied(%$ptr);
}


# ------- FUNCTION WRAPPERS --------

package OSWpl;

*stilEventMapToChar = *OSWplc::stilEventMapToChar;
*destroy = *OSWplc::destroy;
*LONG2long = *OSWplc::LONG2long;
*STR2chars = *OSWplc::STR2chars;
*long2LONG = *OSWplc::long2LONG;
*chars2STR = *OSWplc::chars2STR;
*STIL_SIGNAL = *OSWplc::STIL_SIGNAL;
*STIL_PATTERN = *OSWplc::STIL_PATTERN;
*STIL_VECTOR = *OSWplc::STIL_VECTOR;
*STIL_VECTOR_ITEM = *OSWplc::STIL_VECTOR_ITEM;
*msgGeneric = *OSWplc::msgGeneric;
*msgInfo = *OSWplc::msgInfo;
*msgError = *OSWplc::msgError;
*msgSevere = *OSWplc::msgSevere;
*msgTerminal = *OSWplc::msgTerminal;

############# Class : OSWpl::STILEntity ##############

package OSWpl::STILEntity;
use overload
    "<" => sub { $_[0]->__lt__($_[1])},
    "==" => sub { $_[0]->__eq__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedEntity = *OSWplc::STILEntity_UndefinedEntity;
*__SIMPLE__STIL__ENTITIES = *OSWplc::STILEntity___SIMPLE__STIL__ENTITIES;
*Alignment = *OSWplc::STILEntity_Alignment;
*Ann = *OSWplc::STILEntity_Ann;
*Base = *OSWplc::STILEntity_Base;
*BreakPoint = *OSWplc::STILEntity_BreakPoint;
*CategoryRef = *OSWplc::STILEntity_CategoryRef;
*DataBitCount = *OSWplc::STILEntity_DataBitCount;
*Date = *OSWplc::STILEntity_Date;
*DefaultState = *OSWplc::STILEntity_DefaultState;
*ScanIn = *OSWplc::STILEntity_ScanIn;
*ScanOut = *OSWplc::STILEntity_ScanOut;
*Source = *OSWplc::STILEntity_Source;
*Start = *OSWplc::STILEntity_Start;
*Goto = *OSWplc::STILEntity_Goto;
*X = *OSWplc::STILEntity_X;
*Stop = *OSWplc::STILEntity_Stop;
*IddqTestPoint = *OSWplc::STILEntity_IddqTestPoint;
*Title = *OSWplc::STILEntity_Title;
*Termination = *OSWplc::STILEntity_Termination;
*UserKeywords = *OSWplc::STILEntity_UserKeywords;
*UserStatement = *OSWplc::STILEntity_UserStatement;
*UserBlock = *OSWplc::STILEntity_UserBlock;
*MacroDefsRef = *OSWplc::STILEntity_MacroDefsRef;
*PatternBurstRef = *OSWplc::STILEntity_PatternBurstRef;
*ProceduresRef = *OSWplc::STILEntity_ProceduresRef;
*ScanStructuresRef = *OSWplc::STILEntity_ScanStructuresRef;
*SelectorRef = *OSWplc::STILEntity_SelectorRef;
*SignalGroupsRef = *OSWplc::STILEntity_SignalGroupsRef;
*TimingRef = *OSWplc::STILEntity_TimingRef;
*WaveformTableRef = *OSWplc::STILEntity_WaveformTableRef;
*ScanChainRef = *OSWplc::STILEntity_ScanChainRef;
*TimeUnit = *OSWplc::STILEntity_TimeUnit;
*ResourceTag = *OSWplc::STILEntity_ResourceTag;
*__COMPLEX__STIL__ENTITIES = *OSWplc::STILEntity___COMPLEX__STIL__ENTITIES;
*Main = *OSWplc::STILEntity_Main;
*Terminations = *OSWplc::STILEntity_Terminations;
*Breakpoint = *OSWplc::STILEntity_Breakpoint;
*Call = *OSWplc::STILEntity_Call;
*Category = *OSWplc::STILEntity_Category;
*Condition = *OSWplc::STILEntity_Condition;
*Fixed = *OSWplc::STILEntity_Fixed;
*Header = *OSWplc::STILEntity_Header;
*History = *OSWplc::STILEntity_History;
*Infinite = *OSWplc::STILEntity_Infinite;
*Loop = *OSWplc::STILEntity_Loop;
*Macro = *OSWplc::STILEntity_Macro;
*MacroDefs = *OSWplc::STILEntity_MacroDefs;
*MacroDef = *OSWplc::STILEntity_MacroDef;
*MatchLoop = *OSWplc::STILEntity_MatchLoop;
*PatList = *OSWplc::STILEntity_PatList;
*Pattern = *OSWplc::STILEntity_Pattern;
*PatternBurst = *OSWplc::STILEntity_PatternBurst;
*PatternExec = *OSWplc::STILEntity_PatternExec;
*Pattern_or_PatternBurst = *OSWplc::STILEntity_Pattern_or_PatternBurst;
*Procedures = *OSWplc::STILEntity_Procedures;
*Procedure = *OSWplc::STILEntity_Procedure;
*Selector = *OSWplc::STILEntity_Selector;
*Shift = *OSWplc::STILEntity_Shift;
*Signals = *OSWplc::STILEntity_Signals;
*Signal = *OSWplc::STILEntity_Signal;
*SignalGroups = *OSWplc::STILEntity_SignalGroups;
*SignalGroup = *OSWplc::STILEntity_SignalGroup;
*ScanStructures = *OSWplc::STILEntity_ScanStructures;
*ScanChain = *OSWplc::STILEntity_ScanChain;
*Timing = *OSWplc::STILEntity_Timing;
*Variable = *OSWplc::STILEntity_Variable;
*Vector = *OSWplc::STILEntity_Vector;
*VectorItem = *OSWplc::STILEntity_VectorItem;
*Spec = *OSWplc::STILEntity_Spec;
*WaveformTable = *OSWplc::STILEntity_WaveformTable;
*SubWaveforms = *OSWplc::STILEntity_SubWaveforms;
*SubWaveform = *OSWplc::STILEntity_SubWaveform;
*WaveformEvent = *OSWplc::STILEntity_WaveformEvent;
*TimingWaveformRef = *OSWplc::STILEntity_TimingWaveformRef;
*Waveforms = *OSWplc::STILEntity_Waveforms;
*Waveform = *OSWplc::STILEntity_Waveform;
*WaveformItem = *OSWplc::STILEntity_WaveformItem;
*WFCS = *OSWplc::STILEntity_WFCS;
*WFCSItem = *OSWplc::STILEntity_WFCSItem;
*__END__STIL__ENTITIES = *OSWplc::STILEntity___END__STIL__ENTITIES;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILEntity(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILEntity($self);
        delete $OWNER{$self};
    }
}

*__eq__ = *OSWplc::STILEntity___eq__;
*__lt__ = *OSWplc::STILEntity___lt__;
*init = *OSWplc::STILEntity_init;
*write = *OSWplc::STILEntity_write;
*getName = *OSWplc::STILEntity_getName;
*setName = *OSWplc::STILEntity_setName;
*getValue = *OSWplc::STILEntity_getValue;
*setValue = *OSWplc::STILEntity_setValue;
*getType = *OSWplc::STILEntity_getType;
*getTypeAsString = *OSWplc::STILEntity_getTypeAsString;
*setType = *OSWplc::STILEntity_setType;
*getLabel = *OSWplc::STILEntity_getLabel;
*setLabel = *OSWplc::STILEntity_setLabel;
*getFileName = *OSWplc::STILEntity_getFileName;
*setFileName = *OSWplc::STILEntity_setFileName;
*getLineNumber = *OSWplc::STILEntity_getLineNumber;
*setLineNumber = *OSWplc::STILEntity_setLineNumber;
*getSemanticErrors = *OSWplc::STILEntity_getSemanticErrors;
*setSemanticErrors = *OSWplc::STILEntity_setSemanticErrors;
*isSimple = *OSWplc::STILEntity_isSimple;
*getParseInfo = *OSWplc::STILEntity_getParseInfo;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILBlock ##############

package OSWpl::STILBlock;
use overload
    "<" => sub { $_[0]->__lt__($_[1])},
    "==" => sub { $_[0]->__eq__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILBlock(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILBlock($self);
        delete $OWNER{$self};
    }
}

*__eq__ = *OSWplc::STILBlock___eq__;
*__lt__ = *OSWplc::STILBlock___lt__;
*init = *OSWplc::STILBlock_init;
*clear = *OSWplc::STILBlock_clear;
*iterator = *OSWplc::STILBlock_iterator;
*constIterator = *OSWplc::STILBlock_constIterator;
*addUserKeywords = *OSWplc::STILBlock_addUserKeywords;
*addAnn = *OSWplc::STILBlock_addAnn;
*addEntity = *OSWplc::STILBlock_addEntity;
*addUserStatement = *OSWplc::STILBlock_addUserStatement;
*addUserBlock = *OSWplc::STILBlock_addUserBlock;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STIL ##############

package OSWpl::STIL;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
*OPEN_READ = *OSWplc::STIL_OPEN_READ;
*OPEN_WRITE = *OSWplc::STIL_OPEN_WRITE;
*OPEN_NONE = *OSWplc::STIL_OPEN_NONE;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STIL(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STIL($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STIL_init;
*open = *OSWplc::STIL_open;
*close = *OSWplc::STIL_close;
*verify = *OSWplc::STIL_verify;
*getPatternBufferSize = *OSWplc::STIL_getPatternBufferSize;
*getVersion = *OSWplc::STIL_getVersion;
*setVersion = *OSWplc::STIL_setVersion;
*getNumExtensions = *OSWplc::STIL_getNumExtensions;
*hasExtension = *OSWplc::STIL_hasExtension;
*getExtension = *OSWplc::STIL_getExtension;
*addExtension = *OSWplc::STIL_addExtension;
*getHeader = *OSWplc::STIL_getHeader;
*setHeader = *OSWplc::STIL_setHeader;
*getSignals = *OSWplc::STIL_getSignals;
*setSignals = *OSWplc::STIL_setSignals;
*addSignalGroups = *OSWplc::STIL_addSignalGroups;
*addPatternBurst = *OSWplc::STIL_addPatternBurst;
*addPatternExec = *OSWplc::STIL_addPatternExec;
*addSpec = *OSWplc::STIL_addSpec;
*addCategory = *OSWplc::STIL_addCategory;
*addSelector = *OSWplc::STIL_addSelector;
*addTiming = *OSWplc::STIL_addTiming;
*addScanStructures = *OSWplc::STIL_addScanStructures;
*addProcedures = *OSWplc::STIL_addProcedures;
*addMacroDefs = *OSWplc::STIL_addMacroDefs;
*newPattern = *OSWplc::STIL_newPattern;
*getPatternRefCount = *OSWplc::STIL_getPatternRefCount;
*getEvalEngine = *OSWplc::STIL_getEvalEngine;
*destroyEvalEngine = *OSWplc::STIL_destroyEvalEngine;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILBlockConstIterator ##############

package OSWpl::STILBlockConstIterator;
use overload
    "++" => sub { $_[0]->__plusplus__()},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILBlockConstIterator(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILBlockConstIterator($self);
        delete $OWNER{$self};
    }
}

*__plusplus__ = *OSWplc::STILBlockConstIterator___plusplus__;
*next = *OSWplc::STILBlockConstIterator_next;
*__ref__ = *OSWplc::STILBlockConstIterator___ref__;
*asEntity = *OSWplc::STILBlockConstIterator_asEntity;
*init = *OSWplc::STILBlockConstIterator_init;
*isValid = *OSWplc::STILBlockConstIterator_isValid;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILBlockIterator ##############

package OSWpl::STILBlockIterator;
use overload
    "++" => sub { $_[0]->__plusplus__()},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILBlockIterator(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILBlockIterator($self);
        delete $OWNER{$self};
    }
}

*__plusplus__ = *OSWplc::STILBlockIterator___plusplus__;
*next = *OSWplc::STILBlockIterator_next;
*__ref__ = *OSWplc::STILBlockIterator___ref__;
*asEntity = *OSWplc::STILBlockIterator_asEntity;
*init = *OSWplc::STILBlockIterator_init;
*isValid = *OSWplc::STILBlockIterator_isValid;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILCall ##############

package OSWpl::STILCall;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILCall(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILCall($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILCall_init;
*write = *OSWplc::STILCall_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILCategory ##############

package OSWpl::STILCategory;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILCategory(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILCategory($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILCategory_init;
*write = *OSWplc::STILCategory_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILCondition ##############

package OSWpl::STILCondition;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILCondition(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILCondition($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILCondition_init;
*write = *OSWplc::STILCondition_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILEvalEngine ##############

package OSWpl::STILEvalEngine;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
*NOT_A_CLOCK = *OSWplc::STILEvalEngine_NOT_A_CLOCK;
*POSITIVE_CLK = *OSWplc::STILEvalEngine_POSITIVE_CLK;
*NEGATIVE_CLK = *OSWplc::STILEvalEngine_NEGATIVE_CLK;
*SCAN_CLOCK = *OSWplc::STILEvalEngine_SCAN_CLOCK;
*GENERIC_CLK = *OSWplc::STILEvalEngine_GENERIC_CLK;
*NOT_A_SCAN = *OSWplc::STILEvalEngine_NOT_A_SCAN;
*SCAN_IN = *OSWplc::STILEvalEngine_SCAN_IN;
*SCAN_OUT = *OSWplc::STILEvalEngine_SCAN_OUT;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILEvalEngine(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILEvalEngine($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILEvalEngine_init;
*loadTiming = *OSWplc::STILEvalEngine_loadTiming;
*loadWaveformTable = *OSWplc::STILEvalEngine_loadWaveformTable;
*loadCategory = *OSWplc::STILEvalEngine_loadCategory;
*loadSelector = *OSWplc::STILEvalEngine_loadSelector;
*loadSignalGroups = *OSWplc::STILEvalEngine_loadSignalGroups;
*loadMacroDefs = *OSWplc::STILEvalEngine_loadMacroDefs;
*loadProcedures = *OSWplc::STILEvalEngine_loadProcedures;
*loadScanStructures = *OSWplc::STILEvalEngine_loadScanStructures;
*loadTermination = *OSWplc::STILEvalEngine_loadTermination;
*evalSigRefExpr = *OSWplc::STILEvalEngine_evalSigRefExpr;
*evalWFCS = *OSWplc::STILEvalEngine_evalWFCS;
*callProcedure = *OSWplc::STILEvalEngine_callProcedure;
*returnProcedure = *OSWplc::STILEvalEngine_returnProcedure;
*callMacroDef = *OSWplc::STILEvalEngine_callMacroDef;
*returnMacroDef = *OSWplc::STILEvalEngine_returnMacroDef;
*isClock = *OSWplc::STILEvalEngine_isClock;
*isScanClock = *OSWplc::STILEvalEngine_isScanClock;
*getClockActiveState = *OSWplc::STILEvalEngine_getClockActiveState;
*hasPulse = *OSWplc::STILEvalEngine_hasPulse;
*isScanIn = *OSWplc::STILEvalEngine_isScanIn;
*isScanOut = *OSWplc::STILEvalEngine_isScanOut;
*getScanLength = *OSWplc::STILEvalEngine_getScanLength;
*getTiming = *OSWplc::STILEvalEngine_getTiming;
*findClocks = *OSWplc::STILEvalEngine_findClocks;
*findScanClocks = *OSWplc::STILEvalEngine_findScanClocks;
*setValidateOnlyMode = *OSWplc::STILEvalEngine_setValidateOnlyMode;
*getValidateOnlyMode = *OSWplc::STILEvalEngine_getValidateOnlyMode;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILEventList ##############

package OSWpl::STILEventList;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILEventList(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILEventList($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILEventList_init;
*getCount = *OSWplc::STILEventList_getCount;
*getEvent = *OSWplc::STILEventList_getEvent;
*addEvent = *OSWplc::STILEventList_addEvent;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILExtension ##############

package OSWpl::STILExtension;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
*swig_extName_get = *OSWplc::STILExtension_extName_get;
*swig_extName_set = *OSWplc::STILExtension_extName_set;
*swig_extVersion_get = *OSWplc::STILExtension_extVersion_get;
*swig_extVersion_set = *OSWplc::STILExtension_extVersion_set;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILExtension(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILExtension($self);
        delete $OWNER{$self};
    }
}

sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILFixed ##############

package OSWpl::STILFixed;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILFixed(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILFixed($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILFixed_init;
*write = *OSWplc::STILFixed_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILHeader ##############

package OSWpl::STILHeader;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILHeader(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILHeader($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILHeader_init;
*write = *OSWplc::STILHeader_write;
*getTitle = *OSWplc::STILHeader_getTitle;
*setTitle = *OSWplc::STILHeader_setTitle;
*getDate = *OSWplc::STILHeader_getDate;
*setDate = *OSWplc::STILHeader_setDate;
*getSource = *OSWplc::STILHeader_getSource;
*setSource = *OSWplc::STILHeader_setSource;
*getHistory = *OSWplc::STILHeader_getHistory;
*setHistory = *OSWplc::STILHeader_setHistory;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILHistory ##############

package OSWpl::STILHistory;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILHistory(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILHistory($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILHistory_init;
*write = *OSWplc::STILHistory_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILLoop ##############

package OSWpl::STILLoop;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILLoop(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILLoop($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILLoop_init;
*write = *OSWplc::STILLoop_write;
*setCount = *OSWplc::STILLoop_setCount;
*getCount = *OSWplc::STILLoop_getCount;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILMacroDef ##############

package OSWpl::STILMacroDef;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILMacroDef(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILMacroDef($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILMacroDef_init;
*write = *OSWplc::STILMacroDef_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILMacroDefs ##############

package OSWpl::STILMacroDefs;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILMacroDefs(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILMacroDefs($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILMacroDefs_init;
*write = *OSWplc::STILMacroDefs_write;
*addMacroDef = *OSWplc::STILMacroDefs_addMacroDef;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILMacro ##############

package OSWpl::STILMacro;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILMacro(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILMacro($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILMacro_init;
*write = *OSWplc::STILMacro_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILNumber ##############

package OSWpl::STILNumber;
use overload
    "<" => sub { $_[0]->__lt__($_[1])},
    "==" => sub { $_[0]->__eq__($_[1])},
    ">" => sub { $_[0]->__gt__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILNumber(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILNumber($self);
        delete $OWNER{$self};
    }
}

*__lt__ = *OSWplc::STILNumber___lt__;
*__le__ = *OSWplc::STILNumber___le__;
*__gt__ = *OSWplc::STILNumber___gt__;
*__ge__ = *OSWplc::STILNumber___ge__;
*__eq__ = *OSWplc::STILNumber___eq__;
*getText = *OSWplc::STILNumber_getText;
*asDouble = *OSWplc::STILNumber_asDouble;
*isDefined = *OSWplc::STILNumber_isDefined;
*print = *OSWplc::STILNumber_print;
*init = *OSWplc::STILNumber_init;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatList ##############

package OSWpl::STILPatList;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatList(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatList($self);
        delete $OWNER{$self};
    }
}

*updateEntityList = *OSWplc::STILPatList_updateEntityList;
*init = *OSWplc::STILPatList_init;
*write = *OSWplc::STILPatList_write;
*addBlock = *OSWplc::STILPatList_addBlock;
*locate_inPatList = *OSWplc::STILPatList_locate_inPatList;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatternBlock ##############

package OSWpl::STILPatternBlock;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatternBlock(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatternBlock($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILPatternBlock_init;
*clear = *OSWplc::STILPatternBlock_clear;
*write = *OSWplc::STILPatternBlock_write;
*addVector = *OSWplc::STILPatternBlock_addVector;
*addWaveformTable = *OSWplc::STILPatternBlock_addWaveformTable;
*addCondition = *OSWplc::STILPatternBlock_addCondition;
*addFixed = *OSWplc::STILPatternBlock_addFixed;
*addCall = *OSWplc::STILPatternBlock_addCall;
*addMacro = *OSWplc::STILPatternBlock_addMacro;
*addLoop = *OSWplc::STILPatternBlock_addLoop;
*addGoto = *OSWplc::STILPatternBlock_addGoto;
*addX = *OSWplc::STILPatternBlock_addX;
*addBreakPoint = *OSWplc::STILPatternBlock_addBreakPoint;
*addIddqTestPoint = *OSWplc::STILPatternBlock_addIddqTestPoint;
*addStop = *OSWplc::STILPatternBlock_addStop;
*addScanChain = *OSWplc::STILPatternBlock_addScanChain;
*addShift = *OSWplc::STILPatternBlock_addShift;
*getHasShiftBlock = *OSWplc::STILPatternBlock_getHasShiftBlock;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatternBurstBlock ##############

package OSWpl::STILPatternBurstBlock;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
*TERMINATION_UNDEFINED = *OSWplc::STILPatternBurstBlock_TERMINATION_UNDEFINED;
*TERMINATION_HIGH = *OSWplc::STILPatternBurstBlock_TERMINATION_HIGH;
*TERMINATION_LOW = *OSWplc::STILPatternBurstBlock_TERMINATION_LOW;
*TERMINATION_OFF = *OSWplc::STILPatternBurstBlock_TERMINATION_OFF;
*TERMINATION_UNKNOWN = *OSWplc::STILPatternBurstBlock_TERMINATION_UNKNOWN;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatternBurstBlock(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatternBurstBlock($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILPatternBurstBlock_init;
*write = *OSWplc::STILPatternBurstBlock_write;
*setStart = *OSWplc::STILPatternBurstBlock_setStart;
*setStop = *OSWplc::STILPatternBurstBlock_setStop;
*addSignalGroups = *OSWplc::STILPatternBurstBlock_addSignalGroups;
*addMacroDefs = *OSWplc::STILPatternBurstBlock_addMacroDefs;
*addProcedures = *OSWplc::STILPatternBurstBlock_addProcedures;
*addScanStructures = *OSWplc::STILPatternBurstBlock_addScanStructures;
*addTermination = *OSWplc::STILPatternBurstBlock_addTermination;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatternBurst ##############

package OSWpl::STILPatternBurst;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILPatternBurstBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatternBurst(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatternBurst($self);
        delete $OWNER{$self};
    }
}

*updateEntityList = *OSWplc::STILPatternBurst_updateEntityList;
*init = *OSWplc::STILPatternBurst_init;
*write = *OSWplc::STILPatternBurst_write;
*addPatList = *OSWplc::STILPatternBurst_addPatList;
*locateInPatLists = *OSWplc::STILPatternBurst_locateInPatLists;
*findPattern = *OSWplc::STILPatternBurst_findPattern;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatternEval ##############

package OSWpl::STILPatternEval;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatternEval($self);
        delete $OWNER{$self};
    }
}

*open = *OSWplc::STILPatternEval_open;
*close = *OSWplc::STILPatternEval_close;
*loadPattern = *OSWplc::STILPatternEval_loadPattern;
*getEnvIdx = *OSWplc::STILPatternEval_getEnvIdx;
*evaluate = *OSWplc::STILPatternEval_evaluate;
*getSTIL = *OSWplc::STILPatternEval_getSTIL;
*getCurrEvalEngine = *OSWplc::STILPatternEval_getCurrEvalEngine;
*init = *OSWplc::STILPatternEval_init;
*processVector = *OSWplc::STILPatternEval_processVector;
*processVectorEnd = *OSWplc::STILPatternEval_processVectorEnd;
*processCondition = *OSWplc::STILPatternEval_processCondition;
*processConditionEnd = *OSWplc::STILPatternEval_processConditionEnd;
*processShift = *OSWplc::STILPatternEval_processShift;
*processShiftEnd = *OSWplc::STILPatternEval_processShiftEnd;
*processVectorItem = *OSWplc::STILPatternEval_processVectorItem;
*processWaveformTableRef = *OSWplc::STILPatternEval_processWaveformTableRef;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatternEval(@_);
    bless $self, $pkg if defined($self);
}

sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPatternExec ##############

package OSWpl::STILPatternExec;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPatternExec(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPatternExec($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILPatternExec_init;
*write = *OSWplc::STILPatternExec_write;
*setTiming = *OSWplc::STILPatternExec_setTiming;
*setPatternBurst = *OSWplc::STILPatternExec_setPatternBurst;
*addCategory = *OSWplc::STILPatternExec_addCategory;
*addSelector = *OSWplc::STILPatternExec_addSelector;
*referencesPatternBurst = *OSWplc::STILPatternExec_referencesPatternBurst;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILPattern ##############

package OSWpl::STILPattern;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILPatternBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILPattern(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILPattern($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILPattern_init;
*write = *OSWplc::STILPattern_write;
*setTimeUnit = *OSWplc::STILPattern_setTimeUnit;
*getTimeUnit = *OSWplc::STILPattern_getTimeUnit;
*setParserBlocked = *OSWplc::STILPattern_setParserBlocked;
*getParserBlocked = *OSWplc::STILPattern_getParserBlocked;
*setFlush = *OSWplc::STILPattern_setFlush;
*getFlush = *OSWplc::STILPattern_getFlush;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILProcedure ##############

package OSWpl::STILProcedure;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILPatternBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILProcedure(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILProcedure($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILProcedure_init;
*write = *OSWplc::STILProcedure_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILProcedures ##############

package OSWpl::STILProcedures;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILProcedures(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILProcedures($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILProcedures_init;
*write = *OSWplc::STILProcedures_write;
*addProcedure = *OSWplc::STILProcedures_addProcedure;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILScanChain ##############

package OSWpl::STILScanChain;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILScanChain(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILScanChain($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILScanChain_init;
*write = *OSWplc::STILScanChain_write;
*setScanLength = *OSWplc::STILScanChain_setScanLength;
*getScanLength = *OSWplc::STILScanChain_getScanLength;
*setScanOutLength = *OSWplc::STILScanChain_setScanOutLength;
*getScanOutLength = *OSWplc::STILScanChain_getScanOutLength;
*setScanCells = *OSWplc::STILScanChain_setScanCells;
*getScanCells = *OSWplc::STILScanChain_getScanCells;
*setScanIn = *OSWplc::STILScanChain_setScanIn;
*getScanIn = *OSWplc::STILScanChain_getScanIn;
*setScanOut = *OSWplc::STILScanChain_setScanOut;
*getScanOut = *OSWplc::STILScanChain_getScanOut;
*setScanMasterClock = *OSWplc::STILScanChain_setScanMasterClock;
*getScanMasterClock = *OSWplc::STILScanChain_getScanMasterClock;
*setScanSlaveClock = *OSWplc::STILScanChain_setScanSlaveClock;
*getScanSlaveClock = *OSWplc::STILScanChain_getScanSlaveClock;
*setScanInversion = *OSWplc::STILScanChain_setScanInversion;
*getScanInversion = *OSWplc::STILScanChain_getScanInversion;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILScanStructures ##############

package OSWpl::STILScanStructures;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILScanStructures(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILScanStructures($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILScanStructures_init;
*write = *OSWplc::STILScanStructures_write;
*addScanChain = *OSWplc::STILScanStructures_addScanChain;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSelector ##############

package OSWpl::STILSelector;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSelector(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSelector($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSelector_init;
*write = *OSWplc::STILSelector_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILShift ##############

package OSWpl::STILShift;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILPatternBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILShift(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILShift($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILShift_init;
*write = *OSWplc::STILShift_write;
*setCount = *OSWplc::STILShift_setCount;
*getCount = *OSWplc::STILShift_getCount;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignalBlock ##############

package OSWpl::STILSignalBlock;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedDefaultState = *OSWplc::STILSignalBlock_UndefinedDefaultState;
*ForceUp = *OSWplc::STILSignalBlock_ForceUp;
*ForceDown = *OSWplc::STILSignalBlock_ForceDown;
*ForceOff = *OSWplc::STILSignalBlock_ForceOff;
*UndefinedBase = *OSWplc::STILSignalBlock_UndefinedBase;
*Hex = *OSWplc::STILSignalBlock_Hex;
*Dec = *OSWplc::STILSignalBlock_Dec;
*UndefinedAlignment = *OSWplc::STILSignalBlock_UndefinedAlignment;
*MSB = *OSWplc::STILSignalBlock_MSB;
*LSB = *OSWplc::STILSignalBlock_LSB;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignalBlock(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignalBlock($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSignalBlock_init;
*write = *OSWplc::STILSignalBlock_write;
*setTermination = *OSWplc::STILSignalBlock_setTermination;
*getTermination = *OSWplc::STILSignalBlock_getTermination;
*setDefaultState = *OSWplc::STILSignalBlock_setDefaultState;
*getDefaultState = *OSWplc::STILSignalBlock_getDefaultState;
*setBase = *OSWplc::STILSignalBlock_setBase;
*getBase = *OSWplc::STILSignalBlock_getBase;
*getBaseWFCS = *OSWplc::STILSignalBlock_getBaseWFCS;
*getBaseNumBits = *OSWplc::STILSignalBlock_getBaseNumBits;
*setAlignment = *OSWplc::STILSignalBlock_setAlignment;
*getAlignment = *OSWplc::STILSignalBlock_getAlignment;
*setScanIn = *OSWplc::STILSignalBlock_setScanIn;
*getScanIn = *OSWplc::STILSignalBlock_getScanIn;
*setScanOut = *OSWplc::STILSignalBlock_setScanOut;
*getScanOut = *OSWplc::STILSignalBlock_getScanOut;
*setDataBitCount = *OSWplc::STILSignalBlock_setDataBitCount;
*getDataBitCount = *OSWplc::STILSignalBlock_getDataBitCount;
*convertTermination = *OSWplc::STILSignalBlock_convertTermination;
*convertDefaultState = *OSWplc::STILSignalBlock_convertDefaultState;
*convertBase = *OSWplc::STILSignalBlock_convertBase;
*convertAlignment = *OSWplc::STILSignalBlock_convertAlignment;
*print_vectortrans = *OSWplc::STILSignalBlock_print_vectortrans;
*evalTrans = *OSWplc::STILSignalBlock_evalTrans;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignalGroup ##############

package OSWpl::STILSignalGroup;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILSignalBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignalGroup(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignalGroup($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSignalGroup_init;
*write = *OSWplc::STILSignalGroup_write;
*setSigRefExpr = *OSWplc::STILSignalGroup_setSigRefExpr;
*getSigRefExpr = *OSWplc::STILSignalGroup_getSigRefExpr;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignalGroups ##############

package OSWpl::STILSignalGroups;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignalGroups(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignalGroups($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSignalGroups_init;
*write = *OSWplc::STILSignalGroups_write;
*addSignalGroup = *OSWplc::STILSignalGroups_addSignalGroup;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignal ##############

package OSWpl::STILSignal;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILSignalBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedUsage = *OSWplc::STILSignal_UndefinedUsage;
*In = *OSWplc::STILSignal_In;
*Out = *OSWplc::STILSignal_Out;
*InOut = *OSWplc::STILSignal_InOut;
*Supply = *OSWplc::STILSignal_Supply;
*Pseudo = *OSWplc::STILSignal_Pseudo;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignal(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignal($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSignal_init;
*write = *OSWplc::STILSignal_write;
*setUsage = *OSWplc::STILSignal_setUsage;
*getUsage = *OSWplc::STILSignal_getUsage;
*getFirstIndex = *OSWplc::STILSignal_getFirstIndex;
*setFirstIndex = *OSWplc::STILSignal_setFirstIndex;
*getLastIndex = *OSWplc::STILSignal_getLastIndex;
*setLastIndex = *OSWplc::STILSignal_setLastIndex;
*setID = *OSWplc::STILSignal_setID;
*getID = *OSWplc::STILSignal_getID;
*convertUsage = *OSWplc::STILSignal_convertUsage;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignalList ##############

package OSWpl::STILSignalList;
use overload
    "-" => sub { $_[0]->__sub__($_[1])},
    "+" => sub { $_[0]->__add__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignalList(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignalList($self);
        delete $OWNER{$self};
    }
}

*getSignal = *OSWplc::STILSignalList_getSignal;
*__add__ = *OSWplc::STILSignalList___add__;
*__sub__ = *OSWplc::STILSignalList___sub__;
*init = *OSWplc::STILSignalList_init;
*getCount = *OSWplc::STILSignalList_getCount;
*setSigRefText = *OSWplc::STILSignalList_setSigRefText;
*getSigRefText = *OSWplc::STILSignalList_getSigRefText;
*addSignal = *OSWplc::STILSignalList_addSignal;
*print = *OSWplc::STILSignalList_print;
*resetBaseAttr = *OSWplc::STILSignalList_resetBaseAttr;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSignals ##############

package OSWpl::STILSignals;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSignals(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSignals($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSignals_init;
*write = *OSWplc::STILSignals_write;
*addSignal = *OSWplc::STILSignals_addSignal;
*getCount = *OSWplc::STILSignals_getCount;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSigRefExpr ##############

package OSWpl::STILSigRefExpr;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedOperator = *OSWplc::STILSigRefExpr_UndefinedOperator;
*Plus = *OSWplc::STILSigRefExpr_Plus;
*Minus = *OSWplc::STILSigRefExpr_Minus;
*LeftParen = *OSWplc::STILSigRefExpr_LeftParen;
*RightParen = *OSWplc::STILSigRefExpr_RightParen;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSigRefExpr(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSigRefExpr($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSigRefExpr_init;
*write = *OSWplc::STILSigRefExpr_write;
*addOp = *OSWplc::STILSigRefExpr_addOp;
*addId = *OSWplc::STILSigRefExpr_addId;
*getText = *OSWplc::STILSigRefExpr_getText;
*UndefinedNodeType = *OSWplc::STILSigRefExpr_UndefinedNodeType;
*Id = *OSWplc::STILSigRefExpr_Id;
*Op = *OSWplc::STILSigRefExpr_Op;
*printTree = *OSWplc::STILSigRefExpr_printTree;
*clearTree = *OSWplc::STILSigRefExpr_clearTree;
*copyTree = *OSWplc::STILSigRefExpr_copyTree;
*eval = *OSWplc::STILSigRefExpr_eval;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSpec ##############

package OSWpl::STILSpec;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSpec(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSpec($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSpec_init;
*write = *OSWplc::STILSpec_write;
*addCategory = *OSWplc::STILSpec_addCategory;
*addVariable = *OSWplc::STILSpec_addVariable;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSubWaveform ##############

package OSWpl::STILSubWaveform;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSubWaveform(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSubWaveform($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSubWaveform_init;
*write = *OSWplc::STILSubWaveform_write;
*setDuration = *OSWplc::STILSubWaveform_setDuration;
*getDuration = *OSWplc::STILSubWaveform_getDuration;
*addWaveformEvent = *OSWplc::STILSubWaveform_addWaveformEvent;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILSubWaveforms ##############

package OSWpl::STILSubWaveforms;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILSubWaveforms(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILSubWaveforms($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILSubWaveforms_init;
*write = *OSWplc::STILSubWaveforms_write;
*addSubWaveform = *OSWplc::STILSubWaveforms_addSubWaveform;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTerminationItem ##############

package OSWpl::STILTerminationItem;
use overload
    "<" => sub { $_[0]->__lt__($_[1])},
    "==" => sub { $_[0]->__eq__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTerminationItem(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTerminationItem($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILTerminationItem_init;
*__eq__ = *OSWplc::STILTerminationItem___eq__;
*__lt__ = *OSWplc::STILTerminationItem___lt__;
*write = *OSWplc::STILTerminationItem_write;
*setSigRefExpr = *OSWplc::STILTerminationItem_setSigRefExpr;
*setTermination = *OSWplc::STILTerminationItem_setTermination;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTerminations ##############

package OSWpl::STILTerminations;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTerminations(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTerminations($self);
        delete $OWNER{$self};
    }
}

*write = *OSWplc::STILTerminations_write;
*addTerminationItem = *OSWplc::STILTerminations_addTerminationItem;
*init = *OSWplc::STILTerminations_init;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTimeExpr ##############

package OSWpl::STILTimeExpr;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedOperator = *OSWplc::STILTimeExpr_UndefinedOperator;
*Plus = *OSWplc::STILTimeExpr_Plus;
*Minus = *OSWplc::STILTimeExpr_Minus;
*LeftParen = *OSWplc::STILTimeExpr_LeftParen;
*RightParen = *OSWplc::STILTimeExpr_RightParen;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTimeExpr(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTimeExpr($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILTimeExpr_init;
*write = *OSWplc::STILTimeExpr_write;
*addOp = *OSWplc::STILTimeExpr_addOp;
*addId = *OSWplc::STILTimeExpr_addId;
*addNumber = *OSWplc::STILTimeExpr_addNumber;
*getText = *OSWplc::STILTimeExpr_getText;
*eval = *OSWplc::STILTimeExpr_eval;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTimeList ##############

package OSWpl::STILTimeList;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTimeList(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTimeList($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILTimeList_init;
*getCount = *OSWplc::STILTimeList_getCount;
*addTime = *OSWplc::STILTimeList_addTime;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTiming ##############

package OSWpl::STILTiming;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTiming(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTiming($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILTiming_init;
*write = *OSWplc::STILTiming_write;
*addWaveformTable = *OSWplc::STILTiming_addWaveformTable;
*addSignalGroups = *OSWplc::STILTiming_addSignalGroups;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILTimingWaveformRef ##############

package OSWpl::STILTimingWaveformRef;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILTimingWaveformRef(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILTimingWaveformRef($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILTimingWaveformRef_init;
*getText = *OSWplc::STILTimingWaveformRef_getText;
*setTIM = *OSWplc::STILTimingWaveformRef_setTIM;
*getTIM = *OSWplc::STILTimingWaveformRef_getTIM;
*setWFT = *OSWplc::STILTimingWaveformRef_setWFT;
*getWFT = *OSWplc::STILTimingWaveformRef_getWFT;
*setWAV = *OSWplc::STILTimingWaveformRef_setWAV;
*getWAV = *OSWplc::STILTimingWaveformRef_getWAV;
*setWFC = *OSWplc::STILTimingWaveformRef_setWFC;
*getWFC = *OSWplc::STILTimingWaveformRef_getWFC;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVariable ##############

package OSWpl::STILVariable;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVariable(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVariable($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILVariable_init;
*write = *OSWplc::STILVariable_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVectorBlock ##############

package OSWpl::STILVectorBlock;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVectorBlock(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVectorBlock($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILVectorBlock_init;
*write = *OSWplc::STILVectorBlock_write;
*addVectorItem = *OSWplc::STILVectorBlock_addVectorItem;
*getHasPoundSign = *OSWplc::STILVectorBlock_getHasPoundSign;
*getHasPercentSign = *OSWplc::STILVectorBlock_getHasPercentSign;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVectorEvent ##############

package OSWpl::STILVectorEvent;
use overload
    "<" => sub { $_[0]->__lt__($_[1])},
    "==" => sub { $_[0]->__eq__($_[1])},
    "fallback" => 1;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVectorEvent(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVectorEvent($self);
        delete $OWNER{$self};
    }
}

*__eq__ = *OSWplc::STILVectorEvent___eq__;
*__lt__ = *OSWplc::STILVectorEvent___lt__;
*init = *OSWplc::STILVectorEvent_init;
*getCount = *OSWplc::STILVectorEvent_getCount;
*getEvent = *OSWplc::STILVectorEvent_getEvent;
*getTime = *OSWplc::STILVectorEvent_getTime;
*addEvent = *OSWplc::STILVectorEvent_addEvent;
*addTime = *OSWplc::STILVectorEvent_addTime;
*setWFC = *OSWplc::STILVectorEvent_setWFC;
*getWFC = *OSWplc::STILVectorEvent_getWFC;
*print = *OSWplc::STILVectorEvent_print;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVectorEventList ##############

package OSWpl::STILVectorEventList;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVectorEventList(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVectorEventList($self);
        delete $OWNER{$self};
    }
}

*getVectorEvent = *OSWplc::STILVectorEventList_getVectorEvent;
*init = *OSWplc::STILVectorEventList_init;
*getCount = *OSWplc::STILVectorEventList_getCount;
*setHasScanEvents = *OSWplc::STILVectorEventList_setHasScanEvents;
*getHasScanEvents = *OSWplc::STILVectorEventList_getHasScanEvents;
*addVectorEvent = *OSWplc::STILVectorEventList_addVectorEvent;
*print = *OSWplc::STILVectorEventList_print;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVector ##############

package OSWpl::STILVector;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILVectorBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVector(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVector($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILVector_init;
*write = *OSWplc::STILVector_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILVectorItem ##############

package OSWpl::STILVectorItem;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILVectorItem(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILVectorItem($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILVectorItem_init;
*write = *OSWplc::STILVectorItem_write;
*setSigRefExpr = *OSWplc::STILVectorItem_setSigRefExpr;
*getSigRefExpr = *OSWplc::STILVectorItem_getSigRefExpr;
*setWFCS = *OSWplc::STILVectorItem_setWFCS;
*getWFCS = *OSWplc::STILVectorItem_getWFCS;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWaveformEvent ##############

package OSWpl::STILWaveformEvent;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWaveformEvent(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWaveformEvent($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWaveformEvent_init;
*setTimeExpr = *OSWplc::STILWaveformEvent_setTimeExpr;
*getTimeExpr = *OSWplc::STILWaveformEvent_getTimeExpr;
*setEventList = *OSWplc::STILWaveformEvent_setEventList;
*getEventList = *OSWplc::STILWaveformEvent_getEventList;
*setEventNum = *OSWplc::STILWaveformEvent_setEventNum;
*getEventNum = *OSWplc::STILWaveformEvent_getEventNum;
*setSubWaveformLabel = *OSWplc::STILWaveformEvent_setSubWaveformLabel;
*getSubWaveformLabel = *OSWplc::STILWaveformEvent_getSubWaveformLabel;
*setSubWaveformNum = *OSWplc::STILWaveformEvent_setSubWaveformNum;
*getSubWaveformNum = *OSWplc::STILWaveformEvent_getSubWaveformNum;
*setSubWaveformRepeat = *OSWplc::STILWaveformEvent_setSubWaveformRepeat;
*getSubWaveformRepeat = *OSWplc::STILWaveformEvent_getSubWaveformRepeat;
*write = *OSWplc::STILWaveformEvent_write;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWaveform ##############

package OSWpl::STILWaveform;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWaveform(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWaveform($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWaveform_init;
*write = *OSWplc::STILWaveform_write;
*setSigRefExpr = *OSWplc::STILWaveform_setSigRefExpr;
*getSigRefExpr = *OSWplc::STILWaveform_getSigRefExpr;
*addInheritWaveform = *OSWplc::STILWaveform_addInheritWaveform;
*addWaveformItem = *OSWplc::STILWaveform_addWaveformItem;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWaveformItem ##############

package OSWpl::STILWaveformItem;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWaveformItem(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWaveformItem($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWaveformItem_init;
*write = *OSWplc::STILWaveformItem_write;
*setWFCList = *OSWplc::STILWaveformItem_setWFCList;
*getWFCList = *OSWplc::STILWaveformItem_getWFCList;
*setResourceTag = *OSWplc::STILWaveformItem_setResourceTag;
*getResourceTag = *OSWplc::STILWaveformItem_getResourceTag;
*addInheritWaveform = *OSWplc::STILWaveformItem_addInheritWaveform;
*addWaveformEvent = *OSWplc::STILWaveformItem_addWaveformEvent;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWaveforms ##############

package OSWpl::STILWaveforms;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWaveforms(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWaveforms($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWaveforms_init;
*write = *OSWplc::STILWaveforms_write;
*addWaveform = *OSWplc::STILWaveforms_addWaveform;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWaveformTable ##############

package OSWpl::STILWaveformTable;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILBlock OSWpl );
%OWNER = ();
%ITERATORS = ();
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWaveformTable(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWaveformTable($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWaveformTable_init;
*write = *OSWplc::STILWaveformTable_write;
*setPeriod = *OSWplc::STILWaveformTable_setPeriod;
*getPeriod = *OSWplc::STILWaveformTable_getPeriod;
*setPeriodResourceTag = *OSWplc::STILWaveformTable_setPeriodResourceTag;
*getPeriodResourceTag = *OSWplc::STILWaveformTable_getPeriodResourceTag;
*addInheritWaveformTable = *OSWplc::STILWaveformTable_addInheritWaveformTable;
*setSubWaveforms = *OSWplc::STILWaveformTable_setSubWaveforms;
*getSubWaveforms = *OSWplc::STILWaveformTable_getSubWaveforms;
*setWaveforms = *OSWplc::STILWaveformTable_setWaveforms;
*getWaveforms = *OSWplc::STILWaveformTable_getWaveforms;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWFCS ##############

package OSWpl::STILWFCS;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
*UndefinedBackSlashL = *OSWplc::STILWFCS_UndefinedBackSlashL;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWFCS(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWFCS($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWFCS_init;
*addWFCSItem = *OSWplc::STILWFCS_addWFCSItem;
*expand = *OSWplc::STILWFCS_expand;
*getBackSlashLCount = *OSWplc::STILWFCS_getBackSlashLCount;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


############# Class : OSWpl::STILWFCSItem ##############

package OSWpl::STILWFCSItem;
use vars qw(@ISA %OWNER %ITERATORS %BLESSEDMEMBERS);
@ISA = qw( OSWpl::STILEntity OSWpl );
%OWNER = ();
%ITERATORS = ();
*Undefined = *OSWplc::STILWFCSItem_Undefined;
*WFC = *OSWplc::STILWFCSItem_WFC;
*Repeat = *OSWplc::STILWFCSItem_Repeat;
*Hex = *OSWplc::STILWFCSItem_Hex;
*HexLocal = *OSWplc::STILWFCSItem_HexLocal;
*Dec = *OSWplc::STILWFCSItem_Dec;
*DecLocal = *OSWplc::STILWFCSItem_DecLocal;
*DBC = *OSWplc::STILWFCSItem_DBC;
sub new {
    my $pkg = shift;
    my $self = OSWplc::new_STILWFCSItem(@_);
    bless $self, $pkg if defined($self);
}

sub DESTROY {
    return unless $_[0]->isa('HASH');
    my $self = tied(%{$_[0]});
    return unless defined $self;
    delete $ITERATORS{$self};
    if (exists $OWNER{$self}) {
        OSWplc::delete_STILWFCSItem($self);
        delete $OWNER{$self};
    }
}

*init = *OSWplc::STILWFCSItem_init;
*setEscapeType = *OSWplc::STILWFCSItem_setEscapeType;
*getEscapeType = *OSWplc::STILWFCSItem_getEscapeType;
*setRepeatCount = *OSWplc::STILWFCSItem_setRepeatCount;
*getRepeatCount = *OSWplc::STILWFCSItem_getRepeatCount;
*expandRepeat = *OSWplc::STILWFCSItem_expandRepeat;
sub DISOWN {
    my $self = shift;
    my $ptr = tied(%$self);
    delete $OWNER{$ptr};
}

sub ACQUIRE {
    my $self = shift;
    my $ptr = tied(%$self);
    $OWNER{$ptr} = 1;
}


# ------- VARIABLE STUBS --------

package OSWpl;

*STILBLOCK_BAD_COPY = *OSWplc::STILBLOCK_BAD_COPY;
*STIL_DEFAULT_PAT_BUF_SIZE = *OSWplc::STIL_DEFAULT_PAT_BUF_SIZE;
*UndefinedEvent = *OSWplc::UndefinedEvent;
*ForceDown = *OSWplc::ForceDown;
*ForceUp = *OSWplc::ForceUp;
*ForceOff = *OSWplc::ForceOff;
*ForcePrior = *OSWplc::ForcePrior;
*CompareLow = *OSWplc::CompareLow;
*CompareHigh = *OSWplc::CompareHigh;
*CompareUnknown = *OSWplc::CompareUnknown;
*CompareOff = *OSWplc::CompareOff;
*CompareValid = *OSWplc::CompareValid;
*CompareLowWindow = *OSWplc::CompareLowWindow;
*CompareHighWindow = *OSWplc::CompareHighWindow;
*CompareOffWindow = *OSWplc::CompareOffWindow;
*CompareValidWindow = *OSWplc::CompareValidWindow;
*ExpectLow = *OSWplc::ExpectLow;
*ExpectHigh = *OSWplc::ExpectHigh;
*ExpectOff = *OSWplc::ExpectOff;
*Marker = *OSWplc::Marker;
*ForceUnknown = *OSWplc::ForceUnknown;
*LogicLow = *OSWplc::LogicLow;
*LogicHigh = *OSWplc::LogicHigh;
*LogicZ = *OSWplc::LogicZ;
*Unknown = *OSWplc::Unknown;
*ScanDisabled = *OSWplc::ScanDisabled;
*ScanIn = *OSWplc::ScanIn;
*ScanOut = *OSWplc::ScanOut;
*UndefinedTermination = *OSWplc::UndefinedTermination;
*TerminateHigh = *OSWplc::TerminateHigh;
*TerminateLow = *OSWplc::TerminateLow;
*TerminateOff = *OSWplc::TerminateOff;
*TerminateUnknown = *OSWplc::TerminateUnknown;
*MAX_EVENT_LENGTH = *OSWplc::MAX_EVENT_LENGTH;
*POUND_SIGN = *OSWplc::POUND_SIGN;
*UNDEFD_VAL = *OSWplc::UNDEFD_VAL;
1;
