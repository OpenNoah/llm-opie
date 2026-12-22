/*
 * nmbuttonpics_p.h: the icon buttons' picture table. Each including object
 * gets its own copy (static), as in the vendor library: one in
 * nmicon2button.o, one in nmicon3button.o.
 */
#ifndef NMBUTTONPICS_P_H
#define NMBUTTONPICS_P_H

#include "nmcommondefs.h"

/* [E_ButtonFlag][normal, _clk, _gry] */
static const char *const s_buttonPics[24][3] = {
    { "/pics/np1000/dict/sync.png",
      "/pics/np1000/dict/users.png",
      "/pics/np1000/dict/lock.png" },
    { "/pics/np1000/dict/dui_att_example.png",
      "/pics/np1000/dict/dui_att_example_clk.png",
      "/pics/np1000/dict/dui_att_example_gry.png" },
    { "/pics/np1000/dict/dui_att_usage.png",
      "/pics/np1000/dict/dui_att_usage_clk.png",
      "/pics/np1000/dict/dui_att_usage_gry.png" },
    { "/pics/np1000/dict/dui_att_phrase.png",
      "/pics/np1000/dict/dui_att_phrase_clk.png",
      "/pics/np1000/dict/dui_att_phrase_gry.png" },
    { "/pics/np1000/dict/dui_att_sentence.png",
      "/pics/np1000/dict/dui_att_sentence_clk.png",
      "/pics/np1000/dict/dui_att_sentence_gry.png" },
    { "/pics/np1000/dict/dui_att_derivate.png",
      "/pics/np1000/dict/dui_att_derivate_clk.png",
      "/pics/np1000/dict/dui_att_derivate_gry.png" },
    { "/pics/np1000/dict/dui_att_wordroot.png",
      "/pics/np1000/dict/dui_att_wordroot_clk.png",
      "/pics/np1000/dict/dui_att_wordroot_gry.png" },
    { "/pics/np1000/dict/dui_att_class.png",
      "/pics/np1000/dict/dui_att_class_clk.png",
      "/pics/np1000/dict/dui_att_class_gry.png" },
    { "/pics/np1000/dict/dui_att_study.png",
      "/pics/np1000/dict/dui_att_study_clk.png",
      "/pics/np1000/dict/dui_att_study_gry.png" },
    { "/pics/np1000/dict/dui_att_phonetic.png",
      "/pics/np1000/dict/dui_att_phonetic_clk.png",
      "/pics/np1000/dict/dui_att_phonetic_gry.png" },
    { "/pics/np1000/dict/dui_att_bi_ling.png",
      "/pics/np1000/dict/dui_att_bi_ling_clk.png",
      "/pics/np1000/dict/dui_att_bi_ling_gry.png" },
    { "/pics/np1000/dict/dui_att_see.png",
      "/pics/np1000/dict/dui_att_see_clk.png",
      "/pics/np1000/dict/dui_att_see_gry.png" },
    { "/pics/np1000/dict/dui_att_pic.png",
      "/pics/np1000/dict/dui_att_pic_clk.png",
      "/pics/np1000/dict/dui_att_pic_gry.png" },
    { "/pics/np1000/dict/dui_att_bigfont.png",
      "/pics/np1000/dict/dui_att_bigfont_clk.png",
      "/pics/np1000/dict/dui_att_bigfont_gry.png" },
    { "/pics/np1000/dict/dui_att_compound.png",
      "/pics/np1000/dict/dui_att_compound_clk.png",
      "/pics/np1000/dict/dui_att_compound_gry.png" },
    { "/pics/np1000/dict/dui_att_synonym.png",
      "/pics/np1000/dict/dui_att_synonym_clk.png",
      "/pics/np1000/dict/dui_att_synonym_gry.png" },
    { "/pics/np1000/dict/dui_att_antonym.png",
      "/pics/np1000/dict/dui_att_antonym_clk.png",
      "/pics/np1000/dict/dui_att_antonym_gry.png" },
    { "/pics/np1000/dict/dui_att_discrimination.png",
      "/pics/np1000/dict/dui_att_discrimination_clk.png",
      "/pics/np1000/dict/dui_att_discrimination_gry.png" },
    { "/pics/np1000/dict/dui_att_wordbuilding.png",
      "/pics/np1000/dict/dui_att_wordbuilding_clk.png",
      "/pics/np1000/dict/dui_att_wordbuilding_gry.png" },
    { "/pics/np1000/dict/dui_att_chinese.png",
      "/pics/np1000/dict/dui_att_chinese_clk.png",
      "/pics/np1000/dict/dui_att_chinese_gry.png" },
    { "/pics/np1000/dict/dui_att_english.png",
      "/pics/np1000/dict/dui_att_english_clk.png",
      "/pics/np1000/dict/dui_att_english_gry.png" },
    { "/pics/np1000/dict/dui_att_compare.png",
      "/pics/np1000/dict/dui_att_compare_clk.png",
      "/pics/np1000/dict/dui_att_compare_gry.png" },
    { "/pics/np1000/dict/dui_att_exp.png",
      "/pics/np1000/dict/dui_att_exp_clk.png",
      "/pics/np1000/dict/dui_att_exp_gry.png" },
    { "/pics/np1000/dict/dui_att_idom.png",
      "/pics/np1000/dict/dui_att_idom_clk.png",
      "/pics/np1000/dict/dui_att_idom_gry.png" },
};

static const char *picName(int flag, int state)
{
    int s = state;
    if (flag == BTN_NONE || state == BTN_STATE_NONE) {
        flag = 0;
        s = 0;
    }
    return s_buttonPics[flag][s];
}

#endif
