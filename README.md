# OpenSTIL

OpenSTIL is an open source C++ API for reading, evaluating and writing STIL
(Standard Test Interface Language, IEEE 1450) files. It supports a common
subset of the IEEE 1450 specification.

This is the new home of the original OpenSTIL project, which was first released
in 2006 through a contribution by IBM. It was previously hosted on
[SourceForge](https://sourceforge.net/projects/openstil/), and the full history
from there is included here.

## Building

You need `g++` (with C++11 or newer), `make`, `flex`, `bison` and `gzip`. On Ubuntu:

```bash
sudo apt-get install build-essential flex bison
```

Then:

```bash
cd src
make
make test
```

This creates the library in `lib/` and the programs in `bin/`. It is currently
tested on Ubuntu with g++ 15. The code also has support for AIX and Cygwin from
the original project, which has not been tested recently.

## Example programs

The library is shared, so tell the system where to find it first. From the top
directory:

```bash
export LD_LIBRARY_PATH=$PWD/lib
```

**stilverify** checks the syntax of a STIL file:

```bash
bin/stilverify -Itestcases/samples/simple.stil
```

**stileval** evaluates the patterns in a STIL file, and shows how to use the
API's evaluation engine:

```bash
bin/stileval -Itestcases/samples/simple.stil -Oresult
```

| Option | Meaning |
|---|---|
| `-I<file>` | STIL file to process (`stilverify` reads standard input by default) |
| `-O<file>` | Write the evaluated vector data to files starting with this name (`stileval` only) |
| `-P<name>` | Pattern block to evaluate (`stileval` only; the default is the first PatternExec block) |
| `-h` | Show the command syntax (`stileval` only) |

**stil2wave** converts a STIL file to waveform data (VCD) for viewers such as
GTKWave. It writes the waveform data to standard error and its log messages to
standard output:

```bash
bin/stil2wave testcases/samples/simple.stil 2> simple.vcd
```

The programs return 0 if there were no errors. Otherwise they return 8 (error),
12 (severe error) or 16 (terminal error, the program had to stop).

## Handling errors in your own program

The library prints a message for every problem. If it can't continue, it also
throws a `STILError`:

```cpp
#include "stilcom.h"
#include "stil.h"

int main(int argc, char *argv[]) {
  for (int i = 1; i < argc; i++) {
    try {
      STIL stil;
      stil.open(argv[i]);
      stil.verify();
      stil.close();
    }
    catch (const STILError & error) {
      std::cerr << argv[i] << ": " << error.what() << std::endl;
    }
  }
}
```

Long patterns are read a piece at a time, so an error can also be thrown while
you go through a pattern, not only by `open`. Only one file can be read at a time.

Problems that don't stop the library are only printed. The global variable
`COM_RC` holds the return code of the worst one so far, and you can set it back
to 0.

## Tests

`make test` in `src` runs everything:

- the sample programs
- `devel-tools/featuretest.sh`: small files in `testcases/features` that cover
  loops, scan procedures, macros, copying, writing, and errors in STIL files
- `devel-tools/pathtest.sh`: long paths and unusual file names
- `devel-tools/regtrun.sh`: the original regression testcase. See
  [testcases/README](testcases/README) for how to add one.

To also check for memory errors and leaks:

```bash
make clean
make -j test CXX="g++ -fsanitize=address,undefined -fno-sanitize-recover=all"
```

GitHub runs the tests both ways on every change, and also with a check for
conflicts between threads (`-fsanitize=thread`).

## Contributing

Bug reports, STIL files that show a problem, and changes are welcome. Coding
conventions are in [docs/Programmers.Guidelines](docs/Programmers.Guidelines).

## License

OpenSTIL is distributed under the Common Public License 1.0 (CPL-1.0). See
[LICENSE](LICENSE). Contributions are made under the same license.

Copyright (c) 2006 International Business Machines Corporation and others. See
[AUTHORS](AUTHORS) for the people behind the project.
