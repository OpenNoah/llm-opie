/*
 * catchscreen FILE: the screen (/dev/fb0, 32 bits a pixel) as a JPEG file. The JPEG functions are those of example.c of
 * libjpeg (Independent JPEG Group).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <setjmp.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>

#include <jpeglib.h>

int image_width;
int image_height;
int fb_width;
int fb_height;
unsigned char *fbp = NULL;
JSAMPLE image_buffer[5000000];          /* Vendor bug: no check of the size of the screen */

unsigned char *GetFrameBuffer(char unused)
{
    int fbfd = 0;
    unsigned int screensize = 0;
    struct fb_var_screeninfo vinfo;

    fbfd = open("/dev/fb0", O_RDWR);
    if (fbfd < 0) {
        printf("Error: cannot open framebuffer device.\n");
        exit(1);
    }
    if (ioctl(fbfd, FBIOGET_VSCREENINFO, &vinfo)) {
        printf("Error reading fixed information.\n");
        exit(2);
    }
#ifndef __mips__
    if (vinfo.xres * vinfo.yres * 3 > sizeof(image_buffer))
        exit(2);
#endif
    screensize = vinfo.xres * vinfo.yres * vinfo.bits_per_pixel / 8;
    printf("------------------filesize: %d \n", screensize);
    fb_width = vinfo.xres;
    fb_height = vinfo.yres;
    fbp = mmap(0, screensize, PROT_READ | PROT_WRITE, MAP_SHARED, fbfd, 0);
    if (fbp == MAP_FAILED) {
        printf("Error: failed to map framebuffer device to memory.\n");
        exit(4);
    }
    close(fbfd);
    return fbp;
}

void write_JPEG_file(char *filename, int quality)
{
    struct jpeg_compress_struct cinfo;
    struct jpeg_error_mgr jerr;
    FILE *outfile;
    JSAMPROW row_pointer[1];
    int row_stride;

    cinfo.err = jpeg_std_error(&jerr);
    jpeg_create_compress(&cinfo);
    if ((outfile = fopen(filename, "wb")) == NULL) {
        fprintf(stderr, "can't open %s\n", filename);
        exit(1);
    }
    jpeg_stdio_dest(&cinfo, outfile);
    cinfo.image_width = image_width;
    cinfo.image_height = image_height;
    cinfo.input_components = 3;
    cinfo.in_color_space = JCS_RGB;
    jpeg_set_defaults(&cinfo);
    jpeg_set_quality(&cinfo, quality, TRUE);
    jpeg_start_compress(&cinfo, TRUE);
    row_stride = image_width * 3;
    while (cinfo.next_scanline < cinfo.image_height) {
        row_pointer[0] = &image_buffer[cinfo.next_scanline * row_stride];
        (void)jpeg_write_scanlines(&cinfo, row_pointer, 1);
    }
    jpeg_finish_compress(&cinfo);
    fclose(outfile);
    jpeg_destroy_compress(&cinfo);
}

struct my_error_mgr {
    struct jpeg_error_mgr pub;
    jmp_buf setjmp_buffer;
};
typedef struct my_error_mgr *my_error_ptr;

static void my_error_exit(j_common_ptr cinfo)
{
    my_error_ptr myerr = (my_error_ptr)cinfo->err;
    (*cinfo->err->output_message)(cinfo);
    longjmp(myerr->setjmp_buffer, 1);
}

void put_scanline_someplace(void *buffer, int row_stride)
{
    static int i = 0;
    memcpy(image_buffer + i, buffer, row_stride);
    i += row_stride;
}

/* Never called, like getraw_bak() and showraw() */
int read_JPEG_file(char *filename)
{
    struct jpeg_decompress_struct cinfo;
    struct my_error_mgr jerr;
    FILE *infile;
    JSAMPARRAY buffer;
    int row_stride;

    if ((infile = fopen(filename, "rb")) == NULL) {
        fprintf(stderr, "can't open %s\n", filename);
        return 0;
    }
    cinfo.err = jpeg_std_error(&jerr.pub);
    jerr.pub.error_exit = my_error_exit;
    if (setjmp(jerr.setjmp_buffer)) {
        jpeg_destroy_decompress(&cinfo);
        fclose(infile);
        return 0;
    }
    jpeg_create_decompress(&cinfo);
    jpeg_stdio_src(&cinfo, infile);
    (void)jpeg_read_header(&cinfo, TRUE);
    (void)jpeg_start_decompress(&cinfo);
    image_width = cinfo.output_width;
    image_height = cinfo.output_height;
    row_stride = cinfo.output_width * cinfo.output_components;
    buffer = (*cinfo.mem->alloc_sarray)((j_common_ptr)&cinfo, JPOOL_IMAGE, row_stride, 1);
    while (cinfo.output_scanline < cinfo.output_height) {
        (void)jpeg_read_scanlines(&cinfo, buffer, 1);
        put_scanline_someplace(buffer[0], row_stride);
    }
    (void)jpeg_finish_decompress(&cinfo);
    jpeg_destroy_decompress(&cinfo);
    fclose(infile);
    return 1;
}

/* A screen of 16 bits */
void getraw_bak(void)
{
    int unused;
    unsigned short pixel;
    unsigned char *dst;
    unsigned char *src;
    int i;

    image_width = fb_width;
    image_height = fb_height;
    dst = image_buffer;
    src = fbp;
    printf("fb_width=%i  fb_height=%i\n", fb_width, fb_height);
    for (i = 0; i < image_width * image_height; i++) {
        pixel = *(unsigned short *)src;
        dst[0] = (pixel & 0xf800) >> 8;
        dst[1] = (pixel & 0x07e0) >> 3;
        dst[2] = ((char)pixel & 0x1f) << 3;
        src += 2;
        dst += 3;
    }
}

void getraw(void)
{
    int unused1, unused2;
    unsigned char *dst;
    unsigned char *src;
    int i;

    image_width = fb_width;
    image_height = fb_height;
    dst = image_buffer;
    src = fbp;
    printf("fb_width=%i  fb_height=%i\n", fb_width, fb_height);
    for (i = 0; i < image_width * image_height; i++) {
        dst[2] = *src;
        src++;
        dst[1] = *src;
        src++;
        dst[0] = *src;
        src++;
        src++;
        dst += 3;
    }
}

/* image_buffer to a screen of 16 bits */
void showraw(void)
{
    int y;
    int x;
    char *src;
    unsigned char *dst;
    unsigned short r, g, b;
    unsigned short pixel;

    src = (char *)image_buffer;
    dst = fbp;
    for (y = 0; y < image_height; y++) {
        for (x = 0; x < image_width; x++) {
            r = g = b = pixel = 0;
            r = src[0];
            r = (r & 0xf8) << 8;
            g = src[1];
            g = (g & 0xfc) << 3;
            b = src[2];
            b = (b & 0xf8) >> 3;
            pixel = r | g | b;
            memcpy(dst, &pixel, 2);
            dst += 2;
            src += 3;
        }
        dst = fbp + (y * 2 + 2) * fb_width;
    }
}

int main(int argc, char **argv)
{
    fbp = GetFrameBuffer(0);
    printf("this is catchscreen\n");
    if (argc != 2) {
        printf("usage:\tcatchscreen outfile \n");
        exit(0);
    }
    getraw();
    write_JPEG_file(argv[1], 100);
    return 0;
}
