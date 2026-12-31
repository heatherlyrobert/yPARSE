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
   /*---(shebang)------------------------*/
   DEBUG_YPARSE  yLOG_point   ("a_fullpath", a_fullpath);
   if (a_fullpath != NULL) {
      DEBUG_YPARSE  yLOG_note    ("shebang requested");
      ++x_exp;  fprintf (G_qout.qu_file, "#!%s\n", a_fullpath);
   }
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_value   ("c_fancy"   , c_fancy);
   if (c_fancy == 'y') {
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
   if (c_fancy == 'y') {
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
yPARSE_out_complete     (char c_fancy, int a_count, int a_total)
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
   DEBUG_YPARSE  yLOG_value   ("c_fancy"   , c_fancy);
   if (c_fancy == 'y') {
      DEBUG_YPARSE  yLOG_note    ("fancy requested");
      /*---(spacer)----------------------*/
      ++x_exp;  fprintf (G_qout.qu_file, "\n");
      /*---(optional)--------------------*/
      if (a_count   >= 0)   { ++x_exp;  fprintf (G_qout.qu_file, "#ð included·´··å%dæ\n"    , a_count); }
      if (a_total   >= 0)   { ++x_exp;  fprintf (G_qout.qu_file, "#ÿ total····´··å%dæ\n"    , a_total); }
      /*---(fancy always)----------------*/
      ++x_exp;  fprintf (G_qout.qu_file, "## end-of-file.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando ;)\n");
      /*---(done)------------------------*/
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
yparse_out_ucomplete  (char c_fancy)
{
   return yPARSE_out_complete (c_fancy, -1, -1);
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
/*===----                    formatting verbs                          ----===*/
/*====================------------------------------------====================*/
static void      o___VERB____________________o (void) {;};

/*> char                                                                              <* 
 *> yPARSE_pushverb         (char a_verb [LEN_LABEL])                                 <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    int         n           =    0;                                                <* 
 *>    char        t           [LEN_RECD];                                            <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);                                     <* 
 *>    /+---(prepare)------------------------+/                                       <* 
 *>    rc = yparse_out_purge   ();                                                    <* 
 *>    DEBUG_YPARSE  yLOG_value   ("purge"     , rc);                                 <* 
 *>    --rce;  if (rc < 0)  {                                                         <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(defense)------------------------+/                                       <* 
 *>    rc = yparse_out__defense ('-');                                                <* 
 *>    DEBUG_YPARSE  yLOG_value   ("defense"   , rc);                                 <* 
 *>    --rce;  if (rc < 0)  {                                                         <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(defense)------------------------+/                                       <* 
 *>    DEBUG_YPARSE  yLOG_point   ("a_verb"    , a_verb);                             <* 
 *>    --rce;  if (a_verb == NULL || a_verb [0] == '\0') {                            <* 
 *>       G_qout.qu_good = 'n';                                                       <* 
 *>       DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);                             <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    DEBUG_YPARSE  yLOG_info    ("a_verb"    , a_verb);                             <* 
 *>    /+---(find it)------------------------+/                                       <* 
 *>    n = yparse_queue_enverb (&G_qout, a_verb);                                     <* 
 *>    DEBUG_YPARSE  yLOG_value   ("n"         , n);                                  <* 
 *>    if (n < 0) {                                                                   <* 
 *>       G_qout.qu_good = 'n';                                                       <* 
 *>       DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, n);                               <* 
 *>       return n;                                                                   <* 
 *>    }                                                                              <* 
 *>    sprintf (t, "%-12.12s"  , a_verb);                                             <* 
 *>    /+---(enqueue)------------------------+/                                       <* 
 *>    rc = yparse_queue_enqueue (&G_qout, t);                                        <* 
 *>    DEBUG_YPARSE  yLOG_value   ("enqueue"   , rc);                                 <* 
 *>    if (rc < 0) {                                                                  <* 
 *>       G_qout.qu_good = 'n';                                                       <* 
 *>       DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rc);                              <* 
 *>       return rc;                                                                  <* 
 *>    }                                                                              <* 
 *>    /+---(mark good)----------------------+/                                       <* 
 *>    G_qout.qu_good = 'y';                                                          <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);                                     <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/



/*====================------------------------------------====================*/
/*===----                   variadic driver                            ----===*/
/*====================------------------------------------====================*/
static void      o___DRIVER__________________o (void) {;};

char
yparse_out_variadic     (char a_speclist [LEN_TITLE], va_list a_vlist, char a_numrefs [LEN_TITLE], char *r_asked, char *r_avail, char *r_pass, char *r_skip, char *r_fail)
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
      x_spec = a_speclist [i];
      DEBUG_YPARSE  yLOG_char    ("x_spec"    , x_spec);
      x_ref  = x_numrefs [i];
      DEBUG_YPARSE  yLOG_char    ("x_ref"     , x_ref);
      /*---(get attributes)--------------*/
      x_cat = yparse_spec_cat  (x_spec);
      DEBUG_YPARSE  yLOG_char    ("x_cat"     , x_cat);
      /*---(handle integers)-------------*/
      if      (x_cat == 'n') {
         x_llong   = va_arg (a_vlist, llong);
         rc = yparse_out_integer (x_spec, x_llong, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("integer"   , rc);
      }
      /*---(handle floats)---------------*/
      else if (x_cat == 'f') {
         x_double   = va_arg (a_vlist, double);
         rc = yparse_out_float   (x_spec, x_double, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("float"     , rc);
      }
      /*---(handle strings)--------------*/
      else if (x_cat == 's') {
         x_string   = va_arg (a_vlist, char*);
         rc = yparse_out_string  (x_spec, x_string, x_ref, x_out);
         DEBUG_YPARSE  yLOG_value   ("string"    , rc);
      }
      /*---(handle illegal cat)----------*/
      else {
         DEBUG_YPARSE  yLOG_note    ("not a legal specification category");
         rc = -1;
      }
      /*---(enqueue)------------------------*/
      if (rc <  0) {
         yparse_spec__search  (x_spec, -1, -1, NULL, NULL, NULL, NULL, NULL, NULL, &x_size, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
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
   char        x_temp      =  '-';
   char        x_asked, x_avail, x_pass, x_skip, x_fail;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_beg (&G_qout, "printf", a_verb, a_speclist, x_speclist, &x_temp);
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
   rc = yparse_out_variadic (x_speclist, x_vlist, a_numrefs, &x_asked, &x_avail, &x_pass, &x_skip, &x_fail);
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
yPARSE_uprintf          (char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], ...)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                       <* 
    *> char        rce         =  -10;                                                <* 
    *> char        rc          =    0;                                                <* 
    *> va_list     x_vlist;                                                           <* 
    *> /+---(header)-------------------------+/                                       <* 
    *> DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);                                    <* 
    *> /+---(handler)------------------------+/                                       <* 
    *> rc = yparse_handler_temp  (a_verb, a_speclist);                                <* 
    *> DEBUG_YPARSE   yLOG_value   ("handler"   , rc);                                <* 
    *> --rce;  if (rc < 0)  {                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <* 
    *> /+---(verb)---------------------------+/                                       <* 
    *> rc = yparse_queue_enverb (&G_qout, a_verb);                                    <* 
    *> DEBUG_YPARSE   yLOG_value   ("verb"      , rc);                                <* 
    *> --rce;  if (rc < 0)  {                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <* 
    *> /+---(create variadic)----------------+/                                       <* 
    *> va_start (x_vlist, a_speclist);                                                <* 
    *> DEBUG_YPARSE   yLOG_note    ("va_start successful");                           <* 
    *> /+---(cycle fields)-------------------+/                                       <* 
    *> rc = yparse_out_variadic (a_speclist, x_vlist);                                <* 
    *> DEBUG_YPARSE   yLOG_value   ("variadic"  , rc);                                <* 
    *> --rce;  if (rc < 0)  {                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <* 
    *> /+---(destroy variadic)---------------+/                                       <* 
    *> va_end (x_vlist);                                                              <* 
    *> DEBUG_YPARSE   yLOG_note    ("va_end successful");                             <* 
    *> /+---(write)--------------------------+/                                       <* 
    *> rc = yparse_out_write (NULL, NULL);                                                <* 
    *> DEBUG_YPARSE   yLOG_value   ("write"     , rc);                                <* 
    *> --rce;  if (rc < 0)  {                                                         <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <* 
    *> /+---(complete)-----------------------+/                                       <* 
    *> DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);                                    <* 
    *> return 0;                                                                      <*/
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
    *> rc = yparse_out_write (NULL, NULL);                                                        <* 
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

/*> char                                                                                                          <* 
 *> yparse_out_variadic_OLD    (va_list a_vlist, int n)                                                           <* 
 *> {                                                                                                             <* 
 *>    /+> /+---(locals)-----------+-----+-----+-+/                                                         <*    <* 
 *>     *> char        rce         =  -10;                                                                  <*    <* 
 *>     *> char        rc          =    0;                                                                  <*    <* 
 *>     *> int         i           =    0;                                                                  <*    <* 
 *>     *> char        x_spec      =  '-';                                                                  <*    <* 
 *>     *> char        x_char      =    0;                                                                  <*    <* 
 *>     *> int         x_int       =    0;                                                                  <*    <* 
 *>     *> llong       x_long      =    0;                                                                  <*    <* 
 *>     *> float       x_float     =  0.0;                                                                  <*    <* 
 *>     *> double      x_double    =  0.0;                                                                  <*    <* 
 *>     *> uchar      *x_str       = NULL;                                                                  <*    <* 
 *>     *> int         c           =    0;                                                                  <*    <* 
 *>     *> double      x_val       =  0.0;                                                                  <*    <* 
 *>     *> int         x_end       = NULL;                                                                  <*    <* 
 *>     *> /+---(header)-------------------------+/                                                         <*    <* 
 *>     *> DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);                                                       <*    <* 
 *>     *> /+---(walk fields)--------------------+/                                                         <*    <* 
 *>     *> DEBUG_YPARSE  yLOG_value   ("n"         , n);                                                    <*    <* 
 *>     *> --rce;  for (i = 1; i < n; ++i) {                                                                <*    <* 
 *>     *>    x_spec =  G_qout.qu_spec [i - 1];                                                             <*    <* 
 *>     *>    DEBUG_YPARSE  yLOG_complex ("loop"      , "%2d %c", i, x_spec);                               <*    <* 
 *>     *>    switch (x_spec) {                                                                             <*    <* 
 *>     *>    case 'c' :                                                                                    <*    <* 
 *>     *>       x_char    = va_arg (a_vlist, int);                                                         <*    <* 
 *>     *>       rc = yPARSE_pushchar   (x_char);                                                           <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("char"      , "%d, %c, %3d, %c", i, x_spec, rc, x_char);      <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    case 's' : case 'i' : case ',' :                                                              <*    <* 
 *>     *>       x_int     = va_arg (a_vlist, int);                                                         <*    <* 
 *>     *>       rc = yPARSE_pushint    (x_int);                                                            <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("int"       , "%d, %c, %3d, %ld", i, x_spec, rc, x_int);      <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    case 'l' : case 'h' : case ';' :                                                              <*    <* 
 *>     *>       x_long    = va_arg (a_vlist, llong);                                                       <*    <* 
 *>     *>       rc = yPARSE_pushint    (x_long);                                                           <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("long"      , "%d, %c, %3d, %ld", i, x_spec, rc, x_long);     <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    case 'k' : case 'f' : case 'd' : case 'r' : case 't' : case 'e' :                             <*    <* 
 *>     *>       x_double  = va_arg (a_vlist, double);                                                      <*    <* 
 *>     *>       rc = yPARSE_pushfloat  (x_double);                                                         <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("double"    , "%d, %c, %3d, %lf", i, x_spec, rc, x_double);   <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    case 'C' : case 'S' : case 'T' : case 'U' : case 'L' :                                        <*    <* 
 *>     *>    case '3' : case '4' : case 'D' : case '5' : case '6' :                                        <*    <* 
 *>     *>    case '7' : case '8' : case 'H' : case 'F' : case 'O' :                                        <*    <* 
 *>     *>       x_str     = va_arg (a_vlist, char*);                                                       <*    <* 
 *>     *>       rc = yPARSE_pushstr    (x_str);                                                            <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("string"    , "%d, %c, %3d, %s", i, x_spec, rc, x_str);       <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    default  :                                                                                    <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_complex ("unknown"   , "%d, %c, ---, -", i, x_spec);                   <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                                           <*    <* 
 *>     *>       return rce;                                                                                <*    <* 
 *>     *>       break;                                                                                     <*    <* 
 *>     *>    }                                                                                             <*    <* 
 *>     *>    if (rc < 0)  {                                                                                <*    <* 
 *>     *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                                           <*    <* 
 *>     *>       return rce;                                                                                <*    <* 
 *>     *>    }                                                                                             <*    <* 
 *>     *>    ++c;                                                                                          <*    <* 
 *>     *> }                                                                                                <*    <* 
 *>     *> /+---(check for end)------------------+/                                                         <*    <* 
 *>     *> DEBUG_YPARSE   yLOG_value   ("c"         , c);                                                   <*    <* 
 *>     *> /+> x_end = va_arg (a_vlist, int);                                                 <*            <*    <* 
 *>     *>  *> DEBUG_YPARSE  yLOG_value   ("x_end"     , x_end);                              <*            <*    <* 
 *>     *>  *> if (x_end != NULL) {                                                           <*            <*    <* 
 *>     *>  *>    DEBUG_YPARSE   yLOG_note    ("trailing argument beyond expected count");    <*            <*    <* 
 *>     *>  *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <*            <*    <* 
*>     *>  *>    return rce;                                                                 <*            <*    <* 
*>     *>  *> }                                                                              <+/           <*    <* 
*>     *> /+---(complete)-----------------------+/                                                         <*    <* 
*>     *> DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);                                                       <*    <* 
*>     *> return c;                                                                                        <+/   <* 
*> }                                                                                                             <*/



/*====================------------------------------------====================*/
/*===----                       formatting strings                     ----===*/
/*====================------------------------------------====================*/
static void      o___STRING__________________o (void) {;};

/*> char                                                                                        <* 
 *> yparse__push_string     (char a_func [LEN_TITLE], char a_str [LEN_RECD])                    <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;                                                          <* 
 *>    char        rc          =    0;                                                          <* 
 *>    char        x_spec      =  '-';                                                          <* 
 *>    uchar       s           [LEN_RECD];                                                      <* 
 *>    uchar       t           [LEN_RECD];                                                      <* 
 *>    int         x_len       =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_YPARSE  yLOG_enter   (a_func);                                                     <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    rc = yparse_out__defense ('p');                                                          <* 
 *>    DEBUG_YPARSE  yLOG_value   ("defense"   , rc);                                           <* 
 *>    --rce;  if (rc < 0)  {                                                                   <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (a_func, rce);                                            <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    DEBUG_YPARSE  yLOG_point   ("a_str"     , a_str);                                        <* 
 *>    --rce;  if (a_str == NULL) {                                                             <* 
 *>       DEBUG_YPARSE  yLOG_exitr   (a_func, rce);                                             <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    DEBUG_YPARSE  yLOG_info    ("a_str"     , a_str);                                        <* 
 *>    /+---(prepare field)------------------+/                                                 <* 
 *>    x_len = strlen (a_str);                                                                  <* 
 *>    DEBUG_YPARSE  yLOG_value   ("x_len"     , x_len);                                        <* 
 *>    ystrlcpy  (s, a_str, LEN_RECD);                                                          <* 
 *>    ystrlmark (s, ySTR_HEATH, LEN_RECD);                                                     <* 
 *>    DEBUG_YPARSE  yLOG_info    ("s"         , s);                                            <* 
 *>    /+---(get the spec)-------------------+/                                                 <* 
 *>    /+> x_spec = yparse_spec__out_next ();                                             <+/   <* 
 *>    DEBUG_YPARSE   yLOG_char    ("x_spec"    , x_spec);                                      <* 
 *>    rc = yparse_spec_string (x_spec);                                                        <* 
 *>    DEBUG_YPARSE   yLOG_value   ("check"     , rc);                                          <* 
 *>    --rce;  if (rc < 0) {                                                                    <* 
 *>       G_qout.qu_good = 'n';                                                                 <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (a_func, rce);                                            <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(format)-------------------------+/                                                 <* 
 *>    --rce;  switch (x_spec) {                                                                <* 
 *>    case  'C' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("char");                                                 <* 
 *>       if (s [0] == 0)        ystrlcpy (t, "¬"   , 2);                                       <* 
 *>       else                   sprintf (t, "%c"  , s [0]);                                    <* 
 *>       break;                                                                                <* 
 *>    case  'S' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("short string");                                         <* 
 *>       sprintf (t, "%-5.5s"    , s);                                                         <* 
 *>       break;                                                                                <* 
 *>    case  'T' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("terse string");                                         <* 
 *>       sprintf (t, "%-10.10s"  , s);                                                         <* 
 *>       break;                                                                                <* 
 *>    case  'U' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("user string");                                          <* 
 *>       sprintf (t, "%-12.12s"  , s);                                                         <* 
 *>       break;                                                                                <* 
 *>    case  'L' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("label/address string");                                 <* 
 *>       sprintf (t, "%-20.20s"  , s);                                                         <* 
 *>       break;                                                                                <* 
 *>    case  '3' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("thirty string");                                        <* 
 *>       sprintf (t, "%-30.30s"  , s);                                                         <* 
 *>       break;                                                                                <* 
 *>    case  '4' :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("forty string");                                         <* 
*>       sprintf (t, "%-40.40s"  , s);                                                         <* 
*>       break;                                                                                <* 
*>    case  'D' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("description string");                                   <* 
*>       sprintf (t, "%-50.50s"  , s);                                                         <* 
*>       break;                                                                                <* 
*>    case  '6' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("sixty string");                                         <* 
*>       sprintf (t, "%-60.60s"  , s);                                                         <* 
*>       break;                                                                                <* 
*>    case  '7' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("seventy string");                                       <* 
*>       sprintf (t, "%-70.70s"  , s);                                                         <* 
*>       break;                                                                                <* 
*>    case  '8' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("eigthy string");                                        <* 
*>       sprintf (t, "%-80.80s"  , s);                                                         <* 
*>       break;                                                                                <* 
*>    case  'H' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("hundred string");                                       <* 
*>       sprintf (t, "%-100.100s", s);                                                         <* 
*>       break;                                                                                <* 
*>    case  'F' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("full string");                                          <* 
*>       sprintf (t, "%-200.200s", s);                                                         <* 
*>       break;                                                                                <* 
*>    case  'R' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("record string");                                        <* 
*>       sprintf (t, "%-2000.2000s", s);                                                       <* 
*>       break;                                                                                <* 
*>    case  'O' :                                                                              <* 
*>       DEBUG_YPARSE   yLOG_note    ("open string");                                          <* 
*>       sprintf (t, "%s"        , s);                                                         <* 
*>       break;                                                                                <* 
*>    default    :                                                                             <* 
*>       DEBUG_YPARSE   yLOG_note    ("unknown");                                              <* 
*>       G_qout.qu_good = 'n';                                                                 <* 
*>       DEBUG_YPARSE  yLOG_exitr   (a_func, rce);                                             <* 
*>       return rce;                                                                           <* 
*>       break;                                                                                <* 
*>    }                                                                                        <* 
*>    /+---(encode)-------------------------+/                                                 <* 
*>    rc = ystrlstore (t, x_len);                                                              <* 
*>    if (rc < 0) {                                                                            <* 
   *>       DEBUG_YPARSE  yLOG_exitr   (a_func, rc);                                              <* 
      *>       return rc;                                                                            <* 
      *>    }                                                                                        <* 
      *>    /+---(enqueue)------------------------+/                                                 <* 
      *>    rc = yparse_queue_enqueue (&G_qout, t);                                                  <* 
      *>    if (rc < 0) {                                                                            <* 
         *>       DEBUG_YPARSE  yLOG_exitr   (a_func, rc);                                              <* 
            *>       return rc;                                                                            <* 
            *>    }                                                                                        <* 
            *>    /+---(complete)-----------------------+/                                                 <* 
            *>    DEBUG_YPARSE  yLOG_exit    (a_func);                                                     <* 
            *>    return 0;                                                                                <* 
            *> }                                                                                           <*/

            /*> char yPARSE_pushstr     (char a_str [LEN_RECD]) { return yparse__push_string  (__FUNCTION__, a_str); }   <*/



            /*====================------------------------------------====================*/
            /*===----                       formatting numerics                    ----===*/
            /*====================------------------------------------====================*/
            static void      o___NUMERIC_________________o (void) {;};

/*> char                                                                                         <* 
 *> yparse__push_numeric    (char a_func [LEN_TITLE], double a_val)                              <* 
 *> {                                                                                            <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                  <* 
 *>    char        rce         =  -10;                                                           <* 
 *>    char        rc          =    0;                                                           <* 
 *>    char        x_spec      =  '-';                                                           <* 
 *>    char        t           [LEN_RECD];                                                       <* 
 *>    char        s           [LEN_RECD];                                                       <* 
 *>    llong       v           =    0;                                                           <* 
 *>    /+---(header)-------------------------+/                                                  <* 
 *>    DEBUG_YPARSE  yLOG_enter   (a_func);                                                      <* 
 *>    DEBUG_YPARSE  yLOG_double  ("a_val"     , a_val);                                         <* 
 *>    /+---(defense)------------------------+/                                                  <* 
 *>    rc = yparse_out__defense ('p');                                                           <* 
 *>    DEBUG_YPARSE  yLOG_value   ("defense"   , rc);                                            <* 
 *>    --rce;  if (rc < 0)  {                                                                    <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (a_func, rce);                                             <* 
 *>       return rce;                                                                            <* 
 *>    }                                                                                         <* 
 *>    DEBUG_YPARSE  yLOG_point   ("qu_file"    , G_qout.qu_file);                               <* 
 *>    DEBUG_YPARSE  yLOG_value   ("qu_iverb"   , G_qout.qu_iverb);                              <* 
 *>    DEBUG_YPARSE  yLOG_value   ("qu_count"   , G_qout.qu_count);                              <* 
 *>    --rce;  if (G_qout.qu_file == NULL || G_qout.qu_iverb < 0 || G_qout.qu_count < 1)  {      <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (a_func, rce);                                             <* 
 *>       return rce;                                                                            <* 
 *>    }                                                                                         <* 
 *>    /+---(prepare)------------------------+/                                                  <* 
 *>    /+> x_spec = yparse_spec__out_next ();                                             <+/    <* 
 *>    DEBUG_YPARSE   yLOG_char    ("x_spec"    , x_spec);                                       <* 
 *>    rc = yparse_spec_numeric (x_spec);                                                        <* 
 *>    DEBUG_YPARSE   yLOG_value   ("check"     , rc);                                           <* 
 *>    --rce;  if (rc < 0) {                                                                     <* 
 *>       G_qout.qu_good = 'n';                                                                  <* 
 *>       DEBUG_YPARSE   yLOG_exitr   (a_func, rce);                                             <* 
 *>       return rce;                                                                            <* 
 *>    }                                                                                         <* 
 *>    /+---(format)-------------------------+/                                                  <* 
 *>    --rce;  switch (x_spec) {                                                                 <* 
 *>    case  'c' :                                                                               <* 
 *>       DEBUG_YPARSE   yLOG_note    ("char");                                                  <* 
 *>       if      (a_val < 31)            ystrlcpy (t, "¬", LEN_RECD);                           <* 
 *>       else if (a_val > 255)           ystrlcpy (t, "¬", LEN_RECD);                           <* 
 *>       else                            sprintf (t, "%c"       , (uchar) a_val);               <* 
 *>       break;                                                                                 <* 
 *>    case  's'  :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("short");                                                 <* 
 *>       if      (a_val < -99)           ystrlcpy (t, "¬¬¬", LEN_RECD);                         <* 
 *>       else if (a_val > 999)           ystrlcpy (t, "¬¬¬", LEN_RECD);                         <* 
 *>       else                            sprintf (t, "%3d"      , (int) a_val);                 <* 
 *>       break;                                                                                 <* 
 *>    case  'i'  :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("integer");                                               <* 
 *>       if      (a_val < -99999)        ystrlcpy (t, "¬¬¬¬¬¬", LEN_RECD);                      <* 
 *>       else if (a_val > 999999)        ystrlcpy (t, "¬¬¬¬¬¬", LEN_RECD);                      <* 
 *>       else                            sprintf (t, "%6d"      , (int) a_val);                 <* 
 *>       break;                                                                                 <* 
 *>    case  'l'  :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("long");                                                  <* 
 *>       if      (a_val < -999999999LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
 *>       else if (a_val > 9999999999LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
 *>       else                            sprintf (t, "%10ld"    , (llong) a_val);               <* 
 *>       break;                                                                                 <* 
 *>    case  'h'  :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("huge");                                                  <* 
 *>       if      (a_val < -999999999999998LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);      <* 
 *>       else if (a_val > 9999999999999998LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);      <* 
 *>       else                                  sprintf (t, "%16ld"    , (llong) a_val);         <* 
 *>       break;                                                                                 <* 
 *>    case  ','  :                                                                              <* 
 *>       DEBUG_YPARSE   yLOG_note    ("comma");                                                 <* 
*>       if      (a_val < -9999999)      ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
*>       else if (a_val > 99999999)      ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
*>       else  {                                                                                <* 
   *>          yconv_4float (0, a_val, LEN_LABEL, 'I', '0', '?', s);                               <* 
      *>          sprintf (t, "%10.10s", s);                                                          <* 
      *>       }                                                                                      <* 
      *>       break;                                                                                 <* 
      *>    case  ';'  :                                                                              <* 
      *>       DEBUG_YPARSE   yLOG_note    ("hcomma");                                                <* 
      *>       if      (a_val < -99999999999998LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);    <* 
      *>       else if (a_val > 999999999999998LL)  ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);    <* 
      *>       else {                                                                                 <* 
         *>          yconv_4float (0, a_val, LEN_LABEL, 'I', '0', '?', s);                               <* 
            *>          sprintf (t, "%19.19s", s);                                                          <* 
            *>       }                                                                                      <* 
            *>       break;                                                                                 <* 
            *>    case  'k'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("ykine");                                                 <* 
            *>       if      (a_val < -999.9)        ystrlcpy (t, "¬¬¬¬¬¬", LEN_RECD);                      <* 
            *>       else if (a_val > 9999.9)        ystrlcpy (t, "¬¬¬¬¬¬", LEN_RECD);                      <* 
            *>       else                            sprintf (t, "%6.1lf"   , a_val);                       <* 
            *>       break;                                                                                 <* 
            *>    case  'f'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("float");                                                 <* 
            *>       if      (a_val < -9999.99)      ystrlcpy (t, "¬¬¬¬¬¬¬¬", LEN_RECD);                    <* 
            *>       else if (a_val > 99999.99)      ystrlcpy (t, "¬¬¬¬¬¬¬¬", LEN_RECD);                    <* 
            *>       else                            sprintf (t, "%8.2lf"   , a_val);                       <* 
            *>       break;                                                                                 <* 
            *>    case  'd'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("double");                                                <* 
            *>       if      (a_val < -99999.999)    ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
            *>       else if (a_val > 999999.999)    ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬", LEN_RECD);                  <* 
            *>       else                            sprintf (t, "%10.3lf"  , a_val);                       <* 
            *>       break;                                                                                 <* 
            *>    case  't'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("technical");                                             <* 
            *>       if      (a_val < -9999999999.999990)   ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);   <* 
            *>       else if (a_val > 99999999999.999990)   ystrlcpy (t, "¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬¬", LEN_RECD);   <* 
            *>       else                                   sprintf (t, "%18.6lf"  , a_val);                <* 
            *>       break;                                                                                 <* 
            *>    case  'e'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("small exponent");                                        <* 
            *>       sprintf (t, "%+2.3e"      , a_val);                                                    <* 
            *>       break;                                                                                 <* 
            *>    case  'm'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("medium exponent");                                       <* 
            *>       sprintf (t, "%+2.7e"      , a_val);                                                    <* 
            *>       break;                                                                                 <* 
            *>    case  'b'  :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("big exponent");                                          <* 
            *>       sprintf (t, "%+2.12e"    , a_val);                                                     <* 
            *>       break;                                                                                 <* 
            *>    default    :                                                                              <* 
            *>       DEBUG_YPARSE   yLOG_note    ("unknown");                                               <* 
            *>       G_qout.qu_good = 'n';                                                                  <* 
            *>       DEBUG_YPARSE  yLOG_exitr   (a_func, rce);                                              <* 
            *>       return rce;                                                                            <* 
            *>       break;                                                                                 <* 
            *>    }                                                                                         <* 
            *>    /+---(enqueue)------------------------+/                                                  <* 
            *>    rc = yparse_queue_enqueue (&G_qout, t);                                                   <* 
            *>    if (rc < 0) {                                                                             <* 
               *>       DEBUG_YPARSE  yLOG_exitr   (a_func, rc);                                               <* 
                  *>       return rc;                                                                             <* 
                  *>    }                                                                                         <* 
                  *>    /+---(complete)-----------------------+/                                                  <* 
                  *>    DEBUG_YPARSE  yLOG_exit    (a_func);                                                      <* 
                  *>    return 0;                                                                                 <* 
                  *> }                                                                                            <*/

                  /*> char yPARSE_pushchar    (uchar  a_val)  { return yparse__push_numeric (__FUNCTION__, (double) a_val); }   <*/
                  /*> char yPARSE_pushint     (llong  a_val)  { return yparse__push_numeric (__FUNCTION__, (double) a_val); }   <*/
                  /*> char yPARSE_pushfloat   (double a_val)  { return yparse__push_numeric (__FUNCTION__, a_val); }   <*/




                  /*====================------------------------------------====================*/
                  /*===----                     writing output                           ----===*/
                  /*====================------------------------------------====================*/
                  static void      o___OUTPUT__________________o (void) {;};

/*> char                                                                                        <* 
 *> yparse__popout           (char *a_item)                                                     <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;                                                          <* 
 *>    char        rc          =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_YPARSE yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(prepare)------------------------+/                                                 <* 
 *>    if (a_item != NULL)  ystrlcpy (a_item, "", LEN_LABEL);                                   <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    /+> rc = yparse_out__defense ('-');                                                <*    <* 
 *>     *> DEBUG_YPARSE yLOG_value   ("defense"   , rc);                                  <*    <* 
 *>     *> if (rc < 0)  {                                                                 <*    <* 
 *>     *>    DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rc);                               <*    <* 
 *>     *>    return rc;                                                                  <*    <* 
 *>     *> }                                                                              <+/   <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    DEBUG_YPARSE yLOG_point   ("a_item"    , a_item);                                        <* 
 *>    --rce;  if (a_item == NULL) {                                                            <* 
 *>       DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(dequeue)------------------------+/                                                 <* 
 *>    rc = yparse_queue_dequeue (&G_qout, a_item);                                             <* 
 *>    --rce;  if (rc < 0) {                                                                    <* 
 *>       DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rc);                                         <* 
 *>       return rc;                                                                            <* 
 *>    }                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_YPARSE yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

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
   /*---(defense)------------------------*/
   /*> rc = yparse_out__defense ('-');                                                <* 
    *> DEBUG_YPARSE  yLOG_value   ("defense"   , rc);                                 <* 
    *> --rce;  if (rc < 0)  {                                                         <* 
    *>    G_qout.qu_good = 'X';                                                       <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(defense)------------------------*/
   /*> DEBUG_YPARSE  yLOG_value   ("iverb"     , G_qout.qu_iverb);                    <*/
   /*> --rce;  if (G_qout.qu_iverb < 0)  {                                            <* 
    *>    G_qout.qu_good = 'X';                                                       <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(defense)------------------------*/
   /*> n = yparse_spec_len (&G_qout);                                                 <* 
    *> DEBUG_YPARSE  yLOG_value   ("cols"      , n);                                  <* 
    *> DEBUG_YPARSE  yLOG_value   ("count"     , G_qout.qu_count);                    <* 
    *> --rce;  if (G_qout.qu_count != n)  {                                           <* 
    *>    G_qout.qu_good = 'X';                                                       <* 
    *>    DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                            <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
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
   /*---(aggregate)----------------------*/
   rc = yparse_out_aggregate ();
   DEBUG_YPARSE  yLOG_value   ("aggregate" , rc);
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

