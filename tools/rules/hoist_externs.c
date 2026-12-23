/* SPDX-License-Identifier: MIT */
/*
 * hoist_externs.c -- move unit-local `extern` globals into one shared header.
 *
 * Code rule R2 (docs/code-rules.md): each global is declared `extern` once, in
 * a header, and defined in its owning unit.  This tool reads the declaration
 * listing that `rules_check --list-globals` prints and moves every global
 * that can move safely into the header (include/globals.h by default):
 *
 *   - every unit that declares it uses the same declaration text, except
 *     that an unbounded array (`D_X[]`) agrees with one bounded form
 *     (`D_X[4]`), which the header then uses;
 *   - every type the declaration names is available to the header
 *     (the SDK base types, include/types.h, include/game_vec.h, and the
 *     headers its hand-written part includes by name);
 *   - no unit defines it `static`, and a C definition, if any, agrees with
 *     the declaration apart from array bounds;
 *   - no other header declares it, and no declaration sits inside an #if;
 *   - no macro has its name or is another name for it (a macro that only
 *     uses it in a larger replacement does no harm), and no unit declares it
 *     as a function.
 *
 * Moved declarations are removed from their units, which gain
 * `#include "globals.h"`.  The tool rewrites only the header's generated
 * section, between the BEGIN_GENERATED and END_GENERATED marker lines; anything
 * outside it (hand-added declarations and the #includes they need) is kept
 * as written, and a global declared there is never generated again.
 *
 * A unit marked `hoist-externs: leave` in a comment is left alone.  Seeing
 * thousands more declarations can shift IDO's layout of storage the unit
 * defines itself (file-scope variables, static locals); the byte gates catch
 * that, and the marker with its reason records it.
 *
 * A line that also declares a global that cannot
 * move keeps that global, one declaration per line.  Declarations that
 * cannot move stay where they are and are reported with the reason.
 *
 * A block-scope declaration stays where it is, even when its global gets a
 * header declaration: with -g3 a block that declares something opens a scope,
 * which changes IDO's scheduling (func_150B963C).  File-scope declarations
 * carry no code; the byte gates still verify every application.
 *
 * Usage: hoist_externs [--apply] [--header include/globals.h] listing.tsv
 * Without --apply the tool only reports.  With it, every output is built and
 * checked first and only then written, so an error leaves no file changed.
 * Run from the repository root.
 */

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIELDS 10

typedef struct extern_row_s {
    char *path;
    int   firstLine;
    int   lastLine;
    int   block;                /* block-scope declaration */
    int   clean;
    int   conditional;
    char *name;
    char *declaration;          /* normalized tokens, space separated */
    char *comment;
    int   moves;                /* set when the global moves to the header */
    char *retype;               /* --unify: the declaration this row takes, or NULL */
} extern_row_t;

typedef struct definition_row_s {
    char *path;
    int   isStatic;
    char *name;
    char *declaration;
} definition_row_t;

typedef struct global_s {
    char       *name;
    const char *declaration;
    const char *comment;
    const char *owner;          /* defining unit, or NULL */
    const char *reason;         /* why it stays, or NULL when it moves */
    int         inHeader;       /* already declared in the target header's generated section */
    int         manual;         /* declared in the header outside the generated section */
    int         usesVec;        /* names a type from game_vec.h */
} global_t;

static extern_row_t     *externRows;
static int               numExternRows;
static int               maxExternRows;
static definition_row_t *definitionRows;
static int               numDefinitionRows;
static int               maxDefinitionRows;
static char            **headerTypes;      /* types the target header can name */
static int               numHeaderTypes;
static int               maxHeaderTypes;
static char            **otherTypes;       /* header, type, header, type: types of every other project header */
static int               numOtherTypes;
static int               maxOtherTypes;
static char            **vecTypes;         /* the subset from include/game_vec.h */
static int               numVecTypes;
static int               maxVecTypes;
static char            **functionNames;    /* names declared or defined as functions */
static int               numFunctionNames;
static int               maxFunctionNames;
static char            **macroNames;       /* macros, and the names they stand for */
static int               numMacroNames;
static int               maxMacroNames;
static char            **macroUses;        /* names a macro uses inside a larger replacement */
static int               numMacroUses;
static int               maxMacroUses;
static global_t         *globals;
static int               numGlobals;
static int               maxGlobals;

static const char *headerPath = "include/globals.h";

#define BEGIN_GENERATED "/* BEGIN hoist-externs generated section: ./conker hoist-externs rewrites it */"
#define END_GENERATED   "/* END hoist-externs generated section */"

static char *headerText;            /* the target header as it is, or NULL when it does not exist */
static int   headerBegin;           /* line of BEGIN_GENERATED, 1-based */
static int   headerEnd;             /* line of END_GENERATED */

static const char *const baseTypes[] = {
    "const", "volatile", "unsigned", "signed", "char", "short", "int", "long", "float", "double", "void",
    "struct", "union",
    "u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64",
    "vu8", "vs8", "vu16", "vs16", "vu32", "vs32", "vu64", "vs64",
    NULL
};

/*
================
Error
================
*/
static void Error( const char *fmt, ... ) {
    va_list args;

    va_start( args, fmt );
    fprintf( stderr, "hoist_externs: " );
    vfprintf( stderr, fmt, args );
    fprintf( stderr, "\n" );
    va_end( args );
    exit( 2 );
}

/*
================
Grow
================
*/
static void *Grow( void *array, int count, int *max, size_t elementSize ) {
    if ( count < *max ) {
        return array;
    }
    *max = *max ? *max * 2 : 64;
    array = realloc( array, (size_t)*max * elementSize );
    if ( !array ) {
        Error( "out of memory" );
    }
    return array;
}

/*
================
CopyString
================
*/
static char *CopyString( const char *text ) {
    size_t length = strlen( text );
    char  *copy = malloc( length + 1 );

    if ( !copy ) {
        Error( "out of memory" );
    }
    memcpy( copy, text, length + 1 );
    return copy;
}

/*
================
AddName
================
*/
static void AddName( char ***names, int *count, int *max, const char *name ) {
    *names = Grow( *names, *count, max, sizeof( **names ) );
    ( *names )[( *count )++] = CopyString( name );
}

/*
================
HasName
================
*/
static int HasName( char *const *names, int count, const char *name ) {
    int i;

    for ( i = 0; i < count; i++ ) {
        if ( !strcmp( names[i], name ) ) {
            return 1;
        }
    }
    return 0;
}

/*
================
IsHeader
================
*/
static int IsHeader( const char *path ) {
    size_t length = strlen( path );

    return length > 2 && !strcmp( path + length - 2, ".h" );
}

/*
================
ReadFile

Returns the whole file, or NULL when it cannot be opened.
================
*/
static char *ReadFile( const char *path ) {
    FILE *file;
    long  size;
    char *text;

    file = fopen( path, "rb" );
    if ( !file ) {
        return NULL;
    }
    fseek( file, 0, SEEK_END );
    size = ftell( file );
    fseek( file, 0, SEEK_SET );
    text = malloc( (size_t)size + 1 );
    if ( !text ) {
        Error( "out of memory" );
    }
    if ( fread( text, 1, (size_t)size, file ) != (size_t)size ) {
        Error( "cannot read %s", path );
    }
    text[size] = '\0';
    fclose( file );
    return text;
}

/*
================
StageWrite / FlushWrites

Outputs are staged in memory and written only once every one of them has
been built, so an Error() part way through leaves every file as it was.
================
*/
typedef struct pending_write_s {
    const char *path;
    char       *text;
} pending_write_t;

static pending_write_t *pendingWrites;
static int              numPendingWrites;
static int              maxPendingWrites;

static void StageWrite( const char *path, const char *text ) {
    pendingWrites = Grow( pendingWrites, numPendingWrites, &maxPendingWrites, sizeof( *pendingWrites ) );
    pendingWrites[numPendingWrites].path = path;
    pendingWrites[numPendingWrites].text = CopyString( text );
    numPendingWrites++;
}

static void FlushWrites( void ) {
    int i;

    // every target must be writable before any is touched
    for ( i = 0; i < numPendingWrites; i++ ) {
        FILE *file = fopen( pendingWrites[i].path, "ab" );

        if ( !file ) {
            Error( "cannot write %s; nothing written", pendingWrites[i].path );
        }
        fclose( file );
    }
    for ( i = 0; i < numPendingWrites; i++ ) {
        FILE *file = fopen( pendingWrites[i].path, "wb" );

        if ( !file || fputs( pendingWrites[i].text, file ) < 0 || fclose( file ) ) {
            Error( "cannot write %s (%d of %d files written)", pendingWrites[i].path, i, numPendingWrites );
        }
        free( pendingWrites[i].text );
    }
    numPendingWrites = 0;
}

/*
================
Append

Appends formatted text to a growing buffer.
================
*/
typedef struct buffer_s {
    char  *text;
    size_t length;
    size_t max;
} buffer_t;

static void Append( buffer_t *buffer, const char *fmt, ... ) {
    va_list args;
    int     needed;

    va_start( args, fmt );
    needed = vsnprintf( NULL, 0, fmt, args );
    va_end( args );
    if ( needed < 0 ) {
        Error( "cannot format output" );
    }
    if ( buffer->length + (size_t)needed + 1 > buffer->max ) {
        buffer->max = ( buffer->length + (size_t)needed + 1 ) * 2;
        buffer->text = realloc( buffer->text, buffer->max );
        if ( !buffer->text ) {
            Error( "out of memory" );
        }
    }
    va_start( args, fmt );
    vsnprintf( buffer->text + buffer->length, (size_t)needed + 1, fmt, args );
    va_end( args );
    buffer->length += (size_t)needed;
}

/*
===============================================================================

LISTING

===============================================================================
*/

/*
================
SplitFields

Splits a tab-separated line in place.  Returns the field count.
================
*/
static int SplitFields( char *line, char **fields ) {
    int count = 0;

    fields[count++] = line;
    for ( ; *line; line++ ) {
        if ( *line == '\t' && count < MAX_FIELDS ) {
            *line = '\0';
            fields[count++] = line + 1;
        } else if ( *line == '\n' || *line == '\r' ) {
            *line = '\0';
            break;
        }
    }
    return count;
}

/*
================
LoadListing
================
*/
static void LoadListing( const char *path ) {
    char *text;
    char *line;

    text = ReadFile( path );
    if ( !text ) {
        Error( "cannot open %s", path );
    }
    for ( line = text; *line; ) {
        char *next = strchr( line, '\n' );
        char *fields[MAX_FIELDS];
        int   count;

        if ( next ) {
            *next++ = '\0';
        } else {
            next = line + strlen( line );
        }
        count = SplitFields( line, fields );
        if ( !strcmp( fields[0], "E" ) && count >= 10 ) {
            extern_row_t *row;

            externRows = Grow( externRows, numExternRows, &maxExternRows, sizeof( *externRows ) );
            row = &externRows[numExternRows++];
            row->path = CopyString( fields[1] );
            row->firstLine = atoi( fields[2] );
            row->lastLine = atoi( fields[3] );
            row->block = !strcmp( fields[4], "block" );
            row->clean = atoi( fields[5] );
            row->conditional = atoi( fields[6] );
            row->name = CopyString( fields[7] );
            row->declaration = CopyString( fields[8] );
            row->comment = CopyString( fields[9] );
            row->moves = 0;
        } else if ( !strcmp( fields[0], "D" ) && count >= 6 ) {
            definition_row_t *row;

            definitionRows = Grow( definitionRows, numDefinitionRows, &maxDefinitionRows, sizeof( *definitionRows ) );
            row = &definitionRows[numDefinitionRows++];
            row->path = CopyString( fields[1] );
            row->isStatic = atoi( fields[3] );
            row->name = CopyString( fields[4] );
            row->declaration = CopyString( fields[5] );
        } else if ( !strcmp( fields[0], "P" ) && count >= 3 ) {
            AddName( &functionNames, &numFunctionNames, &maxFunctionNames, fields[2] );
        } else if ( !strcmp( fields[0], "M" ) && count >= 3 ) {
            if ( count >= 4 && !strcmp( fields[3], "uses" ) ) {
                AddName( &macroUses, &numMacroUses, &maxMacroUses, fields[2] );
            } else {
                AddName( &macroNames, &numMacroNames, &maxMacroNames, fields[2] );
            }
        } else if ( !strcmp( fields[0], "T" ) && count >= 3 ) {
            if ( !strcmp( fields[1], "include/types.h" ) ) {
                AddName( &headerTypes, &numHeaderTypes, &maxHeaderTypes, fields[2] );
            } else if ( !strcmp( fields[1], "include/game_vec.h" ) ) {
                AddName( &headerTypes, &numHeaderTypes, &maxHeaderTypes, fields[2] );
                AddName( &vecTypes, &numVecTypes, &maxVecTypes, fields[2] );
            } else if ( IsHeader( fields[1] ) ) {
                AddName( &otherTypes, &numOtherTypes, &maxOtherTypes, fields[1] );
                AddName( &otherTypes, &numOtherTypes, &maxOtherTypes, fields[2] );
            }
        }
        line = next;
    }
    free( text );
}

/*
================
LineStart

The start of 1-based line `number` in text (the end of text past the last line).
================
*/
static const char *LineStart( const char *text, int number ) {
    while ( --number > 0 && *text ) {
        const char *end = strchr( text, '\n' );

        text = end ? end + 1 : text + strlen( text );
    }
    return text;
}

/*
================
AddIncludedTypes

A hand-written `#include "name.h"` line lets the target header name the types
that include/name.h defines.
================
*/
static void AddIncludedTypes( const char *line, size_t length ) {
    static const char include[] = "#include \"";
    size_t            prefix = sizeof( include ) - 1;
    int               i;

    if ( length <= prefix + 1 || strncmp( line, include, prefix ) || line[length - 1] != '"' ) {
        return;
    }
    length -= prefix + 1;
    for ( i = 0; i < numOtherTypes; i += 2 ) {
        const char *base = strrchr( otherTypes[i], '/' );

        base = base ? base + 1 : otherTypes[i];
        if ( strlen( base ) == length && !strncmp( base, line + prefix, length ) ) {
            AddName( &headerTypes, &numHeaderTypes, &maxHeaderTypes, otherTypes[i + 1] );
        }
    }
}

/*
================
LoadHeader

Reads the target header, if it exists, finds its generated section, and
collects the types its hand-written part can name.
================
*/
static void LoadHeader( void ) {
    const char *line;
    int         number = 0;

    headerText = ReadFile( headerPath );
    if ( !headerText ) {
        return;
    }
    for ( line = headerText; *line; ) {
        const char *end = strchr( line, '\n' );
        size_t      length = end ? (size_t)( end - line ) : strlen( line );

        number++;
        if ( length > 0 && line[length - 1] == '\r' ) {
            length--;
        }
        if ( length == strlen( BEGIN_GENERATED ) && !strncmp( line, BEGIN_GENERATED, length ) ) {
            if ( headerBegin ) {
                Error( "%s has two generated sections", headerPath );
            }
            headerBegin = number;
        } else if ( length == strlen( END_GENERATED ) && !strncmp( line, END_GENERATED, length ) ) {
            if ( headerEnd ) {
                Error( "%s has two generated sections", headerPath );
            }
            headerEnd = number;
        } else if ( !headerBegin || headerEnd ) {
            AddIncludedTypes( line, length );
        }
        if ( !end ) {
            break;
        }
        line = end + 1;
    }
    if ( !headerBegin || !headerEnd || headerEnd < headerBegin ) {
        Error( "%s has no generated section: put the declarations the tool may rewrite between the lines\n  %s\n  %s",
            headerPath, BEGIN_GENERATED, END_GENERATED );
    }
}

/*
===============================================================================

DECISIONS

===============================================================================
*/

/*
================
IsWord
================
*/
static int IsWord( const char *token ) {
    return isalnum( (unsigned char)token[0] ) || token[0] == '_';
}

/*
================
CheckTypes

True when every identifier in the declaration, other than the global's own
name, is a type the header can name.  Sets *usesVec for game_vec.h types.
================
*/
static int CheckTypes( const char *declaration, const char *name, int *usesVec ) {
    char *copy = CopyString( declaration );
    char *token;
    int   ok = 1;

    *usesVec = 0;
    for ( token = strtok( copy, " " ); token; token = strtok( NULL, " " ) ) {
        int i;
        int known = 0;

        if ( !IsWord( token ) || isdigit( (unsigned char)token[0] ) || !strcmp( token, name ) ) {
            continue;
        }
        for ( i = 0; baseTypes[i]; i++ ) {
            if ( !strcmp( baseTypes[i], token ) ) {
                known = 1;
            }
        }
        if ( !known && HasName( headerTypes, numHeaderTypes, token ) ) {
            known = 1;
            if ( HasName( vecTypes, numVecTypes, token ) ) {
                *usesVec = 1;
            }
        }
        if ( !known ) {
            ok = 0;
        }
    }
    free( copy );
    return ok;
}

/*
================
WithoutBounds

The declaration with array bounds removed (`s32 D_X [ 4 ]` -> `s32 D_X [ ]`).
================
*/
static char *WithoutBounds( const char *declaration ) {
    char       *result = CopyString( declaration );
    const char *open = strchr( declaration, '[' );
    const char *close = open ? strchr( open, ']' ) : NULL;

    // only the outermost bound: `[ 2 ] [ 4 ]` and `[ ] [ 4 ]` agree, `[ ] [ 8 ]` does not
    if ( close ) {
        sprintf( result + ( open - declaration ), "[ ]%s", close + 1 );
    }
    return result;
}

/*
================
FindGlobal
================
*/
static global_t *FindGlobal( const char *name ) {
    int i;

    for ( i = 0; i < numGlobals; i++ ) {
        if ( !strcmp( globals[i].name, name ) ) {
            return &globals[i];
        }
    }
    return NULL;
}

/*
================
IsTargetHeader
================
*/
static int IsTargetHeader( const char *path ) {
    return !strcmp( path, headerPath );
}

/*
================
CompareGlobals

Owner groups first (by owning unit), then unowned data; by name within.
================
*/
static int CompareGlobals( const void *a, const void *b ) {
    const global_t *globalA = a;
    const global_t *globalB = b;

    if ( !globalA->owner != !globalB->owner ) {
        return globalA->owner ? -1 : 1;
    }
    if ( globalA->owner && strcmp( globalA->owner, globalB->owner ) ) {
        return strcmp( globalA->owner, globalB->owner );
    }
    return strcmp( globalA->name, globalB->name );
}

/*
================
LeftAlone

True when a unit carries the LEAVE_MARKER comment: its externs stay local and
it does not include the shared header.  IDO orders a unit's own storage in a
way that can shift when the unit sees thousands more declarations.  Such a
unit fails the byte gates after a hoist and is then marked with the reason.
================
*/
#define LEAVE_MARKER "hoist-externs: leave"

static char **leftUnits;
static int    numLeftUnits;
static int    maxLeftUnits;
static char **checkedUnits;
static int    numCheckedUnits;
static int    maxCheckedUnits;

static int LeftAlone( const char *path ) {
    char *text;

    if ( HasName( checkedUnits, numCheckedUnits, path ) ) {
        return HasName( leftUnits, numLeftUnits, path );
    }
    AddName( &checkedUnits, &numCheckedUnits, &maxCheckedUnits, path );
    text = ReadFile( path );
    if ( text && strstr( text, LEAVE_MARKER ) ) {
        AddName( &leftUnits, &numLeftUnits, &maxLeftUnits, path );
        free( text );
        return 1;
    }
    free( text );
    return 0;
}

/*
================
Decide

Builds the global table and marks which globals move.
================
*/
static void Decide( void ) {
    int i;
    int j;

    for ( i = 0; i < numExternRows; i++ ) {
        extern_row_t *row = &externRows[i];
        global_t     *global;

        if ( !row->name[0] ) {
            continue;
        }
        global = FindGlobal( row->name );
        if ( !global ) {
            globals = Grow( globals, numGlobals, &maxGlobals, sizeof( *globals ) );
            global = &globals[numGlobals++];
            memset( global, 0, sizeof( *global ) );
            global->name = row->name;
        }
        if ( IsTargetHeader( row->path ) ) {
            // a hand-written declaration (outside the generated section) wins and is never regenerated
            if ( row->firstLine > headerBegin && row->lastLine < headerEnd ) {
                global->inHeader = 1;
                if ( !global->manual ) {
                    global->declaration = row->declaration;
                    global->comment = row->comment;
                }
            } else {
                global->manual = 1;
                global->declaration = row->declaration;
                global->comment = row->comment;
            }
        }
    }

    for ( i = 0; i < numGlobals; i++ ) {
        global_t *global = &globals[i];

        for ( j = 0; j < numExternRows && !global->reason; j++ ) {
            extern_row_t *row = &externRows[j];

            if ( strcmp( row->name, global->name ) || IsTargetHeader( row->path ) ) {
                continue;
            }
            if ( IsHeader( row->path ) ) {
                global->reason = "declared in another header";
            } else if ( row->conditional ) {
                global->reason = "declared inside #if";
            } else if ( !global->declaration ) {
                global->declaration = row->declaration;
                global->comment = row->comment;
            } else if ( strcmp( global->declaration, row->declaration ) ) {
                // declarations that differ only in the outer array bound agree; the header takes the bound
                char *current = WithoutBounds( global->declaration );
                char *other = WithoutBounds( row->declaration );
                int   currentBounded = strcmp( current, global->declaration ) != 0;
                int   otherBounded = strcmp( other, row->declaration ) != 0;

                if ( strcmp( current, other ) || ( currentBounded && otherBounded ) ) {
                    global->reason = "declared with different types";
                } else if ( otherBounded ) {
                    global->declaration = row->declaration;
                }
                free( current );
                free( other );
            }
            if ( global->comment && !global->comment[0] && row->comment[0] ) {
                global->comment = row->comment;
            }
        }
        if ( !global->reason && HasName( macroNames, numMacroNames, global->name ) ) {
            global->reason = "aliased by a macro";
        }
        if ( !global->reason && HasName( functionNames, numFunctionNames, global->name ) ) {
            global->reason = "also declared as a function";
        }
        // a hand-written declaration brings its own #includes
        if ( !global->reason && !global->manual && !CheckTypes( global->declaration, global->name, &global->usesVec ) ) {
            global->reason = "names a type the header cannot see";
        }
        for ( j = 0; j < numDefinitionRows && !global->reason; j++ ) {
            definition_row_t *def = &definitionRows[j];
            char             *defText;
            char             *declText;

            if ( strcmp( def->name, global->name ) ) {
                continue;
            }
            if ( def->isStatic ) {
                global->reason = "a unit defines it static";
                continue;
            }
            defText = WithoutBounds( def->declaration );
            declText = WithoutBounds( global->declaration );
            if ( strcmp( defText, declText ) ) {
                global->reason = "its definition has a different type";
            } else {
                global->owner = def->path;
            }
            free( defText );
            free( declText );
        }
    }

    for ( i = 0; i < numExternRows; i++ ) {
        global_t *global = externRows[i].name[0] ? FindGlobal( externRows[i].name ) : NULL;

        externRows[i].moves = global && !global->reason && !externRows[i].block && !IsHeader( externRows[i].path )
            && !LeftAlone( externRows[i].path );
    }
}

/*
===============================================================================

EDITING

===============================================================================
*/

typedef struct line_s {
    char *text;                 /* without the line ending */
    int   removed;
} line_t;

/*
================
Pretty

Formats normalized declaration tokens as source: `const u8 * D_X [ ]`
becomes `const u8 *D_X[]`.
================
*/
static char *Pretty( const char *declaration ) {
    char       *result = malloc( strlen( declaration ) + 1 );
    char       *copy = CopyString( declaration );
    char       *out = result;
    const char *previous = NULL;
    char       *token;

    if ( !result ) {
        Error( "out of memory" );
    }
    for ( token = strtok( copy, " " ); token; token = strtok( NULL, " " ) ) {
        if ( previous && ( ( IsWord( previous ) && ( IsWord( token ) || !strcmp( token, "*" ) || !strcmp( token, "(" ) ) )
            || !strcmp( previous, "," ) ) ) {
            *out++ = ' ';
        }
        strcpy( out, token );
        out += strlen( token );
        previous = token;
    }
    *out = '\0';
    free( copy );
    return result;
}

/*
================
SplitLines

Splits text into lines; sets *crlf when the file uses CRLF endings.
================
*/
static line_t *SplitLines( char *text, int *count, int *crlf ) {
    line_t *lines = NULL;
    int     max = 0;
    char   *p = text;

    *count = 0;
    *crlf = strstr( text, "\r\n" ) != NULL;
    while ( *p ) {
        char *end = strchr( p, '\n' );
        char *next;

        if ( end ) {
            next = end + 1;
            if ( end > p && end[-1] == '\r' ) {
                end--;
            }
            *end = '\0';
        } else {
            next = p + strlen( p );
        }
        lines = Grow( lines, *count, &max, sizeof( *lines ) );
        lines[*count].text = p;
        lines[*count].removed = 0;
        ( *count )++;
        p = next;
    }
    return lines;
}

/*
================
IsBlank
================
*/
static int IsBlank( const char *text ) {
    for ( ; *text; text++ ) {
        if ( !isspace( (unsigned char)*text ) ) {
            return 0;
        }
    }
    return 1;
}

/*
================
EditUnit

Removes the moved declarations from one unit and adds the include.
Returns the number of declarations removed.
================
*/
static int EditUnit( const char *path, int apply ) {
    char       *text;
    line_t     *lines;
    char      **extra;              /* replacement lines, indexed by line */
    int         count;
    int         crlf;
    int         removed = 0;
    int         lastInclude = -1;
    int         hasInclude = 0;
    int         i;
    int         j;
    const char *newline;
    size_t      size;
    char       *out;
    char       *p;

    text = ReadFile( path );
    if ( !text ) {
        Error( "cannot open %s", path );
    }
    lines = SplitLines( text, &count, &crlf );
    newline = crlf ? "\r\n" : "\n";
    extra = calloc( (size_t)count + 1, sizeof( *extra ) );
    if ( !extra ) {
        Error( "out of memory" );
    }

    // each declaration statement (a line range) is removed when all its globals move
    for ( i = 0; i < numExternRows; i++ ) {
        extern_row_t *row = &externRows[i];
        int           anyMoves = 0;
        int           allMove = 1;
        int           clean = 1;
        size_t        keepSize = 1;
        char         *keep;
        const char   *indent;
        int           indentLength;

        if ( strcmp( row->path, path ) || ( i > 0 && !strcmp( externRows[i - 1].path, path )
            && externRows[i - 1].firstLine == row->firstLine ) ) {
            continue;               // not this unit, or not the first row of its statement
        }
        for ( j = i; j < numExternRows && !strcmp( externRows[j].path, path )
            && externRows[j].firstLine == row->firstLine; j++ ) {
            anyMoves |= externRows[j].moves;
            allMove &= externRows[j].moves;
            clean &= externRows[j].clean;
            keepSize += strlen( externRows[j].declaration ) + strlen( externRows[j].comment ) + 64;
        }
        if ( !anyMoves || !clean || row->firstLine < 1 || row->lastLine > count ) {
            continue;
        }
        for ( j = row->firstLine; j <= row->lastLine; j++ ) {
            lines[j - 1].removed = 1;
        }
        if ( allMove ) {
            continue;
        }

        // keep the globals that stay, one declaration per line, with the line's indent
        indent = lines[row->firstLine - 1].text;
        indentLength = (int)strspn( indent, " \t" );
        keep = malloc( keepSize + (size_t)indentLength * 16 );
        if ( !keep ) {
            Error( "out of memory" );
        }
        keep[0] = '\0';
        for ( j = i; j < numExternRows && !strcmp( externRows[j].path, path )
            && externRows[j].firstLine == row->firstLine; j++ ) {
            char *declaration;

            if ( externRows[j].moves ) {
                continue;
            }
            declaration = Pretty( externRows[j].declaration );
            if ( keep[0] ) {
                strcat( keep, newline );
            }
            strncat( keep, indent, (size_t)indentLength );
            strcat( keep, "extern " );
            strcat( keep, declaration );
            strcat( keep, ";" );
            if ( externRows[j].comment[0] ) {
                strcat( keep, " " );
                strcat( keep, externRows[j].comment );
            }
            free( declaration );
        }
        extra[row->firstLine - 1] = keep;
    }
    for ( i = 0; i < numExternRows; i++ ) {
        if ( !strcmp( externRows[i].path, path ) && externRows[i].moves && lines[externRows[i].firstLine - 1].removed ) {
            removed++;
        }
    }
    if ( !removed ) {
        free( extra );
        free( lines );
        free( text );
        return 0;
    }

    // drop blank lines that a removal left doubled, or left at the top of a block
    for ( i = 0; i < count; i++ ) {
        int before;
        int after;

        if ( !lines[i].removed || extra[i] || ( i + 1 < count && lines[i + 1].removed ) ) {
            continue;
        }
        // i ends a removed run: find the kept neighbours
        for ( before = i; before >= 0 && lines[before].removed && !extra[before]; before-- ) {
        }
        after = i + 1;
        if ( after < count && IsBlank( lines[after].text ) && !extra[after]
            && ( before < 0 || IsBlank( lines[before].text ) || lines[before].text[strlen( lines[before].text ) - 1] == '{' ) ) {
            lines[after].removed = 1;
        }
    }

    // the include goes after the last #include of the leading include block
    for ( i = 0; i < count; i++ ) {
        const char *line = lines[i].text;

        if ( !strncmp( line, "#include", 8 ) ) {
            lastInclude = i;
            if ( strstr( line, "\"globals.h\"" ) ) {
                hasInclude = 1;
            }
            continue;
        }
        if ( !IsBlank( line ) && line[0] != '#' ) {
            break;
        }
    }
    if ( lastInclude < 0 ) {
        Error( "%s has no #include block to extend", path );
    }

    size = strlen( path ) + 64;
    for ( i = 0; i < count; i++ ) {
        size += strlen( lines[i].text ) + 2 + ( extra[i] ? strlen( extra[i] ) + 2 : 0 );
    }
    out = malloc( size );
    if ( !out ) {
        Error( "out of memory" );
    }
    p = out;
    for ( i = 0; i < count; i++ ) {
        if ( extra[i] ) {
            p += sprintf( p, "%s%s", extra[i], newline );
        }
        if ( !lines[i].removed ) {
            p += sprintf( p, "%s%s", lines[i].text, newline );
        }
        if ( i == lastInclude && !hasInclude ) {
            p += sprintf( p, "#include \"globals.h\"%s", newline );
        }
    }
    *p = '\0';
    if ( apply ) {
        StageWrite( path, out );
    }
    for ( i = 0; i < count; i++ ) {
        free( extra[i] );
    }
    free( out );
    free( extra );
    free( lines );
    free( text );
    return removed;
}

/*
================
WriteHeader

Regenerates the generated section of the target header; everything outside
it is kept as written.  A new header gets the standard frame.  Returns the
number of globals the header declares.
================
*/
static int WriteHeader( int apply ) {
    buffer_t    section = { NULL, 0, 0 };
    buffer_t    header = { NULL, 0, 0 };
    global_t  **moved;
    int         numMoved = 0;
    int         numManual = 0;
    int         usesVec = 0;
    const char *group = "";
    int         i;

    qsort( globals, (size_t)numGlobals, sizeof( *globals ), CompareGlobals );
    moved = malloc( ( (size_t)numGlobals + 1 ) * sizeof( *moved ) );
    if ( !moved ) {
        Error( "out of memory" );
    }
    for ( i = 0; i < numGlobals; i++ ) {
        int vec = 0;

        if ( globals[i].manual ) {
            numManual++;
            continue;
        }
        // a global the header already declares stays there even when a unit now disagrees
        if ( globals[i].reason && !globals[i].inHeader ) {
            continue;
        }
        if ( !CheckTypes( globals[i].declaration, globals[i].name, &vec ) ) {
            Error( "%s declares %s in its generated section with a type the header cannot see; "
                "move the declaration out of the generated section, next to the #include it needs",
                headerPath, globals[i].name );
        }
        moved[numMoved++] = &globals[i];
        usesVec |= vec;
    }
    if ( !apply || ( !headerText && !numMoved ) ) {
        free( moved );
        return numMoved + numManual;
    }

    Append( &section, "%s\n", BEGIN_GENERATED );
    if ( usesVec ) {
        Append( &section, "#include \"game_vec.h\"\n" );
    }
    for ( i = 0; i < numMoved; i++ ) {
        const char *owner = moved[i]->owner ? moved[i]->owner : "";
        char       *declaration = Pretty( moved[i]->declaration );

        if ( i == 0 || strcmp( owner, group ) ) {
            group = owner;
            Append( &section, "\n/* %s */\n", owner[0] ? owner : "data not yet owned by a C unit" );
        }
        Append( &section, "extern %s;", declaration );
        if ( moved[i]->comment && moved[i]->comment[0] ) {
            Append( &section, " %s", moved[i]->comment );
        }
        Append( &section, "\n" );
        free( declaration );
    }
    Append( &section, "%s\n", END_GENERATED );

    if ( headerText ) {
        const char *begin = LineStart( headerText, headerBegin );
        const char *end = LineStart( headerText, headerEnd + 1 );

        Append( &header, "%.*s%s%s", (int)( begin - headerText ), headerText, section.text, end );
    } else {
        Append( &header,
            "#ifndef CONKER_GLOBALS_H\n"
            "#define CONKER_GLOBALS_H\n"
            "\n"
            "#include \"types.h\"\n"
            "\n"
            "/*\n"
            " * Globals that matched C uses, each declared once (docs/code-rules.md, R2).\n"
            " * ./conker hoist-externs maintains the generated section below: globals a C\n"
            " * unit defines are grouped under that unit, the rest under data that no C\n"
            " * unit owns yet, sorted by name within each group. Hand-written declarations\n"
            " * and the #includes they need go outside the generated section; the tool\n"
            " * keeps them and never generates a global declared there.\n"
            " */\n"
            "\n"
            "%s"
            "\n"
            "#endif\n", section.text );
    }
    StageWrite( headerPath, header.text );
    free( section.text );
    free( header.text );
    free( moved );
    return numMoved + numManual;
}

/*
===============================================================================

UNIFY (--unify)

A global declared with different types in different units cannot move.  The
unify mode proposes one declaration for it: the variant most units use
(arrays that differ only in the outer bound count as one variant), provided
the header can name its types.  It rewrites the other units' declarations to
that variant.  A retyped unit must then compile to identical object code,
which the caller checks unit by unit; only then can the global move.

===============================================================================
*/

/*
================
DeclarationRank

How much a declaration tells the reader: 3 for a named type (a struct,
typedef or function pointer), 2 for a sized scalar or a pointer to one, 1 for
byte and void placeholders (`u8`, `s8`, `u8 *`, `void *`).
================
*/
static int DeclarationRank( const char *declaration, const char *name ) {
    static const char *const qualifiers[] = { "const", "volatile", "unsigned", "signed", "struct", "union", NULL };
    static const char *const bytes[] = { "u8", "s8", "char", "void", NULL };
    char *copy = CopyString( declaration );
    char *token;
    int   rank = 2;
    int   q;

    if ( strchr( declaration, '(' ) ) {
        free( copy );
        return 3;
    }
    for ( token = strtok( copy, " " ); token; token = strtok( NULL, " " ) ) {
        int qualifier = 0;
        int i;

        if ( !IsWord( token ) || isdigit( (unsigned char)token[0] ) || !strcmp( token, name ) ) {
            continue;
        }
        for ( q = 0; qualifiers[q]; q++ ) {
            qualifier |= !strcmp( qualifiers[q], token );
        }
        if ( qualifier ) {
            continue;
        }
        rank = 3;
        for ( i = 0; baseTypes[i]; i++ ) {
            if ( !strcmp( baseTypes[i], token ) ) {
                rank = 2;
            }
        }
        for ( i = 0; bytes[i]; i++ ) {
            if ( !strcmp( bytes[i], token ) ) {
                rank = 1;
            }
        }
        break;                      // the first type word decides
    }
    free( copy );
    return rank;
}

/*
================
IsPointer / IsArray
================
*/
static int IsPointer( const char *declaration ) {
    return strchr( declaration, '*' ) != NULL;
}

static int IsArray( const char *declaration ) {
    return strchr( declaration, '[' ) != NULL;
}

/*
================
ParkedCandidateUses

True when a parked candidate (an `#if 0` CONKER_DEFERRED_CANDIDATE block) in
the unit names the global.  No build compiles a parked body, so comparing
objects cannot show what a new type would do to it.
================
*/
static int ParkedCandidateUses( const char *path, const char *name ) {
    static const char marker[] = "#if 0 /* CONKER_DEFERRED_CANDIDATE";
    char       *text = ReadFile( path );
    const char *block;
    size_t      length = strlen( name );
    int         used = 0;

    for ( block = text ? strstr( text, marker ) : NULL; block && !used; block = strstr( block + 1, marker ) ) {
        const char *end = strstr( block, "#endif /* CONKER_DEFERRED_CANDIDATE" );
        const char *p;

        for ( p = strstr( block, name ); p && ( !end || p < end ); p = strstr( p + 1, name ) ) {
            if ( !isalnum( (unsigned char)p[-1] ) && p[-1] != '_'
                && !isalnum( (unsigned char)p[length] ) && p[length] != '_' ) {
                used = 1;
                break;
            }
        }
    }
    free( text );
    return used;
}

/*
================
ChooseTarget

Returns the declaration every unit should use for a global, or NULL with
*why set when no safe single choice exists.  Candidates are the variants the
header can name that rank at least as high as every variant and keep every
variant's shape: when any variant is a pointer, a candidate is one too; when
any is an array other than an unbounded byte placeholder (`u8 D_X[]`), a
candidate is an array or a named type.  So no unit's declaration loses
information.  A variant is no candidate either when a unit declaring another
one has a parked candidate that uses the global.  Candidates are ordered by how many units use them; `choice`
picks one, so a caller can try the next when the first changes object code.
================
*/
static const char *ChooseTarget( const global_t *global, int choice, const char **why ) {
    char       *keys[64];
    const char *bounded[64];
    int         units[64];
    int         order[64];
    int         numKeys = 0;
    int         numCandidates = 0;
    int         highest = 0;
    int         needPointer = 0;
    int         needAggregate = 0;
    int         parkedKey = -1;     /* the variant parked candidates need, or -1 */
    int         parkedConflict = 0; /* parked candidates need different variants */
    int         best = -1;
    int         i;
    int         k;
    int         usesVec;

    for ( i = 0; i < numExternRows; i++ ) {
        const extern_row_t *row = &externRows[i];
        char               *key;
        int                 newUnit = 1;

        if ( strcmp( row->name, global->name ) ) {
            continue;
        }
        if ( IsHeader( row->path ) || row->conditional || !row->clean ) {
            *why = "a declaration sits in a header, inside #if or on a shared line";
            goto fail;
        }
        key = WithoutBounds( row->declaration );
        for ( k = 0; k < numKeys && strcmp( keys[k], key ); k++ ) {
        }
        if ( k == numKeys ) {
            if ( numKeys == 64 ) {
                free( key );
                *why = "too many variants";
                goto fail;
            }
            keys[numKeys] = key;
            bounded[numKeys] = NULL;
            units[numKeys] = 0;
            numKeys++;
        } else {
            free( key );
        }
        if ( strcmp( keys[k], row->declaration ) ) {
            if ( bounded[k] && strcmp( bounded[k], row->declaration ) ) {
                *why = "two different array bounds";
                goto fail;
            }
            bounded[k] = row->declaration;
        }
        // count each unit once per variant
        {
            int j;

            for ( j = 0; j < i; j++ ) {
                if ( !strcmp( externRows[j].name, global->name ) && !strcmp( externRows[j].path, row->path ) ) {
                    char *otherKey = WithoutBounds( externRows[j].declaration );

                    if ( !strcmp( otherKey, keys[k] ) ) {
                        newUnit = 0;
                    }
                    free( otherKey );
                }
            }
        }
        units[k] += newUnit;
        if ( newUnit && parkedKey != k && ParkedCandidateUses( row->path, global->name ) ) {
            parkedConflict |= parkedKey >= 0;
            parkedKey = k;
        }
    }
    if ( parkedConflict ) {
        *why = "parked candidates use different types";
        goto fail;
    }
    // no declaration may lose information: candidates rank at least as high as every variant
    for ( k = 0; k < numKeys; k++ ) {
        int rank = DeclarationRank( keys[k], global->name );

        if ( rank > highest ) {
            highest = rank;
        }
        needPointer |= IsPointer( keys[k] );
        // an unbounded byte array is a placeholder for data of unknown type; any other array is a real shape
        needAggregate |= IsArray( keys[k] ) && !IsPointer( keys[k] ) && ( bounded[k] || rank > 1 );
    }
    for ( k = 0; k < numKeys; k++ ) {
        if ( DeclarationRank( keys[k], global->name ) < highest
            || ( parkedKey >= 0 && k != parkedKey )
            || ( needPointer && !IsPointer( keys[k] ) )
            || ( needAggregate && !IsArray( keys[k] ) && DeclarationRank( keys[k], global->name ) < 3 )
            || !CheckTypes( bounded[k] ? bounded[k] : keys[k], global->name, &usesVec ) ) {
            continue;
        }
        order[numCandidates++] = k;
    }
    // most units first, then the order of first appearance
    for ( i = 1; i < numCandidates; i++ ) {
        for ( k = i; k > 0 && units[order[k]] > units[order[k - 1]]; k-- ) {
            int swap = order[k];

            order[k] = order[k - 1];
            order[k - 1] = swap;
        }
    }
    if ( choice < 0 || choice >= numCandidates ) {
        *why = numCandidates ? "no candidate left" : "no candidate keeps every declaration's information";
        goto fail;
    }
    best = order[choice];
    {
        // the bounded form when the variant has one; copied, since the keys are freed
        char *target = CopyString( bounded[best] ? bounded[best] : keys[best] );

        for ( k = 0; k < numKeys; k++ ) {
            free( keys[k] );
        }
        return target;
    }

fail:
    for ( k = 0; k < numKeys; k++ ) {
        free( keys[k] );
    }
    return NULL;
}

/*
================
EditRetype

Rewrites the retyped declarations of one unit, one declaration per line for
statements that declare several globals.  Returns the number retyped.
================
*/
static int EditRetype( const char *path, int apply ) {
    char       *text;
    line_t     *lines;
    char      **extra;
    int         count;
    int         crlf;
    int         retyped = 0;
    int         i;
    int         j;
    const char *newline;
    size_t      size;
    char       *out;
    char       *p;

    text = ReadFile( path );
    if ( !text ) {
        Error( "cannot open %s", path );
    }
    lines = SplitLines( text, &count, &crlf );
    newline = crlf ? "\r\n" : "\n";
    extra = calloc( (size_t)count + 1, sizeof( *extra ) );
    if ( !extra ) {
        Error( "out of memory" );
    }
    for ( i = 0; i < numExternRows; i++ ) {
        extern_row_t *row = &externRows[i];
        int           any = 0;
        size_t        keepSize = 1;
        char         *keep;
        const char   *indent;
        int           indentLength;

        if ( strcmp( row->path, path ) || ( i > 0 && !strcmp( externRows[i - 1].path, path )
            && externRows[i - 1].firstLine == row->firstLine ) ) {
            continue;
        }
        for ( j = i; j < numExternRows && !strcmp( externRows[j].path, path )
            && externRows[j].firstLine == row->firstLine; j++ ) {
            any |= externRows[j].retype != NULL;
            keepSize += strlen( externRows[j].retype ? externRows[j].retype : externRows[j].declaration )
                + strlen( externRows[j].comment ) + 64;
        }
        if ( !any || row->firstLine < 1 || row->lastLine > count ) {
            continue;
        }
        indent = lines[row->firstLine - 1].text;
        indentLength = (int)strspn( indent, " \t" );
        keep = malloc( keepSize + (size_t)indentLength * 16 );
        if ( !keep ) {
            Error( "out of memory" );
        }
        keep[0] = '\0';
        for ( j = i; j < numExternRows && !strcmp( externRows[j].path, path )
            && externRows[j].firstLine == row->firstLine; j++ ) {
            char *declaration = Pretty( externRows[j].retype ? externRows[j].retype : externRows[j].declaration );

            retyped += externRows[j].retype != NULL;
            if ( keep[0] ) {
                strcat( keep, newline );
            }
            strncat( keep, indent, (size_t)indentLength );
            strcat( keep, "extern " );
            strcat( keep, declaration );
            strcat( keep, ";" );
            if ( externRows[j].comment[0] && j == i ) {
                strcat( keep, " " );
                strcat( keep, externRows[j].comment );
            }
            free( declaration );
        }
        for ( j = row->firstLine; j <= row->lastLine; j++ ) {
            lines[j - 1].removed = 1;
        }
        extra[row->firstLine - 1] = keep;
    }
    size = 64;
    for ( i = 0; i < count; i++ ) {
        size += strlen( lines[i].text ) + 2 + ( extra[i] ? strlen( extra[i] ) + 2 : 0 );
    }
    out = malloc( size );
    if ( !out ) {
        Error( "out of memory" );
    }
    p = out;
    for ( i = 0; i < count; i++ ) {
        if ( extra[i] ) {
            p += sprintf( p, "%s%s", extra[i], newline );
        }
        if ( !lines[i].removed ) {
            p += sprintf( p, "%s%s", lines[i].text, newline );
        }
    }
    *p = '\0';
    if ( apply && retyped ) {
        StageWrite( path, out );
    }
    for ( i = 0; i < count; i++ ) {
        free( extra[i] );
    }
    free( out );
    free( extra );
    free( lines );
    free( text );
    return retyped;
}

/*
================
Unify

Plans (and with apply, writes) the retyped declarations.  With `limited`,
only the globals in `only` are considered.  Prints one row per retyped
declaration: U  path  name  from  to.
================
*/
static int *onlyChoices;            /* per-name choice from the --only list, or -1 */

static void Unify( char *const *only, int numOnly, int limited, int choice, int apply ) {
    const char **paths = NULL;
    int          numPaths = 0;
    int          maxPaths = 0;
    int          candidates = 0;
    int          planned = 0;
    int          i;
    int          j;

    for ( i = 0; i < numGlobals; i++ ) {
        global_t   *global = &globals[i];
        const char *why = NULL;
        const char *target;
        char       *targetKey;

        if ( !global->reason || strcmp( global->reason, "declared with different types" ) ) {
            continue;
        }
        int         globalChoice = choice;

        if ( limited ) {
            int k;

            for ( k = 0; k < numOnly && strcmp( only[k], global->name ); k++ ) {
            }
            if ( k == numOnly ) {
                continue;
            }
            if ( onlyChoices[k] >= 0 ) {
                globalChoice = onlyChoices[k];     // a per-global choice from the list
            }
        }
        candidates++;
        if ( HasName( macroNames, numMacroNames, global->name ) || HasName( macroUses, numMacroUses, global->name )
            || HasName( functionNames, numFunctionNames, global->name ) ) {
            why = "aliased by a macro or declared as a function";
            target = NULL;
        } else {
            target = ChooseTarget( global, globalChoice, &why );
        }
        if ( !target ) {
            printf( "S\t%s\t%s\n", global->name, why );
            continue;
        }
        planned++;
        targetKey = WithoutBounds( target );
        for ( j = 0; j < numExternRows; j++ ) {
            extern_row_t *row = &externRows[j];
            char         *key;

            if ( strcmp( row->name, global->name ) ) {
                continue;
            }
            key = WithoutBounds( row->declaration );
            if ( strcmp( key, targetKey ) ) {
                int k;
                int seen = 0;

                row->retype = (char *)target;
                printf( "U\t%s\t%s\t%s\t%s\n", row->path, row->name, row->declaration, target );
                for ( k = 0; k < numPaths; k++ ) {
                    seen |= !strcmp( paths[k], row->path );
                }
                if ( !seen ) {
                    paths = Grow( paths, numPaths, &maxPaths, sizeof( *paths ) );
                    paths[numPaths++] = row->path;
                }
            }
            free( key );
        }
        free( targetKey );
    }
    for ( i = 0; i < numPaths; i++ ) {
        EditRetype( paths[i], apply );
    }
    fprintf( stderr, "%s: %d of %d conflicting globals get one declaration; %d units retyped\n",
        apply ? "unified" : "unify plan", planned, candidates, numPaths );
    free( paths );
}

/*
================
LoadNames

Reads one name per line.
================
*/
static void LoadNames( const char *path, char ***names, int *count, int *max ) {
    char *text = ReadFile( path );
    char *line;

    if ( !text ) {
        Error( "cannot open %s", path );
    }
    for ( line = strtok( text, "\r\n" ); line; line = strtok( NULL, "\r\n" ) ) {
        char *tab = strchr( line, '\t' );

        if ( !line[0] ) {
            continue;
        }
        if ( tab ) {
            *tab = '\0';
        }
        AddName( names, count, max, line );
        onlyChoices = realloc( onlyChoices, (size_t)*max * sizeof( *onlyChoices ) );
        if ( !onlyChoices ) {
            Error( "out of memory" );
        }
        onlyChoices[*count - 1] = tab ? atoi( tab + 1 ) : -1;
    }
    free( text );
}

/*
================
main
================
*/
int main( int argc, char **argv ) {
    const char **paths = NULL;
    const char  *listing = NULL;
    int          numPaths = 0;
    int          maxPaths = 0;
    int          apply = 0;
    int          sites = 0;
    int          units = 0;
    int          moved;
    int          unify = 0;
    int          choice = 0;
    char       **only = NULL;
    int          numOnly = 0;
    int          maxOnly = 0;
    const char  *onlyPath = NULL;
    int          i;

    for ( i = 1; i < argc; i++ ) {
        if ( !strcmp( argv[i], "--apply" ) ) {
            apply = 1;
        } else if ( !strcmp( argv[i], "--unify" ) ) {
            unify = 1;
        } else if ( !strcmp( argv[i], "--choice" ) && i + 1 < argc ) {
            choice = atoi( argv[++i] );
        } else if ( !strcmp( argv[i], "--only" ) && i + 1 < argc ) {
            onlyPath = argv[++i];
        } else if ( !strcmp( argv[i], "--header" ) && i + 1 < argc ) {
            headerPath = argv[++i];
        } else if ( argv[i][0] == '-' ) {
            Error( "usage: hoist_externs [--apply] [--unify [--only names.txt] [--choice N]] [--header include/globals.h] listing.tsv" );
        } else {
            listing = argv[i];
        }
    }
    if ( !listing ) {
        Error( "usage: hoist_externs [--apply] [--unify [--only names.txt] [--choice N]] [--header include/globals.h] listing.tsv" );
    }
    LoadListing( listing );
    LoadHeader();
    Decide();
    if ( unify ) {
        if ( onlyPath ) {
            LoadNames( onlyPath, &only, &numOnly, &maxOnly );
        }
        Unify( only, numOnly, onlyPath != NULL, choice, apply );
        FlushWrites();
        return 0;
    }

    // units with at least one moved declaration, in listing order
    for ( i = 0; i < numExternRows; i++ ) {
        int j;
        int seen = 0;

        if ( !externRows[i].moves ) {
            continue;
        }
        for ( j = 0; j < numPaths; j++ ) {
            if ( !strcmp( paths[j], externRows[i].path ) ) {
                seen = 1;
            }
        }
        if ( !seen ) {
            paths = Grow( paths, numPaths, &maxPaths, sizeof( *paths ) );
            paths[numPaths++] = externRows[i].path;
        }
    }
    for ( i = 0; i < numPaths; i++ ) {
        int removed = EditUnit( paths[i], apply );

        sites += removed;
        units += removed > 0;
    }
    moved = WriteHeader( apply );
    FlushWrites();

    printf( "%s: %d globals declared in %s; %d declarations removed from %d units\n",
        apply ? "applied" : "dry run", moved, headerPath, sites, units );
    printf( "  left alone: %d units marked `" LEAVE_MARKER "`\n", numLeftUnits );
    {
        static const char *const reasons[] = {
            "declared with different types", "names a type the header cannot see", "a unit defines it static",
            "its definition has a different type", "declared in another header", "declared inside #if",
            "aliased by a macro", "also declared as a function", NULL
        };
        int r;

        for ( r = 0; reasons[r]; r++ ) {
            int count = 0;

            for ( i = 0; i < numGlobals; i++ ) {
                if ( globals[i].reason && !strcmp( globals[i].reason, reasons[r] ) ) {
                    count++;
                }
            }
            printf( "  stays: %-40s %5d globals\n", reasons[r], count );
        }
    }
    return 0;
}
