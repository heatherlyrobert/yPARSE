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



tQUEUE      G_qout;



/*====================------------------------------------====================*/
/*===----                        program level                         ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;};

char yparse_out_init         (void) { return yparse_queue_init  (&G_qout, 'O', "OUT"); }
char yparse_out_purge        (void) { return yparse_queue_purge (&G_qout);             }
char yparse_out_reset        (void) { return yparse_queue_reset (&G_qout);             }
char yparse_out_wrap         (void) { return yparse_queue_purge (&G_qout);             }



/*====================------------------------------------====================*/
/*===----                      assigning files                         ----===*/
/*====================------------------------------------====================*/
static void      o___FILE____________________o (void) {;};

char
yPARSE_out_config       (char a_file [LEN_PATH], char c_fancy, char a_fullpath [LEN_HUND], char a_formal [LEN_HUND], char a_purpose [LEN_HUND], char a_vernum [LEN_TERSE], char a_vertxt [LEN_HUND], char a_cmdline [LEN_FULL], char a_title [LEN_HUND], char a_labels [LEN_RECD], char a_sizing [LEN_RECD], char a_context [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_host      [LEN_HUND]  = "";
   char        x_heart     [LEN_HUND]  = "";
   int         x_exp       =    0;
   int         x_act       =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qout.qu_file);
   --rce;  if (G_qout.qu_file != NULL) {
      DEBUG_YPARSE   yLOG_note    ("queue already open");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("qu_loc"     , G_qout.qu_loc);
   /*---(open file)----------------------*/
   rc = yparse_queue_open  (&G_qout, a_file);
   DEBUG_YPARSE  yLOG_value   ("open"      , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save fancy)---------------------*/
   DEBUG_YPARSE  yLOG_value   ("c_fancy"   , c_fancy);
   switch (c_fancy) {
   case '´'  :  myPARSE.my_fancy = c_fancy;  break;     /* simple header/footer only                        */
   case 'r'  :  myPARSE.my_fancy = c_fancy;  break;     /* output record breaks and simple header/footer    */
   case 'h'  :  myPARSE.my_fancy = c_fancy;  break;     /* no record breaks, but full header/footer         */
   case '*'  :  myPARSE.my_fancy = c_fancy;  break;     /* both record breaks and full header/footer        */
   default   :  myPARSE.my_fancy = '-';      break;     /* neither                                          */
   }
   /*---(shebang)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("a_fullpath", a_fullpath);
   if (myPARSE.my_fancy != '-' && a_fullpath != NULL) {
      DEBUG_YPARSE  yLOG_note    ("shebang requested");
      ++x_exp;  fprintf (G_qout.qu_file, "#!%s\n", a_fullpath);
   }
   /*---(header)-------------------------*/
   if (strchr ("*h", myPARSE.my_fancy) != NULL) {
      DEBUG_YPARSE  yLOG_note    ("fancy requested");
      /*---(optional)--------------------*/
      if (a_formal  != NULL && a_formal  [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ö origin···´··å%sæ\n"    , a_formal); }
      if (a_purpose != NULL && a_purpose [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#÷ focus····´··å%sæ\n"    , a_purpose); }
      if (a_vernum  != NULL && a_vernum  [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ý version··´··å%s: %sæ\n", a_vernum, a_vertxt); }
      if (a_cmdline != NULL && a_cmdline [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#è cmdline··´··å%sæ\n"    , a_cmdline); }
      /*---(gather data)-----------------*/
      gethostname (x_host, LEN_HUND);
      yconv_4time (time (NULL), 0.0, LEN_HUND, '%', x_heart);
      /*---(fancy always)----------------*/
      ++x_exp;  fprintf (G_qout.qu_file, "#ë yparse···´··å%s: %sæ\n", P_VERNUM, P_VERTXT);
      ++x_exp;  fprintf (G_qout.qu_file, "#î time·····´··å%sæ\n"    , x_heart + 2);
      ++x_exp;  fprintf (G_qout.qu_file, "#ó machine··´··å%sæ\n"    , x_host);
      ++x_exp;  fprintf (G_qout.qu_file, "#ø process··´··å%dæ\n"    , getpid ());
      /*---(done)------------------------*/
   }
   /*---(exim)---------------------------*/
   if (strchr ("*h", myPARSE.my_fancy) != NULL) {
      /*---(optional)--------------------*/
      if (a_title   != NULL && a_title   [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ú title····´··å%sæ\n"    , a_title); }
      if (a_labels  != NULL && a_labels  [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ò labels···´··å%sæ\n"    , a_labels); }
      if (a_sizing  != NULL && a_sizing  [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ù sizing···´··å%sæ\n"    , a_sizing); }
      if (a_context != NULL && a_context [0] != '\0')  { ++x_exp;  fprintf (G_qout.qu_file, "#ñ context··´··å%sæ\n"    , a_context); }
      /*---(done)------------------------*/
   }
   /*---(flush)--------------------------*/
   fflush  (G_qout.qu_file);
   /*---(check result)-------------------*/
   if (strcmp (G_qout.qu_loc, "stdout") != 0) {
      DEBUG_YPARSE  yLOG_value   ("x_exp"     , x_exp);
      x_act = yENV_lines (G_qout.qu_loc);
      DEBUG_YPARSE  yLOG_value   ("x_act"     , x_act);
      --rce;  if (x_act != x_exp) {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_out_uconfig      (char a_name [LEN_PATH], char a_fullpath [LEN_PATH])
{
   return yPARSE_out_config (a_name, '-', a_fullpath, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
}

char
yPARSE_out_complete     (int a_count, int a_total)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         x_beg       =    0;
   int         x_exp       =    0;
   int         x_act       =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qout.qu_file);
   --rce;  if (G_qout.qu_file == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("qu_loc"     , G_qout.qu_loc);
   /*---(get before lines)---------------*/
   if (strcmp (G_qout.qu_loc, "stdout") != 0) {
      fflush   (G_qout.qu_file);
      x_beg = yENV_lines (G_qout.qu_loc);
      DEBUG_YPARSE  yLOG_value   ("x_beg"     , x_beg);
   }
   /*---(footer)-------------------------*/
   DEBUG_YPARSE  yLOG_value   ("my_fancy"  , myPARSE.my_fancy);
   if (strchr ("*h", myPARSE.my_fancy) != NULL) {
      DEBUG_YPARSE  yLOG_note    ("fancy requested");
      /*---(spacer)----------------------*/
      ++x_exp;  fprintf (G_qout.qu_file, "\n");
      /*---(optional)--------------------*/
      if (a_count   >= 0)   { ++x_exp;  fprintf (G_qout.qu_file, "#ð included·´··å%dæ\n"    , a_count); }
      if (a_total   >= 0)   { ++x_exp;  fprintf (G_qout.qu_file, "#ÿ total····´··å%dæ\n"    , a_total); }
      /*---(done)------------------------*/
   }
   /*---(final line)---------------------*/
   if (myPARSE.my_fancy != '-') {
      ++x_exp;  fprintf (G_qout.qu_file, "## end-of-file.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando ;)\n");
   }
   /*---(flush output)-------------------*/
   if (strcmp (G_qout.qu_loc, "stdout") != 0) {
      fflush   (G_qout.qu_file);
      x_act = yENV_lines (G_qout.qu_loc);
      DEBUG_YPARSE  yLOG_value   ("x_act"     , x_act);
      x_act -= x_beg;
      DEBUG_YPARSE  yLOG_value   ("x_act"     , x_act);
   }
   /*---(close)--------------------------*/
   rc = yparse_queue_close (&G_qout);
   DEBUG_YPARSE  yLOG_value   ("close"     , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check result)-------------------*/
   DEBUG_YPARSE  yLOG_value   ("x_exp"     , x_exp);
   --rce;  if (x_act != x_exp) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_out_ucomplete  (void)
{
   return yPARSE_out_complete ( -1, -1);
}



/*====================------------------------------------====================*/
/*===----                      shared functions                        ----===*/
/*====================------------------------------------====================*/
static void      o___SHARED__________________o (void) {;};

char
yparse_out__defense     (char a_type)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   YPARSE_NOISY  yURG_msg     ('>', "yPARSE output file configuration");
   /*---(major defenses)-----------------*/
   DEBUG_YPARSE   yLOG_char    ("my_ready"   , myPARSE.my_ready);
   --rce;  if (myPARSE.my_ready != 'y')  {
      DEBUG_YPARSE  yLOG_note    ("must call yPARSE_config () first");
      YPARSE_NOISY  yURG_err     (YURG_FATAL, "must call yPARSE_config () first");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("my_mode"    , myPARSE.my_mode);
   --rce;  if (myPARSE.my_mode == YPARSE_SIMPLE) {
      DEBUG_YPARSE   yLOG_note    ("dose not handle YPARSE_SIMPLE");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("qu_good"    , G_qout.qu_good);
   --rce;  if (G_qout.qu_good == 0 || strchr ("-y", G_qout.qu_good) == NULL)  {
      DEBUG_YPARSE   yLOG_note    ("output queue not marked as good/ready");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(file check)---------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qout.qu_file);
   --rce;  if (G_qout.qu_file == NULL) {
      DEBUG_YPARSE   yLOG_note    ("output file not assigned");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(push defense)-------------------*/
   DEBUG_YPARSE  yLOG_char    ("a_type"    , a_type);
   DEBUG_YPARSE  yLOG_value   ("qu_iverb"   , G_qout.qu_iverb);
   --rce;  if (a_type == 'p' && G_qout.qu_iverb < 0) {
      DEBUG_YPARSE   yLOG_note    ("verb number not assignt to queue");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_value   ("qu_count"   , G_qout.qu_count);
   --rce;  if (a_type == 'p' && G_qout.qu_count < 1)  {
      DEBUG_YPARSE   yLOG_note    ("verb not pushed onto queue");
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                   variadic driver                            ----===*/
/*====================------------------------------------====================*/
static void      o___VARIADIC________________o (void) {;};

char
yparse_out_variadic     (char a_speclist [LEN_TITLE], char a_refmask [LEN_TITLE], va_list a_vlist, char a_numrefs [LEN_TITLE], char *r_asked, char *r_avail, char *r_pass, char *r_skip, char *r_fail)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         x_len       =    0;
   char        x_asked     =    0;
   char        x_avail     =    0;
   char        x_pass      =    0;
   char        x_skip      =    0;
   char        x_fail      =    0;
   int         i           =    0;
   char        x_spec      =  '-';
   char        x_cat       =  '-';
   llong       x_llong     =    0;
   double      x_double    =  0.0;
   uchar      *x_string    = NULL;
   char        x_out       [LEN_RECD]  = "";
   short       x_size      =    0;
   char        x_numrefs   [LEN_TITLE] = "";
   char        x_ref       =  '-';
   char        x_refmask   =  '-';
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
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
   /*---(get asked)----------------------*/
   x_asked = x_avail = strlen (a_speclist);
   DEBUG_YPARSE  yLOG_value   ("x_asked"   , x_asked);
   if (r_asked != NULL)  *r_asked = x_asked;
   if (r_avail != NULL)  *r_avail = x_avail;
   /*---(format numrefs)-----------------*/
   sprintf (x_numrefs, "%*.*s", x_avail, x_avail, "------------------------------");
   if (a_numrefs != NULL) {
      x_len = strlen (a_numrefs);
      for (i = 0; i < x_len; ++i) {
         if (a_numrefs [i] == '·')  continue;
         x_numrefs [i] = a_numrefs [i];
      }
   }
   DEBUG_YPARSE  yLOG_value   ("x_numrefs" , x_numrefs);
   /*---(walk fields)--------------------*/
   --rce;  for (i = 0; i < x_asked; ++i) {
      /*---(get specificition)-----------*/
      DEBUG_YPARSE  yLOG_value   ("LOOP"      , i);
      x_spec    = a_speclist [i];
      DEBUG_YPARSE  yLOG_char    ("x_spec"    , x_spec);
      x_ref     = x_numrefs  [i];
      DEBUG_YPARSE  yLOG_char    ("x_ref"     , x_ref);
      x_refmask = a_refmask  [i];
      DEBUG_YPARSE  yLOG_char    ("x_refmask" , x_refmask);
      /*---(get attributes)--------------*/
      x_cat = yparse_spec_cat  (x_spec);
      DEBUG_YPARSE  yLOG_char    ("x_cat"     , x_cat);
      /*---(handle integers)-------------*/
      if      (x_cat == 'n') {
         x_llong   = va_arg (a_vlist, llong);
         rc = yparse_out_integer (x_spec, x_llong , x_refmask, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("integer"   , rc);
      }
      /*---(handle floats)---------------*/
      else if (x_cat == 'f') {
         x_double   = va_arg (a_vlist, double);
         rc = yparse_out_float   (x_spec, x_double, x_refmask, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("float"     , rc);
      }
      /*---(handle strings)--------------*/
      else if (x_cat == 's') {
         x_string   = va_arg (a_vlist, char*);
         rc = yparse_out_string  (x_spec, x_string, x_refmask, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("string"    , rc);
      }
      /*---(handle illegal cat)----------*/
      else {
         DEBUG_YPARSE  yLOG_note    ("not a legal specification category");
         rc = -1;
      }
      /*---(enqueue)------------------------*/
      if (rc <  0) {
         yparse_spec_by_abbr (x_spec, /*1*/ NULL, NULL, /*2*/ NULL, &x_size, NULL, /*3*/ NULL, NULL, NULL, NULL, NULL, NULL);
         sprintf (x_out, "%*.*s", x_size, x_size, YSTR_EDOTS);
      }
      yparse_queue_enqueue (&G_qout, x_out);
      /*---(next)------------------------*/
      if      (rc == RC_POSITIVE) {
         DEBUG_YPARSE  yLOG_note    ("field successfully formatted");
         ++x_pass;
      }
      else if (rc == RC_ACK     ) {
         DEBUG_YPARSE  yLOG_note    ("input was null, skipped");
         ++x_skip;
      }
      else if (rc <  RC_ACK     ) {
         DEBUG_YPARSE  yLOG_note    ("failed conversion to field");
         ++x_fail;
      }
      else {
         DEBUG_YPARSE  yLOG_note    ("something was was truncated/masked");
         ++x_fail;
      }
      /*---(done)------------------------*/
   }
   /*---(save-back)----------------------*/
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
yPARSE_printf           (char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], char a_numrefs [LEN_TITLE], ...)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   va_list     x_vlist;
   char        x_speclist  [LEN_TITLE] = "";
   char        x_refmask   [LEN_TITLE] = "";
   char        x_temp      =  '-';
   char        x_asked, x_avail, x_pass, x_skip, x_fail;
   static char s_last      =    0;
   static int  s_count     =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_beg (&G_qout, "printf", a_verb, a_speclist, x_speclist, x_refmask, &x_temp);
   DEBUG_YPARSE  yLOG_value   ("beg"       , rc);
   --rce; if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check numrefs)------------------*/
   rc = yparse_config_refcheck (a_numrefs);
   DEBUG_YPARSE   yLOG_value   ("refcheck"  , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(verb)---------------------------*/
   rc = yparse_queue_enverb (&G_qout, a_verb);
   DEBUG_YPARSE   yLOG_value   ("verb"      , rc);
   --rce;  if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create variadic)----------------*/
   va_start (x_vlist, a_numrefs);
   DEBUG_YPARSE   yLOG_note    ("va_start successful");
   /*---(cycle fields)-------------------*/
   rc = yparse_out_variadic (x_speclist, x_refmask, x_vlist, a_numrefs, &x_asked, &x_avail, &x_pass, &x_skip, &x_fail);
   DEBUG_YPARSE   yLOG_value   ("variadic"  , rc);
   yparse_verb_stats (a_verb, 'w', x_asked, x_avail, x_pass, x_skip, x_fail, a_numrefs);
   --rce;  if (rc < 0)  {
      rc = yparse_queue_purge   (&G_qout);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      rc = yparse_handler_remove (a_verb);
      DEBUG_YPARSE   yLOG_value   ("remove"    , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(destroy variadic)---------------*/
   va_end (x_vlist);
   DEBUG_YPARSE   yLOG_note    ("va_end successful");
   /*---(output record)------------------*/
   rc = yparse_out_write (NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("write"     , rc);
   --rce;  if (rc < 0)  {
      rc = yparse_queue_purge   (&G_qout);
      DEBUG_YPARSE   yLOG_value   ("purge"     , rc);
      rc = yparse_handler_remove (a_verb);
      DEBUG_YPARSE   yLOG_value   ("remove"    , rc);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(remove temp verb)---------------*/
   rc = yparse_queue_end (&G_qout, "printf", a_verb, x_temp);
   DEBUG_YPARSE  yLOG_value   ("end"       , rc);
   --rce; if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yPARSE_vprintf          (int c, char a_verb [LEN_LABEL], ...)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                               <* 
    *> char        rce         =  -10;                                                        <* 
    *> char        rc          =    0;                                                        <* 
    *> int         n           =    0;                                                        <* 
    *> va_list     x_vlist;                                                                   <* 
    *> /+---(header)-------------------------+/                                               <* 
    *> DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);                                             <* 
    *> DEBUG_YPARSE  yLOG_value   ("c"         , c);                                          <* 
    *> /+---(verb)---------------------------+/                                               <* 
    *> DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);                                    <* 
    *> if (a_verb != NULL) DEBUG_YPARSE  yLOG_info    ("a_verb"    , a_verb);                 <* 
    *> rc = yPARSE_pushverb (a_verb);                                                         <* 
    *> if (rc < 0)  {                                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rc);                                     <* 
    *>    return rc;                                                                          <* 
    *> }                                                                                      <* 
    *> /+---(fancy)--------------------------+/                                               <* 
    *> DEBUG_YPARSE   yLOG_value   ("iverb"     , G_qout.qu_iverb);                           <* 
    *> if (c >= 0 && G_qout.qu_iverb >= 0) {                                                  <* 
    *>    if (s_last != -1 && G_qout.qu_iverb != s_last)   yparse_fancy_end  (s_count + 1);   <* 
    *>    if (c == 0)  {                                                                      <* 
    *>       rc = yparse_fancy_begin (a_verb);                                                <* 
    *>       s_count = -1;                                                                    <* 
    *>    }                                                                                   <* 
    *>    yparse_fancy_break (c);                                                             <* 
    *> }                                                                                      <* 
    *> /+---(column count)-------------------+/                                               <* 
    *> n = yparse_spec_len (&G_qout);                                                         <* 
    *> DEBUG_YPARSE   yLOG_value   ("ncol"      , n);                                         <* 
    *> /+---(call variadic)------------------+/                                               <* 
    *> va_start (x_vlist, a_verb);                                                            <* 
    *> DEBUG_YPARSE   yLOG_note    ("va_start successful");                                   <* 
    *> yparse_out_variadic_OLD (x_vlist, n);                                                  <* 
    *> va_end (x_vlist);                                                                      <* 
    *> /+---(write)--------------------------+/                                               <* 
    *> rc = yparse_out_write (NULL, NULL);                                                    <* 
    *> if (rc < 0)  {                                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rc);                                     <* 
    *>    return rc;                                                                          <* 
    *> }                                                                                      <* 
    *> /+---(save)---------------------------+/                                               <* 
    *> if (G_qout.qu_iverb != -1) {                                                           <* 
    *>    s_last  = G_qout.qu_iverb;                                                          <* 
    *>    s_count = c;                                                                        <* 
    *> }                                                                                      <* 
    *> /+---(complete)-----------------------+/                                               <* 
    *> DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);                                             <* 
    *> return 0;                                                                              <*/
}



/*====================------------------------------------====================*/
/*===----                     writing output                           ----===*/
/*====================------------------------------------====================*/
static void      o___OUTPUT__________________o (void) {;};

char
yparse_out_aggregate    (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   char        x_field     [LEN_RECD];
   int         x_len       =    0;
   char        c           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(walk-thru)----------------------*/
   ystrlcpy (G_qout.qu_recd, "", LEN_RECD);
   rc = yparse_queue_dequeue (&G_qout, x_field);
   while (rc >= 0) {
      ystrlcat (G_qout.qu_recd, x_field, LEN_RECD);
      ystrlcat (G_qout.qu_recd, " § ", LEN_RECD);
      ++c;
      rc = yparse_queue_dequeue (&G_qout, x_field);
   }
   if (c > 0) {
      G_qout.qu_len  = strlen (G_qout.qu_recd);
      G_qout.qu_good = 'C';
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return c;
}

char
yparse_out_write        (int *n, int *c)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD];
   char        x_error     [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_defense   (&G_qin, '´', x_error);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rc);
      return rc;
   }
   /*---(defense)------------------------*/
   --rce;  if (G_qout.qu_file == NULL)  {
      DEBUG_YPARSE   yLOG_note    ("file/stdout not open");
      DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(aggregate)----------------------*/
   rc = yparse_out_aggregate ();
   DEBUG_YPARSE  yLOG_value   ("aggregate" , rc);
   if (rc < 0)  {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rc);
      return rc;
   }
   /*---(write)--------------------------*/
   ystrlcpy  (x_recd, G_qout.qu_recd, LEN_RECD);
   ystrldchg (x_recd, G_CHAR_FIELD, G_KEY_FIELD, LEN_RECD);
   if (G_qout.qu_file != NULL)   fprintf  (G_qout.qu_file, "%s\n", x_recd);
   if (G_qout.qu_file != NULL)   fflush   (G_qout.qu_file);
   G_qout.qu_good = 'W';
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                   variadic interface                         ----===*/
/*====================------------------------------------====================*/
static void      o___STATISTICS______________o (void) {;};

char yparse_out__count        (void) { return G_qout.qu_count; }

char
yPARSE_qout_info         (char r_label [LEN_SHORT], char r_loc [LEN_PATH], void **r_file, int *r_nwrote)
{
   if (r_label  != NULL)  ystrlcpy (r_label, G_qout.qu_label, LEN_SHORT);
   if (r_loc    != NULL)  ystrlcpy (r_loc  , G_qout.qu_loc  , LEN_PATH);
   if (r_file   != NULL)  *r_file   =  G_qout.qu_file;
   if (r_nwrote != NULL)  *r_nwrote =  G_qout.qu_nfull;
   return 0;
}

char    yPARSE_outclear         (void) { return yparse_out_purge   (); }
char*   yPARSE_outrecd          (void) { ystrltrim (G_qout.qu_recd, ySTR_BOTH, LEN_RECD); return G_qout.qu_recd; }



/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void      o___UNITTEST________________o (void) {;};

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse__unit_out        (char *a_question, int a_num)
{
   /*> return yparse__unit_queue (&G_qout, a_question, a_num);                        <*/
}

