/***************************************************************************/
/*                                                                         */
/*  mttypes.h                                                              */
/*                                                                         */
/*    Structures of the minitype driver (reconstructed; the layouts are    */
/*    the vendor's, the names are ours).  All on-disk data is little-      */
/*    endian and is read into these structures as it is (the device is     */
/*    little-endian too).                                                  */
/*                                                                         */
/***************************************************************************/


#ifndef __MTTYPES_H__
#define __MTTYPES_H__


#include <ft2build.h>
#include FT_INTERNAL_OBJECTS_H


FT_BEGIN_HEADER


  /* the driver's error values (the vendor uses these raw numbers) */
#define MT_Err_Not_Found          ( (FT_Error)0xFFFF0000L )
#define MT_Err_Invalid_Table      ( (FT_Error)0xFFFF0100L )
#define MT_Err_Out_Of_Memory      ( (FT_Error)0xFFFF0101L )
#define MT_Err_Invalid_File       ( (FT_Error)0xFFFF0104L )

#define MT_Err_Out_Of_Memory_FT   FT_Err_Out_Of_Memory


  /* table directory entry */
  typedef struct  MTF_TableRec_
  {
    FT_Byte   tag[4];
    FT_ULong  reserved;
    FT_ULong  offset;
    FT_ULong  length;

  } MTF_TableRec, *MTF_Table;


  /* `info' table: a 100-byte header, then one name record per face */
  typedef struct  MTF_NameRec_
  {
    FT_ULong   id;
    FT_Byte    name[16];
    FT_UShort  uname[16];

  } MTF_NameRec, *MTF_Name;


  typedef struct  MTF_InfoRec_
  {
    FT_Byte   date[8];
    FT_Byte   charset[16];
    FT_ULong  num_faces;
    FT_ULong  unknown1;
    FT_ULong  unknown2;
    FT_Byte   copyright[64];

    MTF_Name  names;

  } MTF_InfoRec;


  /* `head' table: a 20-byte header, then the glyph classes */
  typedef struct  MTF_ClassRec_
  {
    FT_UShort  class_id;
    FT_UShort  units;
    FT_ULong   first;
    FT_ULong   last;

  } MTF_ClassRec, *MTF_Class;


  typedef struct  MTF_HeadRec_
  {
    FT_ULong   version;
    FT_ULong   num_glyphs;
    FT_ULong   num_classes;
    FT_ULong   unknown1;
    FT_ULong   unknown2;

    MTF_Class  classes;

  } MTF_HeadRec;


  /* `glyf' table: a 6-byte header, the class records, the glyph data */
  typedef struct  MTF_GlyfClassRec_
  {
    FT_UShort  class_id;
    FT_UShort  unknown;
    FT_UShort  width;
    FT_UShort  height;
    FT_ULong   indexed;
    FT_ULong   first_index;
    FT_ULong   last_index;
    FT_ULong   format;
    FT_ULong   offset;

  } MTF_GlyfClassRec, *MTF_GlyfClass;


  typedef struct  MTF_GlyfRec_
  {
    FT_ULong       version;
    FT_UShort      num;

    MTF_GlyfClass  classes;
    FT_Byte*       data;

  } MTF_GlyfRec;


  /* `cmap' table: a 6-byte header, the subtable offsets, the subtables */
  typedef struct  MTF_CMapGroupsRec_   /* format 0: code ranges (36 bytes) */
  {
    FT_UShort  format;
    FT_UShort  encoding;
    FT_ULong   length;
    FT_ULong   num;

    FT_ULong*  starts;
    FT_ULong*  ends;
    FT_ULong*  glyphs;
    FT_ULong*  flags;
    FT_ULong*  codes;
    FT_Byte*   buffer;

  } MTF_CMapGroupsRec, *MTF_CMapGroups;


  typedef struct  MTF_CMapTableRec_    /* format 2: one code per glyph */
  {
    FT_UShort  format;
    FT_UShort  encoding;
    FT_ULong*  codes;

  } MTF_CMapTableRec, *MTF_CMapTable;


  typedef struct  MTF_CMapRec_
  {
    FT_ULong        version;
    FT_UShort       num_subtables;

    FT_ULong*       offsets;
    FT_UShort       num_groups;
    FT_UShort       num_tables;
    MTF_CMapGroups  groups;
    MTF_CMapTable   tables;

  } MTF_CMapRec;


  /* range table (`cbox', `lsbw'): an 8-byte header, then the data */

  /* the flag words: pointer-typed as in the vendor build where a     */
  /* pointer is 32 bits wide; 32-bit words elsewhere (a macro, not a  */
  /* typedef: a new declaration would shift gcc 4.1's DECL_UIDs and   */
  /* with them the generated code, see notes 24)                      */
#if FT_SIZEOF_LONG > 4 || defined( _WIN64 )
#define MTF_RANGE_FLAG  FT_ULong
#else
#define MTF_RANGE_FLAG  FT_Pointer
#endif

  typedef struct  MTF_RangeRec_
  {
    FT_ULong   version;
    FT_ULong   num;
    FT_ULong*  starts;
    FT_ULong*  ends;
    MTF_RANGE_FLAG*  flags;   /* RE: 32-bit words, only tested for    */
                              /* non-zero; pointer-typed in the vendor */
                              /* build (gcc's null-pointer branch      */
                              /* prediction shows it)                  */
    FT_Byte*   data;
    FT_Byte*   buffer;
    FT_ULong   size;

  } MTF_RangeRec, *MTF_Range;


  /* `ebdt' table: an 8-byte header, the strikes, the bitmap data */
  typedef struct  MTF_StrikeRec_
  {
    FT_Byte   format;
    FT_Byte   y_ppem;
    FT_Byte   x_ppem;
    FT_Byte   pad;
    FT_ULong  indexed;
    FT_ULong  offset;

  } MTF_StrikeRec, *MTF_Strike;


  typedef struct  MTF_EbdtRec_
  {
    FT_ULong    version;
    FT_ULong    num;

    MTF_Strike  strikes;
    FT_Byte*    data;

  } MTF_EbdtRec;


  /* `ebct' table: an 8-byte header, the index offsets, the indices */
  typedef struct  MTF_BitmapIndexRec_
  {
    FT_UShort   id;
    FT_ULong    length;
    FT_UShort   num;

    FT_UShort*  starts;
    FT_UShort*  ends;
    FT_UShort*  deltas;
    FT_UShort*  flags;
    FT_UShort*  glyphs;
    FT_Byte*    buffer;

  } MTF_BitmapIndexRec, *MTF_BitmapIndex;


  typedef struct  MTF_EbctRec_
  {
    FT_ULong         version;
    FT_ULong         num;

    FT_ULong*        offsets;
    FT_UShort        num_indices;
    MTF_BitmapIndex  indices;

  } MTF_EbctRec;


  /* `hint' table: an 8-byte header, the records, the hint data */
  typedef struct  MTF_HintRec_
  {
    FT_UShort  class_id;
    FT_UShort  width;
    FT_UShort  height;
    FT_UShort  pad;
    FT_ULong   count;
    FT_ULong   unknown;
    FT_ULong   offset;
    FT_ULong   end;

  } MTF_HintRec, *MTF_Hint;


  typedef struct  MTF_HintTableRec_
  {
    FT_ULong  version;
    FT_ULong  num;

    MTF_Hint  hints;
    FT_Byte*  data;

  } MTF_HintTableRec;


  /* the parsed font (304 bytes) */
  typedef struct  MTF_FontRec_
  {
    FT_ULong          version;
    FT_UShort         num_tables;
    FT_Byte           magic[8];
    MTF_Table         tables;

    MTF_InfoRec       info;
    MTF_HeadRec       head;
    MTF_GlyfRec       glyf;
    MTF_CMapRec       cmap;
    MTF_RangeRec      cbox;
    MTF_RangeRec      lsbw;
    MTF_EbdtRec       ebdt;
    MTF_EbctRec       ebct;
    MTF_HintTableRec  hint;

  } MTF_FontRec, *MTF_Font;


  /* `ebdt' strike data header (28 bytes, not aligned in the file) */
  typedef struct  MTF_StrikeHeaderRec_
  {
    FT_ULong  unknown;
    FT_ULong  version;
    FT_ULong  unknown2;
    FT_ULong  metrics;
    FT_ULong  colors;
    FT_ULong  offsets;
    FT_ULong  bits;

  } MTF_StrikeHeader;


  /* `ebdt' glyph metrics (5 bytes) */
  typedef struct  MTF_BitmapMetrics_
  {
    FT_Char  left;
    FT_Char  top;
    FT_Byte  width;
    FT_Byte  height;
    FT_Byte  advance;

  } MTF_BitmapMetrics;


  /* `ebdt' strike colours (8 bytes) */
  typedef struct  MTF_BitmapColors_
  {
    FT_UShort  unknown[2];
    FT_UShort  colors[2];

  } MTF_BitmapColors;


  /* a `cbox' entry: the glyph's box in font units */
  typedef struct  MT_BoxRec_
  {
    FT_Short  xMin, yMin;
    FT_Short  xMax, yMax;

  } MT_BoxRec, *MT_Box;


  typedef struct  MT_VectorRec_
  {
    FT_Pos  x;
    FT_Pos  y;

  } MT_VectorRec, *MT_Vector;


  /* the outline being built, in font units (centred on the em box) */
  typedef struct  MT_OutlineRec_
  {
    FT_Short    n_contours;
    FT_Short    n_points;
    FT_Short    max_points;    /* in units of 128 points */
    FT_UInt     width;
    FT_UInt     height;
    MT_Vector   points;
    FT_Byte*    tags;
    FT_Short*   contours;

    FT_Int      has_box;
    MT_BoxRec   box;

  } MT_OutlineRec, *MT_Outline;


  /* format 4 part records: a 2-byte header, then one 4-byte entry per  */
  /* sub-font; the vendor reads both through 32-bit bitfield words, so  */
  /* the header word also covers the first entry's x and y bytes        */
  typedef struct  MT_PartHeaderRec_
  {
    FT_UInt32  count : 5;     /* the number of components    */
    FT_UInt32  index : 11;    /* the component (or its group) */
    FT_UInt32  pad   : 16;

  } MT_PartHeaderRec;


  typedef struct  MT_PartScaleRec_   /* the second half of an entry */
  {
    FT_UInt32  xscale : 6;
    FT_UInt32  yscale : 6;
    FT_UInt32  scale  : 4;
    FT_UInt32  pad    : 16;

  } MT_PartScaleRec;


  /* format 4 component records: a 2-byte index, then 6 bytes per */
  /* sub-font: scale, x, y and this 32-bit word (read unaligned)  */
  typedef struct  MT_CompScaleRec_
  {
    FT_UInt32  xscale : 6;
    FT_UInt32  yscale : 6;
    FT_Int32   dx     : 6;
    FT_Int32   dy     : 6;
    FT_UInt32  pad    : 8;

  } MT_CompScaleRec;


  /* the transformation of one component (stroke group) of a glyph */
  typedef struct  MT_ComponentRec_
  {
    FT_Long  index;      /* the stroke group                     */
    FT_Long  scale;      /* the scale of the stroke deltas, /128 */
    FT_Long  x, y;       /* the offset                           */
    FT_Long  xscale;     /* the scales of the points, /128       */
    FT_Long  yscale;
    FT_Long  dx, dy;     /* the adjustments of special points    */

  } MT_ComponentRec;


  /* a glyph being built (124 bytes) */
  typedef struct  MT_GlyphRec_
  {
    FT_ULong         sub_index;
    FT_ULong         advance;
    FT_ULong         vadvance;

    MT_OutlineRec    outline;
    FT_Short         lsb;
    FT_Short         lsb_advance;

    MT_ComponentRec  comp;

    FT_Byte*         index_table;
    FT_Byte*         comp_table;
    FT_Byte*         stroke_table;
    FT_Byte*         part_table;
    FT_ULong         num_parts;
    FT_UShort        format;
    FT_UShort        unknown;
    FT_UShort        unknown2;
    FT_UShort        num_sub;
    FT_Byte*         sub_table;

    FT_Memory        memory;

  } MT_GlyphRec, *MT_Glyph;


  typedef struct  MT_FaceRec_
  {
    FT_FaceRec   root;
    MTF_FontRec  font;

  } MT_FaceRec, *MT_Face;


  typedef struct  MT_GlyphSlotRec_
  {
    FT_GlyphSlotRec  root;
    FT_UInt          glyph_index;

  } MT_GlyphSlotRec, *MT_GlyphSlot;


  typedef struct  MT_DriverRec_
  {
    FT_DriverRec  root;
    FT_Pointer    unused;

  } MT_DriverRec, *MT_Driver;


  typedef struct  MT_CMapRec_
  {
    FT_CMapRec  cmap;
    FT_ULong    unused;

  } MT_CMapRec, *MT_CMap;


FT_END_HEADER

#endif /* __MTTYPES_H__ */


/* END */
