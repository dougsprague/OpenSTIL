/*******************************************************************************
 * Copyright (c) 2006 International Business Machines Corporation
 * All rights reserved. This program and the accompanying materials
 * are made available under the terms of the Common Public License v1.0
 * which accompanies this distribution, and is available at
 * http://www.opensource.org/licenses/cpl1.0.php
 *
 * Contributors:
 *    Douglas Sprague, Joel Wheeler - initial API and implementation
 *
 *****************************************************************************/

#ifndef COM_H
#define COM_H

/*=== C Libraries ===========================================================*/
#include <string.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <netinet/in.h>  // network byte order & host byte order routines


typedef int                    BOOLEAN;
#ifndef TRUE
  #define TRUE           1
#endif
#ifndef FALSE
  #define FALSE          0
#endif
typedef char                    *STRING;
typedef unsigned char            UCHAR;
typedef signed char              SCHAR;

// if linux/gcc 64bit or AIX/xlC 64bit
#if defined(__LP64__) || defined(__64BIT__)
typedef unsigned int             ULONG;            // 64 bits
typedef signed int               LONG;
#else
typedef unsigned long int        ULONG;            // 32 bits
typedef signed long int          LONG;
#endif
typedef unsigned short int       USHORT;           // 16 bits
typedef signed short int         SHORT;
typedef signed long long int     LONG_LONG;        // 64 bits
typedef unsigned long long int   LONG_ULONG;
typedef float                    FLOAT;
typedef double                   DOUBLE;
typedef long double              LDOUBLE;

typedef LONG_LONG                TIME_T;

/*=== Macros ================================================================*/

//#ifdef _LARGE_FILES
//#define fseek   fseeko
//#endif

#ifndef MIN
#define MIN(X,Y)       ((X) < (Y) ? (X) : (Y))
#endif

#ifndef MAX
#define MAX(X,Y)       ((X) > (Y) ? (X) : (Y))
#endif

#ifndef ABS
#define ABS(X)         ((X) < 0 ? -(X) : (X))
#endif

#ifndef INRANGE
#define INRANGE(X,Y,Z) ((X) >= (Y) && (X) <= (Z))
#endif

/* the types of messages                                                     */
enum   MSG_LEV_ {SEV_T,SEV_S,SEV_E,SEV_W,SEV_I,NOID,FLUSH,STATS,SEV_1,SEV_2,SEV_3,SEV_4,SEV_5};

/*=== Errors ================================================================*/

// Thrown by MSG for a terminal error (SEV_T, or lower if set by com_abortrc).
// The message has already been printed. what() returns its text.
class STILError : public std::runtime_error {
  public:
    STILError(const std::string & text, LONG code) :
      std::runtime_error(text), m_code(code) {}

    // - Get the return code: 16 for SEV_T, 12 for SEV_S, 8 for SEV_E, 4 for SEV_W
    LONG getCode() const { return m_code; }

  private:
    LONG m_code;
};

/*=== Global Variables=======================================================*/
extern LONG      COM_RC;      // Return code of the worst message so far
extern LONG      COM_SRC;
extern LONG      COM_ABORT_RC;
extern LONG      COM_DBGLEV;
extern LONG      COM_MSGFLUSH;

/* generate a severity level trace message                                   */
#define TRACEID(FNAME,TRACELEV)\
          LONG SRC = 0;\
          const char* FUNCNAME = FNAME;\
          MSG(TRACELEV,("entering ..."));

#define MSGSTR  com_msgstr

/* common message handler/formatter (-6 for the T,S,E,W,I,NOID & STATS msgs) */
#define MSG(SEVLEV,PRINTFARG) \
          if (SEVLEV-6 <= COM_DBGLEV) \
            com_msg(SEVLEV,(const char*)FUNCNAME,&SRC,(const char*)com_msgstr PRINTFARG);


/*=== Common Function Prototypes ============================================*/
LONG    com_abortrc(STRING);
LONG    com_debuglevel(STRING);
void    com_msg(MSG_LEV_, const char*, LONG *, const char*);
const char*  com_msgstr(const char*,...);

// Run a program's main function, handle any errors it throws, and return the
// exit code for the program: 0, or the return code of the worst error reported
int     com_run_program(void (*program)(LONG, char **), int argc, char *argv[]);

#endif /* COM_H */
