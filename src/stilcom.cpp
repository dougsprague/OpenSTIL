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



#include <errno.h>
#include <sys/stat.h>

#include <stdarg.h>
#include "stilcomstr.h"

#include "stilcom.h"



using std::ofstream;
using std::cout;
using std::endl;
using std::flush;

#define COM_MSGBUF_LEN  32000


// global variables set to defaults
BOOLEAN  buf_overflow     = false;
LONG     COM_RC           =  0;
LONG     COM_ABORT_RC     = 16;
LONG     COM_DBGLEV       =  0;
LONG     COM_MSGFLUSH     =  0; // don't flush every msg. override for xldb use
char     COM_MSGBUF[COM_MSGBUF_LEN] = "";
ofstream COM_ostats;

//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_abortrc                                                   ³
//!³                                                                          ³
//!³ Purpose  : Common processor of the abort level.                          ³
//!³                                                                          ³
//!³ Parms    : (STRING) the specified abort level (W, E, S or T).            ³
//!³                                                                          ³
//!³ Returns  : (LONG ) SRC.                                                  ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ

LONG  com_abortrc(STRING abortlev) {

  TRACEID("com_abortrc",SEV_5);

  //! Ensure that a valid abort level is specified
  if (strlen(abortlev) != 3) {
    MSG(SEV_E,("Invalid Abort Level specified(%s). Must be '-a#', "
               "where # is W, E, S or T.",abortlev))
  }

  //! Set the global abort RC to the corresponding abort level
  switch (abortlev[2]) {
    case 'w': case 'W': COM_ABORT_RC =  4; break;
    case 'e': case 'E': COM_ABORT_RC =  8; break;
    case 's': case 'S': COM_ABORT_RC = 12; break;
    case 't': case 'T': COM_ABORT_RC = 16; break;
    default : MSG(SEV_E,("Invalid Abort Level specified(%s). Must be '-a#', "
                         "where # is W, E, S or T.",abortlev))
  }

  return(SRC);

} // com_abortrc


//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_debuglevel                                                ³
//!³                                                                          ³
//!³ Purpose  : Common processor of the debug level.                          ³
//!³                                                                          ³
//!³ Parms    : (STRING) the specified debug level (0, 1, 2, 3, 4 or 5).      ³
//!³                                                                          ³
//!³ Returns  : (LONG ) SRC.                                                  ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ

LONG  com_debuglevel(STRING debuglev) {

  TRACEID("com_debuglevel",SEV_5);

  //! Ensure that a valid debug level is specified
  if (strlen(debuglev) != 3) {
    MSG(SEV_E,("Invalid Debug Level specified(%s). Must be '-d#', "
               "where # is 0, 1, 2, 3, 4 or 5.",debuglev))
  }

  //! Set the global debug level
  if ((debuglev[2] >= '0') && (debuglev[2] <= '5')) {
    COM_DBGLEV = atol(&debuglev[2]);
  }
  else { MSG(SEV_E,("Invalid Debug Level specified(%s). Must be '-d#', "
                    "where # is 0, 1, 2, 3, 4 or 5.",debuglev))
  }

  return(SRC);

} // com_debuglevel


//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_msg                                                       ³
//!³                                                                          ³
//!³ Purpose  : Common processor for handling message requests. Also checks   ³
//!³            the corresponding message code against the global return      ³
//!³            code to determine if processing should terminate.             ³
//!³                                                                          ³
//!³ Parms    : (MSG_LEV_) the type of message being written.                 ³
//!³            (const char *) the file id.                                   ³
//!³            (LONG*)        pointer to the local return code               ³
//!³            (const char *) printf-type format sstring.                     ³
//!³                                                                          ³
//!³ Returns  : (void)                                                        ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
void   com_msg(MSG_LEV_       msg_lev,
               const STRING   fileid,
               LONG          *p_SRC,
               const STRING   msgtext) {
  com_msg(msg_lev, (const char*)fileid, p_SRC, (const char*)msgtext);
}

//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_msg                                                       ³
//!³                                                                          ³
//!³ Purpose  : Common processor for handling message requests. Also checks   ³
//!³            the corresponding message code against the global return      ³
//!³            code to determine if processing should terminate.             ³
//!³                                                                          ³
//!³ Parms    : (MSG_LEV_) the type of message being written.                 ³
//!³            (const char *) the file id.                                   ³
//!³            (LONG*)        pointer to the local return code               ³
//!³            (const char *) printf-type format sstring.                     ³
//!³                                                                          ³
//!³ Returns  : (void)                                                        ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
void   com_msg(MSG_LEV_       msg_lev,
               const char*    fileid,
               LONG          *p_SRC,
               const char*    msgtext) {

  const char*  msg_val_[12] = {"T- ","S- ","E- ","W- ","I- ","   ","   ",
                               "1- ","2- ","3- ","4- ","5- "};

  LONG         rc_codes[12] = {16, 12, 8, 4, 0, 0, 0, 0, 0, 0, 0, 0};

  LONG         buf_len      =  0;

  bool         disk_full_reported = false;

  // If the length of the message is equal or greater than the message buffer size
  if (buf_overflow == true) {

     // What is the length of the truncated sstring that overflowed the message buffer.
     buf_len = strlen(msgtext);

     //! Otherwise, append the file name in brackets with a newline.
     cout << " [" << fileid << "]\n";

     //! Maximize the global RC with the RC which corresponds to the message level.
     COM_RC = MAX(COM_RC,16);

     //! Maximize the global SRC with the RC which corresponds to the message level.
     *p_SRC = MAX(*p_SRC,16);

     cout << "   *** The message above was too long and has been cut off.     ***\n";

     // This is always a terminal error
     buf_overflow = false;
     throw STILError(msgtext,16);
  }

  //! If the messages is "STATS" then echo it to the stats stream
  if ((msg_lev == STATS) && (COM_ostats.good()))
     COM_ostats << msgtext << endl;

  //! Output the message type indicator
  cout << msg_val_[msg_lev];

  //! Output the message text
  cout << msgtext;

  //! If the message is a NOID then end it with a newline
  if ( (msg_lev == NOID) || (msg_lev == STATS) ) {
     cout << endl;
  }
  else if (msg_lev == FLUSH) {
    cout << endl;
    cout << flush;
  }
  else {
     //! Otherwise, append the file name in brackets with a newline.
     cout << " [" << fileid << "]\n";

     //! Maximize the global RC with the RC which corresponds to the message level.
     COM_RC = MAX(COM_RC,rc_codes[msg_lev]);

     //! Maximize the global SRC with the RC which corresponds to the message level.
     *p_SRC = MAX(*p_SRC,rc_codes[msg_lev]);

     //! Check to see if fail bit set. If "yes", then disk space is
     //!  probably used up, write to stderr so user sees something since
     //!  log may be empty or missing last message.
     if ((cout.fail()) && (!disk_full_reported)) {
       std::cerr << "Disk appears to be full, last message was:  " << msgtext << endl;
       disk_full_reported = true;

       //! Set COM_RC to ensure that we exit program since no disk space
       //! is a terminal error.
       if (COM_RC < COM_ABORT_RC) {
         COM_RC = COM_ABORT_RC;
       } /* endif */

     } /* endif */

     //! Test this message's RC against the abort RC and give up accordingly.
     //! Not the global RC: the caller may have handled an earlier error.
     if ( (rc_codes[msg_lev] >= COM_ABORT_RC) || disk_full_reported ) {
        cout << flush;            // Flush all terminal messages
        //! Check to see if fail bit set. If "yes", then disk space is
        //!  probably used up, write to stderr so user sees something since
        //!  log may be empty or missing last message.
        if ((cout.fail()) && (!disk_full_reported)) {
          std::cerr << "Flushing buffer failed due to full disk, last message was:  " << msgtext << endl;
          disk_full_reported = true;

        } /* endif */

        throw STILError(msgtext, disk_full_reported ? COM_RC : rc_codes[msg_lev]);
     }

     //! Flush the buffer after the message if globally desired
     if (COM_MSGFLUSH) cout << flush;

  }

} // com_msg

//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_msgstr                                                    ³
//!³                                                                          ³
//!³ Purpose  : Format a sstring with printf-type syntax.                      ³
//!³                                                                          ³
//!³ Parms    : (const STRING) printf-type format sstring.                     ³
//!³                 (copy from function above-change both)                   ³
//!³ Returns  : (STRING)                                                      ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
const char*   com_msgstr( const STRING   format, ...) {

  LONG   i      = 0;
  LONG   msglen = 0;
  char   tmpstr[COM_MSGBUF_LEN];

  // NOTE: The format, ... in the declaration above ... means that the number and types
  //       of arguments may vary. The declaration ... can only appear at the end of an
  //       argument list.

  //! Declare the argument pointer structure
  va_list ap;

  //! Initialize the argument pointer to the first required argument
  va_start(ap,format);

  //! Call "vsnprintf" to format the sstring and save it to the common buffer area
  msglen = vsnprintf(COM_MSGBUF,COM_MSGBUF_LEN,format,ap);

  //! Cleanup argument processing
  va_end(ap);

  // If the length of the message is equal or greater than the message buffer size

  if (msglen >= COM_MSGBUF_LEN) {

      // Set a flag indicating we overflowed the message buffer.
      buf_overflow = true;

      // Clear the temporary area
      memset (&tmpstr, 0, COM_MSGBUF_LEN);

      // Copy the minimum amount (the message buffer length)
      strncpy(tmpstr, COM_MSGBUF, MIN(msglen, COM_MSGBUF_LEN-1));

      tmpstr[MIN(msglen, COM_MSGBUF_LEN-1)] = '\0';

      // Clear the original message buffer area
      memset (&COM_MSGBUF, 0, COM_MSGBUF_LEN);

      // Copy the truncated sstring back to the message buffer area
      strcpy(COM_MSGBUF, tmpstr);

// debug - check the new length of the
msglen = strlen(COM_MSGBUF);
  }

  return COM_MSGBUF;
}


//!ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
//!³                                                                          ³
//!³ Name     : com_msgstr                                                    ³
//!³                                                                          ³
//!³ Purpose  : Format a sstring with printf-type syntax.                      ³
//!³                                                                          ³
//!³ Parms    : (const char *) printf-type format sstring.                     ³
//!³                                                                          ³
//!³ Returns  : (STRING)                                                      ³
//!³                                                                          ³
//!ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
const char*   com_msgstr( const char*    format, ...) {

  LONG   i      = 0;
  LONG   msglen = 0;
  char   tmpstr[COM_MSGBUF_LEN];

  // NOTE: The format, ... in the declaration above ... means that the number and types
  //       of arguments may vary. The declaration ... can only appear at the end of an
  //       argument list.

  //! Declare the argument pointer structure
  va_list ap;

  //! Initialize the argument pointer to the first required argument
  va_start(ap,format);

  //! Call "vsnprintf" to format the sstring and save it to the common buffer area
  msglen = vsnprintf(COM_MSGBUF,COM_MSGBUF_LEN,format,ap);

  //! Cleanup argument processing
  va_end(ap);

  // If the length of the message is equal or greater than the message buffer size

  if (msglen >= COM_MSGBUF_LEN) {

      // Set a flag indicating we overflowed the message buffer.
      buf_overflow = true;

      // Clear the temporary area
      memset (&tmpstr, 0, COM_MSGBUF_LEN);

      // Copy the minimum amount (the message buffer length)
      strncpy(tmpstr, COM_MSGBUF, MIN(msglen, COM_MSGBUF_LEN-1));

      tmpstr[MIN(msglen, COM_MSGBUF_LEN-1)] = '\0';

      // Clear the original message buffer area
      memset (&COM_MSGBUF, 0, COM_MSGBUF_LEN);

      // Copy the truncated sstring back to the message buffer area
      strcpy(COM_MSGBUF, tmpstr);

// debug - check the new length of the
msglen = strlen(COM_MSGBUF);
  }

  return COM_MSGBUF;
}

//--------------------------------------------------------------------------
//!
//!\brief   Run a program's main function and handle any errors it throws
//!
//!\param   program  The function to run
//!\param   argc     Number of arguments for it
//!\param   argv     Arguments for it
//!
//!\return  (int) Exit code for the program: 0, or the return code of the worst
//!               error reported. Warnings do not count.
//!
//--------------------------------------------------------------------------
int com_run_program(void (*program)(LONG, char **), int argc, char *argv[]) {

  try {
    program(argc,argv);
  }
  catch (const STILError & error) {
    // The message has already been printed
    cout << "   *** Abort Level obtained -- Execution Terminated ***\n";
    COM_RC = MAX(COM_RC,error.getCode());
  }
  catch (const std::exception & error) {
    cout << "T- Unexpected error: " << error.what() << "\n";
    COM_RC = 16;
  }

  cout << flush;
  if (cout.fail() && COM_RC < 16) {
    std::cerr << "Unable to write all of the output. The disk may be full." << endl;
    COM_RC = 16;
  }

  return (COM_RC >= 8) ? COM_RC : 0;

} // com_run_program
