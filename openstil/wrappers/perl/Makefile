#TOP        = ../
#SWIG       = $(TOP)/tools/preinst-swig
#CXXRCS     = piosint.cpp
#TARGET     = pios
INTERFACE  = OSWpl.i
LIBS       = -lm -lstil -L
INCLUDES   = -I../../src


all::
	cd ../../src && make -f Makefile
	mkdir -p obj
	cp ../../src/*.o obj
	rm obj/stileval.o obj/stil2wave.o obj/stilverify.o
	# Results of swig are saved in swig.log
	swig -perl5 -c++ $(INCLUDES)  $(INTERFACE) > swig.log 2>&1
	rm -f oswplhelper.o; g++ -shared -c oswplhelper.cpp OSWpl_wrap.cxx -I../../src -DPERL_USE_SAFE_PUTENV -fno-strict-aliasing -pipe -isystem /usr/local/include -I/usr/lib/perl5/5.8/cygwin/CORE
	#g++ -c -fpic    OSWpl_wrap.cxx -I../../src -D_REENTRANT -D_GNU_SOURCE -DTHREADS_HAVE_PIDS -DDEBUGGING -fno-strict-aliasing -isystem /usr/local/include -D_LARGEFILE_SOURCE -D_FILE_OFFSET_BITS=64 -I/usr/include/gdbm -I/lib/perl5/5.8/cygwin/CORE
	g++ -shared    oswplhelper.o OSWpl_wrap.o  -L/usr/lib/perl5/5.8/cygwin/CORE -lperl obj/*.o  -o OSWpl.dll
	#g++ -shared    oswplhelper.o OSWpl_wrap.o ../../src/libstil.dll -L/usr/lib/perl5/5.8/cygwin/CORE -lperl -o OSWpl.dll


