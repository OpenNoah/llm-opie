/*
 * Noah NP1501 vendor layer of libmplayer.so (reconstruction).
 *
 * The vendor turned MPlayer 1.0rc1 into a shared library driven by an
 * embedding application (vainteract, engspirit, libAbstractLayer).  main()
 * was removed and its parts were cut into mplayer_* helper functions; the
 * playback part became PlayMp4MediaFile_(), run on a detached thread by
 * PlayMp4MediaFile()/PlayMp4MediaFileA().  The rest of this file is the
 * vendor's control API (pause/seek/stop polling the playback thread through
 * global flags) and frame save/restore helpers.
 *
 * This file is #included at the end of mplayer.c (RE: it needs mplayer.c's
 * static variables and functions; in the vendor binary all of it sits in
 * mplayer.o).
 *
 * Reconstructed from the vendor binary (disassembly/decompilation) and the
 * upstream main() it was cut from.  Vendor quirks and bugs are kept
 * literally and marked "RE:".
 */

#include <pthread.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>

/* display rectangle passed in by the applications: left, top, right, bottom */
typedef struct {
    int left, top, right, bottom;
} mp4_rect_t;

/* RE: the vendor additions in other files (ipu_outscale_rect, ipu_outValid_rect,
   ipu_image_setout, reset_fb_to_black in vo_fbdev.c; set_video_pic_fun in
   dec_video.c; Set_Display_pos in vf.c; demux_set_seekframe in demux_avi.c;
   stream_setXORcode in stream.c) are called without prototypes (implicit
   declarations), which affects code generation */

/* RE: these were locals of upstream main() */
int file_format=DEMUXER_TYPE_UNKNOWN;
int opt_exit = 0;
struct {double pts; vo_functions_t *vo;} vf_vo_data;

/* vendor globals */
int reclaim_mem_hight = 16384;
int play_maxvolume = 50;

void (*_mp4_callback)(int, int, char *);
pthread_t playthread;
int frmhandle;

int play_has_save_scr = 0;
int play_dismode = 0;
int play_setposmode = 0;
int play_setposmaxtime = 0;
int play_issetover = 0;
int is_second_setpos = 0;
int is_inching_switch = 0;
int is_has_save_scr = 0;
int is_no_pic_video = 0;
int was_getpic_flag = 0;
int was_setpic_flag = 0;
int isquickset = 0;
int was_paused = 0;		/* RE: was a local of upstream main() */
int was_paused_tmp = 0;
int was_paused_flag = 0;
int was_next_pre_flag = 0;
int was_playing_flag = 0;
int was_change_playmode = 0;
int was_setab_startpic = 0;
int play_curvolume = 0;
int play_setvolume = 0;
int Runfinished = 0;
int Runplayered = 0;
int Runsetplaypos = 0;
int PlayTimePos = 0;
int tmpsetn = 0;

mp4_rect_t play_disprect;
char play_filename[257];
mp4_rect_t play_factdisrc;

/* saved pictures for ChangePlayMode()/A-B repeat (320x240, 24 bpp) */
static unsigned char pic_buffer[4][0x38400];

void PlayMp4MediaFile_(void);
void mplayer_again_play(void);

int reclaim_mem(int kb)
{
    int n = reclaim_mem_hight;
    void *p;
    if (kb < reclaim_mem_hight)
        n = kb;
    p = malloc(n << 10);
    if (!p)
        return 0;
    memset(p, 1, n << 10);
    free(p);
    return n;
}

unsigned int get_free_mem(void)
{
    FILE *fp;
    unsigned long total, used, mfree, shared, buffers, cached;
    char line[80];
    unsigned int ret = 0;
    fp = fopen("/proc/meminfo", "r");
    if (fp) {
        fgets(line, sizeof(line), fp);
        fscanf(fp, "Mem: %lu %lu %lu %lu %lu %lu", &total, &used, &mfree,
               &shared, &buffers, &cached);
        fclose(fp);
        ret = mfree >> 10;
    }
    return ret;
}

void mplayer_stream_init(void)
{
  stream=NULL;
  demuxer=NULL;
  if (d_audio) {
    //free_demuxer_stream(d_audio);
    d_audio=NULL;
  }
  if (d_video) {
    //free_demuxer_stream(d_video);
    d_video=NULL;
  }
  sh_audio=NULL;
  sh_video=NULL;
}

void InsidePauseMp4Media(void)
{
      if (video_out && sh_video && vo_config_count)
	 video_out->control(VOCTRL_PAUSE, NULL);

      if (audio_out && sh_audio)
         audio_out->pause();	// pause audio, keep data if possible
}

int Mp4_CutDisp_w(void)
{
    return sh_video->disp_w;
}

int Mp4_CutDisp_h(void)
{
    return sh_video->disp_h;
}

void InitBackCallFun(void (*cb)(int, int, char *))
{
    _mp4_callback = cb;
    if (cb)
        cb(frmhandle, 0, "Cllback Is over");
}

void PauseMp4MediaA(void)
{
    osd_function = OSD_PAUSE;
    was_paused_flag = 1;
}

void ContinueMp4MediaPlayA(void)
{
    was_paused_flag = 0;
}

int IsMp4OnIdle(void)
{
    return !was_playing_flag;
}

/* current position in 1/10 s */
int PlayerGetPosition(void)
{
    if (sh_video)
        return sh_video->pts * 10.0;
    return -1;
}

/* RE: int function without return value (as in the vendor binary) */
int save_ab_start_mpi(void)
{
    was_setpic_flag = 1;
}

void ChangeValidRect(mp4_rect_t *r)
{
    int w, h;
    if (!r) {
        ipu_outValid_rect(0, 0, 0, 0);
        return;
    }
    if (r->right > 0) {
        w = r->right - r->left + 1;
        h = r->bottom - r->top + 1;
        if (w > 320) w = 320;
        if (h > 240) h = 240;
        if (w > 0 && h > 0) {
            ipu_outValid_rect(r->left, r->top, w, h);
            return;
        }
    }
    ipu_outValid_rect(0, 0, 0, 0);
}

int ChangePlayMode(int unused, int mode)
{
    int i;
    if (was_playing_flag && !was_paused_flag) {
        was_getpic_flag = 1;
        was_change_playmode = 1;
        play_dismode = mode;
        play_issetover = 0;
        for (i = 0; i < 61; i++) {
            usleep(100000);
            if (play_issetover)
                return 1;
        }
    }
    return 0;
}

int PlayerSetPlayPos(int pos)
{
    int i;
    tmpsetn = 0;
    PlayTimePos = pos;
    Runsetplaypos = 1;
    was_paused_flag = 0;
    play_issetover = 0;
    for (i = 0; i < 81; i++) {
        usleep(100000);
        if (play_issetover)
            return PlayerGetPosition();
    }
    Runsetplaypos = 0;
    return -1;
}

int PauseMp4Media(void)
{
    int i;
    osd_function = OSD_PAUSE;
    was_paused_flag = 1;
    play_issetover = 0;
    usleep(100000);
    for (i = 0; i < 11; i++) {
        usleep(100000);
        if (play_issetover)
            break;
    }
    play_issetover = 0;
    return 1;
}

void Mp4_QuickBackword(void)
{
    int pos, i;
    if (!was_paused) {
        play_setposmode = 0;
        pos = PlayerGetPosition();
        if (pos > 200) {
            PlayTimePos = pos - 200;
            isquickset = 1;
            Runsetplaypos = 1;
            play_issetover = 0;
        } else
            play_issetover = 1;
        for (i = 0; i < 81; i++) {
            usleep(100000);
            if (play_issetover) {
                PlayerGetPosition();
                return;
            }
        }
        Runsetplaypos = 0;
    }
}

int PlayerSetPlayPosA(int mode, int pos, int maxtime)
{
    int i;
    if (mode == 0) {
        is_has_save_scr = 0;
        was_setab_startpic = 0;
        Runsetplaypos = pos != 0;
        play_setposmaxtime = 0;
        is_no_pic_video = 0;
        PlayTimePos = pos;
        ipu_image_setout(0);
    } else {
        switch (mode) {
        case 1:
        case 2:
            was_setab_startpic = 1;
            is_no_pic_video = mode == 1;
            break;
        case 3:
        case 4:
            is_no_pic_video = 0;
            was_setab_startpic = 0;
            is_has_save_scr = 0;
            break;
        }
        play_setposmaxtime = maxtime;
        Runsetplaypos = 1;
        PlayTimePos = pos;
    }
    was_paused_flag = 0;
    play_setposmode = mode;
    if (PlayTimePos)
        play_issetover = 0;
    else
        play_issetover = 1;
    for (i = 0; i < 81; i++) {
        usleep(100000);
        if (play_issetover)
            return PlayerGetPosition();
    }
    Runsetplaypos = 0;
    return -1;
}

/* length in 1/10 s */
int PlayerGetTimeLen(void)
{
    double len;
    if (!demuxer)
        return -1;
    len = demuxer_get_time_length(demuxer);
    if (len <= 0)
        return -1;
    return len * 10.0;
}

void Mp4_QuickForword(void)
{
    int len, pos, i;
    if (!was_paused) {
        play_setposmode = 0;
        len = PlayerGetTimeLen();
        pos = PlayerGetPosition();
        if (pos + 200 < len) {
            PlayTimePos = pos + 200;
            isquickset = 1;
            Runsetplaypos = 1;
            play_issetover = 0;
        } else
            play_issetover = 1;
        for (i = 0; i < 81; i++) {
            usleep(100000);
            if (play_issetover) {
                PlayerGetPosition();
                return;
            }
        }
        Runsetplaypos = 0;
    }
}

/* called from the playback loop: turn a PlayerSetPlayPos request into a seek */
void mplayer_setpos_handle(void)
{
    int len, pos;
    if (Runsetplaypos) {
        len = PlayerGetTimeLen();
        if (len > 0) {
            pos = PlayerGetPosition();
            if (pos > 0 && PlayTimePos >= 0 && PlayTimePos <= len - 1) {
                is_second_setpos = 0;
                /* RE: the vendor converts the difference to float first */
                rel_seek_secs = (float)(PlayTimePos - pos) * 0.1;
                {
                int f;
                if (rel_seek_secs == 0) {
                    rel_seek_secs = 0.01;
                    f = OSD_FFW;
                } else if (rel_seek_secs > 0)
                    f = OSD_FFW;
                else
                    f = OSD_REW;
                Runsetplaypos = 0;
                osd_function = f;
                }
            }
        }
    }
}

int ContinueMp4MediaPlay(void)
{
    is_second_setpos = 0;
    rel_seek_secs = 0;
    play_setposmode = 0;
    ipu_image_setout(0);
    reset_fb_to_black(0, 0, 0, 0, 0);
    was_paused_flag = 0;
    return 1;
}

int StopMp4Media(void)
{
    int i;
    puts("yecy StopMp4Media-------------------");
    eof = 0xff;
    was_paused_flag = 0;
    for (i = 0; i < 31; i++) {
        usleep(200000);
        if (!was_playing_flag)
            return 1;
    }
    return 0;
}

int DestroyMp4Media(void)
{
    puts("yecy DestroyMp4Media-------------------");
    if (was_playing_flag) {
        ipu_image_setout(1);
        StopMp4Media();
    }
    return 1;
}

int save_pic_buffer(sh_video_t *sh, mp_image_t *mpi);
int desp_pic_buffer(sh_video_t *sh, mp_image_t *mpi);

int InitMp4Media(int handle)
{
    frmhandle = handle;
    set_video_pic_fun(save_pic_buffer, desp_pic_buffer);
    return 1;
}

void Mp4_PreFile(void)
{
    was_next_pre_flag = -1;
    if (playtree_iter) {
	play_tree_iter_t* i = play_tree_iter_new_copy(playtree_iter);
	if(play_tree_iter_step(i,was_next_pre_flag,0) == PLAY_TREE_ITER_ENTRY)
	  eof = (was_next_pre_flag > 0) ? PT_NEXT_ENTRY : PT_PREV_ENTRY;
	play_tree_iter_free(i);
    } else
        eof = PT_PREV_ENTRY;
    if(eof) play_tree_step = was_next_pre_flag;
}

void Mp4_NextFile(void)
{
    was_next_pre_flag = 1;
    if (playtree_iter) {
	play_tree_iter_t* i = play_tree_iter_new_copy(playtree_iter);
	if(play_tree_iter_step(i,was_next_pre_flag,0) == PLAY_TREE_ITER_ENTRY)
	  eof = (was_next_pre_flag > 0) ? PT_NEXT_ENTRY : PT_PREV_ENTRY;
	play_tree_iter_free(i);
    } else
        eof = PT_NEXT_ENTRY;
    if(eof) play_tree_step = was_next_pre_flag;
}

void mplayer_decide_avdecoder(void)
{
  mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_FILENAME=%s\n", filename);
  mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_DEMUXER=%s\n", demuxer->desc->name);
  if (sh_video) {
    /* Assume FOURCC if all bytes >= 0x20 (' ') */
    if (sh_video->format >= 0x20202020)
	mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_FORMAT=%.4s\n", (char *)&sh_video->format);
    else
	mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_FORMAT=0x%08X\n", sh_video->format);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_BITRATE=%d\n", sh_video->i_bps*8);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_WIDTH=%d\n", sh_video->disp_w);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_HEIGHT=%d\n", sh_video->disp_h);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_FPS=%5.3f\n", sh_video->fps);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_VIDEO_ASPECT=%1.4f\n", sh_video->aspect);
  }
  if (sh_audio) {
    /* Assume FOURCC if all bytes >= 0x20 (' ') */
    if (sh_audio->format >= 0x20202020)
      mp_msg(MSGT_IDENTIFY,MSGL_INFO, "ID_AUDIO_FORMAT=%.4s\n", (char *)&sh_audio->format);
    else
      mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_AUDIO_FORMAT=%d\n", sh_audio->format);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_AUDIO_BITRATE=%d\n", sh_audio->i_bps*8);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_AUDIO_RATE=%d\n", sh_audio->samplerate);
    mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_AUDIO_NCH=%d\n", sh_audio->channels);
  }
  mp_msg(MSGT_IDENTIFY,MSGL_INFO,"ID_LENGTH=%.2lf\n", demuxer_get_time_length(demuxer));
}

void InsideContinueMp4MediaPlay(void)
{
      was_paused_flag = 0;
      if (audio_out && sh_audio)
        audio_out->resume();	// resume audio
      if (video_out && sh_video && vo_config_count)
        video_out->control(VOCTRL_RESUME, NULL);	// resume video
      (void)GetRelativeTime();	// keep TF around FT in next cycle
}

/* replaces the upstream "Handle PAUSE" block: wait for ContinueMp4MediaPlay() */
void mplayer_pause_handle(void)
{
  current_module="pause";

  if(osd_function==OSD_PAUSE){
      play_issetover = 1;
      InsidePauseMp4Media();
      while (was_paused_flag == 1) {
	     if(sh_video && video_out && vo_config_count) video_out->check_events();
             usec_sleep(50000);
      }
      osd_function=OSD_PLAY;
      InsideContinueMp4MediaPlay();
      was_paused = 1;
  }

// handle -sstep
if(step_sec>0) {
	osd_function=OSD_FFW;
	rel_seek_secs+=step_sec;
}
}

/* copy the saved picture back into the filter chain images */
int desp_pic_buffer(sh_video_t *sh, mp_image_t *mpi)
{
    vf_instance_t *vf;
    mp_image_t *p;
    unsigned char *src, *dst;
    int n, i;
    if (was_setpic_flag) {
        if (!sh)
            return 0;
        vf = sh->vfilter;
        if (vf) {
            mp_image_t *img[5] = { mpi, vf->imgctx.static_images[0],
                vf->imgctx.static_images[1], vf->imgctx.temp_images[0],
                vf->imgctx.export_images[0] };
            for (n = 0; n < 4; n++) {
                p = img[n];
                if (!p)
                    continue;
                src = pic_buffer[n];
                dst = p->planes[0];
                for (i = 0; i < p->height; i++) {
                    memcpy(dst, src, p->width);
                    src += p->width;
                    dst += p->width;
                }
                for (i = 0; i < p->height / 2; i++) {
                    memcpy(dst, src, p->chroma_width);
                    src += p->chroma_width;
                    dst += p->chroma_width;
                }
                for (i = 0; i < p->height / 2; i++) {
                    memcpy(dst, src, p->chroma_width);
                    src += p->chroma_width;
                    dst += p->chroma_width;
                }
            }
            was_setpic_flag = 0;
            return 1;
        }
    }
    return 0;
}

/* save the filter chain images (for ChangePlayMode()) */
int save_pic_buffer(sh_video_t *sh, mp_image_t *mpi)
{
    vf_instance_t *vf;
    mp_image_t *p;
    unsigned char *src, *dst;
    int n, i;
    if (was_getpic_flag) {
        if (!sh)
            return 0;
        vf = sh->vfilter;
        if (vf) {
            mp_image_t *img[5] = { mpi, vf->imgctx.static_images[0],
                vf->imgctx.static_images[1], vf->imgctx.temp_images[0],
                vf->imgctx.export_images[0] };
            for (n = 0; n < 4; n++) {
                p = img[n];
                if (!p)
                    continue;
                dst = pic_buffer[n];
                src = p->planes[0];
                for (i = 0; i < p->height; i++) {
                    memcpy(dst, src, p->width);
                    dst += p->width;
                    src += p->width;
                }
                for (i = 0; i < p->height / 2; i++) {
                    memcpy(dst, src, p->chroma_width);
                    dst += p->chroma_width;
                    src += p->chroma_width;
                }
                for (i = 0; i < p->height / 2; i++) {
                    memcpy(dst, src, p->chroma_width);
                    dst += p->chroma_width;
                    src += p->chroma_width;
                }
            }
            is_has_save_scr = 1;
            PlayTimePos = PlayerGetPosition();
            if (was_change_playmode)
                eof = 0xfe;
            was_getpic_flag = 0;
            return 1;
        }
    }
    return 0;
}

/*
 * Compute the output placement for display rectangle r and mode:
 * 0 unscaled at r's corner, 1 scale to fit (16-line aligned), 2 scale to r,
 * 3 centred unscaled, 4 full screen (320x240), 5 auto (1 or 3).
 * Writes a "scale=W:H" filter argument into vf when scaling.
 */
int CalcAutoScale(char *vf, mp4_rect_t *r, int mode)
{
    int w, h, rw, rh, nw, nh, x, y;
    if (!sh_video)
        return 0;
    h = sh_video->disp_h;
    w = sh_video->disp_w;
    /* RE: an if/else chain in the vendor code (a switch would compile to a jump table) */
    if (mode == 0) {
        if (!r) {
            Set_Display_pos(0, 0);
            play_factdisrc.bottom = 0;
            play_factdisrc.left = 0;
            play_factdisrc.top = 0;
            play_factdisrc.right = 0;
            return 0;
        }
        Set_Display_pos(r->left, r->top);
        play_factdisrc.left = r->left;
        play_factdisrc.top = r->top;
        play_factdisrc.right = r->left + w;
        play_factdisrc.bottom = r->top + h;
        ipu_outscale_rect(0, 0, 0, 0);
        return 0;
    } else if (mode == 1) {
        if (r) {
            rw = r->right - r->left;
            if (rw <= 20)
                return CalcAutoScale(vf, r, 0);
            rh = r->bottom - r->top;
            if (rh <= 20)
                return CalcAutoScale(vf, r, 0);
            if (rw + 1 < w) {
                if (rh + 1 < h && (double)rw / rh > (double)w / h) {
                    nh = rh - rh % 16;
                    nw = (double)(w * nh) / h;
                } else {
                    /* RE: vendor bug, divides by rw instead of w (nh == h) */
                    nh = (double)(h * rw) / rw;
                    if (nh % 16) {
                        nh = nh - nh % 16;
                        nw = (double)(w * nh) / h;
                    } else {
                        nw = rw;
                        x = 0;
                        goto done;
                    }
                }
            } else {
                if (h <= rh + 1) {
                    nw = w;
                    nh = h;
                    x = (rw - w) / 2;
                    goto done;
                }
                nh = rh - rh % 16;
                nw = (double)(w * nh) / h;
            }
            x = (rw - nw) / 2;
        done:
            y = r->top + (rh - nh) / 2;
            x = r->left + x;
            play_factdisrc.bottom = nh + y;
            play_factdisrc.right = nw + x;
            play_factdisrc.left = x;
            play_factdisrc.top = y;
            Set_Display_pos(x, y);
            sprintf(vf, "scale=%d:%d", nw, nh);
            ipu_outscale_rect(r->left, r->top, r->right - r->left, r->bottom - r->top);
            return 1;
        }
    } else if (mode == 2) {
        if (r) {
            Set_Display_pos(r->left, r->top);
            play_factdisrc = *r;
            sprintf(vf, "scale=%d:%d", r->right - r->left, r->bottom - r->top);
            ipu_outscale_rect(r->left, r->top, r->right - r->left, r->bottom - r->top);
            return 2;
        }
    } else if (mode == 3) {
        if (r) {
            rh = r->bottom - r->top;
            rw = r->right - r->left;
            if (h <= rh + 1 && w <= rw + 1) {
                y = r->top + (rh - h) / 2;
                x = r->left + (rw - w) / 2;
                Set_Display_pos(x, y);
                play_factdisrc.right = w + x;
                play_factdisrc.left = x;
                play_factdisrc.top = y;
                play_factdisrc.bottom = h + y;
                ipu_outscale_rect(r->left, r->top, r->right - r->left, r->bottom - r->top);
                return 3;
            }
        }
    } else if (mode == 4) {
        if (r) {
            if (w <= 320 && h <= 240)
                return 4;
            {
                mp4_rect_t full = { 0, 0, 320, 240 };
                return CalcAutoScale(vf, &full, 2);
            }
        }
    } else if (mode == 5) {
        if (r) {
            if (r->right - r->left > 19 && r->bottom - r->top > 19) {
                if (r->bottom - r->top + 1 < h || r->right - r->left + 1 < w)
                    return CalcAutoScale(vf, r, 1);
                return CalcAutoScale(vf, r, 3);
            }
            return CalcAutoScale(vf, r, 0);
        }
    }
    return CalcAutoScale(vf, r, 0);
}

/* upstream "Handle PAUSE" block (unused by the vendor playback loop) */
void inside_mplayer_pause_handle(void)
{
  current_module="pause";

  if(osd_function==OSD_PAUSE){
    mp_cmd_t* cmd;
      if(!quiet) {
        // Small hack to display the pause message on the OSD line.
        // The pause string is: "\n == PAUSE == \r" so we need to
        // take the first and the last char out
	if(use_term_osd) {
	  char msg[128] = MSGTR_Paused;
	  int mlen = strlen(msg);
	  msg[mlen-1] = '\0';
	  set_osd_msg(OSD_MSG_PAUSE,1,0,"%s",msg+1);
	  update_osd_msg();
	} else
	  mp_msg(MSGT_CPLAYER,MSGL_STATUS,MSGTR_Paused);
        mp_msg(MSGT_IDENTIFY, MSGL_INFO, "ID_PAUSED\n");
	fflush(stdout);
      }
      InsidePauseMp4Media();

      while( (cmd = mp_input_get_cmd(20,1,1)) == NULL) {
	     if(sh_video && video_out && vo_config_count) video_out->check_events();
             usec_sleep(20000);
         }
      if (cmd && cmd->id == MP_CMD_PAUSE) {
      cmd = mp_input_get_cmd(0,1,0);
      mp_cmd_free(cmd);
      }
         osd_function=OSD_PLAY;
      InsideContinueMp4MediaPlay();
      was_paused = 1;
  }

// handle -sstep
if(step_sec>0) {
	osd_function=OSD_FFW;
	rel_seek_secs+=step_sec;
}
}

/* RE: the vendor opens /dev/mixer directly (not PATH_DEV_MIXER) */
int audio_setvol(int vol)
{
    int fd, cur, devmask;
    fd = open("/dev/mixer", O_RDWR);
    if (fd > 0) {
        ioctl(fd, SOUND_MIXER_READ_DEVMASK, &devmask);
        ioctl(fd, SOUND_MIXER_READ_VOLUME, &cur);
        if (vol >= 0)
            ioctl(fd, SOUND_MIXER_WRITE_VOLUME, &vol);
        close(fd);
        return cur & 0xff;
    }
    return -1;
}

int SetVolume(int vol)
{
    play_setvolume = vol;
    audio_setvol(vol);
    return 1;
}

void mplayer_playtree_setup(char *list)
{
    char *argv[] = { "./lgc-mplayer", "-fs", "-framedrop", "-ac", "mad",
                     "-playlist", list };
    playtree = m_config_parse_mp_command_line(mconfig, 7, argv);
    if(playtree == NULL)
      opt_exit = 1;
    else {
    playtree = play_tree_cleanup(playtree);
    if(playtree) {
      playtree_iter = play_tree_iter_new(playtree,mconfig);
      if(playtree_iter) {  
	if(play_tree_iter_step(playtree_iter,0,0) != PLAY_TREE_ITER_ENTRY) {
	  play_tree_iter_free(playtree_iter);
	  playtree_iter = NULL;
	}
	filename = play_tree_iter_get_file(playtree_iter,1);
      }
    }
    }
}

void mplayer_video_init(void)
{
//================== Init VIDEO (codec & libvo) ==========================
if(!fixed_vo || !(inited_flags&INITED_VO)){
current_module="preinit_libvo";

vo_config_count=0;
//if((video_out->preinit(vo_subdevice))!=0){
if(!(video_out=init_best_video_out(video_driver_list))){
    mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_ErrorInitializingVODevice);
    /* RE: no "goto goto_next_file" */
}
sh_video->video_out=video_out;
inited_flags|=INITED_VO;
}

vf_vo_data.vo = video_out;
current_module="init_video_filters";
{
  char* vf_arg[] = { "_oldargs_", (char*)&vf_vo_data , NULL };
  sh_video->vfilter=(void*)vf_open_filter(NULL,"vo",vf_arg);
}
sh_video->vfilter=(void*)append_filters(sh_video->vfilter);

current_module="init_video_codec";

mp_msg(MSGT_CPLAYER,MSGL_INFO,"==========================================================================\n");
init_best_video_codec(sh_video,video_codec_list,video_fm_list);
mp_msg(MSGT_CPLAYER,MSGL_INFO,"==========================================================================\n");

if(!sh_video->inited){
    if(!fixed_vo) uninit_player(INITED_VO);
    sh_video = d_video->sh = NULL;
    /* RE: no "goto main"; sh_video->codec below then reads through NULL */
}

inited_flags|=INITED_VCODEC;

if (sh_video->codec)
    mp_msg(MSGT_IDENTIFY, MSGL_INFO, "ID_VIDEO_CODEC=%s\n", sh_video->codec->name);

if(auto_quality>0){
    // Auto quality option enabled
    output_quality=get_video_quality_max(sh_video);
    if(auto_quality>output_quality) auto_quality=output_quality;
    else output_quality=auto_quality;
    mp_msg(MSGT_CPLAYER,MSGL_V,"AutoQ: setting quality to %d.\n",output_quality);
    set_video_quality(sh_video,output_quality);
}

// ========== Init display (sh_video->disp_w*sh_video->disp_h/out_fmt) ============

current_module="init_vo";

   if(vo_flags & 0x08 && vo_spudec)
      spudec_set_hw_spu(vo_spudec,video_out);
}

void mplayer_catch_term_sig(void)
{
// Init input system
current_module = "init_input";
mp_input_init(use_gui);
  mp_input_add_key_fd(-1,0,mplayer_get_key,NULL);
if(slave_mode)
   mp_input_add_cmd_fd(0,1,NULL,NULL);
else if(!noconsolecontrols)
  mp_input_add_key_fd(0,1,NULL,NULL);

inited_flags|=INITED_INPUT;
current_module = NULL;

  /// Catch signals
  signal(SIGCHLD,child_sighandler);

  //========= Catch terminate signals: ================
  // terminate requests:
  signal(SIGTERM,exit_sighandler); // kill
  signal(SIGHUP,exit_sighandler);  // kill -HUP  /  xterm closed

  signal(SIGINT,exit_sighandler);  // Interrupt from keyboard

  signal(SIGQUIT,exit_sighandler); // Quit from keyboard
  signal(SIGPIPE,exit_sighandler); // Some window managers cause this
#ifdef ENABLE_SIGHANDLER
  // fatal errors:
  signal(SIGBUS,exit_sighandler);  // bus error
  signal(SIGSEGV,exit_sighandler); // segfault
  signal(SIGILL,exit_sighandler);  // illegal instruction
  signal(SIGFPE,exit_sighandler);  // floating point exc.
  signal(SIGABRT,exit_sighandler); // abort()
#endif
}

void mplayer_mconfig_setup(void)
{
    mconfig = m_config_new();
    m_config_register_options(mconfig,mplayer_opts);
    // TODO : add something to let modules register their options
    mp_input_register_options(mconfig);
}

void mplayer_base_init(void)
{
  srand((int) time(NULL)); 

  InitTimer();
  
  mp_msg_init();

  /* RE: vendor banner */
  mp_msg(MSGT_CPLAYER,MSGL_INFO, "MPlayer-" VERSION " (CopyRight Noah  MPlayer Team)\n");
  /* Test for CPU capabilities (and corresponding OS support) for optimizing */
  GetCpuCaps(&gCpuCaps);
}

void mplayer_demuxer_open_detecttype(void)
{
//============ Open DEMUXERS --- DETECT file type =======================
current_module="demux_open";
puts("yecy mplayer_demuxer_open_detecttype  1-----------------------");

demuxer=demux_open(stream,file_format,audio_id,video_id,dvdsub_id,filename);
puts("yecy mplayer_demuxer_open_detecttype  2-----------------------");

// HACK to get MOV Reference Files working

if (demuxer && demuxer->type==DEMUXER_TYPE_PLAYLIST)
{ 
  unsigned char* playlist_entry;
  play_tree_t *list = NULL, *entry = NULL;

  current_module="handle_demux_playlist";
  while (ds_get_packet(demuxer->video,&playlist_entry)>0)
  {	 
    char *temp, *bname;
    
    mp_msg(MSGT_CPLAYER,MSGL_V,"Adding file %s to element entry.\n",playlist_entry);

    bname=mp_basename(playlist_entry);
    if ((strlen(bname)>10) && !strncmp(bname,"qt",2) && !strncmp(bname+3,"gateQT",6))
        continue;

    if (!strncmp(bname,mp_basename(filename),strlen(bname))) // ignoring self-reference
        continue;

    entry = play_tree_new();
    
    if (filename && !strcmp(mp_basename(playlist_entry),playlist_entry)) // add reference path of current file
    {
      temp=malloc((strlen(filename)-strlen(mp_basename(filename))+strlen(playlist_entry)+1));
      if (temp)
      {
	strncpy(temp, filename, strlen(filename)-strlen(mp_basename(filename)));
	temp[strlen(filename)-strlen(mp_basename(filename))]='\0';
	strcat(temp, playlist_entry);
	play_tree_add_file(entry,temp);
	mp_msg(MSGT_CPLAYER,MSGL_V,"Resolving reference to %s.\n",temp);
	free(temp);
      }
    }
    else
      play_tree_add_file(entry,playlist_entry);
    
    if(!list)
      list = entry;
    else
      play_tree_append_entry(list,entry);
  }
  free_demuxer(demuxer);
  demuxer = NULL;

  if (list)
  {
    entry = play_tree_new();
    play_tree_set_child(entry,list);
    eof=playtree_add_playlist(entry);
    /* RE: no "goto goto_next_file" */
  }
}

/* RE: no "if(!demuxer) goto goto_next_file" */
puts("yecy mplayer_demuxer_open_detecttype  3-----------------------");
inited_flags|=INITED_DEMUXER;

if (demuxer->type==DEMUXER_TYPE_MATROSKA) {
  // setup global sub numbering
  global_sub_indices[SUB_SOURCE_DEMUX] = global_sub_size; // the global # of the first demux-specific sub.
  global_sub_size += demux_mkv_num_subs(demuxer);
}
#ifdef HAVE_OGGVORBIS
if (demuxer->type==DEMUXER_TYPE_OGG) {
  // setup global sub numbering
  global_sub_indices[SUB_SOURCE_DEMUX] = global_sub_size; // the global # of the first demux-specific sub.
  global_sub_size += demux_ogg_num_subs(demuxer);
}
#endif
puts("yecy mplayer_demuxer_open_detecttype  4-----------------------");

current_module="demux_open2";

//file_format=demuxer->file_format;

d_audio=demuxer->audio;
d_video=demuxer->video;
d_dvdsub=demuxer->sub;

// DUMP STREAMS:
if((stream_dump_type)&&(stream_dump_type<4)){
  FILE *f;
  demux_stream_t *ds=NULL;
  current_module="dump";
  // select stream to dump
  switch(stream_dump_type){
  case 1: ds=d_audio;break;
  case 2: ds=d_video;break;
  case 3: ds=d_dvdsub;break;
  }
  if(!ds){        
      mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_DumpSelectedStreamMissing);
      exit_player(MSGTR_Exit_error);
  }
  // disable other streams:
  if(d_audio && d_audio!=ds) {ds_free_packs(d_audio); d_audio->id=-2; }
  if(d_video && d_video!=ds) {ds_free_packs(d_video); d_video->id=-2; }
  if(d_dvdsub && d_dvdsub!=ds) {ds_free_packs(d_dvdsub); d_dvdsub->id=-2; }
  // let's dump it!
  f=fopen(stream_dump_name,"wb");
  if(!f){
    mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_CantOpenDumpfile);
    exit_player(MSGTR_Exit_error);
  }
  while(!ds->eof){
    unsigned char* start;
    int in_size=ds_get_packet(ds,&start);
    if( (demuxer->file_format==DEMUXER_TYPE_AVI || demuxer->file_format==DEMUXER_TYPE_ASF || demuxer->file_format==DEMUXER_TYPE_MOV)
	&& stream_dump_type==2) fwrite(&in_size,1,4,f);
    if(in_size>0) fwrite(start,in_size,1,f);
  }
  fclose(f);
  mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_CoreDumped);
  exit_player_with_rc(MSGTR_Exit_eof, 0);
}

sh_audio=d_audio->sh;
sh_video=d_video->sh;
puts("yecy mplayer_demuxer_open_detecttype  5-----------------------");

if(sh_video){

  current_module="video_read_properties";
  if(!video_read_properties(sh_video)) {
    mp_msg(MSGT_CPLAYER,MSGL_ERR,MSGTR_CannotReadVideoProperties);
    sh_video=d_video->sh=NULL;
  } else {
    mp_msg(MSGT_CPLAYER,MSGL_V,"[V] filefmt:%d  fourcc:0x%X  size:%dx%d  fps:%5.2f  ftime:=%6.4f\n",
	   demuxer->file_format,sh_video->format, sh_video->disp_w,sh_video->disp_h,
	   sh_video->fps,sh_video->frametime
	   );

    /* need to set fps here for output encoders to pick it up in their init */
    if(force_fps){
      sh_video->fps=force_fps;
      sh_video->frametime=1.0f/sh_video->fps;
    }
    vo_fps = sh_video->fps;

    if(!sh_video->fps && !force_fps){
      mp_msg(MSGT_CPLAYER,MSGL_ERR,MSGTR_FPSnotspecified);
      sh_video=d_video->sh=NULL;
    }
  }

}
puts("yecy mplayer_demuxer_open_detecttype  6-----------------------");

fflush(stdout);

if(!sh_video && !sh_audio){
    mp_msg(MSGT_CPLAYER,MSGL_FATAL, MSGTR_NoStreamFound);
    /* RE: no "goto goto_next_file" */
}

/* display clip info */
demux_info_print(demuxer);
}

void mplayer_check_codecs(void)
{
char *mem_ptr;

/* Check codecs.conf. */
if(!codecs_file || !parse_codec_cfg(codecs_file)){
  if(!parse_codec_cfg(mem_ptr=get_path("codecs.conf"))){
    /* RE: vendor configuration directory */
    if(!parse_codec_cfg("/opt/mplayer//etc/mplayer/codecs.conf")){
      if(!parse_codec_cfg(NULL)){
	mp_msg(MSGT_CPLAYER,MSGL_HINT,MSGTR_CopyCodecsConf);
        exit_player_with_rc(NULL, 0);
      }
      mp_msg(MSGT_CPLAYER,MSGL_V,MSGTR_BuiltinCodecsConf);
    }
  }
  free( mem_ptr ); // release the buffer created by get_path()
}
}

void InitMp4MediaA(char **argv, int argc)
{
    mplayer_base_init();
    mplayer_mconfig_setup();
    playtree = m_config_parse_mp_command_line(mconfig, argc, argv);
    if(playtree == NULL)
      opt_exit = 1;
    else {
    playtree = play_tree_cleanup(playtree);
    if(playtree) {
      playtree_iter = play_tree_iter_new(playtree,mconfig);
      if(playtree_iter) {  
	if(play_tree_iter_step(playtree_iter,0,0) != PLAY_TREE_ITER_ENTRY) {
	  play_tree_iter_free(playtree_iter);
	  playtree_iter = NULL;
	}
	filename = play_tree_iter_get_file(playtree_iter,1);
      }
    }
    }
    mplayer_check_codecs();
    Runfinished = 1;
    mplayer_catch_term_sig();
}

void *Play_threadfun(void *arg);

int PlayMp4MediaFileA(char *fname, mp4_rect_t *rect, int mode)
{
    char *argv_fs[5], *argv_nofs[5], **argv;
    int ret, i;
    puts("yecy PlayMp4MediaFileA-------------------");
    if (was_playing_flag)
        return 0;
    memset(play_filename, 0, sizeof(play_filename));
    strcpy(play_filename, fname);
    if (rect) {
        play_disprect.left = rect->left;
        play_disprect.top = rect->top;
        play_disprect.right = rect->right;
        play_disprect.bottom = rect->bottom;
        play_dismode = mode;
    }
    /* RE: the vendor fills one of two separate argument arrays */
    if (play_dismode == 4) {
        argv_fs[0] = "";
        argv_fs[1] = "-fs";
        argv_fs[2] = "-ac";
        argv_fs[3] = "mad,";
        argv_fs[4] = fname;
        argv = argv_fs;
    } else {
        argv_nofs[0] = "";
        argv_nofs[1] = "-nofs";
        argv_nofs[2] = "-ac";
        argv_nofs[3] = "mad,";
        argv_nofs[4] = fname;
        argv = argv_nofs;
    }
    eof = 0;
    stream_setXORcode(0, 0, 0);
    play_setposmode = 0;
    is_second_setpos = 0;
    rel_seek_secs = 0;
    ipu_image_setout(0);
    /* RE: unsigned compare in the vendor code (a negative free size never reclaims) */
    if ((int)get_free_mem() / 1024 < 5U)
        reclaim_mem(0x1400);
    InitMp4MediaA(argv, 5);
    ret = pthread_create(&playthread, NULL, Play_threadfun, NULL);
    pthread_detach(playthread);
    if (ret)
        return 4;
    for (i = 0; i < 31; i++) {
        usleep(300000);
        if (was_playing_flag)
            return 0;
    }
    eof = 0xff;
    return 1;
}

int PlayMp4MediaFile(char *fname, int offset, int length, mp4_rect_t *rect,
                     unsigned char xorcode)
{
    char *argv[6];
    int ret, i;
    printf("yecy PlayMp4MediaFile 1 fname=%s,offset=%d,length=%d,ucXORCode=%d-------------------\n",
           fname, offset, length, xorcode);
    if (was_playing_flag)
        return 0;
    memset(play_filename, 0, sizeof(play_filename));
    strcpy(play_filename, fname);
    if (rect) {
        play_disprect = *rect;
        if (!play_dismode)
            play_dismode = 5;
    }
    argv[0] = "";
    argv[1] = "-framedrop";
    argv[2] = "-nofs";
    argv[3] = "-ac";
    argv[4] = "mad,";
    argv[5] = fname;
    eof = 0;
    stream_setXORcode(offset, offset + length, xorcode);
    play_setposmode = 0;
    is_second_setpos = 0;
    rel_seek_secs = 0;
    ipu_image_setout(0);
    /* RE: unsigned compare in the vendor code (a negative free size never reclaims) */
    if ((int)get_free_mem() / 1024 < 5U)
        reclaim_mem(0x1400);
    InitMp4MediaA(argv, 6);
    puts("yecy PlayMp4MediaFile 2--------------");
    ret = pthread_create(&playthread, NULL, Play_threadfun, NULL);
    pthread_detach(playthread);
    if (ret)
        return 4;
    for (i = 0; i < 51; i++) {
        usleep(300000);
        if (was_playing_flag)
            return 0;
    }
    eof = 0xff;
    return 1;
}

void mplayer_global_sub_num_init(void)
{
  // init global sub numbers
  global_sub_size = 0;
  { int i; for (i = 0; i < SUB_SOURCES; i++) global_sub_indices[i] = -1; }

  if (filename) load_per_file_config (mconfig, filename);

// We must enable getch2 here to be able to interrupt network connection
// or cache filling
if(!noconsolecontrols && !slave_mode){
  if(inited_flags&INITED_GETCH2)
    mp_msg(MSGT_CPLAYER,MSGL_WARN,MSGTR_Getch2InitializedTwice);
  else
    getch2_enable();  // prepare stdin for hotkeys...
  inited_flags|=INITED_GETCH2;
  mp_msg(MSGT_CPLAYER,MSGL_DBG2,"\n[[[init getch2]]]\n");
}

    if(filename) mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_Playing, filename);

if (edl_filename) {
    if (edl_records) free_edl(edl_records);
    next_edl_record = edl_records = edl_parse_file();
}
if (edl_output_filename) {
    if (edl_fd) fclose(edl_fd);
    if ((edl_fd = fopen(edl_output_filename, "w")) == NULL)
    {
        mp_msg(MSGT_CPLAYER, MSGL_ERR, MSGTR_EdlCantOpenForWrite,
               edl_output_filename);
    }
}

//==================== Open VOB-Sub ============================

    current_module="vobsub";
    if (vobsub_name){
      vo_vobsub=vobsub_open(vobsub_name,spudec_ifo,1,&vo_spudec);
      if(vo_vobsub==NULL)
        mp_msg(MSGT_CPLAYER,MSGL_ERR,MSGTR_CantLoadSub,vobsub_name);
    }else if(sub_auto && filename && (strlen(filename)>=5)){
      /* try to autodetect vobsub from movie filename ::atmos */
      char *buf = malloc((strlen(filename)-3)),*psub;
      memset(buf,0,strlen(filename)-3); // make sure string is terminated
      strncpy(buf, filename, strlen(filename)-4); 
      vo_vobsub=vobsub_open(buf,spudec_ifo,0,&vo_spudec);
      /* try from ~/.mplayer/sub */
      if(!vo_vobsub && (psub = get_path( "sub/" ))) {
          char *bname;
          int l;
          bname = strrchr(buf,'/');
          if(bname) bname++;
          else bname = buf;
          l = strlen(psub) + strlen(bname) + 1;
          psub = realloc(psub,l);
          strcat(psub,bname);
          vo_vobsub=vobsub_open(psub,spudec_ifo,0,&vo_spudec);
          free(psub);          
      }
      free(buf);
    }
    if(vo_vobsub){
      inited_flags|=INITED_VOBSUB;
      vobsub_set_from_lang(vo_vobsub, dvdsub_lang);
      // check if vobsub requested only to display forced subtitles
      forced_subs_only=vobsub_get_forced_subs_flag(vo_vobsub);

      // setup global sub numbering
      global_sub_indices[SUB_SOURCE_VOBSUB] = global_sub_size; // the global # of the first vobsub.
      global_sub_size += vobsub_get_indexes_count(vo_vobsub);
    }
}

void mplayer_syncstream_open(void)
{
//============ Open & Sync STREAM --- fork cache2 ====================

  current_module="open_stream";
  stream=open_stream(filename,0,&file_format);
  if(!stream) { // error...
    eof = libmpdemux_was_interrupted(PT_NEXT_ENTRY);
    /* RE: no "goto goto_next_file" */
  }
  inited_flags|=INITED_STREAM;

  if(file_format == DEMUXER_TYPE_PLAYLIST) {
    play_tree_t* entry;
    // Handle playlist
    current_module="handle_playlist";
    mp_msg(MSGT_CPLAYER,MSGL_V,"Parsing playlist %s...\n",filename);
    entry = parse_playtree(stream,0);
    eof=playtree_add_playlist(entry);
    /* RE: no "goto goto_next_file" */
  }
  stream->start_pos+=seek_to_byte;

if(stream_dump_type==5){
  unsigned char buf[4096];
  int len;
  FILE *f;
  current_module="dumpstream";
  if(stream->type==STREAMTYPE_STREAM && stream->fd<0){
    mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_DumpstreamFdUnavailable);
    exit_player(MSGTR_Exit_error);
  }
  stream_reset(stream);
  stream_seek(stream,stream->start_pos);
  f=fopen(stream_dump_name,"wb");
  if(!f){
    mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_CantOpenDumpfile);
    exit_player(MSGTR_Exit_error);
  }
  while(!stream->eof){
      len=stream_read(stream,buf,4096);
      if(len>0) {
        if(fwrite(buf,len,1,f) != 1) {
          mp_msg(MSGT_MENCODER,MSGL_FATAL,MSGTR_ErrorWritingFile,stream_dump_name);
          exit_player(MSGTR_Exit_error);
        }
      }
  }
  if(fclose(f)) {
    mp_msg(MSGT_MENCODER,MSGL_FATAL,MSGTR_ErrorWritingFile,stream_dump_name);
    exit_player(MSGTR_Exit_error);
  }
  mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_CoreDumped);
  exit_player_with_rc(MSGTR_Exit_eof, 0);
}
/* RE: no DVD language selection and no cache (stream_enable_cache) */
}

void mplayer_audio_init(void)
{
//================ SETUP AUDIO ==========================

current_module="audio_setup";
if(sh_audio){
  reinit_audio_chain();
  if (sh_audio && sh_audio->codec)
    mp_msg(MSGT_IDENTIFY,MSGL_INFO, "ID_AUDIO_CODEC=%s\n", sh_audio->codec->name);
}

current_module="av_init";

if(sh_video){
  sh_video->timer=0;
  if (! ignore_start)
    audio_delay += sh_video->stream_delay;
}
if(sh_audio){
  if (! ignore_start)
    audio_delay -= sh_audio->stream_delay;
  sh_audio->delay=-audio_delay;
}

if(!sh_audio){
  mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_NoSound);
  mp_msg(MSGT_CPLAYER,MSGL_V,"Freeing %d unused audio chunks.\n",d_audio->packs);
  ds_free_packs(d_audio); // free buffered chunks
  //d_audio->id=-2;         // do not read audio chunks
  //uninit_player(INITED_AO); // close device
}
if(!sh_video){
   mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_Video_NoVideo);
   mp_msg(MSGT_CPLAYER,MSGL_V,"Freeing %d unused video chunks.\n",d_video->packs);
   ds_free_packs(d_video);
   d_video->id=-2;
   //if(!fixed_vo) uninit_player(INITED_VO);
}
}

/* upstream main() from play_next_file on, one file per call */
void PlayMp4MediaFile_(void)
{
char *tmp;

mplayer_global_sub_num_init();
mplayer_stream_init();
mplayer_syncstream_open();
mplayer_demuxer_open_detecttype();

{
  char vf_scale[64];
  memset(vf_scale, 0, sizeof(vf_scale));
  if (play_dismode == 4) {
    mp4_rect_t full = { 0, 0, 320, 240 };
    if (sh_video->disp_w <= 320 && sh_video->disp_h <= 240) {
      Set_Display_pos(0, 0);
      ipu_outscale_rect(0, 0, 0, 0);
      m_config_set_option(mconfig, "fs", NULL);
    } else {
      m_config_set_option(mconfig, "nofs", NULL);
      CalcAutoScale(vf_scale, &full, 2);
      if (vf_scale[0]) {
        m_config_set_option(mconfig, "vf", vf_scale);
        m_config_set_option(mconfig, "sws", "4");
      }
    }
    play_disprect = full;
  } else {
    CalcAutoScale(vf_scale, &play_disprect, play_dismode);
    if (vf_scale[0]) {
      m_config_set_option(mconfig, "vf", vf_scale);
      m_config_set_option(mconfig, "sws", "4");
    }
  }
}

mplayer_decide_avdecoder();

/* RE: audio-only files terminate the process */
if(!sh_video) exit(0);

mplayer_video_init();

{
//int frame_corr_num=0;   //
//float v_frame=0;    // Video
float time_frame=0; // Timer
//float num_frames=0;      // number of frames played
double last_pts = MP_NOPTS_VALUE;
int grab_frames=0;
int drop_frame=0;     // current dropping status
int dropped_frames=0; // how many frames dropped since last non-dropped frame
int too_slow_frame_cnt=0;
int too_fast_frame_cnt=0;
// for auto-quality:
double vdecode_time;
unsigned int lastframeout_ts=0;
/*float time_frame_corr_avg=0;*/ /* unused */

float next_frame_time=0;
int frame_time_remaining=0; // flag
int blit_frame=0;

Runplayered = 1;

    if(playing_msg) {
        char* msg = m_properties_expand_string(mp_properties,playing_msg);
        mp_msg(MSGT_CPLAYER,MSGL_INFO,"%s",msg);
        free(msg);
    }
        

// Disable the term OSD in verbose mode
if(verbose) term_osd = 0;
fflush(stdout);

// Make sure old OSD does not stay around,
// e.g. with -fixed-vo and same-resolution files
clear_osd_msgs();
update_osd_msg();

mplayer_audio_init();

//==================== START PLAYING =======================

if(loop_times>1) loop_times--; else
if(loop_times==1) loop_times = -1;

mp_msg(MSGT_CPLAYER,MSGL_INFO,MSGTR_StartPlaying);fflush(stdout);

total_time_usage_start=GetTimer();
audio_time_usage=0; video_time_usage=0; vout_time_usage=0;
total_frame_cnt=0; drop_frame_cnt=0; // fix for multifile fps benchmark
play_n_frames=play_n_frames_mf;

if(play_n_frames==0){
  eof=PT_NEXT_ENTRY; /* RE: no "goto goto_next_file" */
}

reset_fb_to_black(0, 0, 0, 0, 0);
is_second_setpos = 0;
ipu_image_setout(0);
if (!play_setvolume)
  play_setvolume = audio_setvol(-1);
printf("------------ play_setvolume=%d\n", play_setvolume);
play_curvolume = play_setvolume;
audio_setvol(play_curvolume);
puts("yecy 4---------------------------");

while(!eof){
    float aq_sleep_time=0;
if(!sh_audio && d_audio->sh) {
  sh_audio = d_audio->sh;
  sh_audio->ds = d_audio;
  reinit_audio_chain();
}

/*========================== PLAY AUDIO ============================*/

while(sh_audio && !is_second_setpos){
  unsigned int t;
  double tt;
  int playsize;
  int playflags=0;
  int audio_eof=0;

  /* ramp the volume up after start/seek */
  if (play_curvolume < play_setvolume) {
    printf("------------ play_setvolume=%d,play_curvolume=%d,play_maxvolume=%d\n",
           play_setvolume, play_curvolume, play_maxvolume);
    play_curvolume += 10;
    audio_setvol(play_curvolume);
  }

  current_module="play_audio";
  
  ao_data.pts=((sh_video?sh_video->timer:0)+sh_audio->delay)*90000.0;
  playsize=audio_out->get_space();
  
  // handle audio-only case:
  if(playsize < ao_data.outburst &&
      !sh_video) {  // buffer is full, do not block here!!!
    usec_sleep(10000); // Wait a tick before retry
    continue;
  }
  
  if(playsize>MAX_OUTBURST) playsize=MAX_OUTBURST; // we shouldn't exceed it!

  // Fill buffer if needed:
  current_module="decode_audio";   // Enter AUDIO decoder module
  t=GetTimer();
  while (sh_audio->a_out_buffer_len < playsize) {
    int ret=decode_audio(sh_audio,&sh_audio->a_out_buffer[sh_audio->a_out_buffer_len],
        playsize-sh_audio->a_out_buffer_len,sh_audio->a_out_buffer_size-sh_audio->a_out_buffer_len);
    if(ret<=0) { // EOF?
      if (d_audio->eof) {
	audio_eof = 1;
	if (!sh_video && sh_audio->a_out_buffer_len == 0)
	    eof = PT_NEXT_ENTRY;
      }
      break;
    }
    sh_audio->a_out_buffer_len+=ret;
  }
  t=GetTimer()-t;
  tt = t*0.000001f; audio_time_usage+=tt;
  if (playsize > sh_audio->a_out_buffer_len) {
      playsize = sh_audio->a_out_buffer_len;
      if (audio_eof)
	  playflags |= AOPLAY_FINAL_CHUNK;
  }
  if (!playsize)
      break;

  // play audio:  
  current_module="play_audio";
  playsize = audio_out->play(sh_audio->a_out_buffer, playsize, playflags);

  if(playsize>0){
      sh_audio->a_out_buffer_len-=playsize;
      memmove(sh_audio->a_out_buffer,&sh_audio->a_out_buffer[playsize],sh_audio->a_out_buffer_len);
      sh_audio->delay+=playback_speed*playsize/(double)ao_data.bps;
  }
  else if (audio_eof && audio_out->get_delay() < .04) {
      // Sanity check to avoid hanging in case current ao doesn't output
      // partial chunks and doesn't check for AOPLAY_FINAL_CHUNK
      mp_msg(MSGT_CPLAYER, MSGL_WARN, "Audio output truncated at end.\n");
      sh_audio->a_out_buffer_len = 0;
  }
  break;
} // while(sh_audio)

if(!sh_video) {
  // handle audio-only case:
  double a_pos=0;
  if(!quiet || end_at.type == END_AT_TIME )
    a_pos = playing_audio_pts(sh_audio, d_audio, audio_out);

  /* RE: no print_status() */

  if(end_at.type == END_AT_TIME && end_at.pos < a_pos)
    eof = PT_NEXT_ENTRY;

} else {

/*========================== PLAY VIDEO ============================*/

  float frame_time=next_frame_time;

  vo_pts=sh_video->timer*90000.0;
  vo_fps=sh_video->fps;

  if(!frame_time_remaining){
    //--------------------  Decode a frame: -----------------------
    blit_frame = 0; // Don't blit if we hit EOF
    vdecode_time=video_time_usage;
    if (!correct_pts) while(1)
    {   unsigned char* start=NULL;
	int in_size;
	// get it!
	current_module="video_read_frame";
        in_size=video_read_frame(sh_video,&next_frame_time,&start,force_fps);
	if(in_size<0){ eof=1; break; }
	if(in_size>max_framesize) max_framesize=in_size; // stats
	sh_video->timer+=frame_time;
	if(sh_audio) sh_audio->delay-=frame_time;
	time_frame+=frame_time;  // for nosound
	// video_read_frame can change fps (e.g. for ASF video)
	vo_fps = sh_video->fps;
	// check for frame-drop:
	current_module="check_framedrop";
	if(sh_audio && !d_audio->eof){
	    float delay=playback_speed*audio_out->get_delay();
	    float d=delay-sh_audio->delay;
	    // we should avoid dropping too many frames in sequence unless we
	    // are too late. and we allow 100ms A-V delay here:
	    if(d<-dropped_frames*frame_time-0.100 && osd_function != OSD_PAUSE){
		drop_frame=frame_dropping;
		++drop_frame_cnt;
		++dropped_frames;
	    } else {
		drop_frame=dropped_frames=0;
	    }
	    ++total_frame_cnt;
	}
	// decode:
	current_module="decode_video";
//	printf("Decode! %p  %d  \n",start,in_size);
	blit_frame=decode_video(sh_video,start,in_size,drop_frame, sh_video->pts);
	break;
    }
    else while (1) {
	if (!generate_video_frame(sh_video, d_video)) {
	    eof = 1;
	    break;
	}
	sh_video->pts = vf_vo_data.pts;
	if (sh_video->pts == MP_NOPTS_VALUE) {
	    mp_msg(MSGT_CPLAYER, MSGL_ERR, "pts after filters MISSING\n");
	    sh_video->pts = last_pts;
	}
	if (last_pts == MP_NOPTS_VALUE)
	    last_pts = sh_video->pts;
	else if (last_pts >= sh_video->pts) {
	    last_pts = sh_video->pts;
	    mp_msg(MSGT_CPLAYER, MSGL_WARN, "pts value <= previous");
	}
	frame_time = sh_video->pts - last_pts;
	last_pts = sh_video->pts;
	sh_video->timer += frame_time;
	time_frame += frame_time;  // for nosound
	if(sh_audio)
	    sh_audio->delay -= frame_time;
	blit_frame = 1;
	break;
    }
	
    vdecode_time=video_time_usage-vdecode_time;
    //------------------------ frame decoded. --------------------

    mp_dbg(MSGT_AVSYNC,MSGL_DBG2,"*** ftime=%5.3f ***\n",frame_time);

    if(sh_video->vf_inited<0){
	mp_msg(MSGT_CPLAYER,MSGL_FATAL,MSGTR_NotInitializeVOPorVO);
	eof=1; /* RE: no "goto goto_next_file" */
    }

  }

  /* second stage of a seek: decode up to PlayTimePos without displaying */
  if (is_second_setpos == 1) {
    if ((int)(sh_video->pts * 10.0 + 80) < PlayTimePos)
      is_second_setpos = 3;
    if (PlayTimePos <= (int)(sh_video->pts * 10.0)) {
      is_second_setpos = 2;
      if (was_setab_startpic) {
        if (!is_has_save_scr)
          was_getpic_flag = 1;
        was_setab_startpic = 0;
      }
    } else
      frame_time_remaining = 0;
    continue;
  }

// ==========================================================================
    
//    current_module="draw_osd";
    /* RE: vendor calls draw_osd unconditionally */
    video_out->draw_osd();

    current_module="calc_sleep_time";

    if(drop_frame && !frame_time_remaining && !autosync){
      /*
       * Note: time_frame should not be forced to 0 in autosync mode.
       * It is used as a cumulative counter to predict and correct the
       * delay measurements from the audio driver.  time_frame is already
       * < 0, so the "time to sleep" code does not actually sleep.  Also,
       * blit_frame is already 0 because drop_frame was true when
       * decode_video was called (which causes it to set blit_frame to 0.)
       * When autosync==0, the default behavior is still completely unchanged.
       */

      time_frame=0;	// don't sleep!
      blit_frame=0;	// don't display!
      
    } else {

      // It's time to sleep...
      
      frame_time_remaining=0;
      time_frame-=GetRelativeTime(); // reset timer

      if(sh_audio && !d_audio->eof){
	  float delay=playback_speed*audio_out->get_delay();
	  mp_dbg(MSGT_AVSYNC,MSGL_DBG2,"delay=%f\n",delay);

	  if (autosync){
	    /*
	     * Adjust this raw delay value by calculating the expected
	     * delay for this frame and generating a new value which is
	     * weighted between the two.  The higher autosync is, the
	     * closer to the delay value gets to that which "-nosound"
	     * would have used, and the longer it will take for A/V
	     * sync to settle at the right value (but it eventually will.)
	     * This settling time is very short for values below 100.
	     */
	    float predicted = sh_audio->delay+time_frame;
	    float difference = delay - predicted;
	    delay = predicted + difference / (float)autosync;
	  }

          time_frame=delay-sh_audio->delay;

	// delay = amount of audio buffered in soundcard/driver
	if(delay>0.25) delay=0.25; else
	if(delay<0.10) delay=0.10;
	if(time_frame>delay*0.6){
	    // sleep time too big - may cause audio drops (buffer underrun)
	    frame_time_remaining=1;
	    time_frame=delay*0.5;
	}

      } else {

          // NOSOUND:
          if( (time_frame<-3*frame_time || time_frame>3*frame_time) || benchmark)
	      time_frame=0;
	  
      }

//      if(mp_msg_test(MSGT_CPLAYER,MSGL_DBG2)printf("sleep: %5.3f  a:%6.3f  v:%6.3f  \n",time_frame,sh_audio->timer,sh_video->timer);

      aq_sleep_time+=time_frame;

    }	// !drop_frame
    
//============================== SLEEP: ===================================

time_frame/=playback_speed;

// flag 256 means: libvo driver does its timing (dvb card)
if(time_frame>0.001 && !(vo_flags&256)){

    /* RE: no RTC sleep (rtc_fd was a local of upstream main()) */
    {
	// -------- TIMER + SOFTSLEEP -----------
	// assume kernel HZ=100 for softsleep, works with larger HZ but with
	// unnecessarily high CPU usage
	float margin = softsleep ? 0.011 : 0;
	current_module="sleep_timer";
	while (time_frame > margin) {
	    usec_sleep(1000000 * (time_frame - margin));
	    time_frame -= GetRelativeTime();
	}
	if(softsleep){
	    current_module="sleep_soft";
	    if(time_frame<0) mp_msg(MSGT_AVSYNC, MSGL_WARN, MSGTR_SoftsleepUnderflow);
	    while(time_frame>0) time_frame-=GetRelativeTime(); // burn the CPU
	}
    }
}

//if(!frame_time_remaining){	// should we display the frame now?

//====================== FLIP PAGE (VIDEO BLT): =========================

        current_module="vo_check_events";
	if(vo_config_count) video_out->check_events();

        current_module="flip_page";
        if (!frame_time_remaining) {

         // FIXME: add size based support for -endpos
         if ( end_at.type == END_AT_TIME && end_at.pos < sh_video->pts )
              eof = PT_NEXT_ENTRY;

         if(blit_frame){
	   unsigned int t2=GetTimer();
	   double tt;
	   float j;
#define	FRAME_LAG_WARN	0.2
	   j = ((float)t2 - lastframeout_ts) / 1000000;
	   lastframeout_ts = GetTimer();
	   if (j < frame_time + frame_time * -FRAME_LAG_WARN)
		too_fast_frame_cnt++;
		/* printf ("PANIC: too fast frame (%.3f)!\n", j); */
	   else if (j > frame_time + frame_time * FRAME_LAG_WARN)
		too_slow_frame_cnt++;
		/* printf ("PANIC: too slow frame (%.3f)!\n", j); */

	   if(vo_config_count) video_out->flip_page();
	   if (play_n_frames >= 0) {
	     --play_n_frames;
	     if (play_n_frames <= 0) eof = PT_NEXT_ENTRY;
	   }

//        usec_sleep(50000); // test only!
	   t2=GetTimer()-t2;
	   tt = t2*0.000001f;
	   vout_time_usage+=tt;
	 } else {
             /*
	     Well, no blitting is needed, but some devices (such as yuv4mpeg)
             must output frames otherwise A/V desync will occur. -- Alvieboy
	     */
	    if (vo_config_count)
		video_out->control(VOCTRL_DUPLICATE_FRAME, NULL);
         }
        }
//====================== A-V TIMESTAMP CORRECTION: =========================

  current_module="av_sync";

  if(sh_audio){
    double a_pts, v_pts;

    if (autosync)
      /*
       * If autosync is enabled, the value for delay must be calculated
       * a bit differently.  It is set only to the difference between
       * the audio and video timers.  Any attempt to include the real
       * or corrected delay causes the pts_correction code below to
       * try to correct for the changes in delay which autosync is
       * trying to measure.  This keeps the two from competing, but still
       * allows the code to correct for PTS drift *only*.  (Using a delay
       * value here, even a "corrected" one, would be incompatible with
       * autosync mode.)
       */
	a_pts = written_audio_pts(sh_audio, d_audio) - sh_audio->delay;
    else
	a_pts = playing_audio_pts(sh_audio, d_audio, audio_out);

    v_pts=sh_video ? sh_video->pts : d_video->pts;

      {
	static int drop_message=0;
	double AV_delay = a_pts - audio_delay - v_pts;
	double x;
	if(AV_delay>0.5 && drop_frame_cnt>50 && drop_message==0){
	  ++drop_message;
	  mp_msg(MSGT_AVSYNC,MSGL_WARN,MSGTR_SystemTooSlow);
	}
	if (autosync)
	    x = AV_delay*0.1f;
	else
	    /* Do not correct target time for the next frame if this frame
	     * was late not because of wrong target time but because the
	     * target time could not be met */
	    x = (AV_delay + time_frame * playback_speed) * 0.1f;
        if(x<-max_pts_correction) x=-max_pts_correction; else
        if(x> max_pts_correction) x= max_pts_correction;
        if(default_max_pts_correction>=0)
          max_pts_correction=default_max_pts_correction;
        else
          max_pts_correction=sh_video->frametime*0.10; // +-10% of time
	if(!frame_time_remaining){ sh_audio->delay+=x; c_total+=x;} // correction
        /* RE: no print_status() */
      }
    
  }
  /* RE: no print_status() for the no-audio case */

//============================ Auto QUALITY ============================

/*Output quality adjustments:*/
if(auto_quality>0){
  current_module="autoq";
//  float total=0.000001f * (GetTimer()-aq_total_time);
//  if(output_quality<auto_quality && aq_sleep_time>0.05f*total)
  if(output_quality<auto_quality && aq_sleep_time>0)
      ++output_quality;
  else
//  if(output_quality>0 && aq_sleep_time<-0.05f*total)
  if(output_quality>1 && aq_sleep_time<0)
      --output_quality;
  else
  if(output_quality>0 && aq_sleep_time<-0.050f) // 50ms
      output_quality=0;
//  printf("total: %8.6f  sleep: %8.6f  q: %d\n",(0.000001f*aq_total_time),aq_sleep_time,output_quality);
  set_video_quality(sh_video,output_quality);
}

} // end if(sh_video)

/* RE: the upstream PAUSE, OSD timeout and EDL blocks are replaced by: */
mplayer_pause_handle();
mplayer_setpos_handle();

//================= Keyboard events, SEEKing ====================

  current_module="key_events";

{
  mp_cmd_t* cmd;
  int brk_cmd = 0;
  while( !brk_cmd && (cmd = mp_input_get_cmd(0,0,0)) != NULL) {
   if(!set_property_command(cmd))
    switch(cmd->id) {
    case MP_CMD_SEEK : {
      float v;
      int abs;
      if(sh_video)
        osd_show_percentage = sh_video->fps;
      v = cmd->args[0].v.f;
      abs = (cmd->nargs > 1) ? cmd->args[1].v.i : 0;
      if(abs==2) { /* Absolute seek to a specific timestamp in seconds */
        abs_seek_pos = 1;
	if(sh_video)
	  osd_function= (v > sh_video->pts) ? OSD_FFW : OSD_REW;
	rel_seek_secs = v;
      }
      else if(abs) { /* Absolute seek by percentage */
	abs_seek_pos = 3;
	if(sh_video)
	  osd_function= OSD_FFW;   // Direction isn't set correctly
	rel_seek_secs = v/100.0;
      }
      else {
	rel_seek_secs+= v;
	osd_function= (v > 0) ? OSD_FFW : OSD_REW;
      }
      brk_cmd = 1;
    } break;
    case MP_CMD_SET_PROPERTY: {
        m_option_t* prop = mp_property_find(cmd->args[0].v.s);
        if(!prop) mp_msg(MSGT_CPLAYER,MSGL_WARN,"Unkown property: '%s'\n",cmd->args[0].v.s);
        else if(m_property_parse(prop,cmd->args[1].v.s) <= 0)
            mp_msg(MSGT_CPLAYER,MSGL_WARN,"Failed to set property '%s' to '%s'.\n",
                   cmd->args[0].v.s,cmd->args[1].v.s);
        
    } break;
    case MP_CMD_GET_PROPERTY: {
        m_option_t* prop;
        void* val;
        prop = mp_property_find(cmd->args[0].v.s);
        if(!prop) {
            mp_msg(MSGT_CPLAYER,MSGL_WARN,"Unkown property: '%s'\n",cmd->args[0].v.s);
            break;
        }
        /* Use m_option_print directly to get easily parseable values. */
        val = calloc(1,prop->type->size);
        if(m_property_do(prop,M_PROPERTY_GET,val) <= 0) {
            mp_msg(MSGT_CPLAYER,MSGL_WARN,"Failed to get value of property '%s'.\n",
                   cmd->args[0].v.s);
            break;
        }
        tmp = m_option_print(prop,val);
        if(!tmp || tmp == (char*)-1) {
            mp_msg(MSGT_CPLAYER,MSGL_WARN,"Failed to print value of property '%s'.\n",
                   cmd->args[0].v.s);
            break;
        }
        mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_%s=%s\n",cmd->args[0].v.s,tmp);
        free(tmp);
    } break;
    case MP_CMD_EDL_MARK:
      if( edl_fd ) {
	float v = sh_video ? sh_video->pts :
	    playing_audio_pts(sh_audio, d_audio, audio_out);

	if(begin_skip == MP_NOPTS_VALUE)
	{
	  begin_skip = v; 
	  mp_msg(MSGT_CPLAYER, MSGL_INFO, MSGTR_EdloutStartSkip);
	}else{
	  if(begin_skip > v)
	  {
	    mp_msg(MSGT_CPLAYER, MSGL_WARN, MSGTR_EdloutBadStop);
	  }else{
	    fprintf(edl_fd, "%f %f %d\n", begin_skip, v, 0);
	    mp_msg(MSGT_CPLAYER, MSGL_INFO, MSGTR_EdloutEndSkip);
	  }
	  begin_skip = MP_NOPTS_VALUE;
	}
      }
      break;
    case MP_CMD_SWITCH_RATIO : {
      if (cmd->nargs == 0 || cmd->args[0].v.f == -1)
	movie_aspect = (float) sh_video->disp_w / sh_video->disp_h;
      else
	movie_aspect = cmd->args[0].v.f;
      mpcodecs_config_vo (sh_video, sh_video->disp_w, sh_video->disp_h, 0);
    } break;
    case MP_CMD_SPEED_INCR : {
      float v = cmd->args[0].v.f;
      playback_speed += v;
      set_osd_msg(OSD_MSG_SPEED,1,osd_duration,MSGTR_OSDSpeed, playback_speed);
      build_afilter_chain(sh_audio, &ao_data);
    } break;
    case MP_CMD_SPEED_MULT : {
      float v = cmd->args[0].v.f;
      playback_speed *= v;
      set_osd_msg(OSD_MSG_SPEED,1,osd_duration,MSGTR_OSDSpeed, playback_speed);
      build_afilter_chain(sh_audio, &ao_data);
    } break;
    case MP_CMD_SPEED_SET : {
      float v = cmd->args[0].v.f;
      playback_speed = v;
      set_osd_msg(OSD_MSG_SPEED,1,osd_duration,MSGTR_OSDSpeed, playback_speed);
      build_afilter_chain(sh_audio, &ao_data);
    } break;
    case MP_CMD_FRAME_STEP :
    case MP_CMD_PAUSE : {
      cmd->pausing = 1;
      brk_cmd = 1;
    } break;
    case MP_CMD_FILE_FILTER : {
      file_filter = cmd->args[0].v.i;
      break;
    }
    case MP_CMD_QUIT : {
      exit_player_with_rc(MSGTR_Exit_quit, (cmd->nargs > 0)? cmd->args[0].v.i : 0);
    }
    case MP_CMD_GRAB_FRAMES : {
      grab_frames=2;
    } break;
    case MP_CMD_PLAY_TREE_STEP : {
      /* RE: vendor: the step is was_next_pre_flag (set by the next/previous API calls), read
         at each use; cmd->args[0] is ignored */
      int force = cmd->args[1].v.i;

#ifdef HAVE_NEW_GUI
     if (use_gui) {
	int i=0;
        if (was_next_pre_flag>0)
	  for (i=0;i<was_next_pre_flag;i++)
	    mplNext();
        else
	  for (i=0;i<-1*was_next_pre_flag;i++)
	    mplPrev();
     } else
#endif
     {
      if(!force && playtree_iter) {
	play_tree_iter_t* i = play_tree_iter_new_copy(playtree_iter);
	
	if(play_tree_iter_step(i,was_next_pre_flag,0) == PLAY_TREE_ITER_ENTRY)
	  eof = (was_next_pre_flag > 0) ? PT_NEXT_ENTRY : PT_PREV_ENTRY;
	play_tree_iter_free(i);
      } else
	eof = (was_next_pre_flag > 0) ? PT_NEXT_ENTRY : PT_PREV_ENTRY;
      if(eof)
	play_tree_step = was_next_pre_flag;
      brk_cmd = 1;
     }
    } break;
    case MP_CMD_PLAY_TREE_UP_STEP : {
      int n = cmd->args[0].v.i > 0 ? 1 : -1;
      int force = cmd->args[1].v.i;

      if(!force && playtree_iter) {
	play_tree_iter_t* i = play_tree_iter_new_copy(playtree_iter);
	if(play_tree_iter_up_step(i,n,0) == PLAY_TREE_ITER_ENTRY)
	  eof = (n > 0) ? PT_UP_NEXT : PT_UP_PREV;
	play_tree_iter_free(i);
      } else
	eof = (n > 0) ? PT_UP_NEXT : PT_UP_PREV;
      brk_cmd = 1;
    } break;
    case MP_CMD_PLAY_ALT_SRC_STEP : {
      if(playtree_iter && playtree_iter->num_files > 1) {
	int v = cmd->args[0].v.i;
	if(v > 0 && playtree_iter->file < playtree_iter->num_files)
	  eof = PT_NEXT_SRC;
	else if(v < 0 && playtree_iter->file > 1)
	  eof = PT_PREV_SRC;
      }
      brk_cmd = 1;
    } break;
    case MP_CMD_SUB_STEP : {
#ifdef USE_SUB
    if (sh_video) {
      int movement = cmd->args[0].v.i;
      step_sub(subdata, sh_video->pts, movement);
#ifdef USE_ASS
      if (ass_track)
        sub_delay += ass_step_sub(ass_track, (sh_video->pts + sub_delay) * 1000 + .5, movement) / 1000.;
#endif
      set_osd_msg(OSD_MSG_SUB_DELAY,1,osd_duration,
                  MSGTR_OSDSubDelay, ROUND(sub_delay*1000));
    }
#endif
    } break;
    case MP_CMD_SUB_LOG : {
#ifdef USE_SUB
	log_sub();
#endif
    } break;
    case MP_CMD_OSD :  {
	int v = cmd->args[0].v.i;
	int max = use_term_osd ? MAX_TERM_OSD_LEVEL : MAX_OSD_LEVEL;
	if(osd_level > max) osd_level = max;
	if(v < 0)
	  osd_level=(osd_level+1)%(max+1);
	else
	  osd_level= v > max ? max : v;
	/* Show OSD state when disabled, but not when an explicit
	   argument is given to the OSD command, i.e. in slave mode. */
	if (v == -1 && osd_level <= 1)
	  set_osd_msg(OSD_MSG_OSD_STATUS,0,osd_duration,
                      MSGTR_OSDosd, osd_level ? MSGTR_OSDenabled : MSGTR_OSDdisabled);
	else
	  rm_osd_msg(OSD_MSG_OSD_STATUS);
    } break;
    case MP_CMD_OSD_SHOW_TEXT :  {
      set_osd_msg(OSD_MSG_TEXT,cmd->args[2].v.i,
                  (cmd->args[1].v.i < 0 ? osd_duration : cmd->args[1].v.i),
                  "%-.63s",cmd->args[0].v.s);
    } break;
    case MP_CMD_OSD_SHOW_PROPERTY_TEXT : {
      char* txt = m_properties_expand_string(mp_properties,cmd->args[0].v.s);
      /* if no argument supplied take default osd_duration, else <arg> ms. */
      if(txt) {
        set_osd_msg(OSD_MSG_TEXT,cmd->args[2].v.i,
                    (cmd->args[1].v.i < 0 ? osd_duration : cmd->args[1].v.i),
                    "%-.63s",txt);
        free(txt);
      }
    } break;
    case MP_CMD_LOADFILE : {
      play_tree_t* e = play_tree_new();
      play_tree_add_file(e,cmd->args[0].v.s);

      if (cmd->args[1].v.i) // append
        play_tree_append_entry(playtree, e);
      else {
      // Go back to the starting point.
      /* RE: vendor: play_tree_free_list() is the loop body (upstream: an empty loop, then
         one call), as if the ';' after the NOP comment were missing */
      while(play_tree_iter_up_step(playtree_iter,0,1) != PLAY_TREE_ITER_END)
        play_tree_free_list(playtree->child,1);
      play_tree_set_child(playtree,e);
      play_tree_iter_step(playtree_iter,0,0);
      eof = PT_NEXT_SRC;
      }
      brk_cmd = 1;
    } break;
    case MP_CMD_LOADLIST : {
      play_tree_t* e = parse_playlist_file(cmd->args[0].v.s);
      if(!e)
	mp_msg(MSGT_CPLAYER,MSGL_ERR,MSGTR_PlaylistLoadUnable,cmd->args[0].v.s);
      else {
	if (cmd->args[1].v.i) // append
	  play_tree_append_entry(playtree, e);
	else {
	// Go back to the starting point.
	/* RE: vendor: play_tree_free_list() is the loop body (upstream: an empty loop, then
	   one call), as if the ';' after the NOP comment were missing */
	while(play_tree_iter_up_step(playtree_iter,0,1) != PLAY_TREE_ITER_END)
	  play_tree_free_list(playtree->child,1);
	play_tree_set_child(playtree,e);
	play_tree_iter_step(playtree_iter,0,0);
	eof = PT_NEXT_SRC;	
	}
      }
      brk_cmd = 1;
    } break;
#ifdef USE_RADIO
    case MP_CMD_RADIO_STEP_CHANNEL :  {
      if (demuxer->stream->type==STREAMTYPE_RADIO) {
          int v = cmd->args[0].v.i;
          if(v > 0)
              radio_step_channel(demuxer->stream, RADIO_CHANNEL_HIGHER);
          else
              radio_step_channel(demuxer->stream, RADIO_CHANNEL_LOWER);
          if (radio_get_channel_name(demuxer->stream)) {
              set_osd_msg(OSD_MSG_RADIO_CHANNEL,1,osd_duration,
                      MSGTR_OSDChannel, radio_get_channel_name(demuxer->stream));
          }
      }
    } break;
    case MP_CMD_RADIO_SET_CHANNEL :  {
        if (demuxer->stream->type== STREAMTYPE_RADIO) {
            radio_set_channel(demuxer->stream, cmd->args[0].v.s);
            if (radio_get_channel_name(demuxer->stream)) {
                set_osd_msg(OSD_MSG_RADIO_CHANNEL,1,osd_duration,
                      MSGTR_OSDChannel, radio_get_channel_name(demuxer->stream));
            }
        }
    } break;
    case MP_CMD_RADIO_SET_FREQ :  {
      if (demuxer->stream->type==  STREAMTYPE_RADIO)
        radio_set_freq(demuxer->stream, cmd->args[0].v.f);
    } break;
#endif
#ifdef USE_TV
    case MP_CMD_TV_SET_FREQ :  {
      if (file_format == DEMUXER_TYPE_TV)
        tv_set_freq((tvi_handle_t*)(demuxer->priv), cmd->args[0].v.f * 16.0);
    } break;
    case MP_CMD_TV_SET_NORM :  {
      if (file_format == DEMUXER_TYPE_TV)
        tv_set_norm((tvi_handle_t*)(demuxer->priv), cmd->args[0].v.s);
    } break;
    case MP_CMD_TV_STEP_CHANNEL :  {
      if (file_format == DEMUXER_TYPE_TV) {
	int v = cmd->args[0].v.i;
	if(v > 0){
	  tv_step_channel((tvi_handle_t*)(demuxer->priv), TV_CHANNEL_HIGHER);
	} else {
	  tv_step_channel((tvi_handle_t*)(demuxer->priv), TV_CHANNEL_LOWER);
	}
        if (tv_channel_list) {
          set_osd_msg(OSD_MSG_TV_CHANNEL,1,osd_duration,
                      MSGTR_OSDChannel, tv_channel_current->name);
          //vo_osd_changed(OSDTYPE_SUBTITLE);
        }
      }
    } 
#ifdef HAS_DVBIN_SUPPORT
	if((stream->type == STREAMTYPE_DVB) && stream->priv)
	{
	  dvb_priv_t *priv = (dvb_priv_t*) stream->priv;
	  if(priv->is_on)
	  {
		int dir;
		int v = cmd->args[0].v.i;
	    
		last_dvb_step = v;	
		if(v > 0)
			dir = DVB_CHANNEL_HIGHER;
		else
			dir = DVB_CHANNEL_LOWER;
			
			
		if(dvb_step_channel(priv, dir))
			eof = dvbin_reopen = 1;
	  }
	}
#endif /* HAS_DVBIN_SUPPORT */
    break;
    case MP_CMD_TV_SET_CHANNEL :  {
      if (file_format == DEMUXER_TYPE_TV) {
	tv_set_channel((tvi_handle_t*)(demuxer->priv), cmd->args[0].v.s);
	if (tv_channel_list) {
		set_osd_msg(OSD_MSG_TV_CHANNEL,1,osd_duration,
		            MSGTR_OSDChannel, tv_channel_current->name);
		//vo_osd_changed(OSDTYPE_SUBTITLE);
	}
      }
    } break;
#ifdef HAS_DVBIN_SUPPORT	
  case MP_CMD_DVB_SET_CHANNEL:  
  {
	if((stream->type == STREAMTYPE_DVB) && stream->priv)
	{
	  dvb_priv_t *priv = (dvb_priv_t*) stream->priv;
	  if(priv->is_on)
	  {
		if(priv->list->current <= cmd->args[0].v.i)
		    last_dvb_step = 1;
		else
		    last_dvb_step = -1;

  		if(dvb_set_channel(priv, cmd->args[1].v.i, cmd->args[0].v.i))
		  eof = dvbin_reopen = 1;
	  }
	}
  }
  break;
#endif /* HAS_DVBIN_SUPPORT	*/
    case MP_CMD_TV_LAST_CHANNEL :  {
      if (file_format == DEMUXER_TYPE_TV) {
	tv_last_channel((tvi_handle_t*)(demuxer->priv));
	if (tv_channel_list) {
		set_osd_msg(OSD_MSG_TV_CHANNEL,1,osd_duration,
                            MSGTR_OSDChannel, tv_channel_current->name);
		//vo_osd_changed(OSDTYPE_SUBTITLE);
	}
      }
    } break;
    case MP_CMD_TV_STEP_NORM :  {
      if (file_format == DEMUXER_TYPE_TV)
	tv_step_norm((tvi_handle_t*)(demuxer->priv));
    } break;
    case MP_CMD_TV_STEP_CHANNEL_LIST :  {
      if (file_format == DEMUXER_TYPE_TV)
	tv_step_chanlist((tvi_handle_t*)(demuxer->priv));
    } break;
#endif /* USE_TV */
    case MP_CMD_SUB_LOAD:
    {
#ifdef USE_SUB
      if (sh_video) {
        int n = set_of_sub_size;
        add_subtitles(cmd->args[0].v.s, sh_video->fps, 0);
        if (n != set_of_sub_size) {
          if (global_sub_indices[SUB_SOURCE_SUBS] < 0)
            global_sub_indices[SUB_SOURCE_SUBS] = global_sub_size;
          ++global_sub_size;
        }
      }
#endif
    } break;
    case MP_CMD_SUB_REMOVE:
    {
#ifdef USE_SUB
      if (sh_video) {
        int v = cmd->args[0].v.i;
        sub_data *subd;
        if (v < 0) {
          for (v = 0; v < set_of_sub_size; ++v) {
            subd = set_of_subtitles[v];
            mp_msg(MSGT_CPLAYER, MSGL_STATUS, MSGTR_RemovedSubtitleFile, v + 1, subd->filename);
            sub_free(subd);
            set_of_subtitles[v] = NULL;
          }
          global_sub_indices[SUB_SOURCE_SUBS] = -1;
          global_sub_size -= set_of_sub_size;
          set_of_sub_size = 0;
          if (set_of_sub_pos >= 0) {
            global_sub_pos = -2;
            vo_sub_last = vo_sub = NULL;
            vo_osd_changed(OSDTYPE_SUBTITLE);
            vo_update_osd(sh_video->disp_w, sh_video->disp_h);
            mp_input_queue_cmd(mp_input_parse_cmd("sub_select"));
          }
        }
        else if (v < set_of_sub_size) {
          subd = set_of_subtitles[v];
          mp_msg(MSGT_CPLAYER, MSGL_STATUS, MSGTR_RemovedSubtitleFile, v + 1, subd->filename);
          sub_free(subd);
          if (set_of_sub_pos == v) {
            global_sub_pos = -2;
            vo_sub_last = vo_sub = NULL;
            vo_osd_changed(OSDTYPE_SUBTITLE);
            vo_update_osd(sh_video->disp_w, sh_video->disp_h);
            mp_input_queue_cmd(mp_input_parse_cmd("sub_select"));
          }
          else if (set_of_sub_pos > v) {
            --set_of_sub_pos;
            --global_sub_pos;
          }
          while (++v < set_of_sub_size)
            set_of_subtitles[v - 1] = set_of_subtitles[v];
          --set_of_sub_size;
          --global_sub_size;
          if (set_of_sub_size <= 0)
            global_sub_indices[SUB_SOURCE_SUBS] = -1;
          set_of_subtitles[set_of_sub_size] = NULL;
        }
      }
#endif /* USE_SUB */
    } break;
    case MP_CMD_GET_SUB_VISIBILITY:
	{
#ifdef USE_SUB
	if (sh_video) {
		mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_SUB_VISIBILITY=%d\n", sub_visibility);
	}
#endif
	} break;
    case MP_CMD_SCREENSHOT :
      if(vo_config_count){
	mp_msg(MSGT_CPLAYER,MSGL_INFO,"sending VFCTRL_SCREENSHOT!\n");
	if(CONTROL_OK!=((vf_instance_t *)sh_video->vfilter)->control(sh_video->vfilter, VFCTRL_SCREENSHOT, &cmd->args[0].v.i))
	video_out->control(VOCTRL_SCREENSHOT, NULL);
      }
      break;
    case MP_CMD_VF_CHANGE_RECTANGLE:
	set_rectangle(sh_video, cmd->args[0].v.i, cmd->args[1].v.i);
	break;
	
    case MP_CMD_GET_TIME_LENGTH : {
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_LENGTH=%.2lf\n", demuxer_get_time_length(demuxer));
    } break;

    case MP_CMD_GET_FILENAME : {
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_FILENAME='%s'\n", get_metadata (META_NAME));
    } break;

    case MP_CMD_GET_VIDEO_CODEC : {
        char *inf = get_metadata (META_VIDEO_CODEC);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_VIDEO_CODEC='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_VIDEO_BITRATE : {
        char *inf = get_metadata (META_VIDEO_BITRATE);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_VIDEO_BITRATE='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_VIDEO_RESOLUTION : {
        char *inf = get_metadata (META_VIDEO_RESOLUTION);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_VIDEO_RESOLUTION='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_AUDIO_CODEC : {
        char *inf = get_metadata (META_AUDIO_CODEC);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_AUDIO_CODEC='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_AUDIO_BITRATE : {
        char *inf = get_metadata (META_AUDIO_BITRATE);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_AUDIO_BITRATE='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_AUDIO_SAMPLES : {
        char *inf = get_metadata (META_AUDIO_SAMPLES);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_AUDIO_SAMPLES='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_TITLE : {
        char *inf = get_metadata (META_INFO_TITLE);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_TITLE='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_ARTIST : {
        char *inf = get_metadata (META_INFO_ARTIST);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_ARTIST='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_ALBUM : {
        char *inf = get_metadata (META_INFO_ALBUM);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_ALBUM='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_YEAR : {
        char *inf = get_metadata (META_INFO_YEAR);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_YEAR='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_COMMENT : {
        char *inf = get_metadata (META_INFO_COMMENT);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_COMMENT='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_TRACK : {
        char *inf = get_metadata (META_INFO_TRACK);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_TRACK='%s'\n", inf);
        free (inf);
    } break;

    case MP_CMD_GET_META_GENRE : {
        char *inf = get_metadata (META_INFO_GENRE);
        if (!inf) inf = strdup ("");
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_META_GENRE='%s'\n", inf);
        free (inf);
    } break;

	case MP_CMD_GET_VO_FULLSCREEN : {
	if(video_out && vo_config_count)
		mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_VO_FULLSCREEN=%d\n", vo_fs);
	} break;
    
    case MP_CMD_GET_PERCENT_POS : {
	mp_msg(MSGT_GLOBAL,MSGL_INFO, "ANS_PERCENT_POSITION=%d\n", demuxer_get_percent_pos(demuxer));
    } break;
    case MP_CMD_GET_TIME_POS : {
      float pos = 0;
      if (sh_video)
        pos = sh_video->pts;
      else
      if (sh_audio && audio_out)
        pos = playing_audio_pts(sh_audio, d_audio, audio_out);
      mp_msg(MSGT_GLOBAL, MSGL_INFO, "ANS_TIME_POSITION=%.1f\n", pos);
    } break;
    case MP_CMD_RUN : {
#ifndef __MINGW32__
        if(!fork()) {
          execl("/bin/sh","sh","-c",cmd->args[0].v.s,NULL);
          exit(0);
        }
#endif
    } break;
    case MP_CMD_KEYDOWN_EVENTS : {
		mplayer_put_key(cmd->args[0].v.i);
    } break;
    case MP_CMD_SEEK_CHAPTER : {
        int seek = cmd->args[0].v.i;
        int abs = (cmd->nargs > 1) ? cmd->args[1].v.i : 0;
        int chap;
        float next_pts = 0;
        int num_chapters;
        char *chapter_name;

        rel_seek_secs = 0;
        abs_seek_pos = 0;
        chap = demuxer_seek_chapter(demuxer, seek, abs, &next_pts, &num_chapters, &chapter_name);
        if(chap != -1) {
            if(next_pts > -1.0) {
                abs_seek_pos = 1;
                rel_seek_secs = next_pts;
            }
            if(chapter_name) {
                set_osd_msg(OSD_MSG_TEXT, 1, osd_duration, MSGTR_OSDChapter,
                chap+1, chapter_name);
                free(chapter_name);
            }
        } else {
            if (seek > 0)
                rel_seek_secs = 1000000000.;
            else
                set_osd_msg(OSD_MSG_TEXT, 1, osd_duration, MSGTR_OSDChapter, 0, MSGTR_Unknown);
        }
        break;
    } break;
    case MP_CMD_SET_MOUSE_POS: {
        int button = -1, pointer_x, pointer_y;
        double dx, dy;
        pointer_x = cmd->args[0].v.i;
        pointer_y = cmd->args[1].v.i;
        rescale_input_coordinates(pointer_x, pointer_y, &dx, &dy);
#ifdef USE_DVDNAV
        if(stream->type == STREAMTYPE_DVDNAV && dx > 0.0 && dy > 0.0) {
            pointer_x = (int) (dx * (double) sh_video->disp_w);
            pointer_y = (int) (dy * (double) sh_video->disp_h);
            mp_dvdnav_update_mouse_pos(stream, pointer_x, pointer_y, &button);
            if(button>0) set_osd_msg(OSD_MSG_TEXT, 1, osd_duration, "Selected button number %d", button);
        }
#endif
        break;
    }
#ifdef USE_DVDNAV
    case MP_CMD_DVDNAV: {
      int button = -1;
      if(stream->type != STREAMTYPE_DVDNAV) break;

      if(mp_dvdnav_handle_input(stream, cmd->args[0].v.i, &button)) {
          uninit_player(INITED_ALL-(INITED_STREAM|INITED_INPUT|(fixed_vo ? INITED_VO : 0)));
          goto goto_enable_cache;
      } else if(button>0) set_osd_msg(OSD_MSG_TEXT, 1, osd_duration, "Selected button number %d", button);
      break;
    }
#endif
    default : {
#ifdef HAVE_NEW_GUI
      if ( ( use_gui )&&( cmd->id > MP_CMD_GUI_EVENTS ) ) guiGetEvent( guiIEvent,(char *)cmd->id );
       else
#endif
      mp_msg(MSGT_CPLAYER, MSGL_V, "Received unknown cmd %s\n",cmd->name);
    }
    }
    switch (cmd->pausing) {
      case 1: // "pausing"
        osd_function = OSD_PAUSE;
        break;
      case 3: // "pausing_toggle"
        was_paused = !was_paused;
        // fall through
      case 2: // "pausing_keep"
        if (was_paused) osd_function = OSD_PAUSE;
    }
    mp_cmd_free(cmd);
  }
}
  was_paused = 0;

  if (seek_to_sec) {
    int a,b; float d;
    
    if (sscanf(seek_to_sec, "%d:%d:%f", &a,&b,&d)==3)
	rel_seek_secs += 3600*a +60*b +d ;
    else if (sscanf(seek_to_sec, "%d:%f", &a, &d)==2)
	rel_seek_secs += 60*a +d;
    else if (sscanf(seek_to_sec, "%f", &d)==1)
	rel_seek_secs += d;

     seek_to_sec = NULL;
  }
  
  if (end_at.type != END_AT_NONE) {
    if(end_at.type == END_AT_SIZE) {
      mp_msg(MSGT_CPLAYER, MSGL_WARN, MSGTR_MPEndposNoSizeBased);
      end_at.type = END_AT_NONE;
    } else {
      end_at.pos += rel_seek_secs;
    }
  }

  if (eof) {
  puts("yecy eof-------------------");
  /* Looping. */
  if(eof==1 && loop_times>=0) {
    int l = loop_times;
    play_tree_iter_step(playtree_iter,0,0);
    loop_times = l;
    mp_msg(MSGT_CPLAYER,MSGL_V,"loop_times = %d, eof = %d\n", loop_times,eof);

    if(loop_times>1) loop_times--; else
    if(loop_times==1) loop_times=-1;
    play_n_frames=play_n_frames_mf;
    eof=0;
    abs_seek_pos=3; rel_seek_secs=0; // seek to start of movie (0%)
    loop_seek = 1;
  }
  }

  /* vendor seek: coarse seek, then decode up to PlayTimePos (is_second_setpos) */
  if (is_second_setpos == 3) {
    rel_seek_secs = ((PlayTimePos - (int)(sh_video->pts * 10.0)) - 75) * 0.1;
    if (rel_seek_secs == 0)
      rel_seek_secs = -0.01;
    demux_set_seekframe(1);
    is_second_setpos = 1;
  } else if (is_second_setpos == 2) {
    rel_seek_secs = (PlayTimePos - (int)(sh_video->pts * 10.0)) * 0.1;
    if (rel_seek_secs == 0)
      rel_seek_secs = -0.01;
    demux_set_seekframe(1);
    is_second_setpos = 0;
  } else if (is_second_setpos == 0 && rel_seek_secs) {
    ipu_image_setout(1);
    if (!is_has_save_scr) {
      demux_set_seekframe(0);
      is_second_setpos = 1;
    } else
      demux_set_seekframe(1);
  }

if(rel_seek_secs || abs_seek_pos){
  struct timeval tv;
  audio_setvol(0);
  current_module="seek";
  play_curvolume = 0;
  gettimeofday(&tv, NULL);
  do {
    if(!demux_seek(demuxer,rel_seek_secs,audio_delay,abs_seek_pos))
      goto seek_failed;
    // success:
    if(sh_video) sh_video->pts=d_video->pts;
    rel_seek_secs = (PlayTimePos - (int)(sh_video->pts * 10.0)) * 0.1;
    if (is_second_setpos != 1) {
      ipu_image_setout(is_no_pic_video);
      play_issetover = 1;
      if (was_setab_startpic) {
        if (is_has_save_scr)
          was_setpic_flag = 1;
        was_setab_startpic = 0;
      }
      break;
    }
    puts("<<<<<<<<<<<< demux_seek yecy  2 is_second_setpos=1 ------------------");
    if (isquickset) {
      play_issetover = 1;
      isquickset = 0;
      is_second_setpos = 0;
      ipu_image_setout(0);
      break;
    }
  } while (rel_seek_secs < 0);
  rel_seek_secs=0;
seek_failed:
/*
 * We saw a seek, have to rewind the EDL operations stack
 * and find the next EDL action to take care of.
 */

edl_muted = 0;
next_edl_record = edl_records;

while (next_edl_record)
{
    /* Trying to remember if we need to mute/unmute first;
     * prior EDL implementation lacks this.
     */
  
    if (next_edl_record->start_sec >= sh_video->pts)
        break;

    if (next_edl_record->action == EDL_MUTE) edl_muted = !edl_muted;
    next_edl_record = next_edl_record->next;

}
if ((user_muted | edl_muted) != mixer.muted) mixer_mute(&mixer);

  rel_seek_secs=0;
  abs_seek_pos=0;
  frame_time_remaining=0;
  current_module=NULL;
  loop_seek=0;
}

//================= Update OSD ====================
  
  update_osd_msg();
    
#ifdef USE_SUB
  // find sub
  if(subdata &&  sh_video && sh_video->pts>0){
      float pts=sh_video->pts;
      if(sub_fps==0) sub_fps=sh_video->fps;
      current_module="find_sub";
      if (pts > sub_last_pts || pts < sub_last_pts-1.0 ) {
         find_sub(subdata, (pts+sub_delay) * 
				 (subdata->sub_uses_time ? 100. : sub_fps)); 
	 if (vo_sub) vo_sub_last = vo_sub;
	 // FIXME! frame counter...
         sub_last_pts = pts;
      }
      current_module=NULL;
  }
#endif

  // DVD sub:
if(vo_config_count && vo_spudec) {
  unsigned char* packet=NULL;
  int len,timestamp;
  current_module="spudec";
  spudec_heartbeat(vo_spudec,90000*sh_video->timer);
  /* Get a sub packet from the DVD or a vobsub and make a timestamp
     relative to sh_video->timer */
  while(1) {
    // Vobsub
    len = 0;
    if(vo_vobsub) {
      if(sh_video->pts+sub_delay>=0) {
	// The + next_frame_time is there because we'll display the sub at the next frame
	len = vobsub_get_packet(vo_vobsub,sh_video->pts+sub_delay+next_frame_time,(void**)&packet,&timestamp);
	if(len > 0) {
	  timestamp -= (sh_video->pts + sub_delay - sh_video->timer)*90000;
	  mp_dbg(MSGT_CPLAYER,MSGL_V,"\rVOB sub: len=%d v_pts=%5.3f v_timer=%5.3f sub=%5.3f ts=%d \n",len,sh_video->pts,sh_video->timer,timestamp / 90000.0,timestamp);
	}
      }
    } else {
      // DVD sub
      len = ds_get_packet_sub(d_dvdsub,(unsigned char**)&packet);
      if(len > 0) {
	float x = d_dvdsub->pts - sh_video->pts;
	if (x < -10 || x > 10) // prevent missing subs on pts reset
	  timestamp = 90000*(sh_video->timer + d_dvdsub->pts + sub_delay - sh_video->pts);
	else timestamp = 90000*(sh_video->timer + sub_delay);
	mp_dbg(MSGT_CPLAYER,MSGL_V,"\rDVD sub: len=%d  v_pts=%5.3f  s_pts=%5.3f  ts=%d \n",len,sh_video->pts,d_dvdsub->pts,timestamp);
      }
    }
      if(len<=0 || !packet) break;
      if(timestamp < 0) timestamp = 0;
      else spudec_assemble(vo_spudec,packet,len,timestamp);
  }
  
  /* detect wether the sub has changed or not */
  if(spudec_changed(vo_spudec))
    vo_osd_changed(OSDTYPE_SPU);
  current_module=NULL;
}
  
} // while(!eof)

mp_msg(MSGT_GLOBAL,MSGL_V,"EOF code: %d  \n",eof);
}

mp_msg(MSGT_CPLAYER,MSGL_INFO,"\n");

if(benchmark){
  double tot=video_time_usage+vout_time_usage+audio_time_usage;
  double total_time_usage;
  total_time_usage_start=GetTimer()-total_time_usage_start;
  total_time_usage = (float)total_time_usage_start*0.000001;
  mp_msg(MSGT_CPLAYER,MSGL_INFO,"\nBENCHMARKs: VC:%8.3fs VO:%8.3fs A:%8.3fs Sys:%8.3fs = %8.3fs\n",
	 video_time_usage,vout_time_usage,audio_time_usage,
	 total_time_usage-tot,total_time_usage);
  if(total_time_usage>0.0)
    mp_msg(MSGT_CPLAYER,MSGL_INFO,"BENCHMARK%%: VC:%8.4f%% VO:%8.4f%% A:%8.4f%% Sys:%8.4f%% = %8.4f%%\n",
	   100.0*video_time_usage/total_time_usage,
	   100.0*vout_time_usage/total_time_usage,
	   100.0*audio_time_usage/total_time_usage,
	   100.0*(total_time_usage-tot)/total_time_usage,
	   100.0);
  if(total_frame_cnt && frame_dropping)
    mp_msg(MSGT_CPLAYER,MSGL_INFO,"BENCHMARKn: disp: %d (%3.2f fps)  drop: %d (%d%%)  total: %d (%3.2f fps)\n",
	total_frame_cnt-drop_frame_cnt,
	(total_time_usage>0.5)?((total_frame_cnt-drop_frame_cnt)/total_time_usage):0,
	drop_frame_cnt,
	100*drop_frame_cnt/total_frame_cnt,
	total_frame_cnt,
	(total_time_usage>0.5)?(total_frame_cnt/total_time_usage):0);
  
}

// time to uninit all, except global stuff:
uninit_player(INITED_ALL-(INITED_GUI+INITED_INPUT+(fixed_vo?INITED_VO:0)));

/* RE: no subtitle freeing */

if(eof == PT_NEXT_ENTRY || eof == PT_PREV_ENTRY) {
  eof = eof == PT_NEXT_ENTRY ? 1 : -1;
  if(play_tree_iter_step(playtree_iter,play_tree_step,0) == PLAY_TREE_ITER_ENTRY) {
    eof = 1;
  } else {
    play_tree_iter_free(playtree_iter);
    playtree_iter = NULL;
  }
  play_tree_step = 1;
} else if (eof == PT_UP_NEXT || eof == PT_UP_PREV) {
  eof = eof == PT_UP_NEXT ? 1 : -1;
  if ( playtree_iter ) {
    if(play_tree_iter_up_step(playtree_iter,eof,0) == PLAY_TREE_ITER_ENTRY) {
     eof = 1;
    } else {
      play_tree_iter_free(playtree_iter);
      playtree_iter = NULL;
    }
   }
} else if (eof != 0xfe) { // NEXT PREV SRC
     eof = eof == PT_PREV_SRC ? -1 : 1;
}

/* RE: 0xfe = replay after ChangePlayMode() */
if(eof != 0xfe && eof == 0) eof = 1;

while(playtree_iter != NULL) {
  filename = play_tree_iter_get_file(playtree_iter,eof);
  if(filename == NULL) {
    if( play_tree_iter_step(playtree_iter,eof,0) != PLAY_TREE_ITER_ENTRY) {
      play_tree_iter_free(playtree_iter);
      playtree_iter = NULL;
    };
  } else
    break;
} 

if (eof == 0xfe)
  mplayer_again_play();

if(use_gui || playtree_iter != NULL || player_idle_mode){
  if (!playtree_iter) filename = NULL;
  eof = 0;
  return; /* RE: was "goto play_next_file" */
}

/* RE: no exit_player_with_rc(MSGTR_Exit_eof, 0) */
}

void *Play_threadfun(void *arg)
{
    was_playing_flag = 1;
    PlayMp4MediaFile_();
    if (Runplayered)
        exit_player_with_rc(MSGTR_Exit_quit, 0);
    codecs_uninit_free();
    was_playing_flag = 0;
    pthread_exit("");
}

/* restart playback of the current file in the new play_dismode at PlayTimePos */
void mplayer_again_play(void)
{
    char **argv;
    exit_player_with_rc(MSGTR_Exit_quit, 0);
    codecs_uninit_free();
    if (play_dismode == 4) {
        char *argv_fs[] = { "", "-framedrop", "-fs", "-ac", "mad", play_filename };
        argv = argv_fs;
    } else {
        char *argv_nofs[] = { "", "-framedrop", "-nofs", "-ac", "mad", play_filename };
        argv = argv_nofs;
    }
    eof = 0;
    InitMp4MediaA(argv, 6);
    ipu_image_setout(1);
    play_setposmode = 3;
    eof = 0;
    /* RE: PlayTimePos is in 1/10 s, used here as seconds */
    rel_seek_secs = PlayTimePos;
    PlayMp4MediaFile_();
}
