/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yPARSE.h"
#include    "yPARSE_priv.h"
/*········´ ´·····················´ ´·········································*/



/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/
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
/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/



#define     MAX_TYPES   50
typedef   struct cTYPES  tTYPES;
struct cTYPES {
   /*---(base)--------------*/
   char        sp_abbr;                     /* unique one char id             */
   char        sp_name     [LEN_TERSE];     /* short name                     */
   int         sp_cat;                      /* category -- string, numeric    */
   char        sp_desc     [LEN_LABEL];     /* description                    */
   /*---(usage)-------------*/
   char        sp_varg;                     /* use with vargs                 */
   char        sp_save;                     /* save-to type                   */
   char        sp_size;                     /* final text width               */
   char        sp_sigs;                     /* significant digits             */
   char        sp_decs;                     /* number of decimal digits       */
   char        sp_format   [LEN_LABEL];     /* actual format string           */
   /*---(ranges)------------*/
   char        sp_ranged;                   /* forced range check             */
   llong       sp_lmin;                     /* minimum allowed (int/long)     */
   llong       sp_lmax;                     /* maximum allowed (int/long)     */
   double      sp_dmin;                     /* minimum allowed (float/double) */
   double      sp_dmax;                     /* maximum allowed (float/double) */
   char        sp_mask     [LEN_TITLE];     /* masking for output when wrong  */
   /*---(done)--------------*/
};

/*
 *  c double can reliably, precicely represent 15 significant digits
 *  c long long can precisely hold 18 significant integer digits
 *  « i will fix digits in any format at 15sigs
 *
 *  123456789-123456789-123456789-
 *
 *  ˜123456789012345               
 *  ˜123,456,789.012'345               
 *  (123,456,789.012'345)                
 *  $(123,456,789.012'345)                
 *  123,456,789.012'345 -               
 *  ˜1.234'567'890'123'45Ë˜12
 *  ˜1.234'567'890'123'45Z
 *
 */

static const tTYPES  S_specs [MAX_TYPES] = {
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { '-' , "nothing"     , '-' , "spacer"          , '-' , '-' ,     1 ,     0 ,     0 , ""                , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { 'c' , "char"        , 'n' , "single char"     , 'c' , 'c' ,     1 ,     3 ,     0 , "%c"              , 'u' ,               31   ,              255   ,                0.0 ,                0.0 , "¬"                        },
   { 's' , "short"       , 'n' , "short integer"   , 'i' , 's' ,     4 ,     3 ,     0 , "%4d"             , 'i' ,             -999   ,              999   ,                0.0 ,                0.0 , "˜¬¬¬"                     },
   { 'i' , "integer"     , 'n' , "normal integer"  , 'i' , 'i' ,     8 ,     6 ,     0 , "%6d"             , 'i' ,          -999999   ,           999999   ,                0.0 ,                0.0 , "˜¬¬¬´¬¬¬"                 },
   { 'l' , "long"        , 'n' , "long integer"    , 'l' , 'l' ,    12 ,     9 ,     0 , "%10ld"           , 'L' ,       -999999999LL ,        999999999LL ,                0.0 ,                0.0 , "˜¬¬¬´¬¬¬´¬¬¬"             },
   { 'h' , "huge"        , 'n' , "llong integer"   , 'L' , 'L' ,    20 ,    15 ,     0 , "%16ld"           , 'L' , -999999999999999LL ,  999999999999998LL ,                0.0 ,                0.0 , "˜¬¬¬´¬¬¬´¬¬¬´¬¬¬´¬¬¬"     },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { ',' , "comma"       , 'n' , "comma"           , 'i' , 'i' ,    10 ,    10 ,     0 , ""                , 'i' ,         -9999999LL ,          9999999LL ,                0.0 ,                0.0 , "˜¬´¬¬¬´¬¬¬"               },
   { ';' , "hcomma"      , 'n' , "long comma"      , 'L' , 'L' ,    19 ,    19 ,     0 , ""                , 'L' ,  -99999999999998LL ,   99999999999998LL ,                0.0 ,                0.0 , "˜¬¬´¬¬¬´¬¬¬´¬¬¬´¬¬¬"      },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { 'u' , "micro"       , 'f' , "micro float"     , 'f' , 'f' ,     6 ,     4 ,     3 , "%6.3f"           , 'f' ,                0   ,                0   ,             -9.999 ,              9.999 , "˜¬´¬¬¬"                   },
   { 'n' , "nano"        , 'f' , "nano float"      , 'f' , 'f' ,    10 ,     7 ,     6 , "%9.6f"           , 'f' ,                0   ,                0   ,          -9.999999 ,           9.999999 , "˜¬´¬¬¬á¬¬¬"               },
   { 'k' , "ykine"       , 'f' , "short float"     , 'f' , 'f' ,     6 ,     4 ,     1 , "%6.1f"           , 'f' ,                0   ,                0   ,             -999.9 ,              999.9 , "˜¬¬¬´¬"                   },
   { 'f' , "float"       , 'f' , "normal float"    , 'f' , 'f' ,     9 ,     6 ,     2 , "%8.2f"           , 'f' ,                0   ,                0   ,           -9999.99 ,            9999.99 , "˜¬á¬¬¬´¬¬"                },
   { 'd' , "double"      , 'f' , "double float"    , 'D' , 'D' ,    12 ,     9 ,     3 , "%11.3lf"         , 'f' ,                0   ,                0   ,        -999999.999 ,         999999.999 , "˜¬¬¬á¬¬¬´¬¬¬"             },
   { 't' , "technical"   , 'f' , "technical"       , 'D' , 'D' ,    21 ,    15 ,     6 , ""                , 'D' ,                0   ,                0   ,  -999999999.999999 ,   999999999.999999 , "¬¬¬á¬¬¬á¬¬¬´¬¬¬á¬¬¬²˜"    },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { 'e' , "sml-exp"     , 'f' , "small exponent"  , 'D' , 'D' ,    10 ,     4 ,     3 , "%2.3e"           , '-' ,                0   ,                0   ,                0.0 ,                0.0 , "˜¬´¬¬¬Ë˜¬¬"               },
   { 'm' , "med-exp"     , 'f' , "normal exponent" , 'D' , 'D' ,    14 ,     7 ,     6 , "%2.6e"           , '-' ,                0   ,                0   ,                0.0 ,                0.0 , "˜¬´¬¬¬á¬¬¬Ë˜¬¬"           },
   { 'b' , "big-exp"     , 'f' , "large exponent"  , 'D' , 'D' ,    22 ,    13 ,    12 , "%2.12e"          , '-' ,                0   ,                0   ,                0.0 ,                0.0 , "˜¬´¬¬¬á¬¬¬á¬¬¬á¬¬¬Ë˜¬¬"   },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   { 'C' , "one-char"    , 's' , "1 char string"   , 's' , '*' ,     1 ,     0 ,     0 , "%-1.1s"          , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'S' , "short"       , 's' , "short string"    , 's' , '*' ,     5 ,     0 ,     0 , "%-5.5s"          , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'T' , "terse"       , 's' , "terse string"    , 's' , '*' ,    10 ,     0 ,     0 , "%-10.10s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'U' , "user"        , 's' , "user string"     , 's' , '*' ,    12 ,     0 ,     0 , "%-12.12s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'L' , "label"       , 's' , "label string"    , 's' , '*' ,    20 ,     0 ,     0 , "%-20.20s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { '3' , "thirty"      , 's' , "thirty string"   , 's' , '*' ,    30 ,     0 ,     0 , "%-30.30s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { '4' , "forty"       , 's' , "forty string"    , 's' , '*' ,    40 ,     0 ,     0 , "%-40.40s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'D' , "desc"        , 's' , "desc string"     , 's' , '*' ,    50 ,     0 ,     0 , "%-50.50s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { '6' , "sixty"       , 's' , "sixty string"    , 's' , '*' ,    60 ,     0 ,     0 , "%-60.60s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { '7' , "seventy"     , 's' , "seventy string"  , 's' , '*' ,    70 ,     0 ,     0 , "%-70.70s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { '8' , "eighty"      , 's' , "eighty string"   , 's' , '*' ,    80 ,     0 ,     0 , "%-80.80s"        , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'H' , "hundred"     , 's' , "hundred string"  , 's' , '*' ,   100 ,     0 ,     0 , "%-100.100s"      , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'F' , "full"        , 's' , "two-hundred"     , 's' , '*' ,   200 ,     0 ,     0 , "%-200.200s"      , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'R' , "recd"        , 's' , "two-thousand"    , 's' , '*' ,  2000 ,     0 ,     0 , "%-2000.2000s"    , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   { 'O' , "open"        , 's' , "open string"     , 's' , '*' ,  2000 ,     0 ,     0 , "%s"              , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
   {  0  , "end-of-types", '-' , ""                , '-' , '-' ,     0 ,     0 ,     0 , ""                , '-' ,                0   ,                0   ,                0.0 ,                0.0 , ""                         },
   /*-A-   ---name-------  -C-   ---description----  -V-   -S-  -size-  -sigs-  -decs-   ---format--------   -R-   ---------min-int---  ---------max-int---  -------min-float---  -------max-float---  ---mask------------------- */
};
static char  S_valid       [LEN_DESC]   = "";
static char  S_strings     [LEN_LABEL]  = "";
static char  S_integers    [LEN_LABEL]  = "";
static char  S_floats      [LEN_LABEL]  = "";
static int   S_nspec       =    0;
static int   S_cspec       =    0;



/*====================------------------------------------====================*/
/*===----                        program level                         ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;};

char
yparse_spec_init        (char d_result [LEN_FULL])
{
   /*---(locals)-----------+-----+-----+-*/
   int         i           =    0;
   char        t           [LEN_LABEL];
   char        x_cnt       [LEN_SHORT] = "";
   char        x_all       [LEN_HUND]  = "";
   char        x_str       [LEN_DESC]  = "";
   char        x_int       [LEN_DESC]  = "";
   char        x_flt       [LEN_DESC]  = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (d_result  != NULL)  strcpy (d_result, "··-  all ´·········´·········´·········´·········´·········  str ´·········´·········  int ´·········´·········  flt ´·········´·········  Ï");
   /*---(prepare)------------------------*/
   S_nspec = 0;
   ystrlcpy (S_valid   , "", LEN_DESC);
   ystrlcpy (S_strings , "", LEN_LABEL);
   ystrlcpy (S_integers, "", LEN_LABEL);
   ystrlcpy (S_floats  , "", LEN_LABEL);
   /*---(walk)---------------------------*/
   for (i = 0; i < MAX_TYPES; ++i) {
      DEBUG_YPARSE  yLOG_sint    (i);
      DEBUG_YPARSE  yLOG_snote   (S_specs [i].sp_name);
      if (S_specs [i].sp_abbr ==  0 )  break;
      sprintf (t, "%c", S_specs [i].sp_abbr);
      ystrlcat (S_valid, t, LEN_DESC);
      if (S_specs [i].sp_cat  == 'n')   ystrlcat (S_integers, t, LEN_LABEL);
      if (S_specs [i].sp_cat  == 'f')   ystrlcat (S_floats  , t, LEN_LABEL);
      if (S_specs [i].sp_cat  == 's')   ystrlcat (S_strings , t, LEN_LABEL);
      ++S_nspec;
   }
   DEBUG_YPARSE  yLOG_snote   (S_integers);
   DEBUG_YPARSE  yLOG_snote   (S_floats);
   DEBUG_YPARSE  yLOG_snote   (S_strings);
   DEBUG_YPARSE  yLOG_sint    (S_nspec);
   /*---(save-back)----------------------*/
   if (d_result  != NULL) {
      yconv_padn (S_nspec   ,  3, '>', '.','*', x_cnt);
      yconv_pad  (S_valid   , 50, '‡', '.','*', x_all);
      yconv_pad  (S_strings , 20, '‡', '.','*', x_str);
      yconv_pad  (S_integers, 20, '‡', '.','*', x_int);
      yconv_pad  (S_floats  , 20, '‡', '.','*', x_flt);
      sprintf (d_result, "%-3.3s  all %-50.50s  str %-20.20s  int %-20.20s  flt %-20.20s  Ï", x_cnt, x_all, x_str, x_int, x_flt);
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   return 0;
}

char yparse_spec_wrap  (void)  { return 0; }



/*====================------------------------------------====================*/
/*===----                    verifying spec types                      ----===*/
/*====================------------------------------------====================*/
static void      o___TYPING__________________o (void) {;};

char
yparse_spec_string      (char a_spec)
{
   char        rce         =  -10;
   --rce;  if (a_spec == 0)  return rce;
   --rce;  if (strchr (S_strings, a_spec) == NULL)  return rce;
   return RC_POSITIVE;
}

char
yparse_spec_integer     (char a_spec)
{
   char        rce         =  -10;
   --rce;  if (a_spec == 0)  return rce;
   --rce;  if (strchr (S_integers, a_spec) == NULL) return rce;
   return RC_POSITIVE;
}

char
yparse_spec_float       (char a_spec)
{
   char        rce         =  -10;
   --rce;  if (a_spec == 0)  return rce;
   --rce;  if (strchr (S_floats  , a_spec) == NULL) return rce;
   return RC_POSITIVE;
}

char
yparse_spec_numeric     (char a_spec)
{
   char        rce         =  -10;
   --rce;  if (a_spec == 0)  return rce;
   if (strchr (S_integers, a_spec) != NULL)  return RC_POSITIVE;
   if (strchr (S_floats  , a_spec) != NULL)  return RC_POSITIVE;
   return --rce;
}



/*====================------------------------------------====================*/
/*===----                     searching specs                          ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;};

char
yparse_spec__search     (char a_spec, char a_dir, char a_index, char *r_spec, char r_name [LEN_TERSE], char *r_cat, char r_desc [LEN_LABEL], char *r_varg, char *r_save, char *r_size, char *r_sigs, char *r_decs, char r_format [LEN_LABEL], char *r_ranged, llong *r_lmin, llong *r_lmax, double *r_dmin, double *r_dmax, char r_mask [LEN_TITLE], char d_entry [LEN_FULL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   char        n           =    0;
   char        x_found     =  '-';
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_spec   != NULL)  *r_spec   =  '-';
   if (r_name   != NULL)  strcpy (r_name   , "");
   if (r_cat    != NULL)  *r_cat    =  '-';
   if (r_desc   != NULL)  strcpy (r_desc   , "");
   if (r_varg   != NULL)  *r_varg   =  '-';
   if (r_save   != NULL)  *r_save   =  '-';
   if (r_size   != NULL)  *r_size   =    0;
   if (r_sigs   != NULL)  *r_sigs   =    0;
   if (r_decs   != NULL)  *r_decs   =    0;
   if (r_format != NULL)  strcpy (r_format , "");
   if (r_ranged != NULL)  *r_ranged =  '-';
   if (r_lmin   != NULL)  *r_lmin   =    0;
   if (r_lmax   != NULL)  *r_lmax   =    0;
   if (r_dmin   != NULL)  *r_dmin   =  0.0;
   if (r_dmax   != NULL)  *r_dmax   =  00;
   if (r_mask   != NULL)  strcpy (r_mask   , "");
   if (d_entry  != NULL)  ystrlcpy (d_entry, yparse_spec_empty (), LEN_FULL);
   /*---(quick-out)----------------------*/
   DEBUG_YPARSE  yLOG_value   ("S_nspec"   , S_nspec);
   --rce;  if (S_nspec == 0) {
      if (d_entry  != NULL)  strcpy (d_entry, "(empty)");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   DEBUG_YPARSE yLOG_char    ("a_spec"    , a_spec);
   DEBUG_YPARSE yLOG_char    ("a_dir"     , a_dir);
   DEBUG_YPARSE yLOG_value   ("a_index"   , a_index);
   /*---(handlen verb)-------------------*/
   --rce;  if (a_spec >= 32) {
      DEBUG_YPARSE yLOG_note    ("requested abbr search");
      for (i = 0; i < S_nspec; ++i) {
         if (S_specs [i].sp_abbr != a_spec)      continue;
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
      n = S_cspec;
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
         n = S_nspec - 1;
         break;
      default         :
         if (d_entry  != NULL)  strcpy (d_entry, "(dir)");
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
      if (d_entry  != NULL)  strcpy (d_entry, "(search)");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(handle endpoints)---------------*/
   DEBUG_YPARSE yLOG_value   ("n"         , n);
   --rce;  if (n <  0) {
      if (d_entry != NULL)  strcpy (d_entry, "(underflow)");
      S_cspec = 0;
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (n >= S_nspec) {
      if (d_entry != NULL)  strcpy (d_entry, "(overflow)");
      S_cspec = S_nspec - 1;
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(find)---------------------------*/
   if (a_spec <= 0) {
      for (i = 0; i < S_nspec; ++i) {
         DEBUG_YPARSE yLOG_complex ("loop"      , "%2d#, %2dn, %c, %s", i, n, S_specs [i].sp_abbr, S_specs [i].sp_name);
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
   DEBUG_YPARSE  yLOG_info    ("sp_name"    , S_specs [n].sp_name);
   /*---(save-back)----------------------*/
   S_cspec = n;
   if (r_spec   != NULL)  *r_spec   =  S_specs [n].sp_abbr;
   if (r_name   != NULL)  ystrlcpy (r_name   , S_specs [n].sp_name  , LEN_TERSE);
   if (r_cat    != NULL)  *r_cat    =  S_specs [n].sp_cat;
   if (r_desc   != NULL)  ystrlcpy (r_desc   , S_specs [n].sp_desc  , LEN_LABEL);
   if (r_varg   != NULL)  *r_varg   =  S_specs [n].sp_varg;
   if (r_save   != NULL)  *r_save   =  S_specs [n].sp_save;
   if (r_size   != NULL)  *r_size   =  S_specs [n].sp_size;
   if (r_sigs   != NULL)  *r_sigs   =  S_specs [n].sp_sigs;
   if (r_decs   != NULL)  *r_decs   =  S_specs [n].sp_decs;
   if (r_format != NULL)  ystrlcpy (r_format , S_specs [n].sp_format, LEN_LABEL);
   if (r_ranged != NULL)  *r_ranged =  S_specs [n].sp_ranged;
   if (r_lmin   != NULL)  *r_lmin   =  S_specs [n].sp_lmin;
   if (r_lmax   != NULL)  *r_lmax   =  S_specs [n].sp_lmax;
   if (r_dmin   != NULL)  *r_dmin   =  S_specs [n].sp_dmin;
   if (r_dmax   != NULL)  *r_dmax   =  S_specs [n].sp_dmax;
   if (r_mask   != NULL)  ystrlcpy (r_mask   , S_specs [n].sp_mask  , LEN_TITLE);
   if (d_entry  != NULL)  ystrlcpy (d_entry, yparse_spec_entry (n), LEN_FULL);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return n;
}

char
yparse_spec_by_abbr     (char a_spec, char r_name [LEN_TERSE], char *r_cat, char *r_save, char *r_size, char r_format [LEN_LABEL], char *r_ranged, char r_mask [LEN_LABEL], llong *r_lmin, llong *r_lmax, double *r_dmin, double *r_dmax)
{
   return yparse_spec__search (a_spec, NULL, NULL, NULL, r_name, r_cat, NULL, NULL, r_save, r_size, NULL, NULL, r_format, r_ranged, r_lmin, r_lmax, r_dmin, r_dmax, r_mask, NULL);
}

char*
yparse_spec_abbr_unit   (char a_spec)
{
   yparse_spec__search (a_spec, -1   , -1     , NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, yparse_print);
   return yparse_print;
}

char*
yparse_spec_cursor_unit (char a_dir)
{
   yparse_spec__search (-1    , a_dir, -1     , NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, yparse_print);
   return yparse_print;
}

int
yparse_spec_size         (char a_spec)
{
   int  l = 0;
   yparse_spec__search (a_spec, -1   , -1     , NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &l  , NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL        );
   return l;
}

char
yparse_spec_len         (tQUEUE *a_queue)
{
   int         i           =    0;
   int         n           =    1;   /* start with one for verb  */
   int         l           =    0;
   if (a_queue        == NULL)  return -1;
   if (a_queue->q_iverb <  0   )  return -2;
   /*> DEBUG_YPARSE   yLOG_info    ("spec"      , G_verbs [a_queue->q_iverb].v_specs);    <*/
   l = strlen (G_verbs [a_queue->q_iverb].v_specs);
   return l + 1;

   for (i = 0; i < MAX_COLS; ++i) {
      if (G_verbs [a_queue->q_iverb].v_specs [i] == '\0')   break;
      /*> if (G_verbs [a_queue->q_iverb].v_specs [i] == '-')    break;                    <*/
      ++n;
   }
   return n;
}

/*> char                                                                                                                      <* 
 *> yparse_spec__by_cursor     (char a_spec, char a_dir, int *r_size, char *r_format [LEN_LABEL], char d_entry [LEN_RECD]);   <* 
 *> {                                                                                                                         <* 
 *>    int         i           =    0;                                                                                        <* 
 *>    DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);                                                                             <* 
 *>    DEBUG_YPARSE  yLOG_schar   (a_spec);                                                                                   <* 
 *>    for (i = 0; i < S_nspec; ++i) {                                                                                        <* 
 *>       DEBUG_YPARSE  yLOG_schar   (S_specs [i].sp_abbr);                                                                    <* 
 *>       if (S_specs [i].sp_abbr != a_spec)  continue;                                                                        <* 
 *>       DEBUG_YPARSE  yLOG_snote   ("FOUND");                                                                               <* 
 *>       DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);                                                                          <* 
 *>       return S_specs [i].sp_size;                                                                                          <* 
 *>    }                                                                                                                      <* 
 *>    DEBUG_YPARSE  yLOG_snote   ("nada");                                                                                   <* 
 *>    DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);                                                                             <* 
 *>    return 0;                                                                                                              <* 
 *> }                                                                                                                         <*/

/*> int                                                                               <* 
 *> yparse_spec_size           (char a_spec)                                          <* 
 *> {                                                                                 <* 
 *>    int         i           =    0;                                                <* 
 *>    DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);                                     <* 
 *>    DEBUG_YPARSE  yLOG_schar   (a_spec);                                           <* 
 *>    for (i = 0; i < S_nspec; ++i) {                                                <* 
 *>       DEBUG_YPARSE  yLOG_schar   (S_specs [i].sp_abbr);                            <* 
 *>       if (S_specs [i].sp_abbr != a_spec)  continue;                                <* 
 *>       DEBUG_YPARSE  yLOG_snote   ("FOUND");                                       <* 
 *>       DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);                                  <* 
 *>       return S_specs [i].sp_size;                                                  <* 
 *>    }                                                                              <* 
 *>    DEBUG_YPARSE  yLOG_snote   ("nada");                                           <* 
 *>    DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);                                     <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/



/*====================------------------------------------====================*/
/*===----                      input handling                          ----===*/
/*====================------------------------------------====================*/
static void      o___INPUT___________________o (void) {;};

char
yparse_spec__in_next    (void)
{
   if (s_qin.q_iverb <  0       )  return -2;
   if (s_qin.q_first <  0       )  return -3;
   if (s_qin.q_first >= MAX_COLS)  return -4;
   return G_verbs [s_qin.q_iverb].v_specs [s_qin.q_first - 1];
}

char
yparse_spec__in_int     (char a_spec, char *a_field, llong *r_out)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_name      [LEN_LABEL] = "";
   char        x_cat       =  '-';
   char        x_save      =  '-';
   char        x_size      =    0;
   char        x_ranged    =  '-';
   llong       x_min       =    0;
   llong       x_max       =    0;
   char        t           [LEN_RECD];
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_out   != NULL)  *r_out = 0;
   /*---(defense)-----------------------*/
   DEBUG_YPARSE yLOG_point   ("r_out"     , r_out);
   --rce;  if (r_out  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(gather data)--------------------*/
   DEBUG_YPARSE   yLOG_char    ("a_spec"    , a_spec);
   rc = yparse_spec__search  (a_spec, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, &x_size, NULL, NULL, NULL, &x_ranged, &x_min, &x_max, NULL, NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("search"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_char    ("x_cat"     , x_cat);
   --rce;  if (x_cat != 'n') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);
   --rce;  if (x_save == 0 || strchr ("csilL", x_save) == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
}

char
yparse_spec_input       (tQUEUE *a_queue, va_list a_vlist, char a_speclist [LEN_LABEL])
{
   /*> /+---(locals)-----------+-----+-----+-+/                                                                                                                                         <* 
    *> char        rce         =  -10;                                                                                                                                                  <* 
    *> char        rc          =    0;                                                                                                                                                  <* 
    *> char        x_nspec     =    0;                                                                                                                                                  <* 
    *> int         i           =    0;                                                                                                                                                  <* 
    *> /+---(header)-------------------------+/                                                                                                                                         <* 
    *> DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);                                                                                                                                       <* 
    *> /+---(defense)-----------------------+/                                                                                                                                          <* 
    *> DEBUG_YPARSE yLOG_point   ("a_queue"   , a_queue);                                                                                                                               <* 
    *> --rce;  if (a_queue     == NULL) {                                                                                                                                               <* 
    *>    DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                <* 
    *>    return rce;                                                                                                                                                                   <* 
    *> }                                                                                                                                                                                <* 
    *> DEBUG_YPARSE yLOG_point   ("a_vlist"   , a_vlist);                                                                                                                               <* 
    *> --rce;  if (a_vlist     == NULL) {                                                                                                                                               <* 
    *>    DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                <* 
    *>    return rce;                                                                                                                                                                   <* 
    *> }                                                                                                                                                                                <* 
    *> DEBUG_YPARSE yLOG_point   ("a_speclist", a_speclist);                                                                                                                            <* 
    *> --rce;  if (a_speclist  == NULL) {                                                                                                                                               <* 
    *>    DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                <* 
    *>    return rce;                                                                                                                                                                   <* 
    *> }                                                                                                                                                                                <* 
    *> DEBUG_YPARSE yLOG_info    ("a_speclist", a_speclist);                                                                                                                            <* 
    *> x_nspec = strlen (a_speclist) + 1;                                                                                                                                               <* 
    *> DEBUG_YPARSE yLOG_value   ("x_nspec"   , x_nspec);                                                                                                                               <* 
    *> /+---(walk fields)--------------------+/                                                                                                                                         <* 
    *> --rce;  for (i = 1; i < x_nspec; ++i) {                                                                                                                                          <* 
    *>    /+---(spec)------------------------+/                                                                                                                                         <* 
    *>    x_nspec = a_speclist [i - 1];                                                                                                                                                 <* 
    *>    DEBUG_YPARSE  yLOG_complex ("loop"      , "%2d %c", i, x_nspec);                                                                                                              <* 
    *>    /+---(gather)----------------------+/                                                                                                                                         <* 
    *>    rc = yparse_spec__search  ("yparse_spec_out", x_nspe, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);   <* 
    *>    DEBUG_YPARSE   yLOG_value   ("search"    , rc);                                                                                                                               <* 
    *>    --rce;  if (rc < 0) {                                                                                                                                                         <* 
    *>       DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                           <* 
    *>       return rce;                                                                                                                                                                <* 
    *>    }                                                                                                                                                                             <* 
    *>    DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);                                                                                                                           <* 
    *>    rc = ystrl2comma (a_val, t, 0, 'c', '-', LEN_TITLE);                                                                                                                          <* 
    *>    /+---(retrieve)--------------------+/                                                                                                                                         <* 
    *>    DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);                                                                                                                           <* 
    *>    --rce;  switch (x_save) {                                                                                                                                                     <* 
    *>    case 'c' : x_char    = (char *)   va_arg (a_vlist, int*);     break;                                                                                                          <* 
    *>    case 's' : x_short   = (short *)  va_arg (a_vlist, int*);     break;                                                                                                          <* 
    *>    case 'i' : x_int     = (int *)    va_arg (a_vlist, int*);     break;                                                                                                          <* 
    *>    case 'l' : x_long    = (long *)   va_arg (a_vlist, long*);    break;                                                                                                          <* 
    *>    case 'L' : x_llong   = (llong *)  va_arg (a_vlist, llong*);   break;                                                                                                          <* 
    *>    case 'f' : x_float   = (float *)  va_arg (a_vlist, float*);   break;                                                                                                          <* 
    *>    case 'D' : x_double  = (double *) va_arg (a_vlist, double*);  break;                                                                                                          <* 
    *>    case '*' : x_str     = (char *)   va_arg (a_vlist, int*);     break;                                                                                                          <* 
    *>    default  :                                                                                                                                                                    <* 
    *>               DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                   <* 
    *>               return rce;                                                                                                                                                        <* 
    *>               break;                                                                                                                                                             <* 
    *>    }                                                                                                                                                                             <* 
    *> }                                                                                                                                                                                <*/
}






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
 *> DEBUG_YPARSE  yLOG_value   ("first"     , s_qin.q_first);                                                                                 <* 
 *> /+---(check position)-----------------+/                                                                                                  <* 
 *> if (s_qin.q_first == 0)   yPARSE_toss ();                                                                                                 <* 
 *> /+---(walk fields)--------------------+/                                                                                                  <* 
 *> --rce;  for (i = 1; i < n; ++i) {                                                                                                         <* 
 *>    x_type = yparse_spec__in_next  ();                                                                                                     <* 
 *>    yparse_peek_in (i, &t);                                                                                                                <* 
 *>    DEBUG_YPARSE   yLOG_complex ("FIELD"     , "%2d, %c, %2d, %s", i, x_type, s_qin.q_first, t);                                           <* 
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
 *>       else  ystrl2comma (x_work, &x_val, LEN_LABEL);                                                                                      <* 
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
            *>       else  ystrl2comma (x_work, &x_val, LEN_LABEL);                                                                                      <* 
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
                                                   *> return c;                                                                                                                                 <* 
                                                   *> }                                                                                                                                         <*/



                                                   /*====================------------------------------------====================*/
                                                   /*===----                     output handling                          ----===*/
                                                   /*====================------------------------------------====================*/
                                                   static void      o___OUTPUT__________________o (void) {;};

char
yparse_spec__out_next    (void)
{
   char        x_spec      =  '-';
   if (s_qout.q_iverb <  0       )  return -2;
   if (s_qout.q_count <  0       )  return -3;
   if (s_qout.q_count >= MAX_COLS)  return -4;
   x_spec = G_verbs [s_qout.q_iverb].v_specs [s_qout.q_count - 1];
}

char
yparse_spec__out_int    (char a_spec, llong a_val, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_name      [LEN_LABEL] = "";
   char        x_cat       =  '-';
   char        x_save      =  '-';
   char        x_size      =    0;
   char        x_format    [LEN_LABEL] = "";
   char        x_ranged    =  '-';
   llong       x_min       =    0;
   llong       x_max       =    0;
   char        x_mask      [LEN_TITLE] = "";
   char        t           [LEN_RECD];
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_out   != NULL)  strcpy (r_out, "");
   /*---(defense)-----------------------*/
   DEBUG_YPARSE yLOG_point   ("r_out"     , r_out);
   --rce;  if (r_out  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(gather data)--------------------*/
   DEBUG_YPARSE   yLOG_char    ("a_spec"    , a_spec);
   rc = yparse_spec__search  (a_spec, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, &x_size, NULL, NULL, x_format, &x_ranged, &x_min, &x_max, NULL, NULL, x_mask, NULL);
   DEBUG_YPARSE   yLOG_value   ("search"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);
   DEBUG_YPARSE   yLOG_info    ("x_mask"    , x_mask);
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_char    ("x_cat"     , x_cat);
   --rce;  if (x_cat != 'n') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);
   --rce;  if (x_save == 0 || strchr ("csilL", x_save) == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(range checking)-----------------*/
   DEBUG_YPARSE   yLOG_char    ("x_ranged"  , x_ranged);
   if (x_ranged != '-') {
      DEBUG_YPARSE   yLOG_value   ("a_val"     , a_val);
      DEBUG_YPARSE   yLOG_value   ("x_min"     , x_min);
      if (a_val < x_min) {
         ystrlcpy (r_out, x_mask, LEN_RECD);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
      DEBUG_YPARSE   yLOG_value   ("x_max"     , x_max);
      if (a_val > x_max) {
         ystrlcpy (r_out, x_mask, LEN_RECD);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
   }
   /*---(handle char first)--------------*/
   if (strchr ("cs", a_spec) != NULL) {
      DEBUG_YPARSE yLOG_note    ("handle non-comma char and short formats");
      DEBUG_YPARSE yLOG_info    ("x_format"  , x_format);
      switch (x_save) {
      case  'c' : sprintf (r_out, x_format, (uchar) a_val);        break;
      case  's' : sprintf (r_out, x_format, (short) a_val);        break;
      }
   }
   /*---(comma formats)------------------*/
   else {
      DEBUG_YPARSE yLOG_note    ("handling comma formats");
      rc = yconv_4float (a_val, 0.0, LEN_TITLE, 'F', '0', '?', t);
      DEBUG_YPARSE   yLOG_value   ("comma"     , rc);
      if (rc < 0)  {
         ystrlcpy (r_out, x_mask, LEN_TITLE);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
      sprintf (r_out, "%*.*s", x_size, x_size, t);
      DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
      return RC_POSITIVE;
   }
   /*---(normal formats)-----------------*/
   /*> --rce;  switch (x_save) {                                                      <* 
    *> case  'c' : sprintf (r_out, x_format, (uchar) a_val);        break;            <* 
    *> case  's' : sprintf (r_out, x_format, (short) a_val);        break;            <* 
    *> case  'i' : sprintf (r_out, x_format, (int)   a_val);        break;            <* 
    *> case  'l' : sprintf (r_out, x_format, (long)  a_val);        break;            <* 
    *> case  'L' : sprintf (r_out, x_format, (llong) a_val);        break;            <* 
    *> }                                                                              <*/
   /*---(debug)--------------------------*/
   DEBUG_YPARSE   yLOG_info    ("formatted" , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_spec__out_float  (char a_spec, double a_val, char r_out [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_name      [LEN_LABEL] = "";
   char        x_cat       =  '-';
   char        x_save      =  '-';
   char        x_size      =    0;
   char        x_format    [LEN_LABEL] = "";
   char        x_ranged    =  '-';
   double      x_min       =  0.0;
   double      x_max       =  0.0;
   char        x_mask      [LEN_TITLE] = "";
   char        t           [LEN_RECD];
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_out   != NULL)  strcpy (r_out, "");
   /*---(defense)-----------------------*/
   DEBUG_YPARSE yLOG_double  ("a_val"     , a_val);
   DEBUG_YPARSE yLOG_point   ("r_out"     , r_out);
   --rce;  if (r_out  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(gather data)--------------------*/
   DEBUG_YPARSE   yLOG_char    ("a_spec"    , a_spec);
   rc = yparse_spec__search  (a_spec, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, &x_size, NULL, NULL, x_format, &x_ranged, NULL, NULL, &x_min, &x_max, x_mask, NULL);
   DEBUG_YPARSE   yLOG_value   ("search"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);
   DEBUG_YPARSE   yLOG_info    ("x_mask"    , x_mask);
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_char    ("x_cat"     , x_cat);
   --rce;  if (x_cat != 'f') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);
   --rce;  if (x_save == 0 || strchr ("fD", x_save) == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(range checking)-----------------*/
   DEBUG_YPARSE   yLOG_char    ("x_ranged"  , x_ranged);
   if (x_ranged != '-') {
      DEBUG_YPARSE   yLOG_double  ("a_val"     , a_val);
      DEBUG_YPARSE   yLOG_double  ("x_min"     , x_min);
      if (a_val < x_min) {
         ystrlcpy (r_out, x_mask, LEN_TITLE);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
      DEBUG_YPARSE   yLOG_double  ("x_max"     , x_max);
      if (a_val > x_max) {
         ystrlcpy (r_out, x_mask, LEN_TITLE);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
   }
   /*---(normal formats)-----------------*/
   --rce;  switch (a_spec) {
   case  'u' : case  'k' :
      DEBUG_YPARSE   yLOG_note    ("small, non-comma float type");
      sprintf (r_out, x_format, (float) a_val);
      break;
   case  'n' : case  'f' : case  'd' : case  't' :
      DEBUG_YPARSE   yLOG_note    ("comma-float/technical type");
      switch (a_spec) {
      case 'n' : rc = yconv_4float (0, a_val, LEN_TITLE, 'F', '6', '?', t);  break;
      case 'f' : rc = yconv_4float (0, a_val, LEN_TITLE, 'F', '2', '?', t);  break;
      case 'd' : rc = yconv_4float (0, a_val, LEN_TITLE, 'F', '3', '?', t);  break;
      case 't' : rc = yconv_4float (0, a_val, LEN_TITLE, '#', '6', '?', t);  break;
      }
      DEBUG_YPARSE   yLOG_value   ("comma"     , rc);
      if (rc < 0)  {
         ystrlcpy (r_out, x_mask, LEN_TITLE);
         DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
         return RC_ACK;
      }
      DEBUG_YPARSE   yLOG_info    ("t"         , t);
      DEBUG_YPARSE   yLOG_value   ("x_size"    , x_size);
      sprintf (r_out, "%*.*s", x_size, x_size, t);
      break;
   case  'e' : case  'm' : case  'b' :
      DEBUG_YPARSE   yLOG_note    ("exponent type");
      switch (a_spec) {
      case 'e' : rc = yconv_4sci   (0, a_val, LEN_TITLE, 'E',  3, t);  break;
      case 'm' : rc = yconv_4sci   (0, a_val, LEN_TITLE, 'E',  6, t);  break;
      case 'b' : rc = yconv_4sci   (0, a_val, LEN_TITLE, 'E', 12, t);  break;
      }
      DEBUG_YPARSE   yLOG_info    ("t"         , t);
      DEBUG_YPARSE   yLOG_value   ("x_size"    , x_size);
      sprintf (r_out, "%*.*s", x_size, x_size, t);
      if (r_out [0] == '+')  r_out [0] = ' ';
      break;
   }
   /*---(debug)--------------------------*/
   DEBUG_YPARSE   yLOG_info    ("formatted" , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_spec__out_string (char a_spec, char a_string [LEN_RECD], char r_out [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_name      [LEN_LABEL] = "";
   char        x_cat       =  '-';
   char        x_save      =  '-';
   char        x_format    [LEN_LABEL] = "";
   char        t           [LEN_RECD]  = "";
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE yLOG_enter   (__FUNCTION__);
   /*---(default)-----------------------*/
   if (r_out   != NULL)  strcpy (r_out, "");
   /*---(defense)-----------------------*/
   DEBUG_YPARSE yLOG_point   ("a_string"  , a_string);
   --rce;  if (a_string  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE yLOG_info    ("a_string"  , a_string);
   DEBUG_YPARSE yLOG_point   ("r_out"     , r_out);
   --rce;  if (r_out  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(gather data)--------------------*/
   DEBUG_YPARSE   yLOG_char    ("a_spec"    , a_spec);
   rc = yparse_spec__search  (a_spec, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, NULL, NULL, NULL, x_format, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("search"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_char    ("x_cat"     , x_cat);
   --rce;  if (x_cat != 's') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);
   --rce;  if (x_save != '*') {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare field)------------------*/
   l = strlen (a_string);
   DEBUG_YPARSE   yLOG_value   ("l"         , l);
   if (l == 0)  ystrlcpy (t, "¤"     , LEN_RECD);
   else         ystrlcpy (t, a_string, LEN_RECD);
   DEBUG_YPARSE   yLOG_info    ("t"         , t);
   ystrlmark  (t, ySTR_HEATH, LEN_RECD);
   DEBUG_YPARSE   yLOG_info    ("marked"    , r_out);
   ystrlstore (t, LEN_RECD);
   DEBUG_YPARSE   yLOG_info    ("stored"    , r_out);
   DEBUG_YPARSE   yLOG_info    ("x_format"  , x_format);
   snprintf   (r_out, LEN_RECD, x_format, t);
   DEBUG_YPARSE   yLOG_info    ("formatted" , r_out);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_spec_output      (tQUEUE *a_queue, va_list a_vlist, char a_speclist [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_nspec     =    0;
   int         i           =    0;
   char        x_name      [LEN_LABEL] = "";
   char        x_spec      =  '-';
   char        x_cat       =  '-';
   char        x_save      =  '-';
   llong       x_llong     =    0;
   double      x_double    =  0.0;
   uchar      *x_string    = NULL;
   char        x_out       [LEN_RECD]  = "";
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)-----------------------*/
   DEBUG_YPARSE yLOG_point   ("a_queue"   , a_queue);
   --rce;  if (a_queue     == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE yLOG_point   ("a_vlist"   , a_vlist);
   --rce;  if (a_vlist     == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE yLOG_point   ("a_speclist", a_speclist);
   --rce;  if (a_speclist  == NULL) {
      DEBUG_YPARSE yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE yLOG_info    ("a_speclist", a_speclist);
   x_nspec = strlen (a_speclist) + 1;
   DEBUG_YPARSE yLOG_value   ("x_nspec"   , x_nspec);
   /*---(walk fields)--------------------*/
   --rce;  for (i = 1; i < x_nspec; ++i) {
      /*---(spec)------------------------*/
      x_spec = a_speclist [i - 1];
      DEBUG_YPARSE  yLOG_complex ("loop"      , "%2d %c", i, x_spec);
      /*---(gather)----------------------*/
      rc = yparse_spec__search  (x_spec, -1, -1, NULL, x_name, &x_cat, NULL, NULL, &x_save, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
      DEBUG_YPARSE   yLOG_value   ("search"    , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_YPARSE   yLOG_info    ("x_name"    , x_name);
      /*---(retrieve)--------------------*/
      DEBUG_YPARSE   yLOG_char    ("x_save"    , x_save);
      --rce;  switch (x_save) {
      case 'c' : x_llong   = (uchar) va_arg (a_vlist, int);    break;
      case 'i' : x_llong   = va_arg (a_vlist, int);    break;
      case 'l' : x_llong   = va_arg (a_vlist, long);   break;
      case 'L' : x_llong   = va_arg (a_vlist, llong);  break;
      case 'f' : x_double  = va_arg (a_vlist, double); break;
      case 'D' : x_double  = va_arg (a_vlist, double); break;
      case 's' : x_string  = va_arg (a_vlist, char*);  break;
      default  :
                 DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
                 return rce;
                 break;
      }
      /*---(handle)----------------------*/
      DEBUG_YPARSE   yLOG_char    ("x_cat"     , x_cat);
      --rce;  switch (x_cat) {
      case 'n' :
         rc = yparse_spec__out_int    (x_spec, x_llong , x_out);   break;
         DEBUG_YPARSE   yLOG_complex (x_name      , "%d, %c, %lld, %4d, å%sæ", i, x_spec, x_llong , rc, x_out);
      case 'f' :
         rc = yparse_spec__out_float  (x_spec, x_double, x_out);   break;
         DEBUG_YPARSE   yLOG_complex (x_name      , "%d, %c, %lf, %4d, å%sæ" , i, x_spec, x_double, rc, x_out);
      case 's' :
         rc = yparse_spec__out_string (x_spec, x_string, x_out);   break;
         DEBUG_YPARSE   yLOG_complex (x_name      , "%d, %c, %s, %4d, å%sæ"  , i, x_spec, x_string,rc, x_out);
      default  :
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
         break;
      }
      /*---(trouble)---------------------*/
      --rce;  if (rc < 0) {
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(enqueue)------------------------*/
      rc = yparse_queue_enqueue (a_queue, x_out);
      DEBUG_YPARSE   yLOG_value   ("enqueue"   , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(next)------------------------*/
      ++c;
      /*---(done)------------------------*/
   }
   /*---(check for end)------------------*/
   DEBUG_YPARSE   yLOG_value   ("c"         , c);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return c;
}



/*====================------------------------------------====================*/
/*===----                   output formatting                          ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;}

char*
yparse_spec__entry      (char n)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_temp      [LEN_HUND]  = "";
   /*---(master)-----------+-----+-----+-*/
   char        x_num       [LEN_SHORT] = "";
   char        x_name      [LEN_LABEL] = "";
   char        x_desc      [LEN_TITLE] = "";
   /*---(details)----------+-----+-----+-*/
   char        x_size      [LEN_SHORT] = "";
   char        x_sigs      [LEN_SHORT] = "";
   char        x_decs      [LEN_SHORT] = "";
   char        x_format    [LEN_LABEL] = "";
   char        x_mask      [LEN_LABEL] = "";
   /*---(ranges)-----------+-----+-----+-*/
   char        i           =    0;
   char        x_mini      [LEN_TITLE] = "";
   char        x_maxi      [LEN_TITLE] = "";
   char        x_minf      [LEN_TITLE] = "";
   char        x_maxf      [LEN_TITLE] = "";
   /*---(defenses)-----------------------*/
   if (n <  -2)         return "(underflow)";
   if (n >= S_nspec)    return "(n/a)";
   if (n >= MAX_TYPES)  return "(overflow)";
   /*---(helpers)------------------------*/
   if (n == -2)   return "##  A  name------  C  desc----------------  V  S  sz  sg  de  format---------  R  mask-----------  ------------min-int  ------------max-int  ----------min-float  ----------max-float  Ï";
   if (n == -1)   return "´·  ´  ´·········  ´  ´···················  ´  ´  ·-  ·-  ·-  ´··············  ´  ´··············  ··················-  ··················-  ··················-  ··················-  Ï";
   /*---(format data)--------------------*/
   ystrlcpy (x_num   , yconv_padn_direct (n                     ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_name  , yconv_pad_direct  (S_specs [n].sp_name   , 10, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_desc  , yconv_pad_direct  (S_specs [n].sp_desc   , 20, '‡', '.', '*'), LEN_TITLE);
   sprintf  (x_temp, "%-2.2s  %c  %-10.10s  %c  %-20.20s  ", x_num, S_specs [n].sp_abbr, x_name, S_specs [n].sp_cat, x_desc);
   ystrlcpy (yparse_print, x_temp, LEN_HALF);
   /*---(format details)-----------------*/
   ystrlcpy (x_size  , yconv_padn_direct (S_specs [n].sp_size   ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_sigs  , yconv_padn_direct (S_specs [n].sp_sigs   ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_decs  , yconv_padn_direct (S_specs [n].sp_decs   ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_format, yconv_pad_direct  (S_specs [n].sp_format , 15, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_mask  , yconv_pad_direct  (S_specs [n].sp_mask   , 15, '‡', '.', '*'), LEN_LABEL);
   sprintf  (x_temp, "%c  %c  %-2.2s  %-2.2s  %-2.2s  %-15.15s  %c  %-15.15s  ", S_specs [n].sp_varg, S_specs [n].sp_save, x_size, x_sigs, x_decs, x_format, S_specs [n].sp_ranged, x_mask);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(format ranges)------------------*/
   i = '0' + S_specs [n].sp_decs;
   ystrlcpy (x_mini  , yconv_4direct     (S_specs [n].sp_lmin   , 0.0, 19, '†', 'I', '0', '?', '.', '*', '0'), LEN_TITLE);
   ystrlcpy (x_maxi  , yconv_4direct     (S_specs [n].sp_lmax   , 0.0, 19, '†', 'I', '0', '?', '.', '*', '0'), LEN_TITLE);
   ystrlcpy (x_minf  , yconv_4direct     (S_specs [n].sp_dmin   , 0.0, 19, '†', 'F',  i , '?', '.', '*', '0'), LEN_TITLE);
   ystrlcpy (x_maxf  , yconv_4direct     (S_specs [n].sp_dmax   , 0.0, 19, '†', 'F',  i , '?', '.', '*', '0'), LEN_TITLE);
   sprintf  (x_temp, "%-19.19s  %-19.19s  %-19.19s  %-19.19s  Ï", x_mini, x_maxi, x_minf, x_maxf);
   ystrlcat (yparse_print, x_temp, LEN_HALF);
   /*---(complete)-----------------------*/
   return yparse_print;
}

char*  yparse_spec_titles   (void)    { return yparse_spec__entry (-2); }
char*  yparse_spec_empty    (void)    { return yparse_spec__entry (-1); }
char*  yparse_spec_entry    (char n)  { return yparse_spec__entry ( n); }



static void      o___END_OF_CODE_____________o (void) {;}
/*============================[[    en-code    ]]============================*/
