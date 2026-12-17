#ifndef __SERVER_STRING_H__
#define __SERVER_STRING_H__

#include <wchar.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef char *chs_t;
typedef wchar_t* wcs_t;
typedef void (*func_t) (void);

typedef struct {
  unsigned int m_Length;
  wcs_t m_Values;
} string_t;

typedef struct _stringAry_Node_ {
  string_t *m_Value;
  struct _stringAry_Node_ *Prev;
  struct _stringAry_Node_ *Next;
} string_Node;

typedef struct {
  unsigned int m_Length;
  string_Node *m_Nodes;
} stringAry_t;

#define _UNI_(str) L#str
#define _STR_(str) (_Generic((str),                   \
  chs_t       : String_Constructor_chs,               \
  const chs_t : String_Constructor_chs,               \
  wcs_t       : String_Constructor_wcs,               \
  const wcs_t : String_Constructor_wcs                \
)) (str)

// clang-format off
string_t*       String_Constructor_chs  (const chs_t Value);
string_t*       String_Constructor_wcs  (const wcs_t Value);
bool            String_Destructor       (string_t **Value);
chs_t           String_UTF8Decoder      (const wcs_t Value, int *Size);
wcs_t           String_UTF8Encoder      (const chs_t Value, int *Size);
chs_t           String_getChs           (const string_t* Self);
wcs_t           String_getWcs           (const string_t* Self);
bool            String_setChs           (      string_t* Self, const chs_t Data);
bool            String_setWcs           (      string_t* Self, const wcs_t Data);
bool            String_setStr           (      string_t* Self, const string_t* Data);
bool            String_Compare          (const string_t* Self, const string_t* Target);
int             String_CompareOption    (const string_t* Self, const string_t* Target, const int Flag);
string_t*       String_toUpper          (const string_t* Self);
string_t*       String_toLower          (const string_t* Self);
bool            String_isUpper          (const string_t* Self);
bool            String_isLower          (const string_t* Self);
string_t*       String_Extract          (const string_t* Self, const int Start, const uint32_t Length);
string_t*       String_Reverse          (const string_t* Self);
string_t*       String_Left             (const string_t* Self, const uint32_t Length);
string_t*       String_Right            (const string_t* Self, const uint32_t Length);
string_t*       String_Middle           (const string_t* Self, const int Start, const int Last);
string_t*       String_Trim             (const string_t* Self);
string_t*       String_Join             (const string_t* Self, const string_t* Target);
string_t*       String_Append           (      string_t* Self, const string_t* Target);
string_t*       String_SubString        (const string_t* Self, const string_t* KeyWord);
string_t*       String_Format           (const string_t* Format, ...);
bool            String_Pattern          (const string_t* Self, const string_t* KeyWord);

string_t*       Console_Print           (const string_t* Self);
string_t*       Console_Printf          (const string_t* Format, ...);
string_t*       Console_Println         (const string_t* Self);
string_t*       Console_ErrPrint        (const string_t* Self);
string_t*       Console_ErrPrintf       (const string_t* Format, ...);
string_t*       Console_ErrPrintln      (const string_t* Self);

stringAry_t*    StringAry_Constructor   (const int Count, ...);
bool            StringAry_Destructor    (      stringAry_t** Self);
bool            StringAry_Clear         (      stringAry_t*  Self);
stringAry_t*    StringAry_get           (const stringAry_t*  Self, const uint32_t Index);
bool            StringAry_set           (const stringAry_t*  Self, const uint32_t Index, const string_t* Value);
bool            StringAry_Insert        (      stringAry_t*  Self, const string_t* Value, const uint32_t Index);
bool            StringAry_Remove        (      stringAry_t*  Self, const uint32_t Index);
bool            StringAry_Push          (      stringAry_t*  Self, const string_t* Value);
stringAry_t*    StringAry_Pop           (      stringAry_t*  Self);
stringAry_t*    StringAry_Peak          (const stringAry_t*  Self);
int             StringAry_Search        (const stringAry_t*  Self, const string_t* Value);
bool            StringAry_Contains      (const stringAry_t*  Self, const string_t* Value);
uint32_t        StringAry_Length        (const stringAry_t*  Self);

// clang-format on

#endif