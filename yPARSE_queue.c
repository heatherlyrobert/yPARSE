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



typedef     struct stat       tSTAT;



/*====================------------------------------------====================*/
/*===----                       program level                          ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;};

char
yparse_queue__wipe      (tQUEUE *a_queue, char a_type)
{  /*---(design notes)-------------------*/
   /*
    *   * = everything
    *   i = init
    *   r = reset
    *   p = purge
    *
    *
    *
    */
   /*---(locals)-----------+-----+-----+-*/
   tFIELD     *x_curr      = NULL;
   /*---(naming)-------------------------*/
   if (a_type != 0 && strchr ("*"   , a_type) != 0) {
      a_queue->qu_dir      =  '-';
      strcpy (a_queue->qu_label, "");
   }
   /*---(handler)------------------------*/
   if (a_type != 0 && strchr ("*i"  , a_type) != 0) {
      a_queue->qu_handler  = NULL;
   }
   /*---(master data)--------------------*/
   if (a_type != 0 && strchr ("*ipr", a_type) != 0) {
      a_queue->qu_iverb    =   -1;
      strcpy (a_queue->qu_verb, "");
      strcpy (a_queue->qu_spec, "");
      a_queue->qu_nspec    =    0;
      a_queue->qu_good     =  '-';
      a_queue->qu_hidden   =  '-';
   }
   /*---(file)---------------------------*/
   if (a_type != 0 && strchr ("*i"  , a_type) != 0) {
      strcpy (a_queue->qu_loc, "");
      a_queue->qu_file     = NULL;
   }
   /*---(statistics)---------------------*/
   if (a_type != 0 && strchr ("*ir" , a_type) != 0) {
      a_queue->qu_nfull    =    0;
      a_queue->qu_nused    =    0;
      a_queue->qu_ncurr    =    0;
   }
   /*---(record)-------------------------*/
   if (a_type != 0 && strchr ("*ipr", a_type) != 0) {
      ystrlcpy (a_queue->qu_recd , ""     , LEN_RECD);
      a_queue->qu_len      =    0;
      a_queue->qu_nfield   =    0;
   }
   /*---(fields)-------------------------*/
   if (a_type != 0 && strchr ("pr", a_type) != 0) {
      x_curr = a_queue->qu_head;
      while (x_curr != NULL) {
         yparse_queue_dequeue (a_queue, NULL);
         x_curr = a_queue->qu_head;
      }
   }
   /*---(field counters)-----------------*/
   if (a_type != 0 && strchr ("*ipr", a_type) != 0) {
      a_queue->qu_head     = NULL;
      a_queue->qu_tail     = NULL;
      a_queue->qu_count    =    0;
      a_queue->qu_first    =   -1;
      a_queue->qu_last     =   -1;
      a_queue->qu_curr     =    0;
   }
   /*---(complete)-----------------------*/
   return 1;
}

char yparse_queue_purge      (tQUEUE *a_queue) { return yparse_queue__wipe (a_queue, 'p'); }
char yparse_queue_reset      (tQUEUE *a_queue) { return yparse_queue__wipe (a_queue, 'r'); }

char
yparse_queue_init       (tQUEUE *a_queue, char a_dir, char a_label [LEN_SHORT])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(defense)------------------------*/
   --rce;  if (a_queue == NULL)                                  return rce;
   /*---(purge everything)---------------*/
   yparse_queue__wipe (a_queue, '*');
   /*---(defense)------------------------*/
   --rce;  if (a_dir   == 0    || strchr ("IO", a_dir) == NULL)  return rce;
   --rce;  if (a_label == NULL || a_label [0] == '\0')           return rce;
   /*---(master data)--------------------*/
   a_queue->qu_dir      = a_dir;
   ystrlcpy (a_queue->qu_label, a_label, LEN_SHORT);
   /*---(complete)-----------------------*/
   return 1;
}



/*====================------------------------------------====================*/
/*===----                        access to files                       ----===*/
/*====================------------------------------------====================*/
static void      o___ACCESS__________________o (void) {;};

char
yparse_queue_defense    (tQUEUE *a_queue, char a_action, char r_error [LEN_FULL])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         l           =    0;
   char        x_error     [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_error  != NULL)  strcpy (r_error, "");
   /*---(config check)-------------------*/
   DEBUG_YPARSE  yLOG_schar   (myPARSE.my_ready);
   --rce;  if (myPARSE.my_ready != 'y')  {
      sprintf (x_error, "yPARSE is NOT READY, must first call yPARSE_config ()");
      if (r_error  != NULL)  ystrlcpy (r_error, x_error, LEN_FULL);
      DEBUG_YPARSE  yLOG_snote   (x_error);
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(queue check)--------------------*/
   DEBUG_YPARSE  yLOG_spoint  (a_queue);
   --rce;  if (a_queue == NULL) {
      sprintf (x_error, "queue is NOT READY, must first call yPARSE_config ()");
      if (r_error  != NULL)  ystrlcpy (r_error, x_error, LEN_FULL);
      DEBUG_YPARSE  yLOG_snote   (x_error);
      DEBUG_YPARSE  yLOG_snote   ("null queue");
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(queue action)-------------------*/
   DEBUG_YPARSE  yLOG_spoint  (a_action);
   --rce;  if (a_action == 0 || strchr ("<>´", a_action) == NULL) {
      DEBUG_YPARSE  yLOG_snote   ("queue action not understood, <=in, >=out, or ´=neither only");
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(quick-out)----------------*/
   if (a_action == '´') {
      DEBUG_YPARSE  yLOG_snote   ("just a simple check");
      DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
      return 0;
   }
   /*---(check direction)----------*/
   DEBUG_YPARSE  yLOG_schar   (a_queue->qu_dir);
   --rce;  if (a_queue->qu_dir == 0 || strchr ("IO", a_queue->qu_dir) == NULL) {
      DEBUG_YPARSE  yLOG_snote   ("queue direction not legal");
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(queue label check)--------------*/
   DEBUG_YPARSE  yLOG_snote   (a_queue->qu_label);
   l = ystrllen (a_queue->qu_label, LEN_SHORT);
   DEBUG_YPARSE  yLOG_sint    (l);
   --rce;  if (l <= 0  || l >= LEN_SHORT) {
      DEBUG_YPARSE  yLOG_snote   ("file label empty or too long (>4 char)");
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(check loc/file)-----------*/
   DEBUG_YPARSE  yLOG_snote   (a_queue->qu_loc);
   DEBUG_YPARSE  yLOG_spoint  (a_queue->qu_file);
   /*---(check input)--------------*/
   --rce;  if (a_action == '<') {
      if (strcmp (a_queue->qu_loc, "") != 0) {
         DEBUG_YPARSE  yLOG_snote   ("file loc already filled");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
      if (a_queue->qu_file != NULL) {
         DEBUG_YPARSE  yLOG_snote   ("file already open");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(check output)-------------*/
   --rce;  if (a_action == '>') {
      if (strcmp (a_queue->qu_loc, "") == 0) {
         DEBUG_YPARSE  yLOG_snote   ("file location is empty");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
      if (a_queue->qu_file == NULL) {
         DEBUG_YPARSE  yLOG_snote   ("file already closed");
         DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)-----------------*/
   DEBUG_YPARSE  yLOG_snote   ("data apropiate");
   DEBUG_YPARSE  yLOG_sexit   (__FUNCTION__);
   return 1;
}

char         /*-> open file for reading and prep -----[ leaf   [ge.723.023.20]*/ /*-[01.0000.013.!]-*/ /*-[--.---.---.--]-*/
yparse_queue_open       (tQUEUE *a_queue, char a_name [LEN_PATH])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_type      = YENV_NONE;
   char        x_dir       [LEN_SHORT] = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_defense (a_queue, '<', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL || a_name [0] == '\0') {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("a_name"    , a_name);
   /*---(check for special files)--------*/
   --rce;  switch (a_queue->qu_dir) {
   case 'I'  :
      DEBUG_YPARSE  yLOG_note    ("openning for input/reading");
      ystrlcpy (x_dir, "rt", LEN_LABEL);
      if (strcmp ("stdin"  , a_name) == 0) {
         ystrlcpy (a_queue->qu_loc, a_name, LEN_PATH);
         a_queue->qu_file  = stdin;
         DEBUG_YPARSE  yLOG_note    ("stdin is ready");
         DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
         return 2;
      }
      break;
   case 'O'  :
      DEBUG_YPARSE  yLOG_note    ("openning for output/writing");
      ystrlcpy (x_dir, "wt", LEN_LABEL);
      if (strcmp ("stdout" , a_name) == 0) {
         ystrlcpy (a_queue->qu_loc, a_name, LEN_PATH);
         a_queue->qu_file  = stdout;
         DEBUG_YPARSE  yLOG_note    ("stdout is ready");
         DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
         return 3;
      }
      if (strcmp ("unit"   , a_name) == 0) {
         ystrlcpy (a_queue->qu_loc, a_name, LEN_PATH);
         a_queue->qu_file  = NULL;
         DEBUG_YPARSE  yLOG_note    ("unit-testing null file is ready");
         DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
         return 4;
      }
      break;
   }
   /*---(verify file and type)-----------*/
   x_type = yENV_exists (a_name);
   DEBUG_YPARSE  yLOG_char    ("exists"    , x_type);
   --rce;  if (x_type < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_char    ("x_type"    , x_type);
   --rce;  switch (x_type) {
   case YENV_DIR  :
   case YENV_BLOCK: case YENV_CHAR : case YENV_IPSOC: case YENV_PIPE :
   case YENV_WTF  :
      DEBUG_YPARSE  yLOG_note    ("found a specialty filesystem type");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
      break;
   case YENV_REG  : case YENV_HARD : case YENV_SYM  :
      DEBUG_YPARSE  yLOG_note    ("found regular file, hardlink, or symlink");
      break;
   case YENV_NONE :
      DEBUG_YPARSE  yLOG_note    ("no file found");
      break;
   }
   /*---(check status)-------------------*/
   --rce;  if (a_queue->qu_dir == 'I') {
      if (x_type == YENV_NONE) {
         DEBUG_YPARSE  yLOG_note    ("input file does not exist");
         DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      } else {
         DEBUG_YPARSE  yLOG_note    ("input file exists");
      }
   } else {
      if (x_type == YENV_NONE) {
         DEBUG_YPARSE  yLOG_note    ("ouput file does not exist, will create");
      } else {
         DEBUG_YPARSE  yLOG_note    ("ouput file exists, will overwrite");
      }
   }
   /*---(open file)----------------------*/
   a_queue->qu_file = fopen (a_name, x_dir);
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , a_queue->qu_file);
   --rce;  if (a_queue->qu_file == NULL) {
      DEBUG_YPARSE  yLOG_note    ("file could not be openned");
      strcpy (a_queue->qu_loc, "");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------*/
   ystrlcpy (a_queue->qu_loc, a_name, LEN_PATH);
   /*---(complete)-----------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}

char         /*-> close file for reading and wrap ----[ leaf   [ge.411.011.20]*/ /*-[01.0000.013.!]-*/ /*-[--.---.---.--]-*/
yparse_queue_close      (tQUEUE *a_queue)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_defense (a_queue, '>', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check for pipes)----------------*/
   if (strcmp ("stdin" , a_queue->qu_loc) == 0) {
      DEBUG_YPARSE  yLOG_note    ("deassigning stdin (not close)");
      a_queue->qu_file = NULL;
      strcpy (a_queue->qu_loc, "");
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return 2;
   }
   if (strcmp ("stdout", a_queue->qu_loc) == 0) {
      DEBUG_YPARSE  yLOG_note    ("deassigning stdout (not close)");
      a_queue->qu_file = NULL;
      strcpy (a_queue->qu_loc, "");
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return 3;
   }
   if (strcmp ("unit"  , a_queue->qu_loc) == 0) {
      DEBUG_YPARSE  yLOG_note    ("deassigning unit (not close)");
      a_queue->qu_file = NULL;
      strcpy (a_queue->qu_loc, "");
      DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
      return 4;
   }
   /*---(flush)--------------------------*/
   DEBUG_YPARSE  yLOG_char    ("qu_dir"     , a_queue->qu_dir);
   if (a_queue->qu_dir == 'O') {
      DEBUG_YPARSE  yLOG_note    ("flushing output");
      fflush (a_queue->qu_file);
   }
   /*---(close file)---------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , a_queue->qu_file);
   fclose  (a_queue->qu_file);
   strcpy (a_queue->qu_loc, "");
   a_queue->qu_file = NULL;
   DEBUG_YPARSE  yLOG_point   ("qu_file"    , a_queue->qu_file);
   /*---(complete)-----------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                      variadic support                        ----===*/
/*====================------------------------------------====================*/
static void      o___VARIADIC________________o (void) {;};

char
yparse_queue_beg        (tQUEUE *a_queue, char a_label [LEN_TERSE], char a_verb [LEN_LABEL], char a_speclist [LEN_TITLE], char r_speclist [LEN_TITLE], char r_refmask [LEN_TITLE], char *r_temp)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_speclist  [LEN_TITLE] = "";
   char        x_refmask   [LEN_TITLE] = "";
   char        x_temp      =  '-';
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_speclist != NULL)  strcpy (r_speclist, "");
   if (r_refmask  != NULL)  strcpy (r_refmask , "");
   if (r_temp     != NULL)  *r_temp = '-';
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   --rce;  if (a_verb  == NULL || a_verb  [0] == '\0') {
      YPARSE_NOISY  yURG_err     ('f', "%s was provided a null/empty verb", a_label);
      rc = yparse_queue_purge   (a_queue);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("a_verb"    , a_verb);
   DEBUG_YPARSE   yLOG_point   ("a_speclist", a_speclist);
   /*---(search for handler)-------------*/
   rc = yparse_verb_by_name (a_verb, /*1*/ x_speclist, x_refmask, NULL, /*2*/ NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("by_name"   , rc);
   DEBUG_YPARSE   yLOG_info    ("x_speclist", x_speclist);
   DEBUG_YPARSE   yLOG_info    ("x_refmask" , x_refmask);
   /*---(check existing handler)---------*/
   --rce;  if (rc >= 0)  {
      if (a_speclist == NULL) {
         DEBUG_YPARSE   yLOG_note    ("using existing verb and speclist");
      } else {
         DEBUG_YPARSE   yLOG_note    ("using existing verb BUT NEW speclist");
         rc = yPARSE_handler_max (NULL, /*1*/ a_verb, a_speclist, NULL, /*2*/  -2, NULL, NULL, 0.0, /*3*/ NULL, NULL);
         DEBUG_YPARSE   yLOG_value   ("max"       , rc);
         if (rc >= 0) {
            ystrlcpy (x_speclist, a_speclist, LEN_TITLE);
         } else {
            YPARSE_NOISY  yURG_err     ('f', "%s can not update verb å%sæ speclist", a_label, a_verb);
            rc = yparse_queue_purge   (a_queue);
            DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
      }
   }
   /*---(create a temp handler)----------*/
   else {
      DEBUG_YPARSE   yLOG_note    ("must create a temporary haudler");
      x_temp = 'y';
      rc = yparse_handler_temp (a_verb, a_speclist);
      DEBUG_YPARSE   yLOG_value   ("temp"      , rc);
      if (rc >= 0) {
         rc = yparse_verb_by_name (a_verb, /*1*/ x_speclist, x_refmask, NULL, /*2*/ NULL, NULL, NULL, NULL, /*3*/ NULL, NULL, NULL);
         DEBUG_YPARSE   yLOG_value   ("by_name"   , rc);
         if (rc < 0) {
            YPARSE_NOISY  yURG_err     ('f', "%s can not locate new temp verb å%sæ", a_label, a_verb);
            if (x_temp == 'y')   yparse_handler_remove (a_verb);
            rc = yparse_queue_purge   (a_queue);
            DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
      } else {
         YPARSE_NOISY  yURG_err     ('f', "%s can not create temp verb å%sæ", a_label, a_verb);
         if (x_temp == 'y')   yparse_handler_remove (a_verb);
         rc = yparse_queue_purge   (a_queue);
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   DEBUG_YPARSE   yLOG_info    ("x_speclist", x_speclist);
   DEBUG_YPARSE   yLOG_info    ("x_refmask" , x_refmask);
   /*---(handle trouble)-----------------*/
   DEBUG_YPARSE   yLOG_value   ("handler"   , rc);
   DEBUG_YPARSE   yLOG_char    ("x_temp"    , x_temp);
   --rce;  if (rc < 0)  {
      YPARSE_NOISY  yURG_err     ('f', "%s can not find or create temp verb å%sæ", a_label, a_verb);
      rc = yparse_queue_purge   (a_queue);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check speclist)-----------------*/
   DEBUG_YPARSE   yLOG_point   ("x_speclist", x_speclist);
   --rce;  if (x_speclist  == NULL || x_speclist  [0] == '\0') {
      YPARSE_NOISY  yURG_err     ('f', "verb provided a null/empty speclist");
      if (x_temp == 'y')   yparse_handler_remove (a_verb);
      rc = yparse_queue_purge   (a_queue);
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_speclist != NULL)  ystrlcpy (r_speclist, x_speclist, LEN_TITLE);
   if (r_refmask  != NULL)  ystrlcpy (r_refmask , x_refmask , LEN_TITLE);
   if (r_temp     != NULL)  *r_temp = x_temp;
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
yparse_queue_enverb     (tQUEUE *a_queue, char a_verb [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =   -1;
   char        x_spec      [LEN_TITLE] = "";
   void       *x_reader    = NULL;
   void       *x_writer    = NULL;
   char        x_verb      [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(defense on queue)---------------*/
   DEBUG_YPARSE   yLOG_point   ("a_queue"   , a_queue);
   --rce;  if (a_queue == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   rc = yparse_queue_purge   (a_queue);
   DEBUG_YPARSE  yLOG_value   ("purge"     , rc);
   --rce;  if (rc < 0)  {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense on queue)---------------*/
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   --rce;  if (a_verb  == NULL || a_verb [0] == '\0') {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("a_verb"    , a_verb);
   /*---(find verb)----------------------*/
   n = yparse_verb__search (a_verb, -1, -1, /*1*/ NULL, x_spec, NULL, NULL, /*2*/ &x_reader, &x_writer, NULL, NULL, /*3*/ NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("n"         , n);
   --rce;  if (n < 0) {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update queue)-------------------*/
   DEBUG_YPARSE   yLOG_note    ("updating queue data");
   a_queue->qu_iverb = n;
   ystrlcpy (a_queue->qu_verb, a_verb, LEN_LABEL);
   ystrlcpy (a_queue->qu_spec, x_spec, LEN_TITLE);
   a_queue->qu_nspec = strlen (x_spec);
   if (a_queue->qu_dir == 'I')  a_queue->qu_handler = x_reader;
   if (a_queue->qu_dir == 'O')  a_queue->qu_handler = x_writer;
   /*---(enqueue)------------------------*/
   sprintf (x_verb, "%-12.12s"  , a_verb);
   rc = yparse_queue_enqueue (a_queue, x_verb);
   DEBUG_YPARSE  yLOG_value   ("enqueue"   , rc);
   if (rc < 0) {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rc);
      return rc;
   }
   /*---(mark good)----------------------*/
   a_queue->qu_good = 'y';
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return n;
}

char
yparse_queue_deverb     (tQUEUE *a_queue, char a_verb [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        n           =   -1;
   char        x_spec      [LEN_TITLE] = "";
   void       *x_reader    = NULL;
   void       *x_writer    = NULL;
   char        x_verb      [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(defense on queue)---------------*/
   DEBUG_YPARSE   yLOG_point   ("a_queue"   , a_queue);
   --rce;  if (a_queue == NULL) {
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense)------------------------*/
   DEBUG_YPARSE   yLOG_point   ("a_verb"    , a_verb);
   --rce;  if (a_verb  == NULL || a_verb [0] == '\0') {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE   yLOG_info    ("a_verb"    , a_verb);
   /*---(handle verb)--------------------*/
   rc = yparse_queue_dequeue (&G_qin, x_verb);
   DEBUG_YPARSE  yLOG_value   ("dequeue"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("x_verb"    , x_verb);
   --rce;  if (strcmp (a_verb, x_verb) != 0) {
      DEBUG_YPARSE  yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(find verb)----------------------*/
   n = yparse_verb_by_name (a_verb, /*1*/ x_spec, NULL, NULL, /*2*/ &x_reader, &x_writer, NULL, NULL, /*3*/ NULL, NULL, NULL);
   DEBUG_YPARSE   yLOG_value   ("n"         , n);
   --rce;  if (n < 0) {
      a_queue->qu_good = 'n';
      DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update queue)-------------------*/
   DEBUG_YPARSE   yLOG_note    ("updating queue data");
   a_queue->qu_iverb = n;
   ystrlcpy (a_queue->qu_verb, a_verb, LEN_LABEL);
   ystrlcpy (a_queue->qu_spec, x_spec, LEN_TITLE);
   a_queue->qu_nspec = strlen (x_spec);
   if (a_queue->qu_dir == 'I')  a_queue->qu_handler = x_reader;
   if (a_queue->qu_dir == 'O')  a_queue->qu_handler = x_writer;
   /*---(mark good)----------------------*/
   a_queue->qu_good = 'y';
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return n;
}

char
yparse_queue_enqueue    (tQUEUE *a_queue, char a_data [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tFIELD     *x_new       = NULL;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = yparse_queue_defense   (a_queue, '´', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_point   ("a_data"    , a_data);
   --rce;  if (a_data == NULL || a_data [0] == '\0') {
      DEBUG_YPARSE  yLOG_note    ("null/empty item");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_YPARSE  yLOG_info    ("a_data"    , a_data);
   /*---(full queue)---------------------*/
   DEBUG_YPARSE  yLOG_value   ("qu_last"    , a_queue->qu_last);
   --rce;  if (a_queue->qu_last >= MAX_FIELD)  {
      DEBUG_YPARSE  yLOG_note    ("already full");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create)-------------------------*/
   rc = yENV_new ("field", sizeof (tFIELD), &x_new, NULL, '-', NULL);
   DEBUG_YPARSE  yLOG_value   ("new"       , rc);
   DEBUG_YPARSE  yLOG_point   ("x_new"     , x_new);
   --rce;  if (rc < 0 || x_new == NULL) {
      DEBUG_YPARSE  yLOG_note    ("malloc failed");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(ground pointers)----------------*/
   x_new->fe_next = NULL;
   x_new->fe_prev = NULL;
   /*---(attatch)------------------------*/
   if (a_queue->qu_head == NULL) {
      DEBUG_YPARSE  yLOG_note    ("first");
      a_queue->qu_head   = x_new;
      a_queue->qu_tail   = x_new;
   } else  {
      DEBUG_YPARSE  yLOG_note    ("append");
      a_queue->qu_tail->fe_next = x_new;
      x_new->fe_prev    = a_queue->qu_tail;
      a_queue->qu_tail   = x_new;
   }
   /*---(update counters)----------------*/
   ++a_queue->qu_count;
   DEBUG_YPARSE  yLOG_value   ("qu_count"   , a_queue->qu_count);
   ++a_queue->qu_last;
   DEBUG_YPARSE  yLOG_value   ("qu_last"    , a_queue->qu_last);
   if (a_queue->qu_first <  0) a_queue->qu_first = 0;
   if (a_queue->qu_count == 1) a_queue->qu_first = a_queue->qu_last;
   DEBUG_YPARSE  yLOG_value   ("qu_first"   , a_queue->qu_first);
   /*---(populate)-----------------------*/
   DEBUG_YPARSE  yLOG_note    ("populate");
   x_new->fe_seq  = a_queue->qu_last;
   x_new->fe_data = strdup (a_data);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}

char         /*-> remove item from front of queue ----[ leaf   [fe.A43.223.40]*/ /*-[11.0000.020.!]-*/ /*-[--.---.---.--]-*/
yparse_queue_dequeue    (tQUEUE *a_queue, char r_data [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tFIELD     *x_save      = NULL;
   /*---(header)-------------------------*/
   DEBUG_YPARSE  yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_data != NULL)  strcpy (r_data, "");
   /*---(defense)------------------------*/
   rc = yparse_queue_defense   (a_queue, '´', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(empty queue)--------------------*/
   DEBUG_YPARSE  yLOG_value   ("qu_count"   , a_queue->qu_count);
   --rce;  if (a_queue->qu_count <= 0) {
      DEBUG_YPARSE  yLOG_note    ("empty, nothing to do");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(empty queue)--------------------*/
   DEBUG_YPARSE  yLOG_point   ("qu_head"    , a_queue->qu_head);
   --rce;  if (a_queue->qu_head == NULL)  {
      DEBUG_YPARSE  yLOG_note    ("empty queue");
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(copy and clear)-----------------*/
   if (r_data != NULL)  ystrlcpy (r_data, a_queue->qu_head->fe_data, LEN_RECD);
   if (a_queue->qu_head->fe_data != NULL) {
      DEBUG_YPARSE  yLOG_note    ("free item");
      free (a_queue->qu_head->fe_data);
   }
   /*---(single entry)-------------------*/
   if (a_queue->qu_tail == a_queue->qu_head) {
      DEBUG_YPARSE  yLOG_note    ("single item");
      free (a_queue->qu_head);
      a_queue->qu_tail  = a_queue->qu_head = NULL;
   }
   /*---(multi entry)--------------------*/
   else {
      DEBUG_YPARSE  yLOG_note    ("multiple items");
      x_save  = a_queue->qu_head->fe_next;
      x_save->fe_prev = NULL;
      free (a_queue->qu_head);
      a_queue->qu_head  = x_save;
   }
   /*---(update counters)----------------*/
   --a_queue->qu_count;
   DEBUG_YPARSE  yLOG_value   ("qu_count"   , a_queue->qu_count);
   DEBUG_YPARSE  yLOG_value   ("qu_last"    , a_queue->qu_last);
   if (a_queue->qu_count > 0)  ++a_queue->qu_first;
   DEBUG_YPARSE  yLOG_value   ("qu_first"   , a_queue->qu_first);
   /*---(complete)-----------------------*/
   DEBUG_YPARSE  yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yparse_queue_end        (tQUEUE *a_queue, char a_label [LEN_TERSE], char a_verb [LEN_LABEL], char a_temp)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_YPARSE   yLOG_enter   (__FUNCTION__);
   /*---(remove temp verb)---------------*/
   DEBUG_YPARSE   yLOG_char    ("x_temp"    , a_temp);
   if (a_temp == 'y') {
      DEBUG_YPARSE   yLOG_note    ("must remove temp verb");
      rc = yparse_handler_remove (a_verb);
      DEBUG_YPARSE   yLOG_value   ("remove"    , rc);
      --rce;  if (rc < 0)  {
         YPARSE_NOISY  yURG_err     ('f', "%s cound not remove temp verb å%sæ", a_label, a_verb);
         rc = yparse_queue_purge   (a_queue);
         DEBUG_YPARSE   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(update queue)----------------*/
      a_queue->qu_iverb = -1;
   }
   /*---(complete)-----------------------*/
   DEBUG_YPARSE   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                         searching methods                    ----===*/
/*====================------------------------------------====================*/
static void      o___SEARCH__________________o (void) {;};

char
yparse_queue_count      (tQUEUE *a_queue)
{
   char        rc          =    0;
   rc = yparse_queue_defense   (a_queue, '´', NULL);
   if (rc < 0)  return rc;
   return a_queue->qu_count;
}

char 
yparse_queue__search    (tQUEUE *a_queue, char a_dir, char a_seq, tFIELD **r_field, char r_data [LEN_RECD], char d_entry [LEN_FULL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    1;
   char        n           =    0;
   char        c           =    0;
   tFIELD     *x_field     = NULL;
   /*---(header)-------------------------*/
   DEBUG_YDLST  yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_field != NULL)  *r_field  = NULL;
   if (r_data  != NULL)  strcpy (r_data , "");
   if (d_entry != NULL)  ystrlcpy (d_entry, yparse_queue_empty (), LEN_FULL);
   /*---(defense)------------------------*/
   rc = yparse_queue_defense   (a_queue, '´', NULL);
   DEBUG_YPARSE  yLOG_value   ("defense"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_YPARSE  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(quick-out)----------------------*/
   DEBUG_YPARSE  yLOG_value   ("qu_count"   , a_queue->qu_count);
   --rce;  if (a_queue->qu_count == 0) {
      if (d_entry != NULL)  strcpy (d_entry, "(empty)");
      DEBUG_YDLST   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(preparse)-----------------------*/
   n = a_queue->qu_curr;
   DEBUG_YDLST  yLOG_value   ("n"         , n);
   /*---(handle cursor)------------------*/
   DEBUG_YDLST  yLOG_char    ("a_dir"     , a_dir);
   DEBUG_YDLST  yLOG_value   ("a_seq"     , a_seq);
   --rce;  if (a_dir >  0) {
      DEBUG_YDLST  yLOG_note    ("requested cursoring");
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
         n = a_queue->qu_count - 1;
         break;
      default         :
         DEBUG_YDLST  yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(handle index)-------------------*/
   else if (a_seq >= 0) {
      DEBUG_YDLST  yLOG_note    ("requesed indexing");
      n = a_seq;
   }
   /*---(handle trouble)-----------------*/
   else {
      DEBUG_YDLST   yLOG_note    ("neither cursor or index");
      DEBUG_YDLST   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(handle endpoints)---------------*/
   DEBUG_YDLST  yLOG_value   ("n"         , n);
   --rce;  if (n < 0) {
      if (d_entry != NULL)  strcpy (d_entry, "(underflow)");
      a_queue->qu_curr = 0;
      DEBUG_YDLST   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (n >= MAX_FIELD) {
      if (d_entry != NULL)  strcpy (d_entry, "(overflow)");
      a_queue->qu_curr = a_queue->qu_count - 1;
      DEBUG_YDLST   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(find)---------------------------*/
   x_field = a_queue->qu_head;
   while (x_field != NULL) {
      DEBUG_YDLST  yLOG_info    ("fe_data", x_field->fe_data);
      if (c == n) {
         DEBUG_YDLST  yLOG_note    ("found it");
         break;
      }
      ++c;
      x_field = x_field->fe_next;
   }
   if (x_field == NULL) {
      if (d_entry != NULL)  strcpy (d_entry, "(n/a)");
      DEBUG_YDLST  yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(save-back)----------------------*/
   a_queue->qu_curr = n;
   if (r_field != NULL)  *r_field  = x_field;
   if (r_data  != NULL)  ystrlcpy (r_data , x_field->fe_data, LEN_RECD);
   if (d_entry != NULL)  ystrlcpy (d_entry, yparse_queue_entry (a_queue, x_field), LEN_FULL);
   /*---(complete)-----------------------*/
   DEBUG_YDLST  yLOG_exit    (__FUNCTION__);
   return 1;
}

char
yparse_queue_by_cursor  (tQUEUE *a_queue, char a_dir, tFIELD **r_field, char r_data [LEN_RECD], char d_entry [LEN_FULL])
{
   return yparse_queue__search (a_queue, a_dir, -1   , r_field, r_data, d_entry);
}

char
yparse_queue_by_seq     (tQUEUE *a_queue, char a_seq, tFIELD **r_field, char r_data [LEN_RECD], char d_entry [LEN_FULL])
{
   return yparse_queue__search (a_queue, -1   , a_seq, r_field, r_data, d_entry);
}

char
yparse_queue_top        (tQUEUE *a_queue, char r_data [LEN_RECD])
{
   return yparse_queue__search (a_queue, '['  , -1   , NULL, r_data, NULL);
}

char
yparse_queue_peek       (tQUEUE *a_queue, char a_seq, char r_data [LEN_RECD])
{
   return yparse_queue__search (a_queue, -1   , a_seq, NULL, r_data, NULL);
}



/*====================------------------------------------====================*/
/*===----                       debugging support                      ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING_______________o (void) {;};

char*
yparse_queue__entry     (tQUEUE *a_queue, tFIELD *a_field)
{
   /*---(locals)-----------+-----+-----+-*/
   char        x_seq       [LEN_SHORT] = "";
   char        x_curr      [LEN_DESC]  = "";
   char        x_prev      [LEN_DESC]  = "";
   char        x_next      [LEN_DESC]  = "";
   /*---(helpers)------------------------*/
   if (a_field ==  2)     return "seq  curr--------------------------  prev--------------------------  next--------------------------  Ï";
   if (a_field ==  1)     return "··-  ´·····························  ´·····························  ´·····························  Ï";
   /*---(defenses)-----------------------*/
   if (a_queue == NULL)   return "(null queue)";
   if (a_field == NULL)   return "(null)";
   /*---(prepare fields)-----------------*/
   ystrlcpy (x_seq  , yconv_padn_direct (a_field->fe_seq       ,  3, '†', '.', '?'), LEN_SHORT);
   ystrlcpy (x_curr , yconv_pad_direct  (a_field->fe_data      , 30, '‡', '@', '*'), LEN_DESC);
   if (a_field->fe_prev == NULL)  ystrlcpy (x_prev , yconv_pad_direct  (a_field->fe_prev         , 30, '‡', '@', '*'), LEN_DESC);
   else                           ystrlcpy (x_prev , yconv_pad_direct  (a_field->fe_prev->fe_data, 30, '‡', '@', '*'), LEN_DESC);
   if (a_field->fe_next == NULL)  ystrlcpy (x_next , yconv_pad_direct  (a_field->fe_next         , 30, '‡', '@', '*'), LEN_DESC);
   else                           ystrlcpy (x_next , yconv_pad_direct  (a_field->fe_next->fe_data, 30, '‡', '@', '*'), LEN_DESC);
   /*---(create output-------------------*/
   sprintf (yparse_print, "%-3.3s  %-30.30s  %-30.30s  %-30.30s  Ï", x_seq, x_curr, x_prev, x_next);
   /*---(complete)-----------------------*/
   return yparse_print;
}

char*  yparse_queue_titles (void)                              { return yparse_queue__entry (NULL,  2); }
char*  yparse_queue_empty  (void)                              { return yparse_queue__entry (NULL,  1); }
char*  yparse_queue_entry  (tQUEUE *a_queue, tFIELD *a_field)  { return yparse_queue__entry (a_queue, a_field); }



