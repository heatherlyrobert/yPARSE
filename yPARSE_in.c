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



tQUEUE      G_qin;



/*====================------------------------------------====================*/
/*===----                        program level                         ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;};

char yparse_in_init          (void) { return yparse_queue_init  (&G_qin, 'I', "IN"); }
char yparse_in_purge         (void) { return yparse_queue_purge (&G_qin);            }
char yparse_in_reset         (void) { return yparse_queue_reset (&G_qin);            }
char yparse_in_wrap          (void) { return yparse_queue_purge (&G_qin);            }



/*====================------------------------------------====================*/
/*===----                      assigning files                         ----===*/
/*====================------------------------------------====================*/
static void      o___FILE____________________o (void) {;};

char
yPARSE_in_config        (char a_file [LEN_PATH], char c_extras, char c_numrefs [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        l           =    0;
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   YPARSE_NOISY  yURG_msg     ('>', "yPARSE input file configuration");
   /*---(overall defense)----------------*/
   DEBUG_YPARSE  yLOG_char    ("my_ready"   , myPARSE.my_ready);
   --rce;  if (myPARSE.my_ready != 'y')  {
      DEBUG_YPARSE  yLOG_note    ("must call yPARSE_config () first");
      YPARSE_NOISY  yURG_err     (YURG_FATAL, "must call yPARSE_config () first");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qin.qu_file);
   --rce;  if (G_qin.qu_file != NULL) {
      DEBUG_YPARSE  yLOG_note    ("queue already open");
      YPARSE_NOISY  yURG_err     (YURG_FATAL, "queue is ALREADY open and assigned");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(open file)----------------------*/
   YPARSE_NOISY  yURG_msg     ('-', "openning å%sæ", a_file);
   rc = yparse_queue_open  (&G_qin , a_file);
   DEBUG_YPARSE  yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0)  {
      YPARSE_NOISY  yURG_err     (YURG_FATAL, "queue open failed");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   YPARSE_NOISY  yURG_msg     ('-', "file successfully openned");
   /*---(check extras)-------------------*/
   DEBUG_YPARSE  yLOG_char    ("c_extras"  , c_extras);
   if (c_extras != 'y') {
      myPARSE.my_extras   = '-';
      YPARSE_NOISY  yURG_msg     ('-', "elected to IGNORE system data in file");
   } else {
      myPARSE.my_extras   = 'y';
      YPARSE_NOISY  yURG_msg     ('-', "elected to RECEIVE system data in file");
   }
   /*---(check references)---------------*/
   DEBUG_YPARSE  yLOG_point   ("c_numrefs" , c_numrefs);
   --rce;  if (c_numrefs == NULL) {
      YPARSE_NOISY  yURG_msg     ('-', "will NOT ALLOW suffix reference markers on numbers");
      strcpy   (myPARSE.my_numrefs, "");
   } else if (strcmp (c_numrefs, "") == 0) {
      YPARSE_NOISY  yURG_msg     ('-', "will NOT ALLOW suffix reference markers on numbers");
      strcpy   (myPARSE.my_numrefs, "");
   } else {
      l = strlen (c_numrefs);
      for (i = 0; i < l; ++i) {
         if (strchr (YSTR_NUMBER "+-.,·²()[]{}u", c_numrefs [i]) == NULL)   continue;
         YPARSE_NOISY  yURG_err     ('f', "found illegal char (%c) at (%d) in c_numrefs", c_numrefs [i], i);
         yparse_queue_close  (&G_qin);
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      YPARSE_NOISY  yURG_msg     ('-', "will ALLOW specific suffix reference markers on numbers");
      ystrlcpy (myPARSE.my_numrefs, c_numrefs, LEN_HUND);
   }
   DEBUG_YPARSE  yLOG_info    ("my_numrefs", myPARSE.my_numrefs);
   /*---(message)------------------------*/
   YPARSE_NOISY  yURG_msg     ('-', "input file configuration successful");
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_in_uconfig       (char a_name [LEN_PATH])
{
   return yPARSE_in_config (a_name, '-', NULL);
}

char
yPARSE_in_complete      (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   YPARSE_NOISY  yURG_msg     ('>', "yPARSE input file completion");
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qin.qu_file);
   --rce;  if (G_qin.qu_file == NULL) {
      YPARSE_NOISY  yURG_err     (YURG_FATAL, "queue is NOT open and assigned");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("qu_loc"     , G_qin.qu_loc);
   YPARSE_NOISY  yURG_msg     ('-', "closing å%sæ", G_qin.qu_loc);
   /*---(close)--------------------------*/
   rc = yparse_queue_close (&G_qin);
   DEBUG_YPARSE  yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   YPARSE_NOISY  yURG_msg     ('-', "input file completion successful");
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_in_ucomplete     (void)
{
   return yPARSE_in_complete ();
}


/*====================------------------------------------====================*/
/*===----                      shared functions                        ----===*/
/*====================------------------------------------====================*/
static void      o___SHARED__________________o (void) {;};

char
yparse_in_defense       (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(defense)------------------------*/
   --rce;  if (myPARSE.my_ready != 'y')  {
      DEBUG_YPARSE   yLOG_snote   ("must call yPARSE_config () first");
      return rce;
   }
   --rce;  if (G_qin.qu_good != 'y')  {
      DEBUG_YPARSE   yLOG_snote   ("record processing was not successful");
      return rce;
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
yparse_in_fakeready     (void)
{
   myPARSE.my_ready = 'y';
   G_qin.qu_good  = 'y';
   return 0;
}


char
yparse__popable         (void)
{
   if (G_qin.qu_head == NULL)  return 0;
   return 1;
}

char yparse_good_in          (void) { G_qin.qu_good = 'y'; return 0; }

char
yPARSE_ready            (int *a_count)
{
   if (a_count != NULL)  *a_count = G_qin.qu_count;
   return G_qin.qu_good;
}

char
yPARSE_qin_info          (char r_label [LEN_SHORT], char r_loc [LEN_PATH], void **r_file, int *r_nfull, int *r_nused, int *r_ncurr)
{
   if (r_label != NULL)  ystrlcpy (r_label, G_qin.qu_label, LEN_SHORT);
   if (r_loc   != NULL)  ystrlcpy (r_loc  , G_qin.qu_loc  , LEN_PATH);
   if (r_file  != NULL)  *r_file  =  G_qin.qu_file;
   if (r_nfull != NULL)  *r_nfull =  G_qin.qu_nfull;
   if (r_nused != NULL)  *r_nused =  G_qin.qu_nused;
   if (r_ncurr != NULL)  *r_ncurr =  G_qin.qu_ncurr;
   return 0;
}



/*====================------------------------------------====================*/
/*===----                   variadic interface                         ----===*/
/*====================------------------------------------====================*/
static void      o___VARIADIC________________o (void) {;};

char
yparse_in_variadic      (char a_speclist [LEN_TITLE], va_list a_vlist, char r_numrefs [LEN_TITLE], char *r_asked, char *r_avail, char *r_pass, char *r_skip, char *r_fail)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_asked     =    0;
   char        x_avail     =    0;
   char        x_pass      =    0;
   char        x_skip      =    0;
   char        x_fail      =    0;
   int         i           =    0;
   char        x_spec      =  '-';
   char        x_cat       =  '-';
   char        x_field     [LEN_RECD]  = "";
   llong      *x_llong     = NULL;
   double     *x_double    = NULL;
   uchar      *x_string    = NULL;
   char        x_numref    =  '-';
   char        x_numrefs   [LEN_TITLE] = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_numrefs != NULL)  strcpy (r_numrefs, "");
   if (r_asked   != NULL)  *r_asked = 0;
   if (r_avail   != NULL)  *r_avail = 0;
   if (r_pass    != NULL)  *r_pass  = 0;
   if (r_fail    != NULL)  *r_fail  = 0;
   if (r_skip    != NULL)  *r_skip  = 0;
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("a_speclist", a_speclist);
   --rce;  if (a_speclist == NULL) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("a_speclist", a_speclist);
   /*---(get available)------------------*/
   x_avail = yparse_queue_count (&G_qin);
   DEBUG_YPARSE  yLOG_value   ("x_avail"   , x_avail);
   if (r_avail != NULL)  *r_avail = x_avail;
   sprintf (x_numrefs, "%*.*s", x_avail, x_avail, "------------------------------");
   /*---(get asked)----------------------*/
   x_asked = strlen (a_speclist);
   DEBUG_YPARSE  yLOG_value   ("x_asked"   , x_asked);
   if (r_asked != NULL)  *r_asked = x_asked;
   /*---(check speclist)-----------------*/
   --rce;  if (x_asked < 1 || x_asked >= LEN_TITLE) {
      x_fail = x_avail;
      if (r_fail  != NULL)  *r_fail  = x_fail;
      YPARSE_NOISY  yURG_err     ('f', "variadic results  asked=%-2d  avail=%-2d  pass·=%-2d  skip·=%-2d  fail·=%-2d  asked is out-of-range (1-29)", x_asked, x_avail, x_pass, x_skip, x_fail);
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check over ask)-----------------*/
   --rce;  if (x_avail < x_asked) {
      x_fail = x_avail;
      if (r_fail  != NULL)  *r_fail  = x_fail;
      YPARSE_NOISY  yURG_err     ('f', "variadic results  asked=%-2d  avail=%-2d  pass·=%-2d  skip·=%-2d  fail·=%-2d  asked for more than available", x_asked, x_avail, x_pass, x_skip, x_fail);
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (x_avail > x_asked)  x_skip = x_avail - x_asked;
   /*---(walk fields)--------------------*/
   --rce;  for (i = 0; i < x_asked; ++i) {
      /*---(get specificition)-----------*/
      DEBUG_YPARSE  yLOG_value   ("LOOP"      , i);
      x_spec = a_speclist [i];
      DEBUG_YPARSE  yLOG_char    ("x_spec"    , x_spec);
      /*---(get attributes)--------------*/
      x_cat = yparse_spec_cat  (x_spec);
      DEBUG_YPARSE  yLOG_char    ("x_cat"     , x_cat);
      /*---(dequeue)------------------------*/
      rc = yparse_queue_dequeue (&G_qin, x_field);
      DEBUG_YPARSE  yLOG_value   ("dequeue"   , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
      /*---(handle integers)-------------*/
      if      (x_cat == 'n') {
         x_llong   = va_arg (a_vlist, llong*);
         rc = yparse_in_integer  (x_spec, x_field, x_llong, &x_numref);
         DEBUG_YPARSE  yLOG_value   ("integer"   , rc);
      }
      /*---(handle floats)---------------*/
      else if (x_cat == 'f') {
         x_double   = va_arg (a_vlist, double*);
         rc = yparse_in_float    (x_spec, x_field, x_double, &x_numref);
         DEBUG_YPARSE  yLOG_value   ("float"     , rc);
      }
      /*---(handle strings)--------------*/
      else if (x_cat == 's') {
         x_string   = va_arg (a_vlist, char*);
         rc = yparse_in_string   (x_spec, x_field, x_string, &x_numref);
         DEBUG_YPARSE  yLOG_value   ("string"    , rc);
      }
      /*---(handle illegal cat)----------*/
      else {
         DEBUG_YPARSE  yLOG_note    ("not a legal specification category");
         rc = -1;
      }
      /*---(numref)----------------------*/
      DEBUG_YPARSE  yLOG_char    ("x_numref"  , x_numref);
      x_numrefs [i] = x_numref;
      /*---(next)------------------------*/
      if      (rc == RC_POSITIVE) {
         DEBUG_YPARSE  yLOG_note    ("field successfully assigned to return variable");
         ++x_pass;
      }
      else if (rc == RC_ACK     ) {
         DEBUG_YPARSE  yLOG_note    ("return variable was null, skipped");
         ++x_skip;
      }
      else if (rc <  RC_ACK     ) {
         DEBUG_YPARSE  yLOG_note    ("failed conversion from field");
         ++x_fail;
      }
      else {
         DEBUG_YPARSE  yLOG_note    ("something was was truncated/masked");
         ++x_fail;
      }
      /*---(done)------------------------*/
   }
   /*---(save-back)----------------------*/
   DEBUG_YPARSE  yLOG_info    ("x_numrefs" , x_numrefs);
   if (r_numrefs != NULL)  ystrlcpy (r_numrefs, x_numrefs, LEN_TITLE);
   DEBUG_YPARSE  yLOG_value   ("x_pass"    , x_pass);
   if (r_pass  != NULL)  *r_pass  = x_pass;
   DEBUG_YPARSE  yLOG_value   ("x_fail"    , x_fail);
   if (r_fail  != NULL)  *r_fail  = x_fail;
   DEBUG_YPARSE  yLOG_value   ("x_skip"    , x_skip);
   if (r_skip  != NULL)  *r_skip  = x_skip;
   /*---(catch trouble)------------------*/
   --rce;  if (x_fail > 0) {
      YPARSE_NOISY  yURG_err     ('f', "variadic results  asked=%-2d  avail=%-2d  pass·=%-2d  skip·=%-2d  fail·=%-2d", x_asked, x_avail, x_pass, x_skip, x_fail);
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   YPARSE_NOISY  yURG_msg     ('-', "variadic results  asked=%-2d  avail=%-2d  pass·=%-2d  skip·=%-2d  fail·=%-2d", x_asked, x_avail, x_pass, x_skip, x_fail);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return x_pass;
}

char
yparse_in_scanf         (char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], char r_numrefs [LEN_TITLE], ...)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   va_list     x_vlist;
   char        x_verb      [LEN_LABEL] = "";
   char        x_left      =    0;
   char        x_pass      =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(handler)------------------------*/
   rc = yparse_handler_temp  (a_verb, a_speclist);
   DEBUG_YPARSE   yLOG_value   ("handler"   , rc);
   --rce;  if (rc < 0)  {
      rc = yparse_queue_purge   (&G_qin);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(handle verb in record)----------*/
   rc = yparse_queue_deverb (&G_qin, a_verb);
   DEBUG_YPARSE   yLOG_value   ("deverb"    , rc);
   --rce;  if (rc < 0)  {
      rc = yparse_queue_purge   (&G_qin);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create variadic)----------------*/
   va_start (x_vlist, a_speclist);
   DEBUG_YPARSE   yLOG_note    ("va_start successful");
   /*---(cycle fields)-------------------*/
   x_pass = yparse_in_variadic (a_speclist, x_vlist, r_numrefs, NULL, NULL, NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("variadic"  , x_pass);
   --rce;  if (x_pass < 0)  {
      rc = yparse_queue_purge   (&G_qin);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      rc = yparse_handler_remove (a_verb);
      DEBUG_YPARSE   yLOG_value   ("remove"    , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(destroy variadic)---------------*/
   va_end (x_vlist);
   DEBUG_YPARSE   yLOG_note    ("va_end successful");
   /*---(remove verb)--------------------*/
   rc = yparse_handler_remove (a_verb);
   DEBUG_YPARSE   yLOG_value   ("remove"    , rc);
   --rce;  if (rc < 0)  {
      rc = yparse_queue_purge   (&G_qin);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update queue)-------------------*/
   G_qin.qu_iverb = -1;
   /*---(check for left-overs)-----------*/
   x_left = yparse_queue_count (&G_qin);
   DEBUG_YPARSE  yLOG_value   ("x_left"    , x_left);
   --rce;  if (x_left > 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, RC_WARNING);
      return RC_WARNING;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return x_pass;
}

char
yPARSE_uscanf           (char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], ...)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   va_list     x_vlist;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   rc = yparse_handler_temp  (a_verb, a_speclist);
   DEBUG_YPARSE   yLOG_value   ("handler"   , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(force verb)---------------------*/
   rc = yparse_queue_enverb (&G_qin, a_verb);
   DEBUG_YPARSE   yLOG_value   ("find"      , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*> yPARSE_toss ();                                                                <*/
   /*---(column count)-------------------*/
   n = strlen (a_speclist);
   DEBUG_YPARSE   yLOG_value   ("n"         , n);
   --rce;  if (n < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create variadic)----------------*/
   va_start (x_vlist, a_speclist);
   DEBUG_YPARSE   yLOG_note    ("va_start successful");
   /*---(cycle fields)-------------------*/
   rc = yparse_in_variadic_OLD (x_vlist, n);
   DEBUG_YPARSE   yLOG_value   ("variadic"  , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(destroy variadic)---------------*/
   va_end (x_vlist);
   DEBUG_YPARSE   yLOG_note    ("va_end successful");
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yparse_in_variadic_OLD  (va_list a_vlist, int n)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                                                                                  <* 
    *> char        rce         =  -10;                                                                                                           <* 
    *> char        rc          =    0;                                                                                                           <* 
    *> int         i           =    0;                                                                                                           <* 
    *> uchar       x_type      =  '-';                                                                                                           <* 
    *> uchar      *x_char      = NULL;                                                                                                           <* 
    *> int        *x_short     = NULL;                                                                                                           <* 
    *> int        *x_int       = NULL;                                                                                                           <* 
    *> llong      *x_long      = NULL;                                                                                                           <* 
    *> float      *x_float     = NULL;                                                                                                           <* 
    *> double     *x_double    = NULL;                                                                                                           <* 
    *> uchar      *x_str       = NULL;                                                                                                           <* 
    *> uchar       x_work      [LEN_RECD] = "";                                                                                                  <* 
    *> int         a           =    0;                                                                                                           <* 
    *> int         c           =    0;                                                                                                           <* 
    *> uchar       t           [LEN_RECD] = "";                                                                                                  <* 
    *> double      x_val       =  0.0;                                                                                                           <* 
    *> /+---(header)-------------------------+/                                                                                                  <* 
    *> DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);                                                                                                <* 
    *> DEBUG_YPARSE  yLOG_value   ("n"         , n);                                                                                             <* 
    *> DEBUG_YPARSE  yLOG_value   ("first"     , G_qin.qu_first);                                                                                <* 
    *> /+---(check position)-----------------+/                                                                                                  <* 
    *> if (G_qin.qu_first == 0)   yPARSE_toss ();                                                                                                <* 
    *> /+---(walk fields)--------------------+/                                                                                                  <* 
    *> --rce;  for (i = 1; i < n; ++i) {                                                                                                         <* 
    *>    x_type =  G_qin.qu_spec [i - 1];                                                                                                       <* 
    *>    yparse_peek_in (i, &t);                                                                                                                <* 
    *>    DEBUG_YPARSE   yLOG_complex ("FIELD"     , "%2d, %c, %2d, %s", i, x_type, G_qin.qu_first, t);                                          <* 
    *>    switch (x_type) {                                                                                                                      <* 
    *>    case 'c' :                                                                                                                             <* 
    *>       x_char    = (char *) va_arg (a_vlist, int*);                                                                                        <* 
    *>       if (x_char == NULL) {                                                                                                               <* 
    *>          DEBUG_YPARSE   yLOG_note    ("char type, return null");                                                                          <* 
    *>          yPARSE_toss ();                                                                                                                  <* 
    *>          break;                                                                                                                           <* 
    *>       }                                                                                                                                   <* 
    *>       rc = yPARSE_popchar   (x_char);                                                                                                     <* 
    *>       DEBUG_YPARSE   yLOG_complex ("char"      , "%d, %c, %3d, %p, %d", i, x_type, rc, x_char, *x_char);                                  <* 
    *>       break;                                                                                                                              <* 
    *>    case 's' :                                                                                                                             <* 
    *>       x_short   = (short *) va_arg (a_vlist, int*);                                                                                       <* 
    *>       if (x_short == NULL) {                                                                                                              <* 
    *>          DEBUG_YPARSE   yLOG_note    ("short type, return null");                                                                         <* 
    *>          yPARSE_toss ();                                                                                                                  <* 
    *>          break;                                                                                                                           <* 
    *>       }                                                                                                                                   <* 
    *>       rc = yPARSE_popint    (&a);                                                                                                         <* 
    *>       *x_short = a;                                                                                                                       <* 
    *>       DEBUG_YPARSE   yLOG_complex ("short"     , "%d, %c, %3d, %p, %d", i, x_type, rc, x_short, *x_short);                                <* 
    *>       break;                                                                                                                              <* 
    *>    case 'i' :                                                                                                                             <* 
    *>       x_int     = va_arg (a_vlist, int*);                                                                                                 <* 
    *>       if (x_int == NULL) {                                                                                                                <* 
    *>          DEBUG_YPARSE   yLOG_note    ("int type, return null");                                                                           <* 
    *>          yPARSE_toss ();                                                                                                                  <* 
    *>          break;                                                                                                                           <* 
    *>       }                                                                                                                                   <* 
    *>       rc = yPARSE_popint    (x_int);                                                                                                      <* 
    *>       DEBUG_YPARSE   yLOG_complex ("int"       , "%d, %c, %3d, %p, %d", i, x_type, rc, x_int, *x_int);                                    <* 
    *>       break;                                                                                                                              <* 
    *>    case ',' :                                                                                                                             <* 
    *>       x_int     = va_arg (a_vlist, int*);                                                                                                 <* 
    *>       if (x_int == NULL) {                                                                                                                <* 
    *>          DEBUG_YPARSE   yLOG_note    ("comma type, return null");                                                                         <* 
    *>          yPARSE_toss ();                                                                                                                  <* 
    *>          break;                                                                                                                           <* 
    *>       }                                                                                                                                   <* 
    *>       rc = yPARSE_popstr    (x_work);                                                                                                     <* 
    *>       if (x_work [0] == (uchar) '¬')  x_val = -666.0;                                                                                     <* 
    *>       else  yconv_2float (x_work, NULL, &x_val);                                                                                          <* 
    *>       *x_int = (int) x_val;                                                                                                               <* 
   *>       DEBUG_YPARSE   yLOG_complex ("comma"     , "%d, %c, %3d, %s, %lf, %p, %d", i, x_type, rc, x_work, x_val, x_int, *x_int);            <* 
      *>       break;                                                                                                                              <* 
      *>    case 'l' : case 'h' :                                                                                                                  <* 
      *>       x_long    = va_arg (a_vlist, llong*);                                                                                               <* 
      *>       if (x_long == NULL) {                                                                                                               <* 
         *>          DEBUG_YPARSE   yLOG_note    ("long type, return null");                                                                          <* 
            *>          yPARSE_toss ();                                                                                                                  <* 
            *>          break;                                                                                                                           <* 
            *>       }                                                                                                                                   <* 
            *>       rc = yPARSE_poplong   (x_long);                                                                                                     <* 
            *>       DEBUG_YPARSE   yLOG_complex ("long"      , "%d, %c, %3d, %p, %ld", i, x_type, rc, x_long, *x_long);                                 <* 
            *>       break;                                                                                                                              <* 
            *>    case ';' :                                                                                                                             <* 
            *>       x_long    = va_arg (a_vlist, llong*);                                                                                               <* 
            *>       if (x_long == NULL) {                                                                                                               <* 
               *>          DEBUG_YPARSE   yLOG_note    ("hcomma type, return null");                                                                        <* 
                  *>          yPARSE_toss ();                                                                                                                  <* 
                  *>          break;                                                                                                                           <* 
                  *>       }                                                                                                                                   <* 
                  *>       rc = yPARSE_popstr    (x_work);                                                                                                     <* 
                  *>       if (x_work [0] == (uchar) '¬')  x_val = -666.0;                                                                                     <* 
                  *>       else  yconv_2float (x_work, NULL, &x_val);                                                                                          <* 
                  *>       *x_long = (llong) x_val;                                                                                                            <* 
                  *>       DEBUG_YPARSE   yLOG_complex ("hcomma"    , "%d, %c, %3d, %s, %lf, %p, %ld", i, x_type, rc, x_work, x_val, x_long, *x_long);         <* 
                  *>       break;                                                                                                                              <* 
                  *>    case 'k' : case 'f' :                                                                                                                  <* 
                  *>       x_float   = (float *) va_arg (a_vlist, float*);                                                                                     <* 
                  *>       if (x_float == NULL) {                                                                                                              <* 
                     *>          DEBUG_YPARSE   yLOG_note    ("float type, return null");                                                                         <* 
                        *>          yPARSE_toss ();                                                                                                                  <* 
                        *>          break;                                                                                                                           <* 
                        *>       }                                                                                                                                   <* 
                        *>       rc = yPARSE_popfloat  (x_float);                                                                                                    <* 
                        *>       DEBUG_YPARSE   yLOG_complex ("float"     , "%d, %c, %3d, %p, %f", i, x_type, rc, x_float, (x_float == NULL) ? -666.0 : *x_float);   <* 
                        *>       break;                                                                                                                              <* 
                        *>    case 'd' : case 't' :                                                                                                                  <* 
                        *>       x_double  = va_arg (a_vlist, double*);                                                                                              <* 
                        *>       if (x_double == NULL) {                                                                                                             <* 
                           *>          DEBUG_YPARSE   yLOG_note    ("double type, return null");                                                                        <* 
                              *>          yPARSE_toss ();                                                                                                                  <* 
                              *>          break;                                                                                                                           <* 
                              *>       }                                                                                                                                   <* 
                              *>       rc = yPARSE_popdouble (x_double);                                                                                                   <* 
                              *>       DEBUG_YPARSE   yLOG_complex ("double"    , "%d, %c, %3d, %p, %lf", i, x_type, rc, x_double, *x_double);                             <* 
                              *>       break;                                                                                                                              <* 
                              *>    case 'e' : case 'm' : case 'b' :                                                                                                       <* 
                              *>       x_double  = va_arg (a_vlist, double*);                                                                                              <* 
                              *>       if (x_double == NULL) {                                                                                                             <* 
                                 *>          DEBUG_YPARSE   yLOG_note    ("exp type, return null");                                                                           <* 
                                    *>          yPARSE_toss ();                                                                                                                  <* 
                                    *>          break;                                                                                                                           <* 
                                    *>       }                                                                                                                                   <* 
                                    *>       rc = yPARSE_popexp    (x_double);                                                                                                   <* 
                                    *>       DEBUG_YPARSE   yLOG_complex ("exp"       , "%d, %c, %3d, %p, %lf", i, x_type, rc, x_double, *x_double);                             <* 
                                    *>       break;                                                                                                                              <* 
                                    *>    case 'C' : case 'S' : case 'T' : case 'U' : case 'L' :                                                                                 <* 
                                    *>    case '3' : case '4' : case 'D' : case '5' : case '6' :                                                                                 <* 
                                    *>    case '7' : case '8' : case 'H' : case 'F' : case 'R' : case 'O' :                                                                      <* 
                                    *>       DEBUG_YPARSE  yLOG_note    ("string");                                                                                              <* 
                                    *>       x_str     = (char *) va_arg (a_vlist, int*);                                                                                        <* 
                                    *>       if (x_str == NULL) {                                                                                                                <* 
                                       *>          DEBUG_YPARSE   yLOG_note    ("string type, return null");                                                                        <* 
                                          *>          yPARSE_toss ();                                                                                                                  <* 
                                          *>          break;                                                                                                                           <* 
                                          *>       }                                                                                                                                   <* 
                                          *>       rc = yPARSE_popstr    (x_work);                                                                                                     <* 
                                          *>       DEBUG_YPARSE  yLOG_value   ("popstr"    , rc);                                                                                      <* 
                                          *>       DEBUG_YPARSE  yLOG_info    ("x_work"    , x_work);                                                                                  <* 
                                          *>       if (x_str != NULL) {                                                                                                                <* 
                                             *>          switch (x_type) {                                                                                                                <* 
                                                *>          case 'C'  : *x_str = x_work [0];                  break;                                                                         <* 
                                                   *>          case 'S'  : ystrlcpy (x_str, x_work, LEN_SHORT);   break;                                                                        <* 
                                                   *>          case 'T'  : ystrlcpy (x_str, x_work, LEN_TERSE);   break;                                                                        <* 
                                                   *>          case 'U'  : ystrlcpy (x_str, x_work, LEN_USER );   break;                                                                        <* 
                                                   *>          case 'L'  : ystrlcpy (x_str, x_work, LEN_LABEL);   break;                                                                        <* 
                                                   *>          case '3'  : ystrlcpy (x_str, x_work, LEN_TITLE);   break;                                                                        <* 
                                                   *>          case '4'  : ystrlcpy (x_str, x_work, 40       );   break;                                                                        <* 
                                                   *>          case 'D'  : ystrlcpy (x_str, x_work, LEN_DESC );   break;                                                                        <* 
                                                   *>          case '6'  : ystrlcpy (x_str, x_work, 60       );   break;                                                                        <* 
                                                   *>          case '7'  : ystrlcpy (x_str, x_work, 70       );   break;                                                                        <* 
                                                   *>          case '8'  : ystrlcpy (x_str, x_work, 80       );   break;                                                                        <* 
                                                   *>          case 'H'  : ystrlcpy (x_str, x_work, LEN_HUND );   break;                                                                        <* 
                                                   *>          case 'F'  : ystrlcpy (x_str, x_work, LEN_FULL );   break;                                                                        <* 
                                                   *>          case 'R'  : ystrlcpy (x_str, x_work, LEN_RECD );   break;                                                                        <* 
                                                   *>          case 'O'  : strcpy  (x_str, x_work);              break;                                                                         <* 
                                                   *>          default   : ystrlcpy  (x_str, x_work, LEN_SHORT);  break;                                                                        <* 
                                                   *>          }                                                                                                                                <* 
                                                   *>       }                                                                                                                                   <* 
                                                   *>       DEBUG_YPARSE   yLOG_complex ("string"    , "%d, %c, %3d, %s, %p, %s", i, x_type, rc, x_work, x_str, x_str);                         <* 
                                                   *>       break;                                                                                                                              <* 
                                                   *>    case '-' :                                                                                                                             <* 
                                                   *>       DEBUG_YPARSE   yLOG_bullet  (i           , "skipping field");                                                                       <* 
                                                   *>       rc = yPARSE_toss   ();                                                                                                              <* 
                                                   *>       break;                                                                                                                              <* 
                                                   *>    default  :                                                                                                                             <* 
                                                   *>       DEBUG_YPARSE   yLOG_bullet  (i           , "unknown type");                                                                         <* 
                                                   *>       va_end (a_vlist);                                                                                                                   <* 
                                                   *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
                                                   *>       return rce;                                                                                                                         <* 
                                                   *>       break;                                                                                                                              <* 
                                                   *>    }                                                                                                                                      <* 
                                                   *>    if (rc < 0)  {                                                                                                                         <* 
                                                      *>       va_end (a_vlist);                                                                                                                   <* 
                                                         *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rc);                                                                                     <* 
                                                         *>       return rc;                                                                                                                          <* 
                                                         *>    }                                                                                                                                      <* 
                                                         *>    ++c;                                                                                                                                   <* 
                                                         *> }                                                                                                                                         <* 
                                                         *> /+---(complete)-----------------------+/                                                                                                  <* 
                                                         *> DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);                                                                                                <* 
                                                         *> return c;                                                                                                                                 <*/
}



/*====================------------------------------------====================*/
/*===----                          pop and toss                        ----===*/
/*====================------------------------------------====================*/
static void      o___TOSS____________________o (void) {;};

char
yPARSE_toss             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_in_defense ();
   if (rc < 0)  {
      DEBUG_YPARSE   yLOG_sexitr  (__FUNCTION__, rc);
      return rc;
   }
   /*---(check)--------------------------*/
   rc = yparse_queue_dequeue (&G_qin, NULL);
   if (rc < 0) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rc);
      return rc;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       popping actions                        ----===*/
/*====================------------------------------------====================*/
static void      o___STRINGS_________________o (void) {;};

char
yPARSE_popstr           (char *a_item)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   /*---(prepare)------------------------*/
   if (a_item != NULL)  ystrlcpy (a_item, "", LEN_LABEL);
   /*---(defense)------------------------*/
   rc = yparse_in_defense ();
   DEBUG_YPARSE  yLOG_sint       (rc);
   if (rc < 0)  {
      DEBUG_YPARSE   yLOG_sexitr  (__FUNCTION__, rc);
      return rc;
   }
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_spoint  (a_item);
   --rce;  if (a_item == NULL) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(dequeue)------------------------*/
   rc = yparse_queue_dequeue (&G_qin, a_item);
   DEBUG_YPARSE  yLOG_sint    (rc);
   DEBUG_YPARSE  yLOG_snote   (a_item);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yPARSE_top              (char *a_item)
{
   return yparse_queue_top (&G_qin, a_item);
}

char
yparse_peek_in          (const int a_ref, char *a_item)
{
   return yparse_queue_peek   (&G_qin, a_ref, a_item);
}

char
yparse_peek_verb        (int *a_index, char *a_verb)
{
   if (a_index != NULL)  *a_index = G_qin.qu_iverb;
   if (a_verb  != NULL)  ystrlcpy (a_verb, yPARSE_verb (G_qin.qu_iverb), LEN_LABEL);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    numerical adjustments                     ----===*/
/*====================------------------------------------====================*/
static void      o___ADJUSTMENTS_____________o (void) {;};

/*
 *  c double can reliably, precicely represent 15 significant digits
 *
 *   123456789012345
 *   123,456,789.012'345
 *
 *
 */

/*
 *   - = no context necerrary, just a number
 *   r = explicit relative to last number in same context
 *   a = absolute from center body
 *   g = absolute from center grounded
 *   p = absolute from a set point/environment
 *
 *
 */

char
yPARSE_adjval           (double a_old, const char *a_item, double *a_new)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         x_len       =    0;
   char        x_rel       =  '-';
   char        x_entry     [LEN_LABEL];
   char        x_suffix    =  ' ';
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   /*---(prepare)------------------------*/
   if (a_new != NULL)  *a_new = 0.0;
   /*---(defense)------------------------*/
   rc = yparse_in_defense ();
   if (rc < 0)  {
      DEBUG_YPARSE   yLOG_sexitr  (__FUNCTION__, rc);
      return rc;
   }
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_sdouble (a_old);
   DEBUG_YPARSE  yLOG_spoint  (a_item);
   --rce;  if (a_item == NULL) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_snote   (a_item);
   DEBUG_YPARSE  yLOG_spoint  (a_new);
   --rce;  if (a_new   == NULL) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   *a_new = 0.0;
   ystrlcpy (x_entry, a_item, LEN_LABEL);
   x_len  = strlen (x_entry);
   DEBUG_YPARSE  yLOG_snote   (x_entry);
   DEBUG_YPARSE  yLOG_sint    (x_len);
   /*---(check empty)--------------------*/
   --rce;  if (x_len == 0) {
      DEBUG_YPARSE  yLOG_snote   ("empty");
      *a_new   = 0.0;
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rc);
      return rce;
   }
   /*---(zero degree markers)------------*/
   --rce;  if (strncmp (x_entry, "-.--", 4) == 0) {
      DEBUG_YPARSE  yLOG_snote   ("zero degree");
      x_suffix = x_entry [4];
      if (x_suffix == ' ')  x_suffix = x_entry [5];
      switch (x_suffix) {
      case '\0' :
         DEBUG_YPARSE  yLOG_snote   ("implicit relative");
         *a_new  = a_old;
         break;
      case 'r'  :
         DEBUG_YPARSE  yLOG_snote   ("explicit relative");
         *a_new  = a_old;
         break;
      case 'a'  : case '='  :
         DEBUG_YPARSE  yLOG_snote   ("center absolute");
         *a_new  = 0.0;
         break;
      case 'g'  :
         DEBUG_YPARSE  yLOG_snote   ("ground absolute");
         *a_new  = 0.0;
         break;  /* absolute ground     */
      default   :
         DEBUG_YPARSE  yLOG_snote   ("unknown marker");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rc);
         return rce;
      }
   }
   /*---(zero distance markers)----------*/
   else if (strncmp (x_entry, "-.-", 3) == 0) {
      DEBUG_YPARSE  yLOG_snote   ("zero distance");
      x_suffix = x_entry [3];
      if (x_suffix == ' ')  x_suffix = x_entry [4];
      switch (x_suffix) {
      case '\0' :
         DEBUG_YPARSE  yLOG_snote   ("implicit relative");
         *a_new  = a_old;
         break;
      case 'r'  :
         DEBUG_YPARSE  yLOG_snote   ("explicit relative");
         *a_new  = a_old;
         break;
      case 'a'  : case '='  :
         DEBUG_YPARSE  yLOG_snote   ("center absolute");
         *a_new  = 0.0;
         break;
      case 'g'  :
         DEBUG_YPARSE  yLOG_snote   ("ground absolute");
         *a_new  = 0.0;
         break;
      default   :
         DEBUG_YPARSE  yLOG_snote   ("unknown marker");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rc);
         return rce;
      }
   }
   /*---(no-change markers)--------------*/
   else if (x_len == 1 && strchr ("+-=&~.\"", x_entry [0]) != 0) {
      DEBUG_YPARSE  yLOG_snote   ("universal no-change");
      *a_new  = a_old;
   }
   /*---(filling marker)-----------------*/
   else if (x_len == 1 && x_entry [0] == '*') {
      DEBUG_YPARSE  yLOG_snote   ("universal fill passage/section");
      *a_new  = 10001;
   }
   /*---(check normal value)-------------*/
   else {
      DEBUG_YPARSE  yLOG_snote   ("normal entry");
      if (x_len > 1) {
         switch (x_entry [x_len - 1]) {
         case 'r' :
            DEBUG_YPARSE  yLOG_snote   ("explicit relative");
            x_entry [--x_len] = 0;
            x_rel = 'y';
            break;
         case 'a' : case '=' :
            DEBUG_YPARSE  yLOG_snote   ("center absolute");
            x_entry [--x_len] = 0;
            x_rel = '-';
            break;
         case 'g'  :
            DEBUG_YPARSE  yLOG_snote   ("ground absolute");
            x_entry [--x_len] = 0;
            x_rel = '-';
            break;
         default  :
            DEBUG_YPARSE  yLOG_snote   ("implicit absolute");
            x_rel = '-';
            break;
         }
      } else {
         DEBUG_YPARSE  yLOG_snote   ("implicit absolute");
         x_rel = '-';
      }
      *a_new = atof (x_entry);
      DEBUG_YPARSE  yLOG_sint    (*a_new);
      DEBUG_YPARSE  yLOG_sdouble (a_old);
      DEBUG_YPARSE  yLOG_schar   (x_rel);
      if (x_rel == 'y')   *a_new += a_old;
   }
   /*---(output)-------------------------*/
   DEBUG_YPARSE  yLOG_sint    (*a_new);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   return 0;
}

char
yPARSE_adjfrom          (double a_old, const char *a_item, double *a_new)
{
   char        rc          =    0;
   double      a_temp      =  0.0;
   rc = yPARSE_adjval (0.0, a_item, &a_temp);
   if (rc < 0)  return rc;
   *a_new = a_old + a_temp;
   return 0;
}



/*====================------------------------------------====================*/
/*===----                        numerical pops                        ----===*/
/*====================------------------------------------====================*/
static void      o___NUMBERS_________________o (void) {;};

char
yPARSE_popval           (double a_old, double *a_new)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         x_len       =    0;
   char        x_rel       =  '-';
   uchar       x_item      [LEN_RECD];
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   DEBUG_YPARSE  yLOG_sdouble (a_old);
   /*---(prepare)------------------------*/
   if (a_new != NULL)  *a_new = 0.0;
   /*---(defense)------------------------*/
   rc = yparse_in_defense ();
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(check)--------------------------*/
   rc = yparse_queue_dequeue (&G_qin, x_item);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_snote   (x_item);
   /*---(cdefense)-----------------------*/
   --rce;  if (x_item [0] == (uchar) '¬') {
      if (a_new != NULL)  *a_new = -666.0;
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return 0;
   }
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   /*---(run)----------------------------*/
   rc = yPARSE_adjval (a_old, x_item, a_new);
   if (rc < 0) return rc;
   /*---(complete)-----------------------*/
   return 0;
}

char
yPARSE_popfrom          (double a_old, double *a_new)
{
   char        rc          =    0;
   double      a_temp      =  0.0;
   rc = yPARSE_popval (0.0, &a_temp);
   if (a_new != NULL)  *a_new = a_old + a_temp;
   return 0;
}



/*====================------------------------------------====================*/
/*===----                     trivial simplifiers                      ----===*/
/*====================------------------------------------====================*/
static void      o___SIMPLIFIERS_____________o (void) {;};

char
yPARSE_popchar          (char *a_new)
{
   char        rc        =     0;
   uchar       t         [LEN_RECD];
   rc = yPARSE_popstr (t);
   DEBUG_YPARSE yLOG_info    ("t"         , t);
   DEBUG_YPARSE yLOG_point   ("a_new"     , a_new);
   if (a_new != NULL) {
      *a_new = t [0];
      DEBUG_YPARSE yLOG_char    ("*a_new"    , *a_new);
   }
   return rc;
}

char
yPARSE_popint           (int *a_new)
{
   char        rc        =     0;
   double      a         =   0.0;
   rc = yPARSE_popval (0.0, &a);
   DEBUG_YPARSE yLOG_value   ("a"         , a);
   if (a_new != NULL)  *a_new = (int) a;
   return rc;
}

char
yPARSE_poplong          (long *a_new)
{
   char        rc        =     0;
   double      a         =   0.0;
   rc = yPARSE_popval (0.0, &a);
   if (a_new != NULL)  *a_new = (llong) a;
   return rc;
}

char
yPARSE_popfloat         (float *a_new)
{
   char        rc        =     0;
   double      a         =   0.0;
   rc = yPARSE_popval (0.0, &a);
   if (a_new != NULL)  *a_new = (float) a;
   return rc;
}

char
yPARSE_popdouble        (double *a_new)
{
   char        rc        =     0;
   rc = yPARSE_popval (0.0, a_new);
   return rc;
}

char
yPARSE_popexp           (double *a_new)
{
   char        rc        =     0;
   uchar       t         [LEN_RECD];
   double      a         =   0.0;
   rc = yPARSE_popstr (t);
   DEBUG_YPARSE yLOG_info    ("t"         , t);
   if (a_new != NULL) 
      if (t [0] == (uchar) '¬')  a = -666.0;
      else                       yconv_2float (t, NULL, &a);
   DEBUG_YPARSE yLOG_double  ("a"         , a);
   if (a_new != NULL)  *a_new = a;
   return rc;
}



/*====================------------------------------------====================*/
/*===----                           file control                       ----===*/
/*====================------------------------------------====================*/
static void      o___FILES___________________o (void) {;};

char yPARSE_stdin      (void)                    { return yparse_queue_open  (&G_qin, "stdin"); }
char yPARSE_tmpin      (void)                    { return yparse_queue_open  (&G_qin, "/tmp/yparse.txt"); };
char yPARSE_in_close   (void)                    { return yparse_queue_close (&G_qin);          }

char         /*===[[ read a node ]]=======================[ ------ [ ------ ]=*/
yPARSE_stdin_peek       (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;          /* return code for errors         */
   char        rc          =    0;
   int         x_flags     =    0;
   int         x_ch        =  ' ';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(set stdin to non-blocking)------*/
   DEBUG_INPT   yLOG_note    ("make stdin non-blocking");
   x_flags = fcntl (STDIN_FILENO, F_GETFL, 0);
   rc = fcntl (STDIN_FILENO,  F_SETFL, x_flags | O_NONBLOCK);
   DEBUG_INPT   yLOG_value   ("rc"        , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_value   ("errno"     , errno);
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   } else {
      DEBUG_INPT   yLOG_note    ("success, non-blocking");
   }
   /*---(test stdin for input)-----------*/
   DEBUG_INPT   yLOG_note    ("test for input on stdin");
   x_ch = getc (stdin);
   ungetc (x_ch, stdin);
   /*---(put stdin back to normal)-------*/
   DEBUG_INPT   yLOG_note    ("put stdin back to blocking");
   rc = fcntl  (STDIN_FILENO, F_SETFL, x_flags);
   DEBUG_INPT   yLOG_value   ("rc"        , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_value   ("errno"     , errno);
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   } else {
      DEBUG_INPT   yLOG_note    ("success, back to blocking");
   }
   /*---(test stdin for input)-----------*/
   DEBUG_INPT   yLOG_value   ("x_ch"      , x_ch);
   --rce;  if (x_ch == -1) {
      DEBUG_INPT   yLOG_note    ("no input available");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   } else {
      DEBUG_INPT   yLOG_note    ("success, input found");
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;};

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse__unit_in         (char *a_question, int a_num)
{
   /*> return yparse__unit_queue (&G_qin, a_question, a_num);                         <*/
}

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse__unit_line       (char *a_question, int a_num)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   char        t           [LEN_RECD];
   /*---(preprare)-----------------------*/
   ystrlcpy  (yparse_print, "LINE unit        : question not understood", LEN_FULL);
   /*---(answer)------------------------------------------*/
   if      (strcmp (a_question, "stats"    ) == 0) {
      /*> sprintf (yparse_print, "LINE stats     : nline %2d, cline %2d, total %2d", G_qin.qu_nused, G_qin.qu_ncurr, s_count);   <*/
   }
   /*> else if (strcmp (a_question, "entry"    ) == 0) {                                            <* 
    *>    if (s_count < 1 || a_num >  G_qin.qu_nused) {                                              <* 
    *>       sprintf (yparse_print, "LINE entry  %2d : null", a_num);                        <* 
    *>    } else {                                                                                  <* 
    *>       rc = yparse_line__get (a_num, t);                                                       <* 
    *>       if (rc < 0) {                                                                          <* 
    *>          sprintf (yparse_print, "LINE entry  %2d : not reusable", a_num);             <* 
    *>       } else {                                                                               <* 
    *>          sprintf (yparse_print, "LINE entry  %2d : %2d[%s]", a_num, strlen (t), t);   <* 
    *>       }                                                                                      <* 
    *>    }                                                                                         <* 
    *> }                                                                                            <*/
   /*---(complete)----------------------------------------*/
   return yparse_print;
}


char         /*-> add item to end of queue -----------[ leaf   [fe.A43.223.40]*/ /*-[11.0000.020.!]-*/ /*-[--.---.---.--]-*/
yparse_enqueue_in       (char *a_item)
{
   return yparse_queue_enqueue (&G_qin, a_item);
}

