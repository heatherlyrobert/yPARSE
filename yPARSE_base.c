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


/*--------- ----------- ----------- ----------- ------------------------------*/
tACCESSOR   myPARSE = {
   0, '-',
   YPARSE_MANUAL, NULL, YPARSE_ONETIME,
   '-', YPARSE_FIELDS, YPARSE_NOFILL,
   "", "", '-', 0
};

static      char        yPARSE_ver  [200] = "";

char yparse_print [LEN_RECD];



/*====================------------------------------------====================*/
/*===----                           utility                            ----===*/
/*====================------------------------------------====================*/
static void      o___UTILITY_________________o (void) {;}


char*      /* ---- : return library versioning information -------------------*/
yPARSE_version          (void)
{  /*---(design notes)-------------------*/
   /*
    *    123456789-12 123456789-12  1234 å>
    *    hepthaestus· [gcc·built·]  0.5n åall yparse_spec detailed functions unit-tested, variadic nextæ 
    */
   /*---(locals)-----------+-----+-----+-*/
   char        x_comp      [LEN_LABEL] = "";
   char        x_name      [LEN_LABEL] = "";
   /*---(compilier check)----------------*/
#if    __TINYC__ > 0
   strcpy (x_comp, "[tcc·built·]");
#elif  __HEPH__  > 0
   strcpy (x_comp, "[cbang·made]");
#elif  __GNUC__  > 0
   strcpy (x_comp, "[gcc·built·]");
#else
   strcpy (x_comp, "[··········]");
#endif
   /*---(format result)------------------*/
   snprintf (x_name, LEN_LABEL, "%s························", P_BASENAME);
   sprintf (yparse_print, "%-12.12s %-12.12s  %-4.4s å%sæ", x_name, x_comp, P_VERNUM, P_VERTXT);
   /*---(complete)-----------------------*/
   return yparse_print;
}



/*====================------------------------------------====================*/
/*===----                       program level                          ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char
yparse_init             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(specifications)-----------------*/
   rc = yparse_spec_init  (NULL);
   DEBUG_YPARSE  yLOG_value   ("spec"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(verbs)--------------------------*/
   rc = yparse_verb_init  ();
   DEBUG_YPARSE  yLOG_value   ("verb"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(in queue)-----------------------*/
   rc = yparse_in_init    ();
   DEBUG_YPARSE  yLOG_value   ("in"        , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(out queue)----------------------*/
   rc = yparse_out_init   ();
   DEBUG_YPARSE  yLOG_value   ("out"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(reuse)--------------------------*/
   rc = yparse_reuse_init ();
   DEBUG_YPARSE  yLOG_value   ("reuse"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char
yparse_wrap             (char a_type)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(reuse)--------------------------*/
   if (a_type == '*') {
      rc = yparse_reuse_wrap ();
      DEBUG_YPARSE  yLOG_value   ("reuse"     , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(out queue)----------------------*/
   rc = yparse_out_wrap ();
   DEBUG_YPARSE  yLOG_value   ("out"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(in queue)-----------------------*/
   rc = yparse_in_wrap ();
   DEBUG_YPARSE  yLOG_value   ("in"        , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(verbs)--------------------------*/
   if (a_type == '*') {
      rc = yparse_verb_wrap ();
      DEBUG_YPARSE  yLOG_value   ("verb"      , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(specifications)-----------------*/
   if (a_type == '*') {
      rc = yparse_spec_wrap  ();
      DEBUG_YPARSE  yLOG_value   ("spec"      , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(configuration)------------------*/
   if (a_type == '*') {
      rc = yparse_config_clear ();
      DEBUG_YPARSE  yLOG_value   ("config"    , rc);
      --rce;  if (rc < 0) {
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return RC_POSITIVE;
}

char yPARSE_close_all (void) { return yparse_wrap ('-'); }

char yPARSE_wrap      (void) { return yparse_wrap ('*'); }



/*====================------------------------------------====================*/
/*===----                        other general                         ----===*/
/*====================------------------------------------====================*/
static void      o___OTHER___________________o (void) {;}

char yPARSE_verber_stub      (int n, uchar *a_verb, char a_exist, void *a_handler) { return 0; }

char yPARSE_force            (void) { /* myPARSE.y_good = 'y'; */ return 0; }

char*      /*----: unit testing accessor for clean validation interface ------*/
yparse_base__unit       (char *a_question, int a_num)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   char        x_in        [LEN_HUND];
   char        x_out       [LEN_HUND];
   char        x_del       [LEN_TERSE];
   char        x_ver       [LEN_TERSE];
   /*---(preprare)-----------------------*/
   ystrlcpy  (yparse_print, "BASE unit        : question not understood", LEN_FULL);
   /*---(answer)------------------------------------------*/
   if      (strcmp (a_question, "ready"    ) == 0) {
      yPARSE_qin_info   (NULL, x_in , NULL, NULL, NULL, NULL);
      yPARSE_qout_info  (NULL, x_out, NULL, NULL);
      if      (strcmp (myPARSE.my_dellist, "§")    == 0)  strcpy (x_del, "field");
      else if (strcmp (myPARSE.my_dellist, "§(,)") == 0)  strcpy (x_del, "function");
      else if (strcmp (myPARSE.my_dellist, ""    ) == 0)  strcpy (x_del, "tradition");
      else if (strcmp (myPARSE.my_dellist, "")       == 0)  strcpy (x_del, "·····");
      else                                                  strcpy (x_del, "custom");
      if      (myPARSE.my_verber != NULL)  strcpy (x_ver, "SET");
      else                                strcpy (x_ver, "···");
      sprintf (yparse_print, "BASE ready     : %c  %c  %-3.3s  %c   å%-20.20sæ  å%-20.20sæ  %s", myPARSE.my_ready, myPARSE.my_verbs, x_ver, myPARSE.my_reusing, x_in, x_out, x_del);
   }
   /*---(complete)----------------------------------------*/
   return yparse_print;
}


