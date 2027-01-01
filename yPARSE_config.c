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
/*===----                       configuration                          ----===*/
/*====================------------------------------------====================*/
static void      o___CONFIG__________________o (void) {;}

char
yparse_config_clear     (void)
{
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   myPARSE.my_noisy   = '-';
   myPARSE.my_mode    = YPARSE_MANUAL;
   myPARSE.my_verber  = NULL;
   myPARSE.my_reusing = YPARSE_ONETIME;
   strcpy (myPARSE.my_dellist, "");
   myPARSE.my_deltype = '-';
   myPARSE.my_fill    = '-';
   myPARSE.my_ready   = '-';
   myPARSE.my_extras  = '-';
   strcpy (myPARSE.my_numrefs, "");
   myPARSE.my_fancy   = '-';
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yparse_config__delimit  (char c_delim, char c_fill)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(set delimiters)-----------------*/
   DEBUG_YPARSE  yLOG_char    ("c_delim"   , c_delim);
   --rce;  switch (c_delim) {
   case YPARSE_FUNCTION  :
      ystrlcpy (myPARSE.my_dellist, YPARSE_FUNCTIONS , LEN_LABEL);
      YPARSE_NOISY  yURG_msg ('-', "delimiters placed in FUNCTION mode (%c)", c_delim);
      break;
   case YPARSE_TRADITION :
      ystrlcpy (myPARSE.my_dellist, YPARSE_TRADITIONS, LEN_LABEL);
      YPARSE_NOISY  yURG_msg ('-', "delimiters placed in TRADITION mode (%c)", c_delim);
      break;
   case '-'              :  /* default */
      c_delim = YPARSE_FIELD;
   case YPARSE_FIELD     :
      ystrlcpy (myPARSE.my_dellist, YPARSE_FIELDS    , LEN_LABEL);
      YPARSE_NOISY  yURG_msg ('-', "delimiters placed in FIELD mode (%c)", c_delim);
      c_delim = YPARSE_FIELD;
      break;
   default              :
      yURG_err (YURG_FATAL, "delimiter mode (%c) not understood", c_delim);
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
      break;
   }
   myPARSE.my_deltype = c_delim;
   DEBUG_YPARSE  yLOG_info    ("dellist"   , myPARSE.my_dellist);
   /*---(set filler)---------------------*/
   DEBUG_YPARSE  yLOG_char    ("c_fill"    , c_fill);
   --rce;  switch (c_fill) {
   case YPARSE_NOFILL    :
      YPARSE_NOISY  yURG_msg ('-', "selected NOFILL mode (%c), empty fields left empty", c_fill);
      break;
   case YPARSE_FILL      :
      YPARSE_NOISY  yURG_msg ('-', "selected FILL mode (%c), empty fields are filled", c_fill);
      break;
   case YPARSE_PACK      :
      YPARSE_NOISY  yURG_msg ('-', "selected PACK mode (%c), all fields are packed", c_fill);
      break;
   default              :
      yURG_err (YURG_FATAL, "fill mode (%c) not understood", c_fill);
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
      break;
   }
   myPARSE.my_fill    = c_fill;
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_config__verber   (char c_mode, void *f_verber, char c_reusing)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(configure mode)-----------------*/
   DEBUG_YPARSE  yLOG_char    ("c_mode"    , c_mode);
   --rce;  switch (c_mode) {
   case YPARSE_MANUAL  :
      YPARSE_NOISY  yURG_msg ('-', "yparse placed in MANUAL (%c) mode", c_mode);
      break;
   case YPARSE_SIMPLE  :
      YPARSE_NOISY  yURG_msg ('-', "yparse placed in SIMPLE (%c) mode", c_mode);
      break;
   case YPARSE_AUTO    :
      YPARSE_NOISY  yURG_msg ('-', "yparse placed in AUTO (%c) mode", c_mode);
      break;
   default             :
      yURG_err (YURG_FATAL, "verb mode (%c) not understood", c_mode);
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
      break;
   }
   myPARSE.my_mode    = c_mode;
   /*---(configure verber)---------------*/
   DEBUG_YPARSE  yLOG_point   ("f_verber"  , f_verber);
   if (f_verber != NULL) {
      YPARSE_NOISY  yURG_msg ('-', "verber callback SET");
      myPARSE.my_verber  = f_verber;
   } else {
      YPARSE_NOISY  yURG_msg ('-', "verber callback NOT-IN_USE");
   }
   /*---(configure reuse)----------------*/
   DEBUG_YPARSE  yLOG_char    ("c_reusing" , c_reusing);
   --rce;  switch (c_reusing) {
   case YPARSE_ONETIME :
      YPARSE_NOISY  yURG_msg ('-', "reuse set to ONETIME (%c) mode", c_reusing);
      break;
   case YPARSE_REUSING :
      YPARSE_NOISY  yURG_msg ('-', "reuse set to REUSING (%c) mode", c_reusing);
      break;
   default             :
      yURG_err (YURG_FATAL, "reuse mode (%c) not understood", c_mode);
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
      break;
   }
   myPARSE.my_reusing = c_reusing;
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_config__numrefs  (char c_numrefs [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        l           =    0;
   int         i           =    0;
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
         YPARSE_NOISY  yURG_err     ('f', "illegal char (%c) at (%d) in c_numrefs å%sæ", c_numrefs [i], i, c_numrefs);
         yparse_queue_close  (&G_qin);
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      YPARSE_NOISY  yURG_msg     ('-', "will ALLOW specific suffix reference markers on numbers");
      ystrlcpy (myPARSE.my_numrefs, "á"      , LEN_HUND);
      ystrlcat (myPARSE.my_numrefs, c_numrefs, LEN_HUND);
   }
   DEBUG_YPARSE  yLOG_info    ("my_numrefs", myPARSE.my_numrefs);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_config_refcheck  (char a_numrefs [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   int         i           =    0;
   /*---(prepare)------------------------*/
   if (a_numrefs == NULL)  return 0;
   x_len = strlen (a_numrefs);
   /*---(walk string)--------------------*/
   --rce;  for (i = 0; i < x_len; ++i) {
      if (a_numrefs [i] == '\0')                               return rce;
      if (a_numrefs [i] == '-')                                continue;
      if (a_numrefs [i] == '·')                                continue;
      if (strchr (myPARSE.my_numrefs, a_numrefs [i]) == NULL)  return rce;
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
yparse_config           (char a_1st, char c_noisy, char c_mode, void *f_verber, char c_reusing, char c_delim, char c_fill, char c_numrefs [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(reset all)----------------------*/
   rc = yparse_config_clear ();
   DEBUG_YPARSE  yLOG_value   ("clear"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(check for noisy)----------------*/
   DEBUG_YPARSE  yLOG_char    ("c_noisy"   , c_noisy);
   if (c_noisy == 'y')  myPARSE.my_noisy = 'y';
   YPARSE_NOISY  yURG_msg ('>', "yPARSE main configuration");
   /*---(verber)-------------------------*/
   rc = yparse_config__verber  (c_mode, f_verber, c_reusing);
   DEBUG_YPARSE  yLOG_value   ("verber"    , rc);
   --rce;  if (rc < 0) {
      yparse_config_clear ();
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(reusing)------------------------*/
   rc = yparse_config__delimit (c_delim, c_fill);
   DEBUG_YPARSE  yLOG_value   ("delims"    , rc);
   --rce;  if (rc < 0) {
      yparse_config_clear ();
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(reusing)------------------------*/
   rc = yparse_config__numrefs (c_numrefs);
   DEBUG_YPARSE  yLOG_value   ("numrefs"   , rc);
   --rce;  if (rc < 0) {
      yparse_config_clear ();
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(initialize all areas)-----------*/
   --rce;  if (a_1st == 'y') {
      DEBUG_YPARSE  yLOG_note    ("first time run, intialize data structures");
      rc = yparse_init ();
      DEBUG_YPARSE  yLOG_value   ("init"      , rc);
      if (rc < 0) {
         yparse_config_clear ();
         DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
         return rce;
      }
   } else {
      DEBUG_YPARSE  yLOG_note    ("reconfig run, do not intialize data structures");
   }
   /*---(set ready)----------------------*/
   myPARSE.my_ready   = 'y';
   YPARSE_NOISY  yURG_msg ('-', "yparse configured successfully");
   DEBUG_YPARSE  yLOG_note    ("yPARSE library marked as ready");
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                    external simplifiers                      ----===*/
/*====================------------------------------------====================*/
static void      o___SIMPLIFIERS_____________o (void) {;}

/*> char yPARSE_delimiters  (char c_delim, char c_fill) { return yparse_config__delimit (c_delim, c_fill); }   <*/

/*> char yPARSE_verber      (char c_mode, void *f_verber, char c_reusing) { return yparse_config__verber (c_mode, f_verber, c_reusing); }   <*/

char yPARSE_config      (char c_noisy, char c_mode, void *f_verber, char c_reusing, char c_delim, char c_fill, char c_numrefs [LEN_HUND]) { return yparse_config ('y', c_noisy, c_mode, f_verber, c_reusing, c_delim, c_fill, c_numrefs); }

char yPARSE_reconfig    (char c_noisy, char c_mode, void *f_verber, char c_reusing, char c_delim, char c_fill, char c_numrefs [LEN_HUND]) { return yparse_config ('-', c_noisy, c_mode, f_verber, c_reusing, c_delim, c_fill, c_numrefs); }


