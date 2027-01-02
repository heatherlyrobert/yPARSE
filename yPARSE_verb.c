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

/*
 *  readers and writers must accept two arguments...
 *  1) n       reference number (out is a sequence, in is file line number)
 *  2) a_verb  the string verb name to verify and prepare
 *  these two provide excellent, targeted debugging information
 *
 *
 *
 */


#define     MAX_COLS      29
#define     MAX_VERBS     98 
typedef     struct cVERBS   tVERBS;
struct cVERBS {
   /*---(master)------------*/
   char        ve_source   [LEN_LABEL];     /* program requesting (tracing)   */
   char        ve_verb     [LEN_LABEL];     /* verb name as used in files     */
   char        ve_specs    [LEN_TITLE];     /* field specifications           */
   char        ve_refmask  [LEN_TITLE];     /* where numrefs are allowed      */
   char        ve_mode;                     /* one char yvikeys mode id       */
   char        ve_mask;                     /* field for reload/change        */
   /*---(handlers)----------*/
   int         (*ve_reader)  (int n, char a_verb [LEN_LABEL]);  /* auto-processing       */
   int         (*ve_writer)  (int n, char a_verb [LEN_LABEL]);  /* auto-processing       */
   /*---(enmass)------------*/
   float       ve_seq;                      /* enmass : writing sequence      */
   char        ve_done;                     /* enmass : written (y/n)         */
   /*---(descriptive)-------*/
   char        ve_flags    [LEN_TITLE];     /* flags for source-program       */
   char        ve_labels   [LEN_FULL];      /* field labels for headers       */
   char        ve_desc     [LEN_DESC ];     /* long verb description          */
   /*---(read stats)--------*/
   int         ve_ruses;
   int         ve_rasked;
   int         ve_ravail;
   int         ve_rpass;
   int         ve_rskip;
   int         ve_rfail;
   int         ve_rboom;
   int         ve_rrefs;
   /*---(write stats)-------*/
   int         ve_wuses;
   int         ve_wasked;
   int         ve_wavail;
   int         ve_wpass;
   int         ve_wskip;
   int         ve_wfail;
   int         ve_wboom;
   int         ve_wrefs;
   /*---(done)--------------*/
};
tVERBS      S_verbs   [MAX_VERBS];
int         S_nverb   = 0;
int         S_cverb   = 0;
char       *S_nada    = "";

static struct {
   /*---(read stats)--------*/
   int         to_ruses;
   int         to_rasked;
   int         to_ravail;
   int         to_rpass;
   int         to_rskip;
   int         to_rfail;
   int         to_rboom;
   int         to_rrefs;
   /*---(write stats)-------*/
   int         to_wuses;
   int         to_wasked;
   int         to_wavail;
   int         to_wpass;
   int         to_wskip;
   int         to_wfail;
   int         to_wboom;
   int         to_wrefs;
   /*---(done)--------------*/
} S_total;



/*====================------------------------------------====================*/
/*===----                       program level                          ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;};

char
yparse_verb__wipe       (char n)
{
   char        rce         =  -10;
   /*---(defense)-----------*/
   --rce;  if (n < 0)           return rce;
   --rce;  if (n >= MAX_VERBS)  return rce;
   /*---(master)------------*/
   ystrlcpy (S_verbs [n].ve_source , "", LEN_LABEL);
   ystrlcpy (S_verbs [n].ve_verb   , "", LEN_LABEL);
   ystrlcpy (S_verbs [n].ve_specs  , "", LEN_TITLE);
   ystrlcpy (S_verbs [n].ve_refmask, "", LEN_TITLE);
   S_verbs [n].ve_mode    =  '´';
   S_verbs [n].ve_mask    =   -1;
   /*---(handlers)----------*/
   S_verbs [n].ve_reader  = NULL;
   S_verbs [n].ve_writer  = NULL;
   S_verbs [n].ve_seq     =  0.0;
   S_verbs [n].ve_done    =  '´';
   /*---(descriptive)-------*/
   ystrlcpy (S_verbs [n].ve_flags  , "", LEN_TITLE);
   ystrlcpy (S_verbs [n].ve_labels , "", LEN_FULL);
   ystrlcpy (S_verbs [n].ve_desc   , "", LEN_DESC);
   /*---(read stats)--------*/
   S_verbs [n].ve_ruses   =    0;
   S_verbs [n].ve_rasked  =    0;
   S_verbs [n].ve_ravail  =    0;
   S_verbs [n].ve_rpass   =    0;
   S_verbs [n].ve_rskip   =    0;
   S_verbs [n].ve_rfail   =    0;
   S_verbs [n].ve_rboom   =    0;
   /*---(write stats)-------*/
   S_verbs [n].ve_wuses   =    0;
   S_verbs [n].ve_wasked  =    0;
   S_verbs [n].ve_wavail  =    0;
   S_verbs [n].ve_wpass   =    0;
   S_verbs [n].ve_wskip   =    0;
   S_verbs [n].ve_wfail   =    0;
   S_verbs [n].ve_wboom   =    0;
   /*---(complete)----------*/
   return 0;
}

char
yparse_verb_purge_tot   (void)
{
   /*---(read stats)--------*/
   S_total.to_ruses   =    0;
   S_total.to_rasked  =    0;
   S_total.to_ravail  =    0;
   S_total.to_rpass   =    0;
   S_total.to_rskip   =    0;
   S_total.to_rfail   =    0;
   S_total.to_rboom   =    0;
   /*---(write stats)-------*/
   S_total.to_wuses   =    0;
   S_total.to_wasked  =    0;
   S_total.to_wavail  =    0;
   S_total.to_wpass   =    0;
   S_total.to_wskip   =    0;
   S_total.to_wfail   =    0;
   S_total.to_wboom   =    0;
   /*---(complete)----------*/
   return 0;
}

char
yparse_verb__purge      (void)
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(walk entries)-------------------*/
   for (i = 0; i < MAX_VERBS; ++i) {
      yparse_verb__wipe (i);
   }
   /*---(counts)-------------------------*/
   S_nverb = 0;
   S_cverb = 0;
   yparse_verb_purge_tot ();
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char yparse_verb_init        (void) { return yparse_verb__purge (); }
char yparse_verb_wrap        (void) { return yparse_verb__purge (); }



/*====================------------------------------------====================*/
/*===----                      verb handler                            ----===*/
/*====================------------------------------------====================*/
static void      o___HANDLER_________________o (void) {;};

char
yPARSE_handler_max      (char a_source [LEN_LABEL], char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], char a_refmask [LEN_TITLE], char a_mode, char a_mask, void *a_reader, void *a_writer, float a_seq, char a_flags [LEN_TITLE], char a_labels [LEN_FULL], char a_desc [LEN_DESC])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_len       =    0;
   int         n           =    0;
   char        x_found     =    0;
   char        x_new       =  '-';
   char        x_source    [LEN_LABEL] = "";
   char        x_speclist  [LEN_TITLE] = "";
   char        x_numrefs   [LEN_TITLE] = "";
   char        x_labels    [LEN_FULL]  = "";
   int         ls, ln;
   int         i           =   0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(quick-stop)---------------------*/
   DEBUG_YPARSE   yLOG_char    ("my_ready"   , myPARSE.my_ready);
   --rce;  if (myPARSE.my_ready != 'y') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(manditory defense)--------------*/
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   --rce;  if (a_verb  == NULL || a_verb  [0] == '\0') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("a_verb"    , a_verb);
   x_len = strlen (a_verb);
   DEBUG_YPARSE   yLOG_value   ("x_len"     , x_len);
   --rce;  if (x_len > 12) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   rc = ystrlgood (a_verb, YSTR_VERBS, LEN_LABEL);
   if (rc < 0) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check existing)-----------------*/
   n = x_found = yparse_verb_by_name (a_verb, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("S_nverb"   , S_nverb);
   DEBUG_YPARSE   yLOG_value   ("find"      , n);
   if (n < 0) {
      n = S_nverb;
      x_new = 'y';
   }
   DEBUG_YPARSE   yLOG_value   ("n"         , n);
   /*---(source defense)-----------------*/
   DEBUG_YPARSE   yLOG_point   ("a_source"  , a_source);
   --rce;  if (x_new == 'y' || a_source != NULL) {
      /*---(null/empty)------------------*/
      if (a_source  == NULL || a_source  [0] == '\0') {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YPARSE   yLOG_info    ("a_source"  , a_source);
      /*---(legal)-----------------------*/
      ystrlcpy (x_source, a_source, LEN_LABEL);
      if (strcmp (a_source, "(TEMP)") != 0) {
         rc = ystrlgood (x_source, YSTR_ALPHA, LEN_LABEL);
         DEBUG_YPARSE   yLOG_value   ("source"    , rc);
         if (rc < 0) {
            DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
      }
      /*---(done)------------------------*/
   }
   DEBUG_YPARSE   yLOG_info    ("x_source"  , x_source);
   /*---(speclist defense)---------------*/
   DEBUG_YPARSE   yLOG_point   ("a_speclist", a_speclist);
   --rce;  if (x_new == 'y' || a_speclist != NULL) {
      /*---(null/empty)------------------*/
      if (a_speclist == NULL || a_speclist [0] == '\0') {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YPARSE   yLOG_info    ("a_speclist", a_speclist);
      /*---(legal)-----------------------*/
      rc = yparse_spec_check_list (a_speclist, x_speclist);
      DEBUG_YPARSE   yLOG_point   ("x_speclist", x_speclist);
      DEBUG_YPARSE   yLOG_value   ("check"     , rc);
      if (rc < 0) {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(done)------------------------*/
   }
   DEBUG_YPARSE   yLOG_info    ("x_speclist", x_speclist);
   /*---(numrefs fixing)-----------------*/
   DEBUG_YPARSE   yLOG_point   ("a_refmask" , a_refmask);
   if (strcmp (S_verbs [n].ve_refmask, "") == 0 || a_refmask != NULL) {
      ls = strlen (x_speclist);
      sprintf (x_numrefs, "%*.*s", ls, ls, YSTR_DASH);
      DEBUG_YPARSE   yLOG_info    ("x_numrefs" , x_numrefs);
   }
   if (a_refmask != NULL) {
      DEBUG_YPARSE   yLOG_info    ("a_refmask" , a_refmask);
      ln = strlen (a_refmask);
      if (ln > ls)  ln = ls;
      for (i = 0; i < ln; ++i)  x_numrefs [i] = a_refmask [i];
   }
   DEBUG_YPARSE   yLOG_info    ("x_numrefs" , x_numrefs);
   /*---(labels defense)-----------------*/
   DEBUG_YPARSE   yLOG_point   ("a_labels"  , a_labels);
   --rce;  if (x_new == 'y' || a_labels != NULL) {
      /*---(null/empty)------------------*/
      if (a_labels == NULL || a_labels [0] == '\0')  ystrlcpy (x_labels, ""      , LEN_FULL);
      else                                           ystrlcpy (x_labels, a_labels, LEN_FULL);
      DEBUG_YPARSE   yLOG_info    ("x_labels"  , x_labels);
      /*---(legal)-----------------------*/
      if (strcmp (x_labels, "") != 0) {
         rc = ystrlgood (x_labels, YSTR_ALLCHAR ",@#!?_", LEN_FULL);
         DEBUG_YPARSE   yLOG_value   ("labels"    , rc);
         if (rc < 0) {
            DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
      }
      /*---(done)------------------------*/
   }
   DEBUG_YPARSE   yLOG_info    ("x_labels"  , x_labels);
   /*---(debugging/tracing)--------------*/
   if (strcmp (x_source  , "") != 0)  ystrlcpy (S_verbs [n].ve_source, x_source  , LEN_LABEL);
   /*---(copy manditory)-----------------*/
   if (x_new == 'y')                  ystrlcpy (S_verbs [n].ve_verb   , a_verb    , LEN_LABEL);
   if (strcmp (x_speclist, "") != 0)  ystrlcpy (S_verbs [n].ve_specs  , x_speclist, LEN_TITLE);
   if (strcmp (x_numrefs , "") != 0)  ystrlcpy (S_verbs [n].ve_refmask, x_numrefs , LEN_TITLE);
   /*---(copy optional)------------------*/
   if (a_mode   != 0   )  S_verbs [n].ve_mode    = a_mode;
   if (a_seq    >  0.0 )  S_verbs [n].ve_seq     = a_seq;
   if (a_mask   >  -2  )  S_verbs [n].ve_mask    = a_mask;
   if (a_reader != NULL)  S_verbs [n].ve_reader  = a_reader;
   if (a_writer != NULL)  S_verbs [n].ve_writer  = a_writer;
   if (a_flags  != NULL)  ystrlcpy (S_verbs [n].ve_flags , a_flags , LEN_TITLE);
   if (strcmp (x_labels, "") != 0)  ystrlcpy (S_verbs [n].ve_labels, x_labels, LEN_FULL);
   if (a_desc   != NULL)  ystrlcpy (S_verbs [n].ve_desc  , a_desc  , LEN_DESC);
   /*---(update)-------------------------*/
   if (x_found < 0)  ++S_nverb;
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yPARSE_handler_plus     (char a_source [LEN_LABEL], char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], void *a_reader, void *a_writer, float a_seq, char a_labels [LEN_RECD])
{
   return yPARSE_handler_max (a_source, a_verb, a_speclist, NULL, '´', -1, a_reader, a_writer, a_seq, NULL, a_labels, NULL);
}

char
yPARSE_handler_small    (char a_source [LEN_LABEL], char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], void *a_reader, void *a_writer)
{
   return yPARSE_handler_max (a_source, a_verb, a_speclist, NULL, '´', -1, a_reader, a_writer, 0.0, NULL, NULL, NULL);
}

char
yparse_handler_temp     (char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE])
{
   return yPARSE_handler_max ("(TEMP)", a_verb, a_speclist, NULL, '´', -1, NULL, NULL, 0.0, NULL, NULL, NULL);
}

char
yparse_handler_remove   (char a_verb [LEN_LABEL])
{
   char        rce         =  -10;
   int         n           =    0;
   char        x_source    [LEN_LABEL] = "";
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   n = yparse_verb_by_name     (a_verb, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   DEBUG_YPARSE  yLOG_value   ("by_name"   , n);
   --rce;  if (n < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (x_source, S_verbs [n].ve_source, LEN_LABEL);
   DEBUG_YPARSE  yLOG_info    ("x_source"  , x_source);
   if (strcmp (x_source, "(TEMP)") != 0)  {
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_YPARSE  yLOG_value   ("S_nverb"   , S_nverb);
   if (n + 1 == S_nverb) {
      yparse_verb__wipe (n);
      --S_nverb;
      DEBUG_YPARSE  yLOG_value   ("S_nverb"   , S_nverb);
   }
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      searching for verbs                     ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;};

char yparse_verb_count  (void)  { return S_nverb; }

char
yparse_verb__search     (char a_verb [LEN_LABEL], char a_dir, char a_index, char r_verb [LEN_LABEL], char r_specs [LEN_TITLE], char r_refmask [LEN_TITLE], uchar *r_mode, char *r_mask, void **r_reader, void **r_writer, float *r_seq, char *r_done, char r_flags [LEN_TITLE], char r_labels [LEN_FULL], char r_desc [LEN_DESC], char d_entry [LEN_HALF])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   char        n           =    0;
   char        x_found     =  '-';
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_verb   != NULL)  strcpy (r_verb   , "");
   if (r_specs  != NULL)  strcpy (r_specs  , "");
   if (r_mode   != NULL)  *r_mode   =  '·';
   if (r_mask   != NULL)  *r_mask   =   -1;
   if (r_reader != NULL)  *r_reader = NULL;
   if (r_writer != NULL)  *r_writer = NULL;
   if (r_seq    != NULL)  *r_seq    =  0.0;
   if (r_done   != NULL)  *r_done   =  '-';
   if (r_flags  != NULL)  strcpy (r_flags  , "");
   if (r_labels != NULL)  strcpy (r_labels , "");
   if (r_desc   != NULL)  strcpy (r_desc   , "");
   if (d_entry  != NULL)  ystrlcpy (d_entry, yparse_verb_empty (), LEN_HALF);
   /*---(title)--------------------------*/
   if (a_dir == 'T') {
      if (d_entry  != NULL)  strcpy (d_entry, "##  ---verb-----  ---specs----  M  mk  rdr wrt  seq  D  ---flags----  ---lables-----------------------------------------  ---desc-----------------------  Ï");
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return RC_ACK;
   }
   /*---(quick-out)----------------------*/
   DEBUG_YPARSE  yLOG_value   ("S_nverb"   , S_nverb);
   --rce;  if (S_nverb == 0) {
      if (d_entry  != NULL)  strcpy (d_entry, "(empty)");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   DEBUG_YPARSE yLOG_char    ("a_dir"     , a_dir);
   DEBUG_YPARSE yLOG_value   ("a_index"   , a_index);
   /*---(handlen verb)-------------------*/
   --rce;  if (a_verb != NULL) {
      DEBUG_YPARSE yLOG_note    ("requested name search");
      for (i = 0; i < S_nverb; ++i) {
         if (S_verbs [i].ve_verb [0] != a_verb [0])      continue;
         if (strcmp (S_verbs [i].ve_verb, a_verb) != 0)  continue;
         DEBUG_YPARSE   yLOG_note    ("FOUND");
         n = i;
         x_found = 'y';
         break;
      }
   }
   /*---(handle cursor)------------------*/
   else if (a_dir >  0) {
      DEBUG_YPARSE yLOG_note    ("requested cursoring");
      /*---(prepare)---------------------*/
      n = S_cverb;
      DEBUG_YPARSE yLOG_value   ("n"         , n);
      /*---(update)----------------------*/
      --rce;  switch (a_dir) {
      case YDLST_HEAD : case YDLST_DHEAD :
         n = 0;
         break;
      case YDLST_PREV : case YDLST_DPREV :
         --n;
         break;
      case YDLST_CURR : case YDLST_DCURR :
         n = n;
         break;
      case YDLST_NEXT : case YDLST_DNEXT :
         ++n;
         break;
      case YDLST_TAIL : case YDLST_DTAIL :
         n = S_nverb - 1;
         break;
      default         :
         DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YPARSE yLOG_value   ("n"         , n);
   }
   /*---(handle index)-------------------*/
   else if (a_index >= 0) {
      DEBUG_YPARSE yLOG_note    ("requesed indexing");
      n = a_index;
   }
   /*---(handle trouble)-----------------*/
   else {
      DEBUG_YPARSE  yLOG_note    ("neither verb, cursor, or index search");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(handle endpoints)---------------*/
   DEBUG_YPARSE yLOG_value   ("n"         , n);
   --rce;  if (n <  0) {
      if (d_entry != NULL)  strcpy (d_entry, "(underflow)");
      S_cverb = 0;
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (n >= MAX_VERBS) {
      if (d_entry != NULL)  strcpy (d_entry, "(overflow)");
      S_cverb = S_nverb - 1;
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (n >= S_nverb) {
      if (d_entry != NULL)  strcpy (d_entry, "(n/a)");
      S_cverb = S_nverb - 1;
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(find)---------------------------*/
   if (a_verb == NULL) {
      for (i = 0; i < S_nverb; ++i) {
         DEBUG_YPARSE yLOG_complex ("loop"      , "%2d#, %2dn, %s", i, n, S_verbs [i].ve_verb);
         if (i == n) {
            DEBUG_YPARSE yLOG_note    ("found it");
            x_found = 'y';
            break;
         }
      }
   }
   /*---(not found)----------------------*/
   DEBUG_YPARSE  yLOG_char    ("x_found"   , x_found);
   --rce;  if (x_found != 'y') {
      if (d_entry != NULL)  strcpy (d_entry, "(n/a)");
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   S_cverb = n;
   if (r_verb   != NULL)  ystrlcpy (r_verb   , S_verbs [n].ve_verb  , LEN_LABEL);
   if (r_specs  != NULL)  ystrlcpy (r_specs  , S_verbs [n].ve_specs , LEN_TITLE);
   if (r_mode   != NULL)  *r_mode   =  S_verbs [n].ve_mode;
   if (r_mask   != NULL)  *r_mask   =  S_verbs [n].ve_mask;
   if (r_reader != NULL)  *r_reader =  S_verbs [n].ve_reader;
   if (r_writer != NULL)  *r_writer =  S_verbs [n].ve_writer;
   if (r_seq    != NULL)  *r_seq    =  S_verbs [n].ve_seq;
   if (r_done   != NULL)  *r_done   =  S_verbs [n].ve_done;
   if (r_flags  != NULL)  ystrlcpy (r_flags  , S_verbs [n].ve_flags , LEN_TITLE);
   if (r_labels != NULL)  ystrlcpy (r_labels , S_verbs [n].ve_labels, LEN_FULL);
   if (r_desc   != NULL)  ystrlcpy (r_desc   , S_verbs [n].ve_desc  , LEN_DESC);
   if (d_entry  != NULL)  ystrlcpy (d_entry, yparse_verb_entry (n), LEN_HALF);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return n;
}

char
yparse_verb_by_name     (char a_verb [LEN_LABEL], char r_specs [LEN_TITLE], char r_refmask [LEN_TITLE], uchar *r_mode, char *r_mask, void **r_reader, void **r_writer, float *r_seq, char *r_done, char r_flags [LEN_TITLE], char r_labels [LEN_FULL], char r_desc [LEN_DESC], char d_entry [LEN_HALF])
{
   return yparse_verb__search  (a_verb, -1, -1, NULL, r_specs, r_refmask, r_mode, r_mask, r_reader, r_writer, r_seq, r_done, r_flags, r_labels, r_desc, d_entry);
}

char
yparse_verb_by_cursor   (char a_dir, char r_verb [LEN_LABEL], char r_specs [LEN_TITLE], char r_refmask [LEN_TITLE], uchar *r_mode, char *r_mask, void **r_reader, void **r_writer, float *r_seq, char *r_done, char r_flags [LEN_TITLE], char r_labels [LEN_FULL], char r_desc [LEN_DESC], char d_entry [LEN_HALF])
{
   return yparse_verb__search  (NULL, a_dir, -1, r_verb, r_specs, r_mode, r_refmask, r_mask, r_reader, r_writer, r_seq, r_done, r_flags, r_labels, r_desc, d_entry);
}

char
yparse_verb_by_queue    (tQUEUE *a_queue, char r_verb [LEN_LABEL], char r_specs [LEN_TITLE], char r_refmask [LEN_TITLE], uchar *r_mode, char *r_mask, void **r_reader, void **r_writer, float *r_seq, char *r_done, char r_flags [LEN_TITLE], char r_labels [LEN_FULL], char r_desc [LEN_DESC], char d_entry [LEN_HALF])
{
   char        rce         =  -10;
   char        rc          =    0;
   if (r_verb != NULL)  strcpy (r_verb, "");
   --rce;  if (a_queue           == NULL)   return rce;
   --rce;  if (myPARSE.my_ready  != 'y')    return rce;
   --rce;  if (a_queue->qu_iverb <  0)      return rce;
   rc = yparse_verb_by_name (a_queue->qu_verb, r_specs, r_refmask, r_mode, r_mask, r_reader, r_writer, r_seq, r_done, r_flags, r_labels, r_desc, d_entry);
   --rce;  if (rc < 0)                      return rce;
   if (r_verb != NULL)  ystrlcpy (r_verb, a_queue->qu_verb, LEN_LABEL);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                   specifically for enmass                    ----===*/
/*====================------------------------------------====================*/
static void      o___ENMASS__________________o (void) {;};

char
yparse_verb_lowest      (char r_next [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_verb      [LEN_LABEL] = "";
   float       x_seq       =  0.0;
   char        x_done      =  '´';
   float       x_lowest    =  10.0;
   char        x_run       [LEN_LABEL] = "";
   char        c           =   0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_next != NULL)  strcpy (r_next, "");
   /*---(prepare)------------------------*/
   rc = yparse_verb_by_cursor (YDLST_HEAD, x_verb, NULL, NULL, NULL, NULL, NULL, NULL, &x_seq, &x_done, NULL, NULL, NULL, NULL);
   DEBUG_INPT  yLOG_value   ("head"      , rc);
   /*---(prepare)------------------------*/
   while (rc >= 0) {
      DEBUG_INPT  yLOG_complex ("LOOP"      , "%2d %-12.12s %c %3.1f  -- %-12.12s %4.1f", c, x_verb, x_done, x_seq, x_run, x_lowest);
      if (x_done != 'y' && x_seq < x_lowest) {
         DEBUG_YPARSE  yLOG_note    ("NEW LOWEST");
         x_lowest = x_seq;
         ystrlcpy (x_run , x_verb, LEN_LABEL);
      }
      ++c;
      rc = yparse_verb_by_cursor (YDLST_NEXT, x_verb, NULL, NULL, NULL, NULL, NULL, NULL, &x_seq, &x_done, NULL, NULL, NULL, NULL);
      DEBUG_INPT  yLOG_value   ("next"      , rc);
   }
   /*---(check for trouble)--------------*/
   DEBUG_INPT  yLOG_double  ("x_lowest"  , x_lowest);
   --rce;  if (x_lowest >= 10.0) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT  yLOG_info    ("x_run"     , x_run);
   if (strcmp (x_run, "") == 0) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_next != NULL)  ystrlcpy (r_next, x_run, LEN_LABEL);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_verb_done        (char a_verb [LEN_LABEL])
{
   char        rce         =  -10;
   char        n           =   -1;
   n = yparse_verb__search  (a_verb, -1, -1, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (n <  0)  return rce;
   S_verbs [n].ve_done = 'y';
   return 0;
}

char
yparse_verb_reset       (void)
{
   char        n           =   -1;
   for (n = 0; n < S_nverb; ++n) {
      S_verbs [n].ve_done = '´';
   }
   return 0;
}

char yparse_verb_mask        (int n) { return S_verbs [n].ve_mask; }

char*
yPARSE_verb             (int a_num)
{
   if (a_num <  0      )   return S_nada;
   if (a_num >= S_nverb)   return S_nada;
   return S_verbs [a_num].ve_verb;
}

char 
yparse_verb_stats       (char a_verb [LEN_LABEL], char a_dir, char a_asked, char a_avail, char a_pass, char a_skip, char a_fail, char a_numrefs [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        n           =   -1;
   int         l           =    0;
   int         i           =    0;
   char        x_refs      =    0;
   /*---(read stats)--------*/
   n = yparse_verb__search  (a_verb, -1, -1, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (n <  0)  return rce;
   /*---(get refs)-----------------------*/
   if (a_numrefs != NULL) {
      l = strlen (a_numrefs);
      for (i = 0; i < l; ++i)  { if (a_numrefs [i] != '-')  ++x_refs; }
   }
   /*---(read stats)---------------------*/
   if (a_dir == 'r') {
      /*---(verb-based)------------------*/
      ++(S_verbs [n].ve_ruses);
      S_verbs [n].ve_rasked += a_asked;
      S_verbs [n].ve_ravail += a_avail;
      S_verbs [n].ve_rpass  += a_pass;
      S_verbs [n].ve_rskip  += a_skip;
      S_verbs [n].ve_rfail  += a_fail;
      if (a_fail > 0)   ++(S_verbs [n].ve_rboom);
      S_verbs [n].ve_rrefs  += x_refs;
      /*---(totals)----------------------*/
      ++(S_total.to_ruses);
      S_total.to_rasked += a_asked;
      S_total.to_ravail += a_avail;
      S_total.to_rpass  += a_pass;
      S_total.to_rskip  += a_skip;
      S_total.to_rfail  += a_fail;
      if (a_fail > 0)   ++(S_total.to_rboom);
      S_total.to_rrefs  += x_refs;
      /*---(done)------------------------*/
   }
   /*---(write stats)--------------------*/
   else if (a_dir == 'w') {
      /*---(verb-based)------------------*/
      ++(S_verbs [n].ve_wuses);
      S_verbs [n].ve_wasked += a_asked;
      S_verbs [n].ve_wavail += a_avail;
      S_verbs [n].ve_wpass  += a_pass;
      S_verbs [n].ve_wskip  += a_skip;
      S_verbs [n].ve_wfail  += a_fail;
      if (a_fail > 0)   ++(S_verbs [n].ve_wboom);
      S_verbs [n].ve_wrefs  += x_refs;
      /*---(totals)----------------------*/
      ++(S_total.to_wuses);
      S_total.to_wasked += a_asked;
      S_total.to_wavail += a_avail;
      S_total.to_wpass  += a_pass;
      S_total.to_wskip  += a_skip;
      S_total.to_wfail  += a_fail;
      if (a_fail > 0)   ++(S_total.to_wboom);
      S_total.to_wrefs  += x_refs;
      /*---(done)------------------------*/
   }
   /*---(trouble)------------------------*/
   else {
      return rce;
   }
   /*---(complete)-----------------------*/
   return 0;
}


/*====================------------------------------------====================*/
/*===----                     debugging assistance                     ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;};

char*
yparse_verb__entry      (char n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_FULL]  = "";
   char        x_num       [LEN_SHORT] = "";
   char        x_source    [LEN_LABEL] = "";
   char        x_verb      [LEN_LABEL] = "";
   char        x_specs     [LEN_TITLE] = "";
   char        x_refmsk    [LEN_TITLE] = "";
   char        x_mark      [LEN_SHORT] = "";
   char        x_reader    [LEN_TERSE] = "···";
   char        x_writer    [LEN_TERSE] = "···";
   char        x_seq       [LEN_SHORT] = "";
   char        x_flags     [LEN_LABEL] = "";
   char        x_labels    [LEN_HUND]  = "";
   char        x_desc      [LEN_DESC]  = "";
   char        x_uses      [LEN_TERSE] = "";
   char        x_asked     [LEN_TERSE] = "";
   char        x_avail     [LEN_TERSE] = "";
   char        x_pass      [LEN_TERSE] = "";
   char        x_skip      [LEN_TERSE] = "";
   char        x_fail      [LEN_TERSE] = "";
   char        x_boom      [LEN_TERSE] = "";
   char        x_refs      [LEN_TERSE] = "";
   /*---(defenses)-----------------------*/
   if (n <  -2)         return "(underflow)";
   if (n >= S_nverb)    return "(n/a)";
   if (n >= MAX_VERBS)  return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2)   return "nu  source------  verb--------  speclist------------  refmask-------------  M  mk  rdr  wtr  seq  D  flags-------  labels--------------------------------------------  description-------------------  READ- asked avail -pass -skip -fail -boom -refs  WRITE asked avail -pass -skip -fail -boom -refs  Ï";
   if (n == -1)   return "·-  ´···········  ´···········  ´···················  ´···················  ´  ·-  ´··  ´··  ··-  ´  ´···········  ´·················································  ´·····························  ····- ····- ····- ····- ····- ····- ····- ····-  ····- ····- ····- ····- ····- ····- ····- ····-  Ï";
   /*---(write master)-------------------*/
   ystrlcpy (x_num   , yconv_4direct     ( 0, n                     ,  2, '†', 'i', '0', '?', '.', '?', '0'), LEN_SHORT);
   ystrlcpy (x_source, yconv_pad_direct  (S_verbs [n].ve_source , 12, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_verb  , yconv_pad_direct  (S_verbs [n].ve_verb   , 12, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_specs , yconv_pad_direct  (S_verbs [n].ve_specs  , 20, '‡', '.', '*'), LEN_TITLE);
   ystrlcpy (x_refmsk, yconv_pad_direct  (S_verbs [n].ve_refmask, 20, '‡', '.', '*'), LEN_TITLE);
   ystrlcpy (x_mark  , yconv_4direct     ( 0, S_verbs [n].ve_mask   ,  2, '†', 'i', '0', '?', '.', 'n', '0'), LEN_SHORT);
   sprintf (x_temp, "%-2.2s  %-12.12s  %-12.12s  %-20.20s  %-20.20s  %c  %-2.2s  ",
         x_num, x_source,x_verb, x_specs, x_refmsk, S_verbs [n].ve_mode, x_mark);
   ystrlcpy (yparse_print, x_temp, LEN_HALF);
   /*---(write chars)--------------------*/
   if (S_verbs [n].ve_reader != NULL)  strcpy (x_reader, "SET");
   if (S_verbs [n].ve_writer != NULL)  strcpy (x_writer, "SET");
   ystrlcpy (x_seq   , yconv_4direct     ( 0, S_verbs [n].ve_seq    ,  3, '†', 'F', '1', '?', '.', 'z', '0'), LEN_SHORT);
   ystrlcpy (x_flags , yconv_pad_direct  (S_verbs [n].ve_flags  , 12, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_labels, yconv_pad_direct  (S_verbs [n].ve_labels , 50, '‡', '.', '*'), LEN_HUND);
   ystrlcpy (x_desc  , yconv_pad_direct  (S_verbs [n].ve_desc   , 30, '‡', '.', '*'), LEN_DESC);
   sprintf (x_temp, "%-3.3s  %-3.3s  %-3.3s  %c  %-12.12s  %-50.50s  %-30.30s  ",
         x_reader, x_writer, x_seq, S_verbs [n].ve_done,
         x_flags, x_labels, x_desc);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(write read stats)---------------*/
   ystrlcpy (x_uses  , yconv_4direct     ( 0, S_verbs [n].ve_ruses  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_asked , yconv_4direct     ( 0, S_verbs [n].ve_rasked ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_avail , yconv_4direct     ( 0, S_verbs [n].ve_ravail ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_pass  , yconv_4direct     ( 0, S_verbs [n].ve_rpass  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_skip  , yconv_4direct     ( 0, S_verbs [n].ve_rskip  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_fail  , yconv_4direct     ( 0, S_verbs [n].ve_rfail  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_boom  , yconv_4direct     ( 0, S_verbs [n].ve_rboom  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_refs  , yconv_4direct     ( 0, S_verbs [n].ve_rrefs  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   sprintf (x_temp, "%-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s  ",
         x_uses, x_asked, x_avail, x_pass, x_skip, x_fail, x_boom, x_refs);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(write read stats)---------------*/
   ystrlcpy (x_uses  , yconv_4direct     ( 0, S_verbs [n].ve_wuses  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_asked , yconv_4direct     ( 0, S_verbs [n].ve_wasked ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_avail , yconv_4direct     ( 0, S_verbs [n].ve_wavail ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_pass  , yconv_4direct     ( 0, S_verbs [n].ve_wpass  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_skip  , yconv_4direct     ( 0, S_verbs [n].ve_wskip  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_fail  , yconv_4direct     ( 0, S_verbs [n].ve_wfail  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_boom  , yconv_4direct     ( 0, S_verbs [n].ve_wboom  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_refs  , yconv_4direct     ( 0, S_verbs [n].ve_wrefs  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   sprintf (x_temp, "%-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s  Ï",
         x_uses, x_asked, x_avail, x_pass, x_skip, x_fail, x_boom, x_refs);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(complete)-----------------------*/
   return yparse_print;
}

char*  yparse_verb_titles   (void)    { return yparse_verb__entry (-2); }
char*  yparse_verb_empty    (void)    { return yparse_verb__entry (-1); }
char*  yparse_verb_entry    (char n)  { return yparse_verb__entry ( n); }

char*
yparse_verb_totals      (char n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_FULL]  = "";
   char        x_uses      [LEN_TERSE] = "";
   char        x_asked     [LEN_TERSE] = "";
   char        x_avail     [LEN_TERSE] = "";
   char        x_pass      [LEN_TERSE] = "";
   char        x_skip      [LEN_TERSE] = "";
   char        x_fail      [LEN_TERSE] = "";
   char        x_boom      [LEN_TERSE] = "";
   char        x_refs      [LEN_TERSE] = "";
   /*---(defenses)-----------------------*/
   if (n <  -2)         return "(underflow)";
   if (n >  0)          return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2)   return "READ- asked avail -pass -skip -fail -boom -refs  WRITE asked avail -pass -skip -fail -boom -refs  Ï";
   if (n == -1)   return "····- ····- ····- ····- ····- ····- ····- ····-  ····- ····- ····- ····- ····- ····- ····- ····-  Ï";
   /*---(write read stats)---------------*/
   ystrlcpy (x_uses  , yconv_4direct     ( 0, S_total.to_ruses  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_asked , yconv_4direct     ( 0, S_total.to_rasked ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_avail , yconv_4direct     ( 0, S_total.to_ravail ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_pass  , yconv_4direct     ( 0, S_total.to_rpass  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_skip  , yconv_4direct     ( 0, S_total.to_rskip  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_fail  , yconv_4direct     ( 0, S_total.to_rfail  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_boom  , yconv_4direct     ( 0, S_total.to_rboom  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_refs  , yconv_4direct     ( 0, S_total.to_rrefs  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   sprintf (x_temp, "%-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s  ",
         x_uses, x_asked, x_avail, x_pass, x_skip, x_fail, x_boom, x_refs);
   ystrlcpy (yparse_print, x_temp, LEN_HALF);
   /*---(write read stats)---------------*/
   ystrlcpy (x_uses  , yconv_4direct     ( 0, S_total.to_wuses  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_asked , yconv_4direct     ( 0, S_total.to_wasked ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_avail , yconv_4direct     ( 0, S_total.to_wavail ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_pass  , yconv_4direct     ( 0, S_total.to_wpass  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_skip  , yconv_4direct     ( 0, S_total.to_wskip  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_fail  , yconv_4direct     ( 0, S_total.to_wfail  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_boom  , yconv_4direct     ( 0, S_total.to_wboom  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   ystrlcpy (x_refs  , yconv_4direct     ( 0, S_total.to_wrefs  ,  5, '†', 'I', '0', '?', '.', '*', '0'), LEN_TERSE);
   sprintf (x_temp, "%-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s %-5.5s  Ï",
         x_uses, x_asked, x_avail, x_pass, x_skip, x_fail, x_boom, x_refs);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(complete)-----------------------*/
   return yparse_print;
}


/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;};

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse__unit_verb       (char *a_question, char *a_verb, int a_seq)
{
   /*---(locals)-----------+-----+-----+-*/
   int         n           =    0;
   char        t           [LEN_RECD]  = "";
   /*---(preprare)-----------------------*/
   ystrlcpy  (yparse_print, "VERB unit        : question not understood", LEN_FULL);
   /*---(check existing)-----------------*/
   if      (strcmp (a_question, "count"    ) == 0) {
      sprintf (yparse_print, "VERB count       : %d", S_nverb);
   }
   else if (strcmp (a_question, "entry"    ) == 0) {
      n = a_seq;
      if (n < 0 || n >= MAX_VERBS)       sprintf (yparse_print, "VERB entry  (--) : out of range");
      else if (S_verbs [n].ve_verb [0] == '£') sprintf (yparse_print, "VERB entry  (%2d) : verb slot not used", n);
      else sprintf (yparse_print, "VERB entry  (%2d) : %c, %-12.12s [%-12.12s] %cr %cw %3.1fs %2dm [%-20.20s] [%-10.10s]", n, S_verbs [n].ve_mode, S_verbs [n].ve_verb, S_verbs [n].ve_specs, (S_verbs [n].ve_reader != NULL) ? 'y' : '-', (S_verbs [n].ve_writer != NULL) ? 'y' : '-', S_verbs [n].ve_seq, S_verbs [n].ve_mask, S_verbs [n].ve_labels, S_verbs [n].ve_desc);
   }
   /*---(answer)------------------------------------------*/
   else if (strcmp (a_question, "by_name"  ) == 0) {
      if (a_verb == NULL || a_verb [0] == '\0') {
         sprintf (yparse_print, "VERB name   (--) : verb not given");
      } else {
         n = yparse_queue_enverb (NULL, a_verb);
         if (n < 0) sprintf (yparse_print, "VERB name   (--) : %s is unknown", a_verb);
         else       sprintf (yparse_print, "VERB name   (%2d) : %c, %-12.12s [%-12.12s] %cr %cw %3.1fs %2dm [%-20.20s] [%-10.10s]", n, S_verbs [n].ve_mode, S_verbs [n].ve_verb, S_verbs [n].ve_specs, (S_verbs [n].ve_reader != NULL) ? 'y' : '-', (S_verbs [n].ve_writer != NULL) ? 'y' : '-', S_verbs [n].ve_seq, S_verbs [n].ve_mask, S_verbs [n].ve_labels, S_verbs [n].ve_desc);
      }
   }
   /*> else if (strcmp (a_question, "section"  ) == 0) {                              <* 
    *>    ystrlcpy    (t, s_sect, LEN_RECD);                                          <* 
    *>    ystrlencode (t, ySTR_NORM, LEN_RECD);                                       <* 
    *>    sprintf (yparse_print, "VERB section     : %2d[%s]", strlen (t), t);        <* 
    *> }                                                                              <*/
   /*> else if (strcmp (a_question, "divider"  ) == 0) {                              <* 
    *>    ystrlcpy    (t, s_div, LEN_RECD);                                           <* 
    *>    ystrlencode (t, ySTR_NORM, LEN_RECD);                                       <* 
    *>    sprintf (yparse_print, "VERB divider     : %2d[%s]", strlen (t), t);        <* 
    *> }                                                                              <*/
   /*> else if (strcmp (a_question, "footer"   ) == 0) {                              <* 
    *>    ystrlcpy    (t, s_foot, LEN_RECD);                                          <* 
    *>    ystrlencode (t, ySTR_NORM, LEN_RECD);                                       <* 
    *>    sprintf (yparse_print, "VERB footer      : %2d[%s]", strlen (t), t);        <* 
    *> }                                                                              <*/
   /*---(complete)----------------------------------------*/
   return yparse_print;
}



