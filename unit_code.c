/*============================[[    beg-code    ]]============================*/
/*········´ ´·············headers·´ ´·········································*/
#include    "yPARSE.h"
#include    "yPARSE_priv.h"



/*====================------------------------------------====================*/
/*===----                     unit test endcaps                        ----===*/
/*====================------------------------------------====================*/
static void      o___ENDCAPS_________________o (void) {;}

char         /*-> set up programgents/debugging ------[ light  [uz.320.011.05]*/ /*-[00.0000.00#.#]-*/ /*-[--.---.---.--]-*/
yparse__unit_quiet      (void)
{
   yparse_config_clear ();
   yparse_init   ();
   return 0;
}

char         /*-> set up programgents/debugging ------[ light  [uz.320.011.05]*/ /*-[00.0000.00#.!]-*/ /*-[--.---.---.--]-*/
yparse__unit_loud       (void)
{
   int         x_narg       = 2;
   char       *x_args [ 2]  = {"yPARSE_unit" , "@@yconv"  };
   yURG_logger   (x_narg, x_args);
   yURG_urgs     (x_narg, x_args);
   yURG_by_name  ("yparse", 'y');
   yURG_by_name  ("ystr"  , 'y');
   yURG_by_name  ("yconv" , 'y');
   yparse_config_clear ();
   yparse_init   ();
   return 0;
}

char         /*-> set up program urgents/debugging ---[ light  [uz.210.001.01]*/ /*-[00.0000.00#.!]-*/ /*-[--.---.---.--]-*/
yparse__unit_end        (void)
{
   yLOGS_end     ();
   return 0;
}



/*====================------------------------------------====================*/
/*===----                     unit test support                        ----===*/
/*====================------------------------------------====================*/
static void      o___SUPPORT_________________o (void) {;}

char*
yparse_config_status    (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   char        x_ready     [LEN_TERSE] = "FROZEN·";
   char        x_verbs     [LEN_TERSE] = "manual·";
   char        x_reuse     [LEN_TERSE] = "onetime";
   char        x_del       [LEN_LABEL] = "´·········";
   char        x_ver       [LEN_TERSE] = "···";
   char        x_fill      [LEN_TERSE] = "´·····";
   char        x_in        [LEN_PATH]  = "";
   char        x_in2       [LEN_PATH]  = "";
   char        x_out       [LEN_PATH]  = "";
   char        x_out2      [LEN_PATH]  = "";
   char        x_fancy     [LEN_TERSE] = "´······";
   char        x_numrefs   [LEN_DESC]  = "";
   /*---(master data)--------------------*/
   if      (myPARSE.my_ready   == 'y')            strcpy (x_ready , "ready··");
   if      (myPARSE.my_mode    == YPARSE_AUTO  )  strcpy (x_verbs , "auto···");
   else if (myPARSE.my_mode    == YPARSE_SIMPLE)  strcpy (x_verbs , "simple·");
   if      (myPARSE.my_reusing == YPARSE_REUSING) strcpy (x_reuse , "reusing");
   if      (strcmp (myPARSE.my_dellist, YPARSE_FIELDS)     == 0)  strcpy (x_del, "field·····");
   else if (strcmp (myPARSE.my_dellist, YPARSE_FUNCTIONS)  == 0)  strcpy (x_del, "function··");
   else if (strcmp (myPARSE.my_dellist, YPARSE_TRADITIONS) == 0)  strcpy (x_del, "tradition·");
   else if (strcmp (myPARSE.my_dellist, "")                != 0)  strcpy (x_del, "custom····");
   if      (myPARSE.my_verber != NULL)  strcpy (x_ver , "SET");
   if      (myPARSE.my_fill   == YPARSE_FILL)   strcpy (x_fill, "fill··");
   else if (myPARSE.my_fill   == YPARSE_PACK)   strcpy (x_fill, "pack··");
   if      (myPARSE.my_fancy  == '´')           strcpy (x_fancy, "little·");
   else if (myPARSE.my_fancy  == 'r')           strcpy (x_fancy, "recd···");
   else if (myPARSE.my_fancy  == 'h')           strcpy (x_fancy, "header·");
   else if (myPARSE.my_fancy  == '*')           strcpy (x_fancy, "full···");
   /*---(file data)----------------------*/
   yPARSE_qin_info   (NULL, x_in , NULL, NULL, NULL, NULL);
   ystrlcpy (x_in2  , yconv_pad_direct  (x_in , 20, '‡', '@', '*'), LEN_DESC);
   yPARSE_qout_info  (NULL, x_out, NULL, NULL);
   ystrlcpy (x_out2 , yconv_pad_direct  (x_out, 20, '‡', '@', '*'), LEN_DESC);
   ystrlcpy (x_numrefs, yconv_pad_direct  (myPARSE.my_numrefs, 30, '‡', '.', '*'), LEN_DESC);
   /*---(write output)-------------------*/
   sprintf (yparse_print, "%c/%-7.7s  %c/%-7.7s  verber %-3.3s  %c/%-7.7s  ·inå%-20.20sæ  outå%-20.20sæ  %c/%-10.10s %c/%-6.6s %c/%-7.7s  å%-30.30sæ  Ï",
         myPARSE.my_ready, x_ready, myPARSE.my_mode, x_verbs, x_ver, myPARSE.my_reusing, x_reuse,
         x_in2, x_out2, myPARSE.my_deltype, x_del, myPARSE.my_fill, x_fill, myPARSE.my_fancy, x_fancy, x_numrefs);
   /*---(complete)-----------------------*/
   return yparse_print;
}

char
yparse_queue_rando      (tQUEUE *a_queue)
{
   /*---(master data)--------------------*/
   a_queue->qu_dir      =  '*';
   strcpy (a_queue->qu_label, "abc");
   a_queue->qu_handler  = 0x01;
   a_queue->qu_good     =  'g';
   a_queue->qu_hidden   =  'h';
   /*---(file)---------------------------*/
   strcpy (a_queue->qu_loc, "test file");
   a_queue->qu_file     = 0x03;
   a_queue->qu_nfull    =    6;
   a_queue->qu_nused    =    7;
   a_queue->qu_ncurr    =    8;
   /*---(verb)---------------------------*/
   a_queue->qu_iverb    =   14;
   strcpy (a_queue->qu_verb , "hope");
   strcpy (a_queue->qu_spec , "ciiO");
   a_queue->qu_nspec    =   16;
   strcpy (a_queue->qu_recd , "lots of fields");
   a_queue->qu_len      =    9;
   a_queue->qu_nfield   =   15;
   /*---(fields)-------------------------*/
   a_queue->qu_head     = NULL;
   a_queue->qu_tail     = NULL;
   a_queue->qu_count    =    8;
   a_queue->qu_first    =    5;
   a_queue->qu_last     =   12;
   a_queue->qu_curr     =   11;
   /*---(complete)-----------------------*/
   return 0;
}

char*
yparse_queue_status     (tQUEUE *a_queue)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    1;
   char        x_temp      [LEN_FULL]  = "";
   char        x_label     [LEN_TERSE] = "";
   char        x_handler   [LEN_SHORT] = "···";
   char        x_loc       [LEN_DESC]  = "";
   char        x_file      [LEN_SHORT] = "";
   char        x_nfull     [LEN_SHORT] = "";
   char        x_nused     [LEN_SHORT] = "";
   char        x_ncurr     [LEN_SHORT] = "";
   char        x_iverb     [LEN_SHORT] = "";
   char        x_verb      [LEN_LABEL] = "";
   char        x_spec      [LEN_LABEL] = "";
   char        x_nspec     [LEN_SHORT] = "";
   char        x_len       [LEN_SHORT] = "";
   char        x_recd      [LEN_DESC]  = "";
   char        x_nfield    [LEN_SHORT] = "";
   char        x_head      [LEN_LABEL] = "";
   char        x_tail      [LEN_LABEL] = "";
   char        x_count     [LEN_SHORT] = "";
   char        x_first     [LEN_SHORT] = "";
   char        x_last      [LEN_SHORT] = "";
   char        x_curr      [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(quick-out)----------------------*/
   if (a_queue == 'T') {
      DEBUG_YPARSE  yLOG_note    ("requested titles");
      strcpy (yparse_print, "D label hnd  G H  ---location--------- ful use cur  nv ---verb----- ---specs---- ns len ---record------------------------------- nf  ---head--- ---tail--- cnt fst lst cur  Ï");
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return yparse_print;
   }
   DEBUG_YPARSE  yLOG_note    ("requested actual queue");
   /*---(defense)------------------------*/
   rc = yparse_queue_defense   (a_queue, '´', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      strcpy (yparse_print, "(run yPARSE_config and yparse_queue_init first)");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return yparse_print;
   }
   /*---(defaults)-----------------------*/
   strcpy (yparse_print, "- ´···· ···  - -  ´··················· ··- ··- ··-  ·- ´··········· ´··········· ·- ··- ´······································· ·-  ´········· ´········· ··- ··- ··- ··-  Ï");
   /*---(write master data)--------------*/
   ystrlcpy (x_label  , yconv_pad_direct  (a_queue->qu_label  ,  5, '‡', '.', '*'), LEN_TERSE);
   if (a_queue->qu_handler  != NULL)  strcpy   (x_handler, "SET");
   sprintf  (x_temp, "%c %-5.5s %-3.3s  %c %c  ", a_queue->qu_dir, x_label, x_handler, a_queue->qu_good, a_queue->qu_hidden);
   ystrlcpy (yparse_print, x_temp, LEN_FULL);
   /*---(write file stats)---------------*/
   ystrlcpy (x_loc    , yconv_pad_direct  (a_queue->qu_loc    , 20, '‡', '.', '*'), LEN_DESC);
   ystrlcpy (x_nfull  , yconv_padn_direct (a_queue->qu_nfull  ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_nused  , yconv_padn_direct (a_queue->qu_nused  ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_ncurr  , yconv_padn_direct (a_queue->qu_ncurr  ,  3, '†', '.', '*'), LEN_SHORT);
   if (a_queue->qu_file     != NULL)  strcpy   (x_file   , "SET");
   sprintf  (x_temp, "%-20.20s %-3.3s %-3.3s %-3.3s  ", x_loc, x_nfull, x_nused, x_ncurr);
   ystrlcat (yparse_print, x_temp, LEN_FULL);
   /*---(write record stats)-------------*/
   ystrlcpy (x_iverb  , yconv_padn_direct (a_queue->qu_iverb  ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_verb   , yconv_pad_direct  (a_queue->qu_verb   , 12, '‡', '.', '*'), LEN_LABEL);
   ystrlcpy (x_spec   , yconv_pad_direct  (a_queue->qu_spec   , 12, '‡', '@', '*'), LEN_LABEL);
   ystrlcpy (x_nspec  , yconv_padn_direct (a_queue->qu_nspec  ,  2, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_len    , yconv_padn_direct (a_queue->qu_len    ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_recd   , yconv_pad_direct  (a_queue->qu_recd   , 40, '‡', '@', '*'), LEN_DESC);
   ystrlcpy (x_nfield , yconv_padn_direct (a_queue->qu_nfield ,  2, '†', '.', '*'), LEN_SHORT);
   sprintf  (x_temp, "%-2.2s %-12.12s %-12.12s %-2.2s %-3.3s %-40.40s %-2.2s  ", x_iverb, x_verb, x_spec, x_nspec, x_len, x_recd, x_nfield);
   ystrlcat (yparse_print, x_temp, LEN_FULL);
   /*---(write field stats)--------------*/
   if (a_queue->qu_head     == NULL)  ystrlcpy (x_head   , yconv_pad_direct  (a_queue->qu_head         , 10, '‡', '@', '*'), LEN_LABEL);
   else                               ystrlcpy (x_head   , yconv_pad_direct  (a_queue->qu_head->fe_data, 10, '‡', '@', '*'), LEN_LABEL);
   if (a_queue->qu_tail     == NULL)  ystrlcpy (x_tail   , yconv_pad_direct  (a_queue->qu_tail         , 10, '‡', '@', '*'), LEN_LABEL);
   else                               ystrlcpy (x_tail   , yconv_pad_direct  (a_queue->qu_tail->fe_data, 10, '‡', '@', '*'), LEN_LABEL);
   ystrlcpy (x_count  , yconv_padn_direct (a_queue->qu_count  ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_first  , yconv_padn_direct (a_queue->qu_first  ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_last   , yconv_padn_direct (a_queue->qu_last   ,  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_curr   , yconv_padn_direct (a_queue->qu_curr   ,  3, '†', '.', '*'), LEN_SHORT);
   sprintf  (x_temp, "%-10.10s %-10.10s %-3.3s %-3.3s %-3.3s %-3.3s  Ï", x_head, x_tail, x_count, x_first, x_last, x_curr);
   ystrlcat (yparse_print, x_temp, LEN_FULL);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return yparse_print;
}

char*
yparse_queue_record     (tQUEUE *a_queue)
{
   char        x_len       [LEN_SHORT] = "";
   char        x_lens      [LEN_SHORT] = "";
   ystrlcpy (x_len  , yconv_padn_direct (strlen (a_queue->qu_recd),  3, '†', '.', '*'), LEN_SHORT);
   ystrlcpy (x_lens , yconv_padn_direct (a_queue->qu_len          ,  3, '†', '.', '*'), LEN_SHORT);
   sprintf (yparse_print, "%-3.3s  %-3.3så%sæ", x_len, x_lens, a_queue->qu_recd);
   return yparse_print;
}

char
yparse_unit_printf      (tQUEUE *a_queue, char a_speclist [LEN_TITLE], ...)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =    0;
   va_list     x_vlist;
   /*---(defense)------------------------*/
   --rce;  if (a_queue    == NULL)  return rce;
   --rce;  if (a_speclist == NULL)  return rce;
   /*---(prepare)------------------------*/
   n = strlen (a_speclist) + 1;
   /*---(create variadic)----------------*/
   va_start (x_vlist, a_speclist);
   /*---(cycle fields)-------------------*/
   rc = yparse_out_variadic (a_speclist, NULL, x_vlist, NULL, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (rc < 0)  return rce;
   /*---(destroy variadic)---------------*/
   va_end (x_vlist);
   /*---(complete)-----------------------*/
   return rc;
}

char*
yparse_queue_by_ucursor (tQUEUE *a_queue, char a_dir)
{
   yparse_queue__search (a_queue, a_dir, -1   , NULL , NULL, yparse_print);
   return yparse_print;
}

char*
yparse_queue_by_useq    (tQUEUE *a_queue, char a_seq)
{
   yparse_queue__search (a_queue, -1   , a_seq, NULL, NULL, yparse_print);
   return yparse_print;
}

char*
yparse_spec_by_uabbr    (char a_spec)
{
   yparse_spec__search (a_spec, -1, -1, /*1*/ NULL, NULL, NULL, NULL, /*2*/ NULL, NULL, NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, NULL, NULL, NULL, NULL, /*4*/ yparse_print);
   return yparse_print;
}

char*
yparse_spec_by_ucursor  (char a_dir)
{
   yparse_spec__search (-1, a_dir, -1, /*1*/ NULL, NULL, NULL, NULL, /*2*/ NULL, NULL, NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, NULL, NULL, NULL, NULL, /*4*/ yparse_print);
   return yparse_print;
}

char*
yparse_verb_by_uname    (char a_verb [LEN_LABEL])
{
   yparse_verb_by_name   (a_verb, /*1*/ NULL, NULL, NULL, /*2*/ NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, yparse_print);
   return yparse_print;
}

char*
yparse_verb_by_ucursor  (char a_dir)
{
   yparse_verb_by_cursor (a_dir, /*1*/ NULL, NULL, NULL, NULL, /*2*/ NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, yparse_print);
   return yparse_print;
}

char
yparse_verb_reader      (int n, char a_verb [LEN_LABEL])
{
   return 0;
}

char
yparse_verb_writer      (int n, char a_verb [LEN_LABEL])
{
   return 0;
}

/*====================------------------------------------====================*/
/*===----                      mock test helpers                       ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_SUPPORT____________o (void) {;}

static char    *i_verb        [LEN_LABEL];
static char    *i_label       [LEN_LABEL];
static char    *i_terse       [LEN_TERSE];
static int      i_int         = 0;
static llong    i_long        = 0;
static float    i_float       = 0.0;
static double   i_double      = 0.0;
static char     i_char        = 0;
static double   i_exp         = 0.0;
static char    *i_desc        [LEN_DESC];
static char    *i_string      [LEN_RECD];

static char    *s_verb           = NULL;
static char    *s_label          = NULL;
static char    *s_terse          = NULL;
static int     *s_int            = NULL;
static llong   *s_long           = NULL;
static float   *s_float          = NULL;
static double  *s_double         = NULL;
static char    *s_char           = NULL;
static double  *s_exp            = NULL;
static char    *s_desc           = NULL;
static char    *s_string         = NULL;

/*> char                                                                              <* 
 *> yparse_mock__clear      (void)                                                    <* 
 *> {                                                                                 <* 
 *>    int         i           =    0;                                                <* 
 *>    for (i = 0; i < 10; ++i) {                                                     <* 
 *>       strcpy (g_mocks [i].recd, "");                                              <* 
 *>       g_mocks [i].x_ch    = '·';                                                  <* 
 *>       g_mocks [i].x_int   = -1;                                                   <* 
 *>       strcpy (g_mocks [i].x_str , "-");                                           <* 
 *>       g_mocks [i].x_float = -1.1;                                                 <* 
 *>       strcpy (g_mocks [i].x_str2, "-");                                           <* 
 *>    }                                                                              <* 
 *>    g_nmock = 0;                                                                   <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/


#define    MAX_MOCK   50
static struct {
   /*---(input)-------------*/
   char       *d_recd      [LEN_RECD];
   char       *d_verb      [LEN_LABEL];
   /*---(fields)------------*/
   char       *d_label     [LEN_LABEL];
   char        d_terse     [LEN_TERSE];
   int         d_int;
   llong       d_long;
   float       d_float;
   double      d_double;
   char        d_char;
   double      d_exp;
   char       *d_desc      [LEN_DESC];
   char       *d_string    [LEN_RECD];
   /*---(done)--------------*/
} s_mocks [MAX_MOCK];
/*> } s_mocks [MAX_MOCK] = {                                                                                                                                                                                                                                                                       <* 
 *>    /+--name-------- +/                                                                                                                                                                                                                                                                         <* 
 *>    { 'i' , "i"           , "num"         , "num § 15 § "                                                                                     , "num          §     15 § "                                                                                                                 },   <* 
 *>    { 't' , "c"           , "tiny"        , "tiny § y § "                                                                                     , "tiny         § y § "                                                                                                                      },   <* 
 *>    { 's' , "TL"          , "small"       , "small        § twelve     § eight hundred two    § "                                             , "small        § twelve     § eight hundred two    § "                                                                                      },   <* 
 *>    { 'm' , "TidcO"       , "medium"      , "medium § label § 32 § 3.14159265359 § a § arstieanrstieanrstie §"                                , "medium       § label      §     32 §  3.1415927 § arstieanrstieanrstie § "                                                                },   <* 
 *>    { 'l' , "LTfdcileTO"  , "large"       , "large § one § 25.6 § 3.14159265359 § a § 99 § 86 § 2.689e+11 § address § arstieanrstieanrstie §" , "large        § one                  §     25.6 §  3.1415927 § a §     99 §         86 §  2.689e+11 § address    § arstieanrstieanrstie §" },   <* 
 *>    { 'P' , "TO"          , "#]"          , "#] § program § gyges § "                                                                         , "#]           § program    § gyges § "                                                                                                     },   <* 
 *>    { 'O' , "TO"          , "#]"          , "#] § oneline § gyges-hekatonkheires²(hundred-handed)²wicked²technical²spreadsheet § "            , "#]           § oneline    § gyges-hekatonkheires²(hundred-handed)²wicked²technical²spreadsheet § "                                        },   <* 
 *>    { 'V' , "TSO"         , "#]"          , "#] § version § 5.6i§ dictionary²view²back²after²the²massive²re-write²for²new²structures § "      , "#]           § version    § 5.6i  § dictionary²view²back²after²the²massive²re-write²for²new²structures § "                                },   <* 
 *>    {  0  , ""            , ""            , ""                                                                                                , ""                                                                                                                                         },   <* 
 *> };                                                                                                                                                                                                                                                                                             <*/
static char   s_nmock   = 0;

char
yparse_mock_clear       (void)
{
   int         i           =    0;
   for (i = 0; i < MAX_MOCK; ++i) {
      /*---(input)-----------------------*/
      ystrlcpy (s_mocks [i].d_recd      , "", LEN_RECD);
      ystrlcpy (s_mocks [i].d_verb      , "", LEN_LABEL);
      /*---(fields)----------------------*/
      ystrlcpy (s_mocks [i].d_label     , "", LEN_LABEL);
      ystrlcpy (s_mocks [i].d_terse     , "", LEN_LABEL);
      s_mocks [i].d_int       = 0;
      s_mocks [i].d_long      = 0;
      s_mocks [i].d_float     = 0.0;
      s_mocks [i].d_double    = 0.0;
      s_mocks [i].d_char      = 0;
      s_mocks [i].d_exp       = 0.0;
      ystrlcpy (s_mocks [i].d_desc      , "", LEN_DESC);
      ystrlcpy (s_mocks [i].d_string    , "", LEN_RECD);
      /*---(done)------------------------*/
   }
   s_nmock = 0;
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      mock test shared                        ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_SHARED_____________o (void) {;}

char
yparse_mock_internal    (void)
{
   s_verb    = i_verb;
   s_label   = i_label;
   s_terse   = i_terse;
   s_int     = &i_int;
   s_long    = &i_long;
   s_float   = &i_float;
   s_double  = &i_double;
   s_char    = &i_char;
   s_exp     = &i_exp;
   s_desc    = i_desc;
   s_string  = i_string;
   return 0;
}

char
yparse_mock_external    (char *a_verb, char *a_label, char *a_terse, int *a_int, llong *a_long, float *a_float, double *a_double, char *a_char, double *a_exp, char *a_desc, char *a_str)
{
   s_verb    = a_verb;
   s_label   = a_label;
   s_terse   = a_terse;
   s_int     = a_int;
   s_long    = a_long;
   s_float   = a_float;
   s_double  = a_double;
   s_char    = a_char;
   s_exp     = a_exp;
   s_desc    = a_desc;
   s_string  = a_str;
   return 0;
}

char
yparse_mock_handler     (int n, uchar *a_verb, char a_exist, void *a_handler)
{
   char rc = 0;
   ystrlcpy (s_verb, a_verb, LEN_USER);
   if      (strcmp (a_verb, "tiny"    ) == 0) {
      rc = yPARSE_scanf  (a_verb, "i"         , NULL, s_int);
      yPARSE_printf ("tiny"     , "i"         , NULL, *s_int);
   }
   else if (strcmp (a_verb, "small"   ) == 0) {
      rc = yPARSE_scanf  (a_verb, "TL"        , NULL, s_terse, s_label);
      yPARSE_printf ("small"    , "TL"        , NULL, s_terse, s_label);
   }
   else if (strcmp (a_verb, "medium"  ) == 0) {
      rc = yPARSE_scanf  (a_verb, "TidcO"     , NULL, s_terse, s_int, s_double, s_char, s_string);
      yPARSE_printf ("medium"   , "TidcO"     , NULL, s_terse, *s_int, *s_double, *s_char, s_string);
   }
   else if (strcmp (a_verb, "large"   ) == 0) {
      rc = yPARSE_scanf  (a_verb, "LTfdcileLO", NULL, s_label, s_terse, s_float, s_double, s_char, s_int, s_long, s_exp, s_desc, s_string);
      yPARSE_printf ("large"    , "LTfdcileLO", NULL, s_label, s_terse, *s_float, *s_double, *s_char, *s_int, *s_long, *s_exp, s_desc, s_string);
   }
   else if (strcmp (a_verb, "sample"  ) == 0) {
      rc = yPARSE_scanf  (a_verb, "LifcO"     , NULL, s_label, s_int, s_float, s_char, s_desc);
      yPARSE_printf ("sample"   , "LifcO"     , NULL, s_label, *s_int, *s_float, *s_char, s_desc);
   }
   else {
      rc = -100;
   }
   return rc;
}

char
yparse_mock_verber      (void)
{
   char       *x_masking   = " ik_pure ik_from fk_pure fk_from ";
   char        t           [LEN_LABEL];
   yPARSE_toss ();
   sprintf (t, " %s ", G_qin.qu_verb);
   /*> if (strstr (x_masking, t) != NULL)  return 1;                                  <*/
   return 0;
}

char
yparse_mock_header      (void)
{
   yPARSE_printf  ("#]", "TcOO" , NULL, "control", 'y', "0.6w", "testing integration");
   yPARSE_printf  ("#]", "TO"   , NULL, "format" , "mimecat");
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    mock test tiny model                     ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_TINY_______________o (void) {;}

char
yparse_mock_rtiny       (int n, uchar *a_verb)
{
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   if (a_verb != NULL) DEBUG_YPARSE  yLOG_info    ("a_verb"    , a_verb);
   yPARSE_scanf (a_verb, "i", NULL, s_int);
   ystrlcpy (s_mocks [s_nmock].d_verb      , a_verb    , LEN_LABEL);
   s_mocks [s_nmock].d_int     = *s_int;
   ++s_nmock;
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yparse_mock__wtiny       (char a_fancy, int n, uchar *a_verb)
{
   int         i           =    0;
   int         c           =    0;
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   if (a_verb != NULL) DEBUG_YPARSE  yLOG_info    ("a_verb"    , a_verb);
   for (i = 0; i < MAX_MOCK; ++i) {
      DEBUG_YPARSE   yLOG_info    ("check"     , s_mocks [i].d_verb);
      if (strcmp (s_mocks [i].d_verb, a_verb) != 0)  continue;
      DEBUG_YPARSE  yLOG_info    ("a_verb"    , a_verb);
      if (a_fancy == 'f')  yPARSE_vprintf (c , a_verb, s_mocks [i].d_int);
      else                 yPARSE_vprintf (-1, a_verb, s_mocks [i].d_int);
      ++c;
   }
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return c;
}

char yparse_mock_wtiny    (int n, uchar *a_verb) { return yparse_mock__wtiny ('-', n, a_verb); }
char yparse_mock_ftiny    (int n, uchar *a_verb) { return yparse_mock__wtiny ('f', n, a_verb); }



/*====================------------------------------------====================*/
/*===----                    mock test small model                     ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_SMALL______________o (void) {;}

char
yparse_mock_rsmall      (int n, uchar *a_verb)
{
   yPARSE_scanf (a_verb, "TL", NULL, s_terse, s_label);
   ystrlcpy (s_mocks [s_nmock].d_verb      , a_verb    , LEN_LABEL);
   ystrlcpy (s_mocks [s_nmock].d_terse     , s_terse   , LEN_TERSE);
   ystrlcpy (s_mocks [s_nmock].d_label     , s_label   , LEN_LABEL);
   ++s_nmock;
   return 0;
}

char
yparse_mock__wsmall      (char a_fancy, int n, uchar *a_verb)
{
   int         i           =    0;
   int         c           =    0;
   for (i = 0; i < MAX_MOCK; ++i) {
      if (strcmp (s_mocks [i].d_verb, a_verb) != 0)  continue;
      if (a_fancy == 'f')  yPARSE_vprintf (c , a_verb, s_mocks [i].d_terse, s_mocks [i].d_label);
      else                 yPARSE_vprintf (-1, a_verb, s_mocks [i].d_terse, s_mocks [i].d_label);
      ++c;
   }
   return c;
}

char yparse_mock_wsmall   (int n, uchar *a_verb) { return yparse_mock__wsmall ('-', n, a_verb); }
char yparse_mock_fsmall   (int n, uchar *a_verb) { return yparse_mock__wsmall ('f', n, a_verb); }



/*====================------------------------------------====================*/
/*===----                   mock test medium model                     ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_MEDIUM_____________o (void) {;}

char
yparse_mock_rmedium     (int n, uchar *a_verb)
{
   yPARSE_scanf (a_verb, "SidcO", NULL, s_terse, s_int, s_double, s_char, s_string);
   ystrlcpy (s_mocks [s_nmock].d_verb      , a_verb    , LEN_LABEL);
   ystrlcpy (s_mocks [s_nmock].d_terse     , s_terse   , LEN_TERSE);
   s_mocks [s_nmock].d_int     = *s_int;
   s_mocks [s_nmock].d_double  = *s_double;
   s_mocks [s_nmock].d_char    = *s_char;
   ystrlcpy (s_mocks [s_nmock].d_string    , s_string  , LEN_RECD);
   ++s_nmock;
   return 0;
}

char
yparse_mock__wmedium     (char a_fancy, int n, uchar *a_verb)
{
   int         i           =    0;
   int         c           =    0;
   for (i = 0; i < MAX_MOCK; ++i) {
      if (strcmp (s_mocks [i].d_verb, a_verb) != 0)  continue;
      if (a_fancy == 'f')  yPARSE_vprintf (c , a_verb, s_mocks [i].d_terse, s_mocks [i].d_int, s_mocks [i].d_double, s_mocks [i].d_char, s_mocks [i].d_string);
      else                 yPARSE_vprintf (-1, a_verb, s_mocks [i].d_terse, s_mocks [i].d_int, s_mocks [i].d_double, s_mocks [i].d_char, s_mocks [i].d_string);
      ++c;
   }
   return c;
}

char yparse_mock_wmedium (int n, uchar *a_verb) { return yparse_mock__wmedium ('-', n, a_verb); }
char yparse_mock_fmedium (int n, uchar *a_verb) { return yparse_mock__wmedium ('f', n, a_verb); }



/*====================------------------------------------====================*/
/*===----                   mock test large model                     ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_LARGE______________o (void) {;}

char
yparse_mock_rlarge      (int n, uchar *a_verb)
{
   yPARSE_scanf (a_verb, "TidcO", NULL, s_terse, s_int, s_double, s_char, s_string);
   ystrlcpy (s_mocks [s_nmock].d_verb      , a_verb    , LEN_LABEL);
   ystrlcpy (s_mocks [s_nmock].d_terse     , s_terse   , LEN_TERSE);
   ystrlcpy (s_mocks [s_nmock].d_label     , s_label   , LEN_LABEL);
   s_mocks [s_nmock].d_float   = *s_float;
   s_mocks [s_nmock].d_double  = *s_double;
   s_mocks [s_nmock].d_char    = *s_char;
   s_mocks [s_nmock].d_int     = *s_int;
   s_mocks [s_nmock].d_long    = *s_long;
   s_mocks [s_nmock].d_exp     = *s_exp;
   ystrlcpy (s_mocks [s_nmock].d_desc      , s_desc    , LEN_DESC);
   ystrlcpy (s_mocks [s_nmock].d_string    , s_string  , LEN_RECD);
   ++s_nmock;
   return 0;
}

char
yparse_mock__wlarge      (char a_fancy, int n, uchar *a_verb)
{
   int         i           =    0;
   int         c           =    0;
   for (i = 0; i < MAX_MOCK; ++i) {
      if (strcmp (s_mocks [i].d_verb, a_verb) != 0)  continue;
      if (a_fancy == 'f')  yPARSE_vprintf (c , a_verb, s_mocks [i].d_terse, s_mocks [i].d_label, s_mocks [i].d_float, s_mocks [i].d_double, s_mocks [i].d_char, s_mocks [i].d_int, s_mocks [i].d_long, s_mocks [i].d_exp, s_mocks [i].d_desc, s_mocks [i].d_string);
      else                 yPARSE_vprintf (-1, a_verb, s_mocks [i].d_terse, s_mocks [i].d_label, s_mocks [i].d_float, s_mocks [i].d_double, s_mocks [i].d_char, s_mocks [i].d_int, s_mocks [i].d_long, s_mocks [i].d_exp, s_mocks [i].d_desc, s_mocks [i].d_string);
      ++c;
   }
   return c;
}

char yparse_mock_wlarge  (int n, uchar *a_verb) { return yparse_mock__wlarge ('-', n, a_verb); }
char yparse_mock_flarge  (int n, uchar *a_verb) { return yparse_mock__wlarge ('f', n, a_verb); }



/*====================------------------------------------====================*/
/*===----                      mock test exim                          ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK_EXIM_______________o (void) {;}

char
yparse_mock_writer      (void)
{
   yPARSE_vprintf   (-1, "macro"        , 'A', 32726, "jub jub"       , 3.1416, "hey"          );
   ystrlcpy (s_mocks [s_nmock++].d_recd, G_qout.qu_recd, LEN_RECD);
   yPARSE_vprintf   (-1, "macro"        , 'z',    12, "testing"       , 14.46 , "hey back"     );
   ystrlcpy (s_mocks [s_nmock++].d_recd, G_qout.qu_recd, LEN_RECD);
   yPARSE_vprintf   (-1, "macro"        , 'f', -4922, "another string", 186.0 , "hey one last" );
   ystrlcpy (s_mocks [s_nmock++].d_recd, G_qout.qu_recd, LEN_RECD);
   return 0;
}

char
yparse_mock_reader      (void)
{
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   DEBUG_YPARSE  yLOG_value   ("s_nmock"   , s_nmock);
   yPARSE_scanf    ("macro", "ciTfO", &(s_mocks[s_nmock].d_char), &(s_mocks[s_nmock].d_int), &(s_mocks[s_nmock].d_label), &(s_mocks[s_nmock].d_float), &(s_mocks[s_nmock].d_desc));
   DEBUG_YPARSE  yLOG_info    ("recd"      , G_qin.qu_recd);
   ystrlcpy (s_mocks [s_nmock++].d_recd, G_qin.qu_recd, LEN_RECD);
   DEBUG_YPARSE  yLOG_value   ("s_nmock"   , s_nmock);
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                        mock testing                          ----===*/
/*====================------------------------------------====================*/
static void      o___MOCK____________________o (void) {;}

/*> tMOCK       g_mocks     [10];                                                     <*/
/*> int         g_nmock     = 0;                                                      <*/

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse_mock__unit       (char *a_question, int a_num)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                                                                                                                                                       <* 
    *> char        rc          =    0;                                                                                                                                                                                <* 
    *> char        t           [LEN_RECD];                                                                                                                                                                            <* 
    *> /+---(preprare)-----------------------+/                                                                                                                                                                       <* 
    *> ystrlcpy  (yparse_print, "MOCK unit        : question not understood", LEN_FULL);                                                                                                                        <* 
    *> /+---(answer)------------------------------------------+/                                                                                                                                                      <* 
    *> if      (strcmp (a_question, "count"    ) == 0) {                                                                                                                                                              <* 
    *>    sprintf (yparse_print, "MOCK count     : %2d", g_nmock);                                                                                                                                             <* 
    *> }                                                                                                                                                                                                              <* 
    *> else if (strcmp (a_question, "recd"     ) == 0) {                                                                                                                                                              <* 
    *>    sprintf (yparse_print, "MOCK recd   %2d : %2d[%s]", a_num, strlen (g_mocks [a_num].recd), g_mocks [a_num].recd);                                                                                     <* 
    *> }                                                                                                                                                                                                              <* 
    *> else if (strcmp (a_question, "detail"   ) == 0) {                                                                                                                                                              <* 
    *>    sprintf (yparse_print, "MOCK detail %2d : %c %5d %-20.20s %11.5f %s", a_num, g_mocks [a_num].x_ch, g_mocks [a_num].x_int, g_mocks [a_num].x_str, g_mocks [a_num].x_float, g_mocks [a_num].x_str2);   <* 
    *> }                                                                                                                                                                                                              <* 
    *> /+---(complete)----------------------------------------+/                                                                                                                                                      <* 
    *> return yparse_print;                                                                                                                                                                                    <*/
}

