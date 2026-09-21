#define private public
#include <tqfont.h>
#undef private

#include <tqapplication.h>
#include <tqfile.h>
#include <tqfontmetrics.h>
#include <tqpainter.h>
#include <tqprinter.h>
#include <tqstringlist.h>
#include <tqtextstream.h>

#define protected public
#include <private/tqfontengine_p.h>
#undef protected
#include <private/tqtextengine_p.h>

#include <fontconfig/fontconfig.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static int failures = 0;
static int skips = 0;

static void pass( const char *name )
{
    printf( "PASS %s\n", name );
}

static void fail( const char *name, const TQString &why )
{
    failures++;
    printf( "FAIL %s: %s\n", name, why.latin1() );
}

static void skip( const char *name, const TQString &why )
{
    skips++;
    printf( "SKIP %s: %s\n", name, why.latin1() );
}

static TQString hexCode( uint ucs4 )
{
    TQString s;
    s.sprintf( "U+%04X", ucs4 );
    return s;
}

static TQString makeString( uint ch1, uint ch2 = 0, uint ch3 = 0 )
{
    TQString s;
    s += TQChar( ch1 );
    if ( ch2 )
	s += TQChar( ch2 );
    if ( ch3 )
	s += TQChar( ch3 );
    return s;
}

static bool charsetHas( FcCharSet *charset, uint ucs4 )
{
    return charset && FcCharSetHasChar( charset, (FcChar32)ucs4 );
}

static TQStringList familiesForCoverage( uint present, uint absent1, uint absent2 = 0 )
{
    TQStringList result;
    FcPattern *pat = FcPatternCreate();
    FcObjectSet *os = FcObjectSetBuild( FC_FAMILY, FC_CHARSET, (char *)0 );
    FcFontSet *fs = FcFontList( 0, pat, os );

    if ( fs ) {
	for ( int i = 0; i < fs->nfont; ++i ) {
	    FcChar8 *family = 0;
	    FcCharSet *charset = 0;
	    if ( FcPatternGetString( fs->fonts[i], FC_FAMILY, 0, &family ) != FcResultMatch )
		continue;
	    if ( FcPatternGetCharSet( fs->fonts[i], FC_CHARSET, 0, &charset ) != FcResultMatch )
		continue;
	    if ( !charsetHas( charset, present ) )
		continue;
	    if ( absent1 && charsetHas( charset, absent1 ) )
		continue;
	    if ( absent2 && charsetHas( charset, absent2 ) )
		continue;
	    TQString fam = TQString::fromUtf8( (const char *)family );
	    if ( result.find( fam ) == result.end() )
		result << fam;
	}
	FcFontSetDestroy( fs );
    }

    if ( os )
	FcObjectSetDestroy( os );
    if ( pat )
	FcPatternDestroy( pat );
    return result;
}

static bool fontExists( const TQString &family )
{
    FcPattern *pat = FcPatternBuild( 0, FC_FAMILY, FcTypeString, family.utf8().data(), (char *)0 );
    FcObjectSet *os = FcObjectSetBuild( FC_FAMILY, (char *)0 );
    FcFontSet *fs = FcFontList( 0, pat, os );
    bool exists = fs && fs->nfont > 0;
    if ( fs )
	FcFontSetDestroy( fs );
    if ( os )
	FcObjectSetDestroy( os );
    if ( pat )
	FcPatternDestroy( pat );
    return exists;
}

static TQStringList candidateFamilies( uint present, uint absent1, uint absent2 = 0 )
{
    TQStringList families;
    if ( fontExists( "Comic Sans MS" ) )
	families << "Comic Sans MS";
    TQStringList discovered = familiesForCoverage( present, absent1, absent2 );
    for ( TQStringList::ConstIterator it = discovered.begin(); it != discovered.end(); ++it ) {
	if ( families.find( *it ) == families.end() )
	    families << *it;
    }
    return families;
}

struct ShapeCheck {
    TQString family;
    int items;
    int glyphs;
    int baseEngine;
    int markEngine;
    int secondMarkEngine;
    int markAdvance;
    int secondMarkAdvance;
    int markOffsetX;
    int markOffsetY;
    int secondMarkOffsetX;
    int secondMarkOffsetY;
    bool markFlag;
    bool secondMarkFlag;
    bool sameCluster;
    bool secondSameCluster;
    bool positioned;
};

static bool shapeText( const TQString &family, const TQString &text, ShapeCheck *out )
{
    TQFont font( family, 24 );
    TQFontMetrics fm( font );
    (void)fm.ascent();

    TQTextEngine engine( text, font.d );
    engine.itemize( TQTextEngine::Full );
    if ( engine.items.size() < 1 )
	return false;
    engine.shape( 0 );

    const TQScriptItem &si = engine.items[0];
    glyph_t *glyphs = engine.glyphs( &si );
    advance_t *advances = engine.advances( &si );
    qoffset_t *offsets = engine.offsets( &si );
    GlyphAttributes *attrs = engine.glyphAttributes( &si );
    unsigned short *clusters = engine.logClusters( &si );

    out->family = family;
    out->items = engine.items.size();
    out->glyphs = si.num_glyphs;
    out->baseEngine = si.num_glyphs > 0 ? TQFontEngineMulti::engineIndex( glyphs[0] ) : -1;
    out->markEngine = si.num_glyphs > 1 ? TQFontEngineMulti::engineIndex( glyphs[1] ) : -1;
    out->secondMarkEngine = si.num_glyphs > 2
            ? TQFontEngineMulti::engineIndex( glyphs[2] ) : -1;
    out->markAdvance = si.num_glyphs > 1 ? advances[1] : -1;
    out->secondMarkAdvance = si.num_glyphs > 2 ? advances[2] : -1;
    out->markOffsetX = si.num_glyphs > 1 ? offsets[1].x : 0;
    out->markOffsetY = si.num_glyphs > 1 ? offsets[1].y : 0;
    out->secondMarkOffsetX = si.num_glyphs > 2 ? offsets[2].x : 0;
    out->secondMarkOffsetY = si.num_glyphs > 2 ? offsets[2].y : 0;
    out->markFlag = si.num_glyphs > 1 && attrs[1].mark;
    out->secondMarkFlag = si.num_glyphs > 2 && attrs[2].mark;
    out->sameCluster = text.length() > 1 && clusters[0] == clusters[1];
    out->secondSameCluster = text.length() > 2 && clusters[0] == clusters[2];
    out->positioned = si.hasPositioning;
    return true;
}

static bool isGoodCombiningResult( const ShapeCheck &c, bool requireSecondMark )
{
    if ( c.items != 1 || c.glyphs < ( requireSecondMark ? 3 : 2 ) )
	return false;
    if ( c.baseEngine != 0 || c.markEngine <= 0 )
	return false;
    if ( !c.sameCluster || !c.markFlag || c.markAdvance != 0 || !c.positioned )
	return false;
    if ( c.markOffsetX == 0 && c.markOffsetY == 0 )
	return false;
    if ( requireSecondMark ) {
	if ( c.secondMarkEngine <= 0 || !c.secondSameCluster || !c.secondMarkFlag
	     || c.secondMarkAdvance != 0 )
	    return false;
    }
    return true;
}

static void testEncodeDecode()
{
    glyph_t encoded = TQFontEngineMulti::encodeGlyph( 7, 0x1234 );
    int engine = -1;
    glyph_t plain = 0;
    TQFontEngineMulti::decodeGlyph( encoded, &engine, &plain );

    if ( engine == 7 && plain == 0x1234
	 && TQFontEngineMulti::engineIndex( encoded ) == 7
	 && TQFontEngineMulti::plainGlyph( encoded ) == 0x1234 )
	pass( "multi-glyph-encode-decode" );
    else
	fail( "multi-glyph-encode-decode", "encoded glyph did not round-trip" );
}

static void testNamedFamilyMulti()
{
    TQStringList families = candidateFamilies( 0x0078, 0x0301 );
    TQString mark = makeString( 0x0301 );

    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	TQFont font( *it, 24 );
	TQFontMetrics fm( font );
	(void)fm.ascent();
	TQFontEngine *engine = font.d->engineData->engines[TQFont::Latin];
	if ( !engine || engine->type() != TQFontEngine::Multi )
	    continue;

	TQFontEngineMulti *multi = (TQFontEngineMulti *)engine;
	if ( multi->_engineCount < 1 || !multi->_engines[0] )
	    continue;
	TQFontEngine *primary = multi->_engines[0];
	if ( primary->canRender( mark.unicode(), 1 ) )
	    continue;

	if ( engine->fontDef.family != primary->fontDef.family
	     || engine->fontDef.pixelSize != primary->fontDef.pixelSize
	     || engine->fontDef.weight != primary->fontDef.weight
	     || engine->fontDef.italic != primary->fontDef.italic
	     || engine->fontDef.fixedPitch != primary->fontDef.fixedPitch
	     || primary->lineThickness() <= 0
	     || primary->underlinePosition() <= 0 ) {
	    fail( "named-family-fontdef-propagation", "primary and Multi font definitions differ" );
	    return;
	}

	int before = multi->_engineCount;
	bool primaryCanRender = primary->canRender( mark.unicode(), 1 );
	int afterPrimary = multi->_engineCount;
	bool multiCanRender = engine->canRender( mark.unicode(), 1 );
	int afterMulti = multi->_engineCount;
	if ( primaryCanRender || afterPrimary != before || !multiCanRender || afterMulti <= before ) {
	    fail( "selection-primary-only-canrender", "primary validation did not remain fallback-free" );
	    return;
	}

	printf( "INFO named-family family=\"%s\" primary=%s fallback-engines=%d\n",
		(*it).utf8().data(), primary->fontDef.family.latin1(), afterMulti - before );
	pass( "named-family-fontdef-propagation" );
	pass( "selection-primary-only-canrender" );
	return;
    }

    skip( "named-family-fontdef-propagation",
	  "no installed named family lacked the combining sample" );
    skip( "selection-primary-only-canrender",
	  "no installed named family lacked the combining sample" );
}

static bool runCombiningCase( const char *name, uint base, uint mark1, uint mark2, bool required )
{
    TQStringList families = candidateFamilies( base, mark1, mark2 );
    TQString text = makeString( base, mark1, mark2 );
    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	ShapeCheck c;
	if ( !shapeText( *it, text, &c ) )
	    continue;
	if ( isGoodCombiningResult( c, mark2 != 0 ) ) {
	    printf( "INFO %s family=\"%s\" base=%s mark1=%s",
		    name, c.family.utf8().data(), hexCode( base ).latin1(), hexCode( mark1 ).latin1() );
	    if ( mark2 )
		printf( " mark2=%s", hexCode( mark2 ).latin1() );
	    printf( " engines=%d,%d", c.baseEngine, c.markEngine );
	    if ( mark2 )
		printf( ",%d", c.secondMarkEngine );
	    printf( " offsets=%d,%d", c.markOffsetX, c.markOffsetY );
	    if ( mark2 )
		printf( " secondOffsets=%d,%d", c.secondMarkOffsetX, c.secondMarkOffsetY );
	    printf( "\n" );
	    pass( name );
	    return true;
	}
    }

    TQString why = TQString( "no installed primary/fallback pair produced the required " )
		   + hexCode( base ) + "+" + hexCode( mark1 );
    if ( mark2 )
	why += TQString( "+" ) + hexCode( mark2 );
    if ( required )
	fail( name, why );
    else
	skip( name, why );
    return false;
}

static void testRepeatedCombining()
{
    TQStringList families = candidateFamilies( 0x0078, 0x0301 );
    TQString text;
    text += TQChar( 0x0078 );
    text += TQChar( 0x0301 );
    text += TQChar( ' ' );
    text += TQChar( 0x0078 );
    text += TQChar( 0x0301 );
    text += TQChar( ' ' );
    text += TQChar( 0x006E );
    text += TQChar( 0x0303 );
    const int bases[] = { 0, 3, 6 };
    const int marks[] = { 1, 4, 7 };

    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	TQFont font( *it, 24 );
	TQFontMetrics fm( font );
	(void)fm.ascent();
	TQTextEngine engine( text, font.d );
	engine.itemize( TQTextEngine::Full );
	int attachedPairs = 0;
	int fallbackMarks = 0;
	for ( int item = 0; item < engine.items.size(); ++item ) {
	    engine.shape( item );
	    const TQScriptItem &si = engine.items[item];
	    glyph_t *glyphs = engine.glyphs( &si );
	    advance_t *advances = engine.advances( &si );
	    GlyphAttributes *attrs = engine.glyphAttributes( &si );
	    unsigned short *clusters = engine.logClusters( &si );
	    int pairsInItem = 0;
	    int itemFallbackMarks = 0;

	    for ( int pair = 0; pair < 3; ++pair ) {
		if ( bases[pair] >= si.position
		     && marks[pair] >= si.position
		     && bases[pair] < si.position + engine.length( item )
		     && marks[pair] < si.position + engine.length( item ) ) {
		    pairsInItem++;
		    int baseRel = bases[pair] - si.position;
		    int markRel = marks[pair] - si.position;
		    if ( clusters[baseRel] == clusters[markRel] )
			attachedPairs++;
		}
	    }

	    for ( int g = 1; g < si.num_glyphs; ++g ) {
		if ( attrs[g].mark && TQFontEngineMulti::engineIndex( glyphs[g] ) > 0
		     && advances[g] == 0 )
		    itemFallbackMarks++;
	    }
	    if ( itemFallbackMarks >= pairsInItem )
		fallbackMarks += itemFallbackMarks;
	}
	if ( attachedPairs == 3 && fallbackMarks >= 3 ) {
	    printf( "INFO repeated-combining family=\"%s\" attachedPairs=%d fallbackMarks=%d\n",
		    (*it).utf8().data(), attachedPairs, fallbackMarks );
	    pass( "repeated-combining-clusters" );
	    return;
	}
    }
    skip( "repeated-combining-clusters",
	  "no installed font pair produced repeated fallback marks" );
}

static int testContextualArabicWithExistingMulti( const char *name,
							 const TQString &text )
{
    TQStringList families = candidateFamilies( 0x0078, 0x0301 );
    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	TQFont font( *it, 24 );
	TQFontMetrics fm( font );
	(void)fm.ascent();
	TQFontEngine *fontEngine = font.d->engineData->engines[TQFont::Latin];
	if ( !fontEngine || fontEngine->type() != TQFontEngine::Multi )
	    continue;
	TQFontEngineMulti *multi = (TQFontEngineMulti *)fontEngine;
	if ( multi->_engineCount < 1 || !multi->_engines[0]
	     || multi->_engines[0]->canRender( text.unicode(), text.length() ) )
	    continue;

	int selected = 0;
	if ( !multi->engineForString( text.unicode(), text.length(), &selected )
	     || selected <= 0 )
	    continue;

	TQTextEngine engine( text, font.d );
	engine.itemize( TQTextEngine::Full );
	if ( engine.items.size() != 1 )
	    return -1;
	engine.items[0].fontEngine = fontEngine;
	engine.shape( 0 );

	const TQScriptItem &si = engine.items[0];
	if ( si.num_glyphs < 1 )
	    return -1;
	glyph_t *glyphs = engine.glyphs( &si );
	int shapedChild = TQFontEngineMulti::engineIndex( glyphs[0] );
	bool sameChild = shapedChild == selected;
	for ( int g = 0; g < si.num_glyphs; ++g ) {
	    if ( TQFontEngineMulti::engineIndex( glyphs[g] ) != shapedChild )
		sameChild = false;
	}
	if ( !sameChild )
	    return -1;

	printf( "INFO %s isolated-family=\"%s\" glyphs=%d child=%d\n",
		name, (*it).utf8().data(), si.num_glyphs, shapedChild );
	return 1;
    }
    return 0;
}

static void testContextualArabicCase( const char *name, const TQString &text,
        uint present, uint absent )
{
    TQStringList families = candidateFamilies( present, absent );
    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	TQFont font( *it, 24 );
	TQFontMetrics fm( font );
	(void)fm.ascent();
	TQTextEngine engine( text, font.d );
	engine.itemize( TQTextEngine::Full );
	if ( engine.items.size() != 1 )
	    continue;

	engine.shape( 0 );
	const TQScriptItem &si = engine.items[0];
	if ( si.num_glyphs < 1 )
	    continue;
	glyph_t *glyphs = engine.glyphs( &si );
	int selected = TQFontEngineMulti::engineIndex( glyphs[0] );
	if ( selected <= 0 )
	    continue;
	bool sameChild = true;
	for ( int g = 0; g < si.num_glyphs; ++g ) {
	    if ( TQFontEngineMulti::engineIndex( glyphs[g] ) != selected )
		sameChild = false;
	}
	if ( sameChild ) {
	    printf( "INFO %s family=\"%s\" glyphs=%d child=%d\n",
		    name, (*it).utf8().data(), si.num_glyphs, selected );
	    pass( name );
	    return;
	}
	fail( name, "shaped glyphs were not all tagged with the selected whole-span child" );
	return;
    }
    int isolated = testContextualArabicWithExistingMulti( name, text );
    if ( isolated > 0 ) {
	pass( name );
	return;
    }
    if ( isolated < 0 ) {
	fail( name, "isolated contextual Multi shaping selected multiple child engines" );
	return;
    }
    skip( name,
	  "no installed primary/fallback pair produced a complete Arabic whole-span fallback" );
}

static void testContextualArabic()
{
    TQString salaam;
    salaam += TQChar( 0x0633 );
    salaam += TQChar( 0x0644 );
    salaam += TQChar( 0x0627 );
    salaam += TQChar( 0x0645 );
    testContextualArabicCase( "contextual-arabic-single-child-span", salaam, 0x0630, 0x0644 );

    TQString withJoinControl;
    withJoinControl += TQChar( 0x0633 );
    withJoinControl += TQChar( 0x200D );
    withJoinControl += TQChar( 0x0644 );
    withJoinControl += TQChar( 0x0627 );
    testContextualArabicCase( "contextual-arabic-zwj-single-child-span",
	    withJoinControl, 0x0630, 0x0644 );
}

static bool fileContains( const TQString &path, const char *needle )
{
    TQFile f( path );
    if ( !f.open( IO_ReadOnly ) )
	return false;
    TQCString data( f.size() + 1 );
    f.readBlock( data.data(), f.size() );
    data[(uint)f.size()] = '\0';
    f.close();
    return data.find( needle ) >= 0;
}

static bool fileHasDecorationBeforeXYT( const TQString &path )
{
    TQFile f( path );
    if ( !f.open( IO_ReadOnly ) )
	return false;
    TQCString data( f.size() + 1 );
    f.readBlock( data.data(), f.size() );
    data[(uint)f.size()] = '\0';
    f.close();

    int lineStart = 0;
    while ( lineStart >= 0 && lineStart < (int)data.length() ) {
	int lineEnd = data.find( '\n', lineStart );
	if ( lineEnd < 0 )
	    lineEnd = data.length();
	TQCString line = data.mid( lineStart, lineEnd - lineStart );
	int tl = line.find( " Tl" );
	int xyt = line.find( " XYT" );
	if ( tl >= 0 && xyt >= 0 && tl < xyt )
	    return true;
	lineStart = lineEnd + 1;
    }
    return false;
}

static void testPostScript()
{
    TQStringList families = candidateFamilies( 0x0078, 0x0301 );
    TQString family;
    int fallbackChild = -1;
    for ( TQStringList::ConstIterator it = families.begin(); it != families.end(); ++it ) {
	ShapeCheck c;
	if ( shapeText( *it, makeString( 0x0078, 0x0301 ), &c )
	     && isGoodCombiningResult( c, false ) ) {
	    family = *it;
	    fallbackChild = c.markEngine;
	    break;
	}
    }

    if ( family.isEmpty() ) {
	skip( "postscript-multi-fallback",
	      "no installed font pair exercised Multi fallback before printing" );
	return;
    }

    TQString path = TQString( "/tmp/tqt-xftfallback-regression-%1.ps" ).arg( getpid() );
    TQPrinter printer;
    printer.setOutputFileName( path );
    printer.setFullPage( true );

    TQPainter painter;
    if ( !painter.begin( &printer ) ) {
	fail( "postscript-multi-fallback", "could not begin printer painter" );
	return;
    }
    TQFont font( family, 24 );
    painter.setFont( font );
    TQString text = makeString( 0x0078, 0x0301 );
    text += "  A ";
    text += TQChar( 0x2022 );
    text += " B ";
    text += TQChar( 0x25E6 );
    painter.drawText( 80, 120, text );
    font.setUnderline( true );
    font.setStrikeOut( true );
    painter.setFont( font );
    painter.drawText( 80, 180, text );
    painter.end();

    if ( fileContains( path, "YF" ) ) {
	fail( "postscript-multi-fallback", "fused Y/font token found" );
	TQFile::remove( path );
	return;
    }
    if ( fileContains( path, "010000" ) || fileContains( path, "020000" ) ) {
	fail( "postscript-multi-fallback",
	      "encoded Multi engine tag leaked into PostScript glyph stream" );
	TQFile::remove( path );
	return;
    }
    if ( !fileHasDecorationBeforeXYT( path ) ) {
	fail( "postscript-multi-fallback", "decorated Multi text did not emit Tl before XYT" );
	TQFile::remove( path );
	return;
    }
    printf( "INFO postscript-multi-fallback family=\"%s\" fallbackChild=%d file=\"%s\"\n",
	    family.utf8().data(), fallbackChild, path.latin1() );
    TQFile::remove( path );
    pass( "postscript-multi-fallback" );
}

int main( int argc, char **argv )
{
    TQApplication app( argc, argv );
    FcInit();

    testEncodeDecode();
    testNamedFamilyMulti();
    runCombiningCase( "combining-x-acute", 0x0078, 0x0301, 0, false );
    runCombiningCase( "combining-x-acute-dotbelow", 0x0078, 0x0301, 0x0323, false );
    testRepeatedCombining();
    runCombiningCase( "basic-greek-alpha-acute", 0x03B1, 0x0301, 0, false );
    runCombiningCase( "basic-cyrillic-a-acute", 0x0430, 0x0301, 0, false );
    testContextualArabic();
    testPostScript();

    printf( "RESULT failures=%d skips=%d\n", failures, skips );
    return failures == 0 ? 0 : 1;
}
