/***************************************************************************/
/*                                                                         */
/*  minitype.c                                                             */
/*                                                                         */
/*    The NP1501 vendor's FreeType driver for HiFont MiniType (.mtf)       */
/*    fonts, reconstructed from the vendor's libfreetype.so.6.3.8.         */
/*                                                                         */
/*    The names of the exported functions and objects are the vendor's;    */
/*    everything else (file name, static function names, structure and    */
/*    field names) is ours.  Vendor quirks are kept and marked `RE:'.      */
/*                                                                         */
/*    Behaviour matches the vendor driver; not every function compiles    */
/*    to the vendor's code yet (see np1501/notes/24-libfreetype.md).       */
/*                                                                         */
/***************************************************************************/


#include <ft2build.h>
#include FT_INTERNAL_DEBUG_H
#include FT_INTERNAL_OBJECTS_H
#include FT_INTERNAL_STREAM_H
#include FT_INTERNAL_GLYPH_LOADER_H

  /* The driver was written for a 32-bit target: it overlays FT_ULong  */
  /* arrays and structures on the file's 32-bit words and does its     */
  /* arithmetic in 32 bits.  Keep those semantics on 64-bit hosts (the */
  /* FreeType headers above keep their own types).  The one value that */
  /* holds an address (MT_do_hinting's `offset') is a size_t.  Only    */
  /* where long is wider than 32 bits: on the target, unsigned int and */
  /* unsigned long are distinct types to gcc 4.1 (alias sets) and the  */
  /* mapping would change the generated code.                          */
#if FT_SIZEOF_LONG > 4
#define FT_ULong  FT_UInt32
#define FT_Long   FT_Int32
#endif

#include "mttypes.h"


  /* RE: prototypes of the two lookups (they also shift gcc 4.1's     */
  /* DECL_UIDs: with them get_embeded_index_by_glyph_index gets the    */
  /* vendor's operand orders, notes 24)                                */

  FT_ULong
  get_glyph_index_by_encode( MTF_Font  font,
                             FT_ULong  code,
                             FT_Int    encoding );

  FT_ULong
  get_embeded_index_by_glyph_index( MTF_Font   font,
                                    FT_UShort  glyph_index,
                                    FT_UInt    strike_id );




  /* the 64-entry byte permutation used to read the 3- and 4-byte offsets */
  /* of the glyph and bitmap indices (writable data in the vendor build)  */
  unsigned char  mri[64] =
  {
    0x0F, 0x37, 0x17, 0x3F, 0x1F, 0x27, 0x07, 0x2F,
    0x0E, 0x36, 0x16, 0x3E, 0x1E, 0x26, 0x06, 0x2E,
    0x0D, 0x35, 0x15, 0x3D, 0x1D, 0x25, 0x05, 0x2D,
    0x0C, 0x34, 0x14, 0x3C, 0x1C, 0x24, 0x04, 0x2C,
    0x0B, 0x33, 0x13, 0x3B, 0x1B, 0x23, 0x03, 0x2B,
    0x0A, 0x32, 0x12, 0x3A, 0x1A, 0x22, 0x02, 0x2A,
    0x09, 0x31, 0x11, 0x39, 0x19, 0x21, 0x01, 0x29,
    0x08, 0x30, 0x10, 0x38, 0x18, 0x20, 0x00, 0x28
  };


  /* read an unsigned little-endian value of `n' bytes */
  static FT_ULong
  mt_get_value( FT_Byte*  p,
                FT_UInt   n )
  {
    FT_ULong  value = 0;
    FT_UInt   i;


    for ( i = 0; i < n; i++ )
      value |= (FT_ULong)*p++ << ( i * 8 );

    return value;
  }


  FT_Error
  MT_do_hinting( MT_Face     face,
                 FT_Bitmap*  bitmap,
                 FT_UInt     glyph_index )
  {
    MTF_HeadRec*   head;
    MTF_Class      cls;
    MTF_GlyfClass  gc;
    MTF_Hint       hint;
    FT_ULong       i, idx, start, end;
    size_t         offset;
    FT_ULong       pos;
    FT_UShort      class_id;
    FT_Byte*       base;


    if ( face->font.hint.num == 0 || bitmap->pixel_mode == FT_PIXEL_MODE_MONO )
      return 0;

    head = &face->font.head;
    if ( glyph_index < 4 )
      return MT_Err_Not_Found;
    glyph_index -= 4;

    for ( i = 0; i < head->num_classes; i++ )
    {
      cls = head->classes + i;
      if ( glyph_index >= cls->first && glyph_index <= cls->last )
      {
        idx = glyph_index - cls->first;
        break;
      }
    }
    class_id = cls->class_id;
    if ( i == head->num_classes )
      return MT_Err_Not_Found;

    for ( i = 0, gc = face->font.glyf.classes;
          i < face->font.glyf.num;
          i++, gc++ )
      if ( gc->class_id == class_id )
        break;
    if ( i == face->font.glyf.num )
      return MT_Err_Not_Found;

    idx += gc->first_index;
    if ( idx > gc->last_index )
      return MT_Err_Not_Found;

    for ( i = 0, hint = face->font.hint.hints;
          i < face->font.hint.num;
          i++, hint++ )
      if ( hint->class_id == class_id )
        break;
    if ( i == face->font.hint.num )
      return MT_Err_Not_Found;

    if ( hint->width != face->root.size->metrics.y_ppem )
      return 0;
    if ( hint->height != face->root.size->metrics.x_ppem )
      return 0;

    offset = (size_t)( face->font.hint.data + hint->offset );

    for ( i = 0; i < hint->count; i++, offset += 6 )
    {
      if ( ( mt_get_value( (FT_Byte*)offset, 2 ) & 0xFFFF ) == idx )
      {
        start = mt_get_value( (FT_Byte*)offset + 2, 4 );
        if ( hint->count - 1 == i )
          end = hint->end;
        else
          end = mt_get_value( (FT_Byte*)offset + 8, 4 );
        break;
      }
    }
    if ( i == hint->count )
      return MT_Err_Not_Found;

    /* The row records are addressed both as an integer (offset + pos) */
    /* and through `base'; with gcc 4.1 this mix (and the number of    */
    /* temporaries it creates, see notes 24) gives the vendor code.    */
    base   = face->font.hint.data + hint->offset + start;
    offset = (size_t)base;
    pos    = 0;
    for (;;)
    {
      FT_Byte*   p     = (FT_Byte*)( offset + pos );
      FT_UInt    row   = p[0];
      FT_Byte    count = p[1];
      FT_UInt    k;


      pos += 2;
      for ( k = 0; k < count; k++ )
      {
        FT_Byte*  q   = base + pos;
        FT_Byte   col = q[0];
        FT_Byte   val = q[1];


        if ( col < hint->height && (FT_UShort)row < hint->width )
          bitmap->buffer[row * bitmap->pitch + col] = val;
        pos += 2;
      }
      if ( start + pos >= end )
        return 0;
    }
  }


  /* the `do_hinting' interface: hint the bitmap of a loaded glyph */
  static FT_Error
  mt_do_hinting_service( MT_GlyphSlot  slot )
  {
    return MT_do_hinting( (MT_Face)slot->root.face,
                          &slot->root.bitmap,
                          slot->glyph_index );
  }


  static FT_Byte
  mt_get_byte( FT_Byte*  p )
  {
    return p[0];
  }


  /* look up `idx' in a range table (cbox); fill `box' and return 1 */
  static FT_Int
  mt_get_range( MTF_Range  range,
                MT_Box     box,
                FT_ULong   idx )
  {
    FT_ULong  i;
    FT_ULong  pos = 0;


    if ( !range->size || !range->num )
      return 0;

    for ( i = 0; i < range->num; i++ )
    {
      if ( idx >= range->starts[i] && idx <= range->ends[i] )
        break;

      if ( range->flags[i] )
        pos++;
      else
        pos += range->ends[i] - range->starts[i] + 1;
    }
    if ( i == range->num )
      return 0;

    if ( !range->flags[i] )
      pos += idx - range->starts[i];

    *box = ( (MT_Box)range->data )[pos];
    return 1;
  }


  FT_ULong
  get_glyph_index_by_encode( MTF_Font  font,
                             FT_ULong  code,
                             FT_Int    encoding )
  {
    FT_UInt         i;
    FT_ULong        g, k;
    MTF_CMapGroups  cm;
    MTF_CMapTable   ct;


    if ( encoding == 0x1001 )
    {
      for ( i = 0; i < font->cmap.num_groups; i++ )
        if ( font->cmap.groups[i].encoding == 0 )
          goto Found_Group;
      for ( i = 0; i < font->cmap.num_tables; i++ )
        if ( font->cmap.tables[i].encoding == 0 )
          goto Found_Table;
      return MT_Err_Not_Found;
    }
    else if ( encoding == 0x1000 )
    {
      for ( i = 0; i < font->cmap.num_groups; i++ )
        if ( font->cmap.groups[i].encoding == 1 )
          goto Found_Group;
      for ( i = 0; i < font->cmap.num_tables; i++ )
        if ( font->cmap.tables[i].encoding == 1 )
          goto Found_Table;
      return MT_Err_Not_Found;
    }
    return MT_Err_Not_Found;

  Found_Group:
    cm = font->cmap.groups + i;
    if ( cm->num == 0 )
      return MT_Err_Not_Found;

    for ( k = 0; k < cm->num; k++ )
    {
      if ( cm->flags[k] )
      {
        FT_ULong*  p = cm->codes + ( ( cm->flags[k] - 1 ) >> 2 );


        for ( g = cm->starts[k]; g <= cm->ends[k]; g++ )
          if ( code == *p++ )
            return g;
      }
      else
      {
        if ( code >= cm->starts[k] && code <= cm->ends[k] )
          return code - cm->starts[k] + cm->glyphs[k];
      }
    }
    return MT_Err_Not_Found;

  Found_Table:
    ct = font->cmap.tables + i;
    if ( font->head.num_glyphs == 0 )
      return MT_Err_Not_Found;

    for ( g = 0; g < font->head.num_glyphs; g++ )
      if ( ct->codes[g] == code )
        return g;
    return MT_Err_Not_Found;
  }



  FT_ULong
  get_embeded_index_by_glyph_index( MTF_Font   font,
                                    FT_UShort  glyph_index,
                                    FT_UInt    strike_id )
  {
    MTF_BitmapIndex  bi;
    FT_UInt          i;


    for ( i = 0; i < font->ebct.num_indices; i++ )
    {
      bi = font->ebct.indices + i;
      if ( strike_id == bi->id )
        break;
    }
    if ( i == font->ebct.num_indices )
      return MT_Err_Not_Found;

    for ( i = 0; i < bi->num; i++ )
      if ( bi->flags[i] == 0                &&
           glyph_index >= bi->starts[i]     &&
           glyph_index <= bi->ends[i]       )
        return (FT_UShort)( glyph_index - bi->starts[i] + bi->deltas[i] );

    for ( i = 0; i < bi->num; i++ )
    {
      FT_UInt  f = bi->flags[i];


      if ( f )
      {
        FT_UInt     g = bi->starts[i];
        FT_UShort*  p = bi->glyphs + f - 1;


        for ( ; g <= bi->ends[i]; g = (FT_UShort)( g + 1 ), p++ )
          if ( *p == glyph_index )
            return g;
      }
    }

    return MT_Err_Not_Found;
  }


  static FT_Error
  mt_cmap_init( MT_CMap  cmap )
  {
    cmap->unused = 0;
    return 0;
  }


  static void
  mt_cmap_done( MT_CMap  cmap )
  {
    cmap->unused = 0;
  }


  static FT_UInt
  mt_cmap_char_index( MT_CMap    cmap,
                      FT_UInt32  char_code )
  {
    MT_Face  face = (MT_Face)cmap->cmap.charmap.face;
    FT_UInt  idx;


    idx = get_glyph_index_by_encode( &face->font, char_code, 0x1001 );
    if ( idx == MT_Err_Not_Found )
      return 0;
    return idx + 4;
  }


  static FT_UInt
  mt_cmap_char_next( MT_CMap     cmap,
                     FT_UInt32  *pchar_code )
  {
    MT_Face    face      = (MT_Face)cmap->cmap.charmap.face;
    FT_UInt32  char_code = *pchar_code;
    FT_UInt    idx       = MT_Err_Not_Found;


    /* RE: the iteration stops at U+9FFF (notes 18) */
    while ( ++char_code < 0xA000 )
    {
      idx = get_glyph_index_by_encode( &face->font, char_code, 0x1001 );
      if ( idx != MT_Err_Not_Found )
      {
        *pchar_code = char_code;
        goto Exit;
      }
    }

    *pchar_code = 0;
    if ( idx == MT_Err_Not_Found )
      return 0;

  Exit:
    return idx + 4;
  }


  FT_CALLBACK_TABLE_DEF
  const FT_CMap_ClassRec  mt_cmap_class =
  {
    sizeof ( MT_CMapRec ),

    (FT_CMap_InitFunc)     mt_cmap_init,
    (FT_CMap_DoneFunc)     mt_cmap_done,
    (FT_CMap_CharIndexFunc)mt_cmap_char_index,
    (FT_CMap_CharNextFunc) mt_cmap_char_next
  };


  void
  mt_driver_done( MT_Driver  driver )
  {
    FT_UNUSED( driver );
  }


  FT_Error
  mt_size_init( FT_Size  size )
  {
    size->metrics.x_ppem      = 0;
    size->metrics.y_ppem      = 0;
    size->metrics.x_scale     = 0;
    size->metrics.y_scale     = 0;
    size->metrics.ascender    = 0;
    size->metrics.descender   = 0;
    size->metrics.height      = 0;
    size->metrics.max_advance = 0;
    return 0;
  }


  void
  mt_size_done( FT_Size  size )
  {
    FT_UNUSED( size );
  }


  FT_Error
  mt_size_reset( FT_Size  size )
  {
    size->metrics.x_scale = 0x10000L;
    size->metrics.y_scale = 0x10000L;
    return 0;
  }


  static FT_Error
  mt_set_char_sizes( FT_Size  size )
  {
    return mt_size_reset( size );
  }


  static FT_Module_Interface
  mt_get_interface( MT_Driver    driver,
                    const char*  name )
  {
    FT_UNUSED( driver );

    if ( strcmp( name, "do_hinting" ) == 0 )
      return (FT_Module_Interface)mt_do_hinting_service;
    return 0;
  }


  FT_Error
  mt_driver_init( MT_Driver  driver )
  {
    return FT_GlyphLoader_CreateExtra( driver->root.glyph_loader );
  }


  void
  free_glyph_slot( MT_Glyph   glyph,
                   FT_Memory  memory )
  {
    if ( !glyph )
      return;

    if ( glyph->outline.contours )
      FT_FREE( glyph->outline.contours );
    if ( glyph->outline.tags )
      FT_FREE( glyph->outline.tags );
    if ( glyph->outline.points )
      FT_FREE( glyph->outline.points );
    FT_FREE( glyph );
  }


  /* The per-table free functions below are inlined by gcc into */
  /* free_font_record (each reloads `stream->memory').            */

  static void
  mtf_free_cmap( MTF_CMapRec*  cmap,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;
    FT_UShort  i;


    if ( cmap->offsets )
    {
      FT_FREE( cmap->offsets );
      cmap->offsets = NULL;
    }

    if ( cmap->num_groups )
    {
      i = 0;
      do
      {
        FT_FREE( cmap->groups[i].buffer );
        cmap->groups[i].buffer = NULL;
        i++;
      } while ( i < cmap->num_groups );
      FT_FREE( cmap->groups );
      cmap->groups = NULL;
    }

    if ( cmap->num_tables )
    {
      i = 0;
      do
      {
        FT_FREE( cmap->tables[i].codes );
        cmap->tables[i].codes = NULL;
        i++;
      } while ( i < cmap->num_tables );
      FT_FREE( cmap->tables );
      cmap->tables = NULL;
    }
  }


  static void
  mtf_free_info( MTF_InfoRec*  info,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;


    if ( info->names )
    {
      FT_FREE( info->names );
      info->names = NULL;
    }
  }


  static void
  mtf_free_head( MTF_HeadRec*  head,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;


    if ( head->classes )
    {
      FT_FREE( head->classes );
      head->classes = NULL;
    }
  }


  static void
  mtf_free_glyf( MTF_GlyfRec*  glyf,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;


    if ( glyf->classes )
    {
      FT_FREE( glyf->classes );
      glyf->classes = NULL;
    }
    if ( stream->read && glyf->data )
      FT_FREE( glyf->data );
    glyf->data = NULL;
  }


  static __inline__ void
  mtf_free_range( MTF_RangeRec*  range,
                  FT_Stream      stream )
  {
    FT_Memory  memory = stream->memory;


    if ( range->buffer )
    {
      FT_FREE( range->buffer );
      range->buffer = NULL;
    }
  }


  static void
  mtf_free_ebdt( MTF_EbdtRec*  ebdt,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;


    if ( ebdt->strikes )
    {
      FT_FREE( ebdt->strikes );
      ebdt->strikes = NULL;
    }
    if ( stream->read && ebdt->data )
      FT_FREE( ebdt->data );
    ebdt->data = NULL;
  }


  static void
  mtf_free_ebct( MTF_EbctRec*  ebct,
                 FT_Stream     stream )
  {
    FT_Memory  memory = stream->memory;
    FT_UShort  i;


    if ( ebct->offsets )
    {
      FT_FREE( ebct->offsets );
      ebct->offsets = NULL;
    }
    i = 0;
    if ( ebct->num_indices )
    {
      do
      {
        FT_FREE( ebct->indices[i].buffer );
        ebct->indices[i].buffer = NULL;
        i++;
      } while ( i < ebct->num_indices );
      FT_FREE( ebct->indices );
      ebct->indices = NULL;
    }
  }


  static void
  mtf_free_hint( MTF_HintTableRec*  hint,
                 FT_Stream          stream )
  {
    FT_Memory  memory = stream->memory;


    if ( hint->data )
    {
      FT_FREE( hint->data );
      hint->data = NULL;
    }
    if ( stream->read && hint->hints )
    {
      FT_FREE( hint->hints );
      hint->hints = NULL;
    }
  }


  void
  free_font_record( MTF_Font   font,
                    FT_Stream  stream )
  {
    FT_Memory  memory = stream->memory;


    if ( !font )
      return;

    if ( font->tables )
      FT_FREE( font->tables );

    mtf_free_cmap( &font->cmap, stream );
    mtf_free_info( &font->info, stream );
    mtf_free_head( &font->head, stream );
    mtf_free_glyf( &font->glyf, stream );
    mtf_free_range( &font->cbox, stream );
    mtf_free_range( &font->lsbw, stream );
    mtf_free_ebdt( &font->ebdt, stream );
    mtf_free_ebct( &font->ebct, stream );
    mtf_free_hint( &font->hint, stream );

    FT_MEM_ZERO( font, sizeof ( *font ) );
  }



  void
  mt_face_done( MT_Face  face )
  {
    free_font_record( &face->font, face->root.stream );
  }


  MT_Glyph
  new_glyph_slot( FT_Memory  memory )
  {
    MT_Glyph  glyph;
    FT_Error  error;


    if ( FT_ALLOC( glyph, sizeof ( *glyph ) ) )
      return NULL;

    FT_MEM_ZERO( glyph, sizeof ( *glyph ) );

    if ( FT_ALLOC( glyph->outline.contours, 256 ) )
    {
      FT_FREE( glyph );
      return NULL;
    }

    FT_MEM_ZERO( glyph->outline.contours, 256 );
    glyph->memory = memory;
    return glyph;
  }


  MTF_Font
  new_font_record( FT_Stream  stream )
  {
    FT_Memory  memory = stream->memory;
    MTF_Font   font;
    FT_Error   error;


    if ( FT_ALLOC( font, sizeof ( *font ) ) )
      return NULL;

    FT_MEM_ZERO( font, sizeof ( *font ) );
    return font;
  }


  /* the outline builder                                               */
  /*                                                                   */
  /* RE: forward declarations.  They only shift gcc 4.1's DECL_UIDs   */
  /* (one per declaration and parameter): with them mt_add_point and   */
  /* MT_Load_Glyph get the vendor's operand orders (notes 24).         */

  static void
  mt_add_point( MT_Glyph  glyph,
                FT_Pos    x,
                FT_Pos    y,
                FT_Char   tag );

  static void
  mt_add_lines( MT_Glyph    glyph,
                FT_Vector*  vec,
                FT_Int      n,
                FT_Pos      dx,
                FT_Pos      dy );

  static void
  mt_add_conics( MT_Glyph    glyph,
                 FT_Vector*  vec,
                 FT_Int      n,
                 FT_Pos      dx,
                 FT_Pos      dy );

  static void
  mt_decode_glyph( MT_Glyph  glyph );

  static void
  mt_set_lsb( MTF_Range  range,
              MT_Glyph   glyph,
              FT_ULong   idx );


  /* append a point (font units, origin at the em-box centre) */
  static void
  mt_add_point( MT_Glyph  glyph,
                FT_Pos    x,
                FT_Pos    y,
                FT_Char   tag )
  {
    MT_Outline  outline = &glyph->outline;
    FT_Memory   memory  = glyph->memory;
    FT_Error    error;
    FT_Short    n       = outline->n_points;


    if ( n >= outline->max_points * 128 )
    {
      outline->max_points++;
      if ( FT_REALLOC( glyph->outline.points,
                       ( outline->max_points - 1 ) * 128 * sizeof ( FT_Vector ),
                       outline->max_points * 128 * sizeof ( FT_Vector ) ) )
        return;
      if ( FT_REALLOC( glyph->outline.tags,
                       ( outline->max_points - 1 ) * 128,
                       outline->max_points * 128 ) )
        return;
      n = outline->n_points;
    }

    if ( outline->has_box && outline->box.yMax > outline->box.yMin )
    {
      if ( outline->box.xMin < outline->box.xMax )
      {
        x -= outline->box.xMin;
        glyph->advance = outline->box.xMax - outline->box.xMin;
      }
    }

    x = ( outline->width  >> 1 ) + x;
    y = ( outline->height >> 1 ) - y;
    outline->points[n].x = x;
    outline->points[n].y = y;
    outline->tags[n]     = tag;
    outline->n_points++;
  }


  static void
  mt_add_lines( MT_Glyph    glyph,
                FT_Vector*  vec,
                FT_Int      n,
                FT_Pos      dx,
                FT_Pos      dy )
  {
    FT_Int  i;


    for ( i = 0; i < n; i++ )
    {
      vec[i].x += dx;
      vec[i].y += dy;
    }

    i = 0;
    if ( glyph->outline.n_points )
      i = 1;
    for ( ; i < n; i++ )
      mt_add_point( glyph, vec[i].x, vec[i].y, 1 );
  }


  static void
  mt_add_conics( MT_Glyph    glyph,
                 FT_Vector*  vec,
                 FT_Int      n,
                 FT_Pos      dx,
                 FT_Pos      dy )
  {
    FT_Int  i;


    for ( i = 0; i < n; i++ )
    {
      vec[i].x += dx;
      vec[i].y += dy;
    }

    i = 0;
    if ( glyph->outline.n_points )
      i = 1;
    for ( ; i < n; i++ )
      mt_add_point( glyph, vec[i].x, vec[i].y, ( i & 1 ) ^ 1 );
  }


  /* scale a font-file coordinate by a factor in 1/128 */
#define MT_SCALE( v, s )  ( ( (v) * (s) + 64 ) >> 7 )


  /* decode one stroke group (`glyph->comp.index') into the outline */
  static void
  mt_decode_glyph( MT_Glyph  glyph )
  {
    /* RE: the declaration order gives the vendor's stack slots for the */
    /*     spilled locals (gcc numbers them in reverse order)           */
    FT_Byte*          p;
    FT_Byte*          q;
    FT_Char*          s;
    FT_UInt           type, b;
    FT_Int            n, i, j, k, t, cnt, dir, end, flag;
    FT_Long           px, py, qx, qy, x0, y0;
    MT_ComponentRec*  comp;
    FT_Long           y1, x1;
    FT_Long           xs, ys;
    FT_Char           types[16];
    FT_Vector         vec[20];
    FT_Vector         points[20];
    FT_Vector         ctrls[16 * 16];   /* RE: flat, indexed i * 16 + k (the */
                                        /* vendor forms the row as i << 4)   */


    if ( glyph->format == 1 || glyph->format == 3 )
      p = glyph->part_table + mt_get_value( glyph->part_table, 4 );
    else
      p = glyph->stroke_table;

    comp = &glyph->comp;
    if ( mt_get_value( p, 2 ) < (FT_ULong)comp->index || !comp->index )
      return;

    x0 = comp->x;
    y0 = comp->y;

    s    = (FT_Char*)p + mt_get_value( p + glyph->comp.index * 6 - 4, 4 );
    q    = p + glyph->comp.index * 6;
    type = mt_get_byte( q );
    n    = mt_get_byte( q + 1 );

    px = (FT_Char)*s++;
    py = (FT_Char)*s++;

    /* RE: types 11 and 13 add dx to the y coordinate */
    switch ( type )
    {
    case 1:
      px += comp->dx;
      py += comp->dy;
      break;
    case 4: case 6: case 10: case 12:
      px += comp->dx;
      break;
    case 5: case 7:
      py += comp->dy;
      break;
    case 11: case 13:
      py += comp->dx;
      break;
    }

    xs  = comp->xscale;
    ys  = comp->yscale;

    /* the points of the skeleton, with their control points */
    i = 0;
    t = 0;
    do
    {
      if ( i != 0 )
      {
        px = (FT_Char)*s++;
        py = (FT_Char)*s++;

        vec[t + 1].x = points[i].x = MT_SCALE( px, xs );
        vec[t + 1].y = points[i].y = MT_SCALE( py, ys );
      }
      else
      {
        points[0].x = vec[0].x = MT_SCALE( px, xs );
        points[0].y = vec[0].y = MT_SCALE( py, ys );
      }

      b        = *s++;
      t        = b & 3;
      types[i] = (FT_Byte)t;

      if ( t )
      {
        /* RE: `!=' exit test, as in the vendor's code */
        for ( k = 0; k != t; k++ )
        {
          ctrls[i * 16 + k].x = (FT_Char)*s++;
          ctrls[i * 16 + k].y = (FT_Char)*s++;
        }

        /* RE: type 15 adds dx to the y coordinate */
        if ( n == i )
        {
          switch ( type )
          {
          case 2:
            ctrls[n * 16 + t - 1].x += comp->dx;
            ctrls[n * 16 + t - 1].y += comp->dy;
            break;
          case 4: case 9: case 13:
            ctrls[n * 16 + t - 1].y += comp->dy;
            break;
          case 5: case 8: case 14:
            ctrls[n * 16 + t - 1].x += comp->dx;
            break;
          case 15:
            ctrls[n * 16 + t - 1].y += comp->dx;
            break;
          }
        }

        for ( k = 0; k < t; k++ )
        {
          vec[k + 1].x = ctrls[i * 16 + k].x = MT_SCALE( ctrls[i * 16 + k].x, xs );
          vec[k + 1].y = ctrls[i * 16 + k].y = MT_SCALE( ctrls[i * 16 + k].y, ys );
        }
      }

      vec[0].x = points[i].x;
      vec[0].y = points[i].y;
      end      = b & 4;
      i++;

    } while ( !end );

    /* the last point */
    x1 = (FT_Char)s[0];
    y1 = (FT_Char)s[1];

    /* RE: types 10 and 14 add dy to the x coordinate */
    switch ( type )
    {
    case 3:
      x1 += comp->dx;
      y1 += comp->dy;
      break;
    case 6: case 8: case 11: case 15:
      y1 += comp->dy;
      break;
    case 7: case 9:
      x1 += comp->dx;
      break;
    case 10: case 14:
      x1 += comp->dy;
      break;
    }

    s += 2;

    vec[t + 1].x = points[i].x = MT_SCALE( x1, xs );
    vec[t + 1].y = points[i].y = MT_SCALE( y1, ys );

    /* RE: in both arms the statement order follows the vendor's code */
    /*     (found by an order search; each read precedes its use)     */
    if ( t )
    {
      py  = (FT_Char)s[1];
      qx  = (FT_Char)s[2];
      qy  = (FT_Char)s[3];
      vec[0].x = points[i].x;
      px  = (FT_Char)s[0];
      vec[0].y = points[i].y;
      vec[1].x = points[i].x + MT_SCALE( px, xs );
      vec[2].x = points[i].x + MT_SCALE( qx, xs );
      vec[1].y = points[i].y + MT_SCALE( py, ys );
      vec[2].y = points[i].y + MT_SCALE( qy, ys );
      s  += 4;
    }
    else
    {
      px  = (FT_Char)s[0];
      vec[0].x = points[i].x;
      py  = (FT_Char)s[1];
      qx  = 0;
      qy  = 0;
      vec[0].y = points[i].y;
      vec[1].x = points[i].x + MT_SCALE( px, xs );
      vec[1].y = points[i].y + MT_SCALE( py, ys );
      s  += 2;
    }

    /* the strokes: along the skeleton, then back to its start */
    dir  = 1;
    cnt  = 0;
    j    = 0;
    flag = 0;

    while ( j != 0 || dir != -1 )
    {
      if ( j > 0 || dir == 1 )
      {
        /* a stroke: its start P and end Q around the skeleton point */
        b    = s[0];
        end  = b & 4;
        if ( end == 4 )
          dir = -1;
        cnt  = ( (FT_Char)b >> 4 ) & 15;
        flag = b & 3;

        px = points[j].x + MT_SCALE( (FT_Char)s[1], comp->scale );
        py = points[j].y + MT_SCALE( (FT_Char)s[2], comp->scale );
        qx = points[j].x + MT_SCALE( (FT_Char)s[3], comp->scale );
        qy = points[j].y + MT_SCALE( (FT_Char)s[4], comp->scale );
        s += 5;
      }

      if ( j == 0 )
      {
        /* RE: if the first stroke is also the last one, the contour is */
        /* closed at the unscaled last point (x1, y1)                   */
        if ( dir == 1 )
        {
          x1 = px;
          y1 = py;
        }
      }
      else if ( j > 0 )
      {
        /* join the previous stroke to this one */
        vec[t + 1].x = px;
        vec[t + 1].y = py;
        if ( t )
          mt_add_conics( glyph, vec, t + 2, x0, y0 );
        else
          mt_add_lines( glyph, vec, 2, x0, y0 );
      }

      vec[0].x = px;
      vec[0].y = py;

      if ( cnt )
      {
        for ( k = 0; k < cnt; k++ )
        {
          vec[k + 1].x = MT_SCALE( (FT_Char)s[2 * k], comp->scale ) + points[j].x;
          vec[k + 1].y = MT_SCALE( (FT_Char)s[2 * k + 1], comp->scale ) + points[j].y;
        }
        s += cnt * 2;

        vec[cnt + 1].x = qx;
        vec[cnt + 1].y = qy;
        if ( flag )
          mt_add_conics( glyph, vec, cnt + 2, x0, y0 );
        else
          mt_add_lines( glyph, vec, cnt + 2, x0, y0 );
      }
      else
      {
        if ( !glyph->outline.n_points )
          mt_add_point( glyph, px + x0, py + y0, 1 );
        mt_add_point( glyph, qx + x0, qy + y0, 1 );
      }

      vec[0].x = qx;
      vec[0].y = qy;

      if ( dir == -1 )
        j--;

      /* the control points of the skeleton segment, as deltas */
      t = types[j];
      if ( t )
      {
        for ( k = 0; k < t; k++ )
        {
          FT_Long  dx = MT_SCALE( (FT_Char)s[0], comp->scale );
          FT_Long  dy = MT_SCALE( (FT_Char)s[1], comp->scale );


          s += 2;
          if ( dir == 1 )
          {
            vec[k + 1].x = dx + ctrls[j * 16 + k].x;
            vec[k + 1].y = dy + ctrls[j * 16 + k].y;
          }
          else
          {
            vec[k + 1].x = dx + ctrls[j * 16 + t - 1 - k].x;
            vec[k + 1].y = dy + ctrls[j * 16 + t - 1 - k].y;
          }
        }
      }

      if ( dir == 1 && end != 4 )
        j++;
    }

    /* close the contour at the first stroke's start */
    vec[t + 1].x = x1;
    vec[t + 1].y = y1;
    if ( t )
      mt_add_conics( glyph, vec, t + 2, x0, y0 );
    else
      mt_add_lines( glyph, vec, 2, x0, y0 );

    glyph->outline.contours[glyph->outline.n_contours] = glyph->outline.n_points - 1;
    glyph->outline.n_contours++;
  }


  /* apply the left side bearing of `idx' from the `lsbw' table */
  static void
  mt_set_lsb( MTF_Range  range,
              MT_Glyph   glyph,
              FT_ULong   idx )
  {
    FT_ULong    i;
    FT_ULong    pos = 0;
    FT_UShort*  e;
    FT_Short    lsb;
    FT_Short    k;


    if ( !range->size || !range->num )
      return;

    for ( i = 0; i < range->num; i++ )
    {
      if ( idx >= range->starts[i] && idx <= range->ends[i] )
        break;

      if ( range->flags[i] )
        pos++;
      else
        pos += range->ends[i] - range->starts[i] + 1;
    }
    if ( i == range->num )
      return;

    if ( !range->flags[i] )
      pos += idx - range->starts[i];

    e = (FT_UShort*)range->data + pos * 2;
    glyph->lsb_advance = e[1];
    glyph->lsb         = e[0];
    glyph->advance     = (FT_Short)e[1];
    lsb                = (FT_Short)e[0];

    for ( k = 0; k < glyph->outline.n_points; k++ )
      glyph->outline.points[k].x += lsb;
  }


  /* the byte getter of the format 0 components, called through a pointer */
  static FT_Byte  (*mt_byte_getter)( FT_Byte*  p ) = mt_get_byte;


  /* build the outline of `glyph_index' into `glyph' */
  FT_ULong
  get_glyph( MTF_Font  font,
             MT_Glyph  glyph,
             FT_ULong  glyph_index )
  {
    MTF_HeadRec*    head = &font->head;
    MTF_Class       cls;
    MTF_GlyfClass   gc;
    FT_UInt         i, j;
    FT_UShort      units, class_id;
    FT_ULong       idx, off;
    FT_Byte*       p;
    FT_Byte*       data;
    FT_Byte*       rec;
    FT_UInt        count, c;
    MT_BoxRec      box;


    for ( i = 0; i < head->num_classes; i++ )
    {
      cls = head->classes + i;
      if ( glyph_index >= cls->first && glyph_index <= cls->last )
        break;
    }

    units    = cls->units;
    class_id = cls->class_id;
    idx      = glyph_index - cls->first;
    if ( i == head->num_classes )
      return MT_Err_Not_Found;
    if ( !units )
      return MT_Err_Not_Found;

    /* RE: without a matching `glyf' class the first one is used, with */
    /* the glyph's offset in its class reset to 0                      */
    gc = font->glyf.classes;
    for ( j = 0; j < font->glyf.num; j++ )
      if ( font->glyf.classes[j].class_id == class_id )
      {
        gc = font->glyf.classes + j;
        break;
      }
    if ( j == font->glyf.num )
      idx = 0;

    /* the class offsets count from the start of the `glyf' table */
    p = font->glyf.data + gc->offset - font->glyf.num * 28 - 6;

    glyph->outline.width  = gc->width;
    glyph->outline.height = gc->height;

    FT_MEM_ZERO( &glyph->index_table, 32 );
    FT_MEM_COPY( &glyph->format, p, 8 );
    glyph->sub_table  = p + 8;
    glyph->part_table = p + 124;

    if ( gc->format == glyph->format )
    {
      off = 0;
      if ( gc->format == 4 )
      {
        if ( !glyph->num_sub )
          goto Tables_Done;
        for ( j = 0; ; j++ )
        {
          if ( j == glyph->num_sub )
            goto Tables_Done;
          if ( ( (FT_UShort*)glyph->sub_table )[j * 2] == units )
            break;
        }
        off = ( (FT_UShort*)glyph->sub_table )[j * 2 + 1] << 2;
      }
      else if ( gc->format == 1 )
      {
        glyph->part_table = p + 128;
        glyph->num_parts  = mt_get_value( p + 132, 4 );
        goto Tables_Done;
      }
      else if ( gc->format != 0 )
        goto Tables_Done;

      glyph->index_table  = p + 124 + mt_get_value( p + 128, 4 );
      glyph->comp_table   = glyph->part_table +
                              mt_get_value( glyph->part_table + 8, 4 );
      glyph->stroke_table = glyph->part_table +
                              mt_get_value( glyph->part_table + off + 12, 4 );
      glyph->num_parts    = mt_get_value( glyph->index_table, 4 );
    }

  Tables_Done:
    if ( !gc->indexed )
    {
      if ( !glyph->num_sub )
        return MT_Err_Not_Found;
      for ( j = 0; ; j++ )
      {
        if ( j == glyph->num_sub )
          return MT_Err_Not_Found;
        if ( ( (FT_UShort*)glyph->sub_table )[j * 2] == units )
          break;
      }
      glyph->sub_index = j;
    }

    /* RE: the class size is stored, then overwritten with 256 */
    glyph->advance  = gc->width;
    glyph->vadvance = gc->height;
    glyph->outline.has_box  = mt_get_range( &font->cbox, &glyph->outline.box, glyph_index );
    glyph->vadvance = 256;
    glyph->advance  = 256;
    if ( mt_get_range( &font->cbox, &box, glyph_index ) )
      glyph->advance = box.xMax - box.xMin;

    idx += gc->first_index;

    if ( gc->format == 1 )
    {
      FT_Byte*  base;
      FT_ULong  pos = idx * 4;


      (void)mt_get_value( glyph->part_table, 4 );
      base = glyph->part_table + 8;
      if ( pos < ( ( mt_get_value( glyph->part_table + 4, 4 ) * 4 ) >> 6 ) << 6 )
      {
        FT_Byte*  blk = base + ( ( pos >> 6 ) << 6 );
        FT_Byte*  r   = mri + ( pos & 63 );
        FT_ULong  m   = 1;
        FT_Int    k;


        count = mt_get_value( blk + r[0], 1 );
        off   = 0;
        for ( k = 0; k < 3; k++ )
        {
          off += mt_get_value( blk + r[k + 1], 1 ) * m;
          m  <<= 8;
        }
        data = base + glyph->num_parts * 4 + off;
      }
      else
      {
        data  = base + glyph->num_parts * 4 +
                  mt_get_value( base + pos + 1, 3 );
        count = mt_get_value( base + pos, 1 );
      }

      for ( c = 0; c < count; c++ )
      {
        glyph->comp.index  = mt_get_value( data, 2 );
        glyph->comp.scale  = mt_get_byte( data + 2 );
        glyph->comp.x      = (FT_Char)data[3];
        glyph->comp.y      = (FT_Char)data[4];
        glyph->comp.xscale = mt_get_byte( data + 5 );
        glyph->comp.yscale = mt_get_byte( data + 6 );
        glyph->comp.dx     = (FT_Char)data[7];
        glyph->comp.dy     = (FT_Char)data[8];
        mt_decode_glyph( glyph );
        data += 9;
      }
    }
    else if ( gc->format == 0 )
    {
      FT_Byte*  tab = glyph->index_table;
      FT_ULong  pos = ( idx - 1 ) * 4;


      if ( pos < ( ( mt_get_value( tab, 4 ) * 4 ) >> 6 ) << 6 )
      {
        FT_Byte*  r   = mri + ( pos & 63 );
        FT_Byte*  blk = tab + 4 + ( ( pos >> 6 ) << 6 );
        FT_ULong  m   = 1;
        FT_Int    k;


        count = mt_get_value( blk + r[3], 1 );
        off   = 0;
        for ( k = 0; k < 3; k++ )
        {
          off += mt_get_value( blk + r[k], 1 ) * m;
          m  <<= 8;
        }
        data = glyph->index_table + off;
      }
      else
      {
        data  = tab + mt_get_value( tab + idx * 4, 3 );
        count = mt_get_value( glyph->index_table + idx * 4 + 3, 1 );
      }

      for ( c = 0; c < count; c++ )
      {
        FT_ULong  n      = mt_get_value( data, 2 );
        FT_Int    xs     = mt_get_byte( data + 5 );
        FT_Int    ys     = mt_get_byte( data + 6 );
        FT_Int    k      = (FT_Char)data[2];
        FT_Int    sc     = mt_get_byte( data + 7 ) << 1;
        FT_Long   ox     = (FT_Char)data[3];
        FT_Long   oy     = (FT_Char)data[4];
        FT_ULong  start  = mt_get_value( glyph->comp_table + k * 4 + 4, 4 );


        data += 8;
        if ( k )
        {
          FT_Byte  (*getter)( FT_Byte* ) = mt_byte_getter;
          FT_Int   m = 0;


          rec = glyph->comp_table + start + k * ( n * 9 - 9 );
          do
          {
            if ( k == 1 )
            {
              /* a single component: the record's own transformation */
              glyph->comp.xscale = xs << 1;
              glyph->comp.x      = ox;
              glyph->comp.index  = n;
              glyph->comp.yscale = ys << 1;
              glyph->comp.scale  = sc << 1;
              glyph->comp.y      = oy;
              glyph->comp.dx     = 0;
              glyph->comp.dy     = 0;
              m++;
              mt_decode_glyph( glyph );
            }
            else
            {
              m++;
              glyph->comp.index  = mt_get_value( rec, 2 );
              glyph->comp.scale  = ( sc * getter( rec + 2 ) + 32 ) >> 6;
              glyph->comp.x      = ox + ( ( xs * (FT_Char)rec[3] + 32 ) >> 6 );
              glyph->comp.y      = oy + ( ( ys * (FT_Char)rec[4] + 32 ) >> 6 );
              glyph->comp.xscale = ( xs * getter( rec + 5 ) + 32 ) >> 6;
              glyph->comp.yscale = ( ys * getter( rec + 6 ) + 32 ) >> 6;
              glyph->comp.dx     = (FT_Char)rec[7];
              glyph->comp.dy     = (FT_Char)rec[8];
              mt_decode_glyph( glyph );
              rec += 9;
            }
          } while ( m != k );
        }
      }
    }
    else if ( gc->format == 4 )
    {
      FT_Byte*  base;


      base  = glyph->index_table +
                mt_get_value( glyph->index_table + idx * 4, 3 );
      count = mt_get_value( glyph->index_table + idx * 4 + 3, 1 );

      for ( c = 0; c < count; c++ )
      {
        MT_PartHeaderRec*  hdr;
        MT_PartScaleRec*   ps;
        FT_Int             sx, xs, ys;
        FT_Long            ox, oy;
        FT_ULong           start;
        FT_UShort          m;


        /* RE: these records are not aligned; the vendor reads them */
        /* with word loads                                          */
        hdr = (MT_PartHeaderRec*)( base + ( glyph->num_sub * 4 + 2 ) * c );
        ps  = (MT_PartScaleRec*)( (FT_Byte*)hdr + glyph->sub_index * 4 + 4 );
        sx  = ( ( ps->scale << 7 ) + 3104 ) >> 6;
        xs  = ps->xscale + 32;
        ys  = ps->yscale + 32;
        ox  = (FT_Char)( (FT_Byte*)hdr )[glyph->sub_index * 4 + 2];
        oy  = (FT_Char)( (FT_Byte*)hdr )[glyph->sub_index * 4 + 3];

        start = mt_get_value( glyph->comp_table + hdr->count * 4 + 4, 4 );
        if ( hdr->count <= 0 )
          continue;

        rec = glyph->comp_table + start +
                ( glyph->num_sub * 6 + 2 ) * ( ( hdr->index - 1 ) * hdr->count );
        for ( m = 0; ; )
        {
          glyph->comp.index = mt_get_value( rec, 2 );
          if ( hdr->count == 1 )
          {
            glyph->comp.x      = ox;
            glyph->comp.y      = oy;
            glyph->comp.xscale = xs * 2;
            glyph->comp.yscale = ys * 2;
            glyph->comp.scale  = sx * 2;
            glyph->comp.dx     = 0;
            glyph->comp.dy     = 0;
            glyph->comp.index  = hdr->index;
          }
          else
          {
            FT_Byte*          q  = rec + 2 + glyph->sub_index * 6;
            MT_CompScaleRec*  cs = (MT_CompScaleRec*)( q + 3 );


            glyph->comp.scale  = mt_get_byte( q );
            glyph->comp.xscale = cs->xscale * 2 + 64;
            glyph->comp.yscale = cs->yscale * 2 + 64;
            glyph->comp.dx     = cs->dx;
            glyph->comp.dy     = cs->dy;
            glyph->comp.x      = ox + ( ( xs * (FT_Char)q[1] + 32 ) >> 6 );
            glyph->comp.y      = oy + ( ( ys * (FT_Char)q[2] + 32 ) >> 6 );
            glyph->comp.xscale = ( xs * glyph->comp.xscale + 32 ) >> 6;
            glyph->comp.yscale = ( ys * glyph->comp.yscale + 32 ) >> 6;
            glyph->comp.scale  = ( sx * glyph->comp.scale + 32 ) >> 6;
          }
          mt_decode_glyph( glyph );

          m++;
          if ( m >= hdr->count )
            break;
          rec += glyph->num_sub * 6 + 2;
        }
      }
    }

    mt_set_lsb( &font->lsbw, glyph, glyph_index );
    return 0;
  }


  /* RE: the vendor assigns the comparison, not the error code: a failed */
  /* read makes MTF_Parser_File return 1                                 */
#define MT_READ_AT( pos, buf, len )                                     \
          ( error = FT_Stream_ReadAt( stream, (pos), (FT_Byte*)(buf),  \
                                      (len) ) != 0 )


  /* RE: the parser and its per-table loaders carry errors as FT_ULong   */
  /* (the MT_Err_* codes become large positive constants).  The         */
  /* vendor's block layout depends on this: gcc 4.1 predicts paths to   */
  /* a positive constant return as taken but negative ones as not.     */
  /* Every table, including `info', `head' and `hint', has its own     */
  /* loader inlined into MTF_Parser_File.                               */

  static FT_ULong
  mtf_load_info( MTF_Font   font,
                FT_Stream  stream )
  {
    FT_Memory     memory;
    FT_ULong      error;
    FT_UShort     i;
    FT_ULong      offset;
    MTF_Table     table;
    MTF_InfoRec*  info;


    /* `info' */
    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "info", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return MT_Err_Invalid_File;

    info   = &font->info;
    offset = table->offset;
    if ( MT_READ_AT( offset, info, 100 ) )
      return error;
    memory = stream->memory;
    if ( info->num_faces == 0 )
      return MT_Err_Invalid_Table;
    if ( FT_Alloc( memory, info->num_faces * 52,
                   (void**)&font->info.names ) )
      return MT_Err_Invalid_Table;
    if ( MT_READ_AT( offset + 100, info->names,
                     info->num_faces * 52 ) )
      return error;

    return 0;
  }


  static FT_ULong
  mtf_load_head( MTF_Font   font,
                FT_Stream  stream )
  {
    FT_Memory     memory;
    FT_ULong      error;
    FT_UShort     i;
    FT_ULong      offset;
    MTF_Table     table;
    MTF_HeadRec*  head;


    /* `head' */
    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "head", 4 ) )
        goto Found_Head;
    }
    return MT_Err_Invalid_File;

  Found_Head:

    head   = &font->head;
    offset = table->offset;
    if ( MT_READ_AT( offset, head, 20 ) )
      return error;
    memory = stream->memory;
    if ( head->num_classes == 0 )
      return MT_Err_Invalid_Table;
    if ( FT_Alloc( memory, head->num_classes * 12,
                   (void**)&font->head.classes ) )
      return MT_Err_Invalid_Table;
    if ( MT_READ_AT( offset + 20, head->classes,
                     head->num_classes * 12 ) )
      return error;

    return 0;
  }


  static FT_ULong
  mtf_load_cmap( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory       memory = stream->memory;
    FT_ULong        error;
    MTF_CMapRec*    cmap;
    MTF_Table       table;
    FT_UShort       i, j, k;
    FT_UShort       format;
    FT_ULong        pos;
    FT_ULong        offset;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "cmap", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return MT_Err_Invalid_File;

    cmap   = &font->cmap;
    offset = table->offset;
    if ( MT_READ_AT( offset, cmap, 6 ) )
      return error;
    if ( cmap->num_subtables == 0 )
      return MT_Err_Invalid_File;

    if ( FT_ALLOC( font->cmap.offsets, cmap->num_subtables * 4 ) )
      return MT_Err_Out_Of_Memory;
    if ( MT_READ_AT( offset + 6, cmap->offsets,
                     cmap->num_subtables * 4 ) )
      return error;

    cmap->num_groups = 0;
    cmap->num_tables = 0;
    if ( cmap->num_subtables == 0 )
      return MT_Err_Invalid_Table;

    for ( i = 0; i < cmap->num_subtables; i++ )
    {
      if ( MT_READ_AT( table->offset + cmap->offsets[i], &format, 2 ) )
        return error;

      if ( format == 0 )
        cmap->num_groups++;
      else if ( format == 2 )
        cmap->num_tables++;
      else
        return MT_Err_Invalid_File;
    }

    {
      FT_Memory  memory = stream->memory;


      if ( cmap->num_subtables == 0 )
        return MT_Err_Invalid_Table;

      if ( cmap->num_groups                                       &&
           FT_ALLOC( cmap->groups, cmap->num_groups *
                     sizeof ( MTF_CMapGroupsRec ) )        )
        return MT_Err_Invalid_Table;
      if ( cmap->num_tables                                       &&
           FT_ALLOC( cmap->tables, cmap->num_tables *
                     sizeof ( MTF_CMapTableRec ) )         )
        return MT_Err_Invalid_Table;
    }

    for ( i = 0, j = 0, k = 0; i < cmap->num_subtables; i++ )
    {
      pos = table->offset + cmap->offsets[i];
      FT_Stream_ReadAt( stream, pos, (FT_Byte*)&format, 2 );

      if ( format == 0 )
      {
        if ( MT_READ_AT( pos, &cmap->groups[j], 12 ) )
          return error;
        if ( FT_ALLOC( cmap->groups[j].buffer, cmap->groups[j].length - 12 ) )
          return MT_Err_Out_Of_Memory;
        if ( MT_READ_AT( pos + 12, cmap->groups[j].buffer,
                         cmap->groups[j].length - 12 ) )
          return error;

        {
          MTF_CMapGroups  g = &cmap->groups[j];


          g->starts = (FT_ULong*)g->buffer;
          g->ends   = g->starts + g->num;
          g->glyphs = g->ends   + g->num;
          g->flags  = g->glyphs + g->num;
          g->codes  = g->flags  + g->num;
        }
        j++;
      }
      else
      {
        if ( MT_READ_AT( pos, &cmap->tables[k], 4 ) )
          return error;
        if ( FT_ALLOC( cmap->tables[k].codes, font->head.num_glyphs * 4 ) )
          return MT_Err_Out_Of_Memory;
        if ( MT_READ_AT( pos + 4, cmap->tables[k].codes,
                         font->head.num_glyphs * 4 ) )
          return error;
        k++;
      }
    }

    return 0;
  }


  static FT_ULong
  mtf_load_glyf( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_ULong      error;
    MTF_GlyfRec*  glyf;
    MTF_Table     table;
    FT_UShort     i;
    FT_ULong      n;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "glyf", 4 ) )
        break;
    }
    if ( i == font->num_tables )
    {
      font->glyf.num     = 0;
      font->glyf.classes = NULL;
      font->glyf.data    = NULL;
      return 0;
    }

    glyf = &font->glyf;
    if ( MT_READ_AT( table->offset, glyf, 6 ) )
      return error;

    n = 0;
    if ( glyf->num )
    {
      /* RE: the allocation is not checked */
      FT_Alloc( stream->memory, glyf->num * 28, (void**)&font->glyf.classes );
      n = glyf->num;
    }
    if ( MT_READ_AT( table->offset + 6, glyf->classes, n * 28 ) )
      return error;

    return 0;
  }


  static FT_ULong
  mtf_load_glyf_data( MTF_Font   font,
                      FT_Stream  stream )
  {
    FT_Memory     memory = stream->memory;
    FT_ULong      error;
    MTF_GlyfRec*  glyf;
    MTF_Table     table;
    FT_UShort     i;
    FT_ULong      offset, pos, size;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "glyf", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    glyf   = &font->glyf;
    offset = glyf->num * 28 + 6;
    pos    = offset + table->offset;
    if ( !stream->read )
      glyf->data = stream->base + pos;
    else
    {
      size = table->length - offset;
      if ( FT_ALLOC( font->glyf.data, size ) )
        return MT_Err_Out_Of_Memory;
      if ( MT_READ_AT( pos, glyf->data, size ) )
        return error;
    }

    return 0;
  }


  static FT_ULong
  mtf_load_cbox( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory      memory = stream->memory;
    FT_ULong       error;
    MTF_RangeRec*  range;
    MTF_Table  table;
    FT_UShort  i;
    FT_ULong*  p;
    FT_ULong   offset;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "cbox", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    range       = &font->cbox;
    offset      = table->offset;
    range->size = table->length;
    if ( range->size == 0 )
      return MT_Err_Invalid_File;
    if ( FT_ALLOC( font->cbox.buffer, range->size ) )
      return MT_Err_Invalid_File;
    if ( MT_READ_AT( offset, range->buffer, range->size ) )
      return error;

    p              = (FT_ULong*)range->buffer;
    range->version = p[0];
    range->num     = p[1];
    range->starts  = p + 2;
    range->ends    = range->starts + range->num;
    range->flags   = (MTF_RANGE_FLAG*)( range->ends + range->num );
    range->data    = (FT_Byte*)( range->flags + range->num );

    return 0;
  }


  static FT_ULong
  mtf_load_lsbw( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory      memory = stream->memory;
    FT_ULong       error;
    MTF_RangeRec*  range;
    MTF_Table  table;
    FT_UShort  i;
    FT_ULong*  p;
    FT_ULong   offset;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "lsbw", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    range       = &font->lsbw;
    offset      = table->offset;
    range->size = table->length;
    if ( range->size == 0 )
      return MT_Err_Invalid_File;
    if ( FT_ALLOC( font->lsbw.buffer, range->size ) )
      return MT_Err_Invalid_File;
    if ( MT_READ_AT( offset, range->buffer, range->size ) )
      return error;

    p              = (FT_ULong*)range->buffer;
    range->version = p[0];
    range->num     = p[1];
    range->starts  = p + 2;
    range->ends    = range->starts + range->num;
    range->flags   = (MTF_RANGE_FLAG*)( range->ends + range->num );
    range->data    = (FT_Byte*)( range->flags + range->num );

    return 0;
  }


  static FT_ULong
  mtf_load_ebdt( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory     memory = stream->memory;
    FT_ULong      error;
    MTF_EbdtRec*  ebdt;
    MTF_Table     table;
    FT_UShort     i;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "ebdt", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    ebdt = &font->ebdt;
    if ( MT_READ_AT( table->offset, ebdt, 8 ) )
      return error;
    if ( ebdt->num == 0 )
      return MT_Err_Invalid_File;
    if ( FT_Alloc( stream->memory, ebdt->num * 12,
                   (void**)&font->ebdt.strikes ) )
      return MT_Err_Invalid_File;
    if ( MT_READ_AT( table->offset + 8, ebdt->strikes, ebdt->num * 12 ) )
      return error;

    if ( !stream->read )
      ebdt->data = stream->base + table->offset;
    else
    {
      if ( FT_ALLOC( font->ebdt.data, table->length ) )
        return MT_Err_Out_Of_Memory;
      if ( MT_READ_AT( table->offset, ebdt->data, table->length ) )
        return error;
    }

    return 0;
  }


  static FT_ULong
  mtf_load_ebct( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory     memory = stream->memory;
    FT_ULong      error;
    MTF_EbctRec*  ebct;
    MTF_Table     table;
    FT_UShort     i, k;
    FT_UShort     format;
    FT_ULong      pos;


    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "ebct", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    ebct = &font->ebct;
    if ( MT_READ_AT( table->offset, ebct, 8 ) )
      return error;
    if ( ebct->num == 0 )
      return MT_Err_Invalid_File;
    if ( FT_ALLOC( font->ebct.offsets, ebct->num * 4 ) )
      return MT_Err_Out_Of_Memory;
    if ( MT_READ_AT( table->offset + 8, ebct->offsets, ebct->num * 4 ) )
      return error;

    ebct->num_indices = 0;
    if ( ebct->num == 0 )
      return MT_Err_Invalid_Table;

    for ( i = 0; i < ebct->num; i++ )
    {
      if ( MT_READ_AT( table->offset + ebct->offsets[i], &format, 2 ) )
        return error;
      if ( format )
        ebct->num_indices++;
    }

    {
      FT_Memory  memory = stream->memory;


      if ( ebct->num == 0 )
        return MT_Err_Invalid_Table;
      if ( ebct->num_indices                                        &&
           FT_ALLOC( ebct->indices, ebct->num_indices *
                     sizeof ( MTF_BitmapIndexRec ) )        )
        return MT_Err_Invalid_Table;
    }

    for ( i = 0, k = 0; i < ebct->num; i++ )
    {
      pos = table->offset + ebct->offsets[i];
      if ( MT_READ_AT( pos, &format, 2 ) )
        return error;
      if ( format )
      {
        if ( MT_READ_AT( pos, &ebct->indices[k].id, 2 ) )
          return error;
        if ( MT_READ_AT( pos + 2, &ebct->indices[k].length, 4 ) )
          return error;
        if ( MT_READ_AT( pos + 6, &ebct->indices[k].num, 2 ) )
          return error;
        if ( FT_ALLOC( ebct->indices[k].buffer, ebct->indices[k].length - 8 ) )
          return MT_Err_Out_Of_Memory;
        if ( MT_READ_AT( pos + 8, ebct->indices[k].buffer,
                         ebct->indices[k].length - 8 ) )
          return error;

        {
          MTF_BitmapIndex  b = &ebct->indices[k];


          b->starts = (FT_UShort*)b->buffer;
          b->ends   = b->starts + b->num;
          b->deltas = b->ends   + b->num;
          b->flags  = b->deltas + b->num;
          b->glyphs = b->flags  + b->num;
        }
        k++;
      }
    }

    return 0;
  }


  static FT_ULong
  mtf_load_hint( MTF_Font   font,
                 FT_Stream  stream )
  {
    FT_Memory          memory;
    FT_ULong           error;
    FT_UShort          i;
    FT_ULong           offset;
    MTF_Table          table;
    MTF_HintTableRec*  hint;


    /* `hint' */
    memory = stream->memory;
    for ( i = 0; i < font->num_tables; i++ )
    {
      table = font->tables + i;
      if ( !memcmp( table->tag, "hint", 4 ) )
        break;
    }
    if ( i == font->num_tables )
      return 0;

    hint   = &font->hint;
    offset = table->offset;
    if ( MT_READ_AT( offset, hint, 8 ) )
      return error;
    if ( hint->num == 0 )
      return MT_Err_Invalid_File;
    if ( FT_Alloc( stream->memory, hint->num * 24,
                   (void**)&font->hint.hints ) )
      return MT_Err_Invalid_File;
    if ( MT_READ_AT( offset + 8, hint->hints, hint->num * 24 ) )
      return error;

    if ( !stream->read )
      hint->data = stream->base + table->offset;
    else
    {
      if ( FT_ALLOC( font->hint.data, table->length ) )
        return MT_Err_Invalid_File;
      MT_READ_AT( table->offset, hint->data, table->length );
    }

    return error;
  }


  FT_ULong
  MTF_Parser_File( MTF_Font   font,
                   FT_Stream  stream )
  {
    FT_Memory          memory = stream->memory;
    FT_ULong           error;
    FT_ULong           size;


    FT_MEM_ZERO( font, sizeof ( *font ) );

    if ( MT_READ_AT( 0, font, 16 ) )
      return error;

    /* RE: the magic is accepted if any one of the four matches */
    if ( memcmp( font->magic, "MiniType", 8 ) &
         memcmp( font->magic, "minitype", 8 ) &
         memcmp( font->magic, "MobiType", 8 ) &
         memcmp( font->magic, "mobitype", 8 ) )
      return MT_Err_Invalid_File;

    if ( (FT_UShort)( font->num_tables - 4 ) > 20 )
      return MT_Err_Invalid_File;

    size = font->num_tables * 16;
    if ( FT_ALLOC( font->tables, size ) )
      return MT_Err_Out_Of_Memory;
    if ( MT_READ_AT( 16, font->tables, size ) )
      return error;

    if ( ( error = mtf_load_info( font, stream ) )                    ||
         ( error = mtf_load_head( font, stream ) )                    ||
         ( error = mtf_load_cmap( font, stream ) )                    ||
         ( error = mtf_load_glyf( font, stream ) )                    ||
         ( error = mtf_load_glyf_data( font, stream ) )               ||
         ( error = mtf_load_cbox( font, stream ) )                    ||
         ( error = mtf_load_lsbw( font, stream ) )                    ||
         ( error = mtf_load_ebdt( font, stream ) )                    ||
         ( error = mtf_load_ebct( font, stream ) )                    )
      return error;

    return mtf_load_hint( font, stream );
  }


  FT_Error
  mtf_load_font( MTF_Font   font,
                 FT_Stream  stream,
                 FT_Memory  memory )
  {
    FT_Error  error;

    FT_UNUSED( memory );

    error = MTF_Parser_File( font, stream );
    if ( error )
      free_font_record( font, stream );
    return error;
  }


  FT_Error
  mt_face_init( FT_Stream      stream,
                MT_Face        face,
                FT_Int         face_index,
                FT_Int         num_params,
                FT_Parameter*  params )
  {
    FT_Error    error;
    FT_CharMapRec  charmap;

    FT_UNUSED( num_params );
    FT_UNUSED( params );


    error = mtf_load_font( &face->font, stream, face->root.memory );
    if ( error || (FT_ULong)face_index >= face->font.info.num_faces )
    {
      free_font_record( &face->font, stream );
      return FT_Err_Unknown_File_Format;
    }

    /* The order of these independent assignments decides how gcc       */
    /* schedules the stores and shares constant registers; this order   */
    /* reproduces the vendor code (found by search, see notes 24).      */
    face->root.face_flags      = FT_FACE_FLAG_SCALABLE | FT_FACE_FLAG_HORIZONTAL;
    face->root.style_flags     = 0;
    face->root.num_glyphs      = face->font.head.num_glyphs;
    face->root.family_name     = (FT_String*)face->font.info.names[face_index].name;
    face->root.style_name      = (FT_String*)"Regular";
    face->root.num_fixed_sizes = 0;
    face->root.available_sizes = NULL;
    face->root.num_charmaps    = 0;
    face->root.max_advance_height  = 256;
    face->root.ascender     = 220;
    face->root.num_faces       = face->font.info.num_faces;
    face->root.face_index      = face_index;
    face->root.descender    = -36;
    face->root.height       = 294;
    face->root.max_advance_width   = 256;
    face->root.units_per_EM = 256;
    face->root.bbox.xMax    = 256;
    face->root.bbox.xMin    = 0;
    face->root.bbox.yMin    = -36;
    face->root.bbox.yMax    = 220;
    face->root.underline_position  = -22;
    face->root.underline_thickness = 12;

    charmap.face        = (FT_Face)face;
    charmap.encoding    = FT_ENCODING_UNICODE;
    charmap.platform_id = 3;
    charmap.encoding_id = 1;

    error = FT_CMap_New( (FT_CMap_Class)&mt_cmap_class, NULL, &charmap, NULL );
    if ( face->root.num_charmaps )
      face->root.charmap = face->root.charmaps[0];
    return error;
  }


  FT_Error
  MT_Load_EmbeddedGlyph( FT_Size       size,
                         MT_GlyphSlot  slot,
                         FT_UShort     glyph_index )
  {
    MT_Face            face;
    MTF_EbdtRec*       ebdt;
    MTF_Strike         strike;
    MTF_StrikeHeader   header;
    MTF_BitmapMetrics  metrics;
    MTF_BitmapColors   colors;
    FT_Byte*           p;
    FT_Byte*           bits;
    FT_ULong           i, idx, offset;
    FT_UInt            x, y, bit;
    FT_Error           error;
    FT_Bitmap*         bitmap;
    FT_ULong           offsets, bitpos;
    FT_UShort          x_ppem, y_ppem;


    if ( glyph_index < 4 )
      return MT_Err_Not_Found;

    face   = (MT_Face)slot->root.face;
    ebdt   = &face->font.ebdt;
    offset = 0;

    x_ppem = size->metrics.x_ppem;
    y_ppem = size->metrics.y_ppem;
    for ( i = 0; i < ebdt->num; i++ )
    {
      strike = ebdt->strikes + i;
      if ( strike->y_ppem == y_ppem && strike->x_ppem == x_ppem )
        break;
    }
    if ( i == ebdt->num )
      return MT_Err_Not_Found;

    strike = ebdt->strikes + i;
    glyph_index -= 4;
    if ( strike->indexed )
      idx = get_embeded_index_by_glyph_index( &face->font,
                                              glyph_index,
                                              strike->indexed );
    else
      idx = glyph_index;
    if ( idx == MT_Err_Not_Found )
      return MT_Err_Not_Found;

    p = ebdt->data + strike->offset;
    FT_MEM_COPY( &header,  p, sizeof ( header ) );
    offsets = header.offsets;
    bitpos  = header.bits;
    FT_MEM_COPY( &metrics, p + header.metrics + idx * 5, 5 );
    FT_MEM_COPY( &colors,  p + header.colors, 8 );

    bitmap = &slot->root.bitmap;

    slot->root.outline.n_points    = 0;
    slot->root.outline.n_contours  = 0;
    bitmap->num_grays    = 256;
    slot->root.num_subglyphs       = 0;
    bitmap->pixel_mode   = FT_PIXEL_MODE_GRAY;
    bitmap->width        = metrics.width;
    bitmap->rows         = metrics.height;
    bitmap->pitch        = metrics.width;

    error = ft_glyphslot_alloc_bitmap( &slot->root,
                                       metrics.width * metrics.height );
    if ( error )
      return error;

    if ( strike->format == 1 )
    {
      bits = p + offsets;
      if ( idx * 4 < ( header.bits - header.offsets ) / 64 * 64 )
      {
        FT_Byte*  q   = bits + idx * 4 / 64 * 64;
        FT_UInt   j   = ( idx * 4 ) & 63;
        FT_ULong  mul = 1;
        FT_Int    k;


        for ( k = 0; k < 4; k++ )
        {
          offset += mul * q[mri[j + k]];
          mul   <<= 8;
        }
      }
      else
        FT_MEM_COPY( &offset, bits + idx * 4, 4 );

      bits = p + bitpos + offset;
      for ( y = 0; y < metrics.height; y++ )
        for ( x = 0; x < metrics.width; x++ )
        {
          bit = y * metrics.width + x;
          bitmap->buffer[y * bitmap->pitch + x] =
            (FT_Byte)colors.colors[( bits[bit >> 3] >> ( ~bit & 7 ) ) & 1];
        }
    }
    else if ( strike->format == 2 )
    {
      /* RE: format 2 strikes are not drawn */
      if ( header.version == 2 )
        return MT_Err_Not_Found;
    }
    else
      return MT_Err_Not_Found;

    slot->root.format                     = FT_GLYPH_FORMAT_BITMAP;
    slot->root.metrics.width              = metrics.width   << 6;
    slot->root.metrics.height             = metrics.height  << 6;
    slot->root.metrics.horiBearingX       = metrics.left    << 6;
    slot->root.metrics.horiBearingY       = metrics.top     << 6;
    slot->root.metrics.horiAdvance        = metrics.advance << 6;
    slot->root.metrics.vertAdvance        = metrics.height  << 6;
    slot->root.bitmap_left                = metrics.left;
    slot->root.bitmap_top                 = metrics.top;
    slot->root.linearHoriAdvance          = metrics.width   << 6;
    slot->root.linearVertAdvance          = metrics.height  << 6;
    slot->root.advance.x                  = metrics.advance << 6;
    slot->root.advance.y                  = 0;

    return 0;
  }


  FT_Error
  MT_Load_Glyph( FT_Size       size,
                 MT_GlyphSlot  slot,
                 FT_UShort     glyph_index,
                 FT_Int32      load_flags )
  {
    MT_Face         face;
    FT_Memory       memory;
    MT_Glyph        glyph;
    FT_GlyphLoader  loader;
    FT_Error        error;
    FT_Int          i, n;
    FT_Pos          x, y, xMin, xMax, yMin, yMax;
    FT_UInt         x_ppem, y_ppem;
    MT_Outline      outline;
    FT_Outline*     target;

    FT_UNUSED( load_flags );


    if ( glyph_index < 4 )
      glyph_index = 0;
    else
      glyph_index -= 4;

    face   = (MT_Face)slot->root.face;
    memory = face->root.memory;
    glyph  = new_glyph_slot( memory );
    if ( !glyph )
      return MT_Err_Out_Of_Memory_FT;

    error = get_glyph( &face->font, glyph, glyph_index );
    if ( error )
    {
      free_glyph_slot( glyph, memory );
      return error;
    }

    outline           = &glyph->outline;
    loader            = slot->root.internal->loader;
    slot->root.format = FT_GLYPH_FORMAT_OUTLINE;
    x_ppem            = size->metrics.x_ppem;
    y_ppem            = size->metrics.y_ppem;

    error = FT_GlyphLoader_CheckPoints( loader, outline->n_points,
                                        outline->n_contours );
    if ( error )
    {
      free_glyph_slot( glyph, memory );
      return error;
    }

    target = &loader->base.outline;
    n      = outline->n_points;
    for ( i = 0; i < outline->n_points; i++ )
      outline->points[i].y += face->root.descender;

    if ( n == 0 )
      xMin = xMax = yMin = yMax = 0;
    else
    {
      xMin = xMax = (FT_Pos)( x_ppem * outline->points[0].x ) >> 2;
      yMin = yMax = (FT_Pos)( y_ppem * outline->points[0].y ) >> 2;

      for ( i = 0; i < outline->n_points; i++ )
      {
        target->points[i].x =
          (FT_Pos)( x_ppem * outline->points[i].x ) >> 2;
        target->points[i].y =
          (FT_Pos)( y_ppem * outline->points[i].y ) >> 2;
        target->tags[i] = outline->tags[i];

        x = (FT_Pos)( x_ppem * outline->points[i].x ) >> 2;
        if ( x < xMin )
          xMin = x;
        if ( x > xMax )
          xMax = x;
        y = (FT_Pos)( y_ppem * outline->points[i].y ) >> 2;
        if ( y < yMin )
          yMin = y;
        if ( y > yMax )
          yMax = y;
      }
    }

    for ( i = 0; i < outline->n_contours; i++ )
      target->contours[i] = outline->contours[i];

    /* RE: statement order as the vendor's instruction schedule implies */
    target->n_points   = outline->n_points;
    slot->root.outline.points     = target->points;
    target->n_contours = outline->n_contours;

    slot->root.outline.n_points   = target->n_points;
    slot->root.outline.contours   = target->contours;
    slot->root.outline.tags       = target->tags;
    slot->root.outline.n_contours = target->n_contours;

    slot->root.linearHoriAdvance    = ( x_ppem * glyph->advance ) >> 2;
    slot->root.linearVertAdvance    = ( y_ppem * glyph->vadvance ) >> 2;

    slot->root.metrics.width        = xMax - xMin;
    slot->root.metrics.height       = yMax - yMin;
    slot->root.metrics.horiBearingX = xMin;
    slot->root.metrics.horiBearingY = yMax;
    slot->root.metrics.horiAdvance  = ( x_ppem * glyph->advance ) >> 2;
    slot->root.metrics.vertBearingX = -slot->root.metrics.width >> 1;
    slot->root.metrics.vertBearingY = size->metrics.ascender - yMax;
    slot->root.metrics.vertAdvance  = ( y_ppem * glyph->vadvance ) >> 2;

    free_glyph_slot( glyph, memory );
    return 0;
  }


  static FT_Error
  mt_load_glyph( MT_GlyphSlot  slot,
                 FT_Size       size,
                 FT_UInt       glyph_index,
                 FT_Int32      load_flags )
  {
    MT_Face   face;
    FT_Error  error = 0;


    glyph_index      = (FT_UShort)glyph_index;
    slot->glyph_index = glyph_index;
    face             = (MT_Face)slot->root.face;

    if ( !( load_flags & FT_LOAD_NO_BITMAP ) )
    {
      error = MT_Load_EmbeddedGlyph( size, slot, glyph_index );
      if ( error != MT_Err_Not_Found )
        return error;
    }

    if ( face->font.glyf.num )
      return MT_Load_Glyph( size, slot, glyph_index, load_flags );

    return error;
  }


  FT_CALLBACK_TABLE_DEF
  const FT_Driver_ClassRec  mt_driver_class =
  {
    {
      ft_module_font_driver      |
      ft_module_driver_scalable  |
      ft_module_driver_has_hinter,

      sizeof ( MT_DriverRec ),

      "minitype",
      0x10000L,
      0x20000L,

      0,    /* format interface */

      (FT_Module_Constructor)mt_driver_init,
      (FT_Module_Destructor) mt_driver_done,
      (FT_Module_Requester)  mt_get_interface,
    },

    sizeof ( MT_FaceRec ),
    sizeof ( FT_SizeRec ),
    sizeof ( MT_GlyphSlotRec ),

    (FT_Face_InitFunc)        mt_face_init,
    (FT_Face_DoneFunc)        mt_face_done,
    (FT_Size_InitFunc)        mt_size_init,
    (FT_Size_DoneFunc)        mt_size_done,
    (FT_Slot_InitFunc)        0,
    (FT_Slot_DoneFunc)        0,

    (FT_Size_ResetPointsFunc) mt_set_char_sizes,
    (FT_Size_ResetPixelsFunc) mt_set_char_sizes,
    (FT_Slot_LoadFunc)        mt_load_glyph,

    (FT_Face_GetKerningFunc)  0,
    (FT_Face_AttachFunc)      0,
    (FT_Face_GetAdvancesFunc) 0
  };


/* END */
