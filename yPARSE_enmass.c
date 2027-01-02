/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yPARSE.h"
#include    "yPARSE_priv.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2018 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might "    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/



/*====================------------------------------------====================*/
/*===----                      configuration                           ----===*/
/*====================------------------------------------====================*/
static void      o___CONFIG__________________o (void) {;}

/* auto     means it immediately reads all records and uses a_verber to handle each of them */
char yPARSE_autoread  (char a_ifile [LEN_PATH], char a_ofile [LEN_PATH], void *a_verber) { return yparse_opener (YPARSE_MANUAL, a_ifile, a_ofile, a_verber, YPARSE_READALL, YPARSE_ONETIME); }

/* manual   means when you call uread, it immediately uses a_verber to handle the current record */
char yPARSE_justread  (char a_ifile [LEN_PATH], char a_ofile [LEN_PATH], void *a_verber) { return yparse_opener (YPARSE_MANUAL, a_ifile, a_ofile, a_verber, YPARSE_NOREAD , YPARSE_ONETIME); }

/* planned  means it configures the system, you define all the verbs, then call yPARSE_read_all which does all the work */
char yPARSE_planned   (char a_ifile [LEN_PATH], char a_ofile [LEN_PATH], void *a_verber) { return yparse_opener (YPARSE_AUTO  , a_ifile, a_ofile, a_verber, YPARSE_NOREAD , YPARSE_ONETIME); }



/*====================------------------------------------====================*/
/*===----                        reading                               ----===*/
/*====================------------------------------------====================*/
static void      o___IN______________________o (void) {;}

char
yPARSE_read_all         (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         n           =   -1;
   int         c           =    0;
   float       x_lowest    =  0.0;
   int         x_next      =   -1;
   char        x_verb      [LEN_LABEL];
   void       *x_voidr     = NULL;
   char      (*x_reader)   (int n, char a_verb [LEN_LABEL]);
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   while (1) {
      rc = yPARSE_read_one (NULL, NULL);
      DEBUG_YPARSE  yLOG_value   ("read"      , n);
      if (rc == 0)  {
         DEBUG_YPARSE   yLOG_note    ("end-of-file");
         break;
      }
      if (rc <  0)  {
         DEBUG_YPARSE   yLOG_note    ("trouble reading record");
         continue;
      }
      yparse_peek_verb (&n, x_verb);
      DEBUG_YPARSE  yLOG_value   ("n"         , n);
      if (n < 0)  {
         DEBUG_YPARSE   yLOG_note    ("verb not recognized");
         continue;
      }
      DEBUG_YPARSE  yLOG_info    ("verb"      , x_verb);
      rc = yparse_verb_by_name   (x_verb, NULL, NULL, NULL, NULL, &x_voidr, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
      DEBUG_YPARSE  yLOG_point   ("reader"    , x_voidr);
      if (x_voidr == NULL) {
         DEBUG_YPARSE   yLOG_note    ("reader not assigned");
         continue;
      }
      x_reader = x_voidr;
      rc = x_reader (G_qin.qu_nfull, x_verb);
      if (rc < 0)  {
         DEBUG_YPARSE   yLOG_note    ("handler not successful");
         continue;
      }
      ++c;
   }
   /*---(limits)-------------------------*/
   DEBUG_YPARSE  yLOG_value   ("c"         , c);
   if (c > 99)  c = 99;
   DEBUG_YPARSE  yLOG_value   ("c"         , c);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return c;
}



/*====================------------------------------------====================*/
/*===----                     outgoing                                 ----===*/
/*====================------------------------------------====================*/
static void      o___OUT_____________________o (void) {;}

char
yPARSE_write_all        (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_verb      [LEN_LABEL] = "";
   void       *x_voidw     = NULL;
   char      (*x_writer)   (int n, char a_verb [LEN_LABEL]);
   float       x_seq       =  0.0;
   char        x_done      =  '-';
   float       x_lowest    =  0.0;
   char        x_run       [LEN_LABEL] = "";
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   DEBUG_YPARSE  yLOG_value   ("count"     , yparse_verb_count ());
   /*---(prepare)------------------------*/
   yparse_verb_reset ();
   /*---(call writers)-------------------*/
   while (1) {
      /*---(find next)-------------------*/
      x_lowest = 999999.0;
      rc = yparse_verb_by_cursor (YDLST_HEAD, x_verb, NULL, NULL, NULL, NULL, &x_voidw, x_writer, &x_seq, x_done, NULL, NULL, NULL, NULL);
      strcpy (x_run, "");
      while (rc >= 0) {
         if      (x_done == 'y')      ;
         else if (x_seq >=  x_lowest) ;
         else    { x_lowest = x_seq;  ystrlcpy (x_run , x_verb, LEN_LABEL); }
         rc = yparse_verb_by_cursor (YDLST_NEXT, x_verb, NULL, NULL, NULL, NULL, &x_voidw, x_writer, &x_seq, x_done, NULL, NULL, NULL, NULL);
      }
      if (x_lowest > 999.0)         break;
      if (strcmp (x_run, "") == 0)  break;
      yparse_verb_done (x_run);
      /*---(filter)----------------------*/
      DEBUG_INPT  yLOG_info    ("x_run"     , x_run);
      DEBUG_INPT  yLOG_point   ("writer"    , x_voidw);
      if (x_voidw == NULL)         continue;
      /*---(handle)----------------------*/
      x_writer = x_voidw;
      rc = x_writer (G_qout.qu_nfull, x_run);
      DEBUG_INPT  yLOG_value   ("call"      , rc);
      if (rc >= 0)  ++c;
      /*---(done)------------------------*/
   }
   /*---(limits)-------------------------*/
   DEBUG_YPARSE  yLOG_value   ("c"         , c);
   if (c > 99)  c = 99;
   DEBUG_YPARSE  yLOG_value   ("c"         , c);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return c;
}



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    end-code    ]]============================*/
