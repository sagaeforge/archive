cmake_minimum_required(VERSION 3.0.0)
project(CppPockerServer VERSION 0.1.0)

include(CTest)
enable_testing()

set (
  String_SRCS
  
  String/Console/Console_ErrPrint.c
  String/Console/Console_ErrPrintf.c
  String/Console/Console_ErrPrintln.c
  String/Console/Console_Print.c
  String/Console/Console_Printf.c
  String/Console/Console_Println.c

  String/String/String_Append.c
  String/String/String_Constructor_wcs.c
  String/String/String_Left.c
  String/String/String_SubString.c
  String/String/String_getWcs.c
  String/String/String_setWcs.c
  String/String/String_Compare.c
  String/String/String_Destructor.c
  String/String/String_Middle.c
  String/String/String_Trim.c
  String/String/String_isLower.c
  String/String/String_toLower.c
  String/String/String_CompareOption.c
  String/String/String_Extract.c
  String/String/String_Pattern.c
  String/String/String_UTF8Decoder.c
  String/String/String_isUpper.c
  String/String/String_toUpper.c
  String/String/String_Format.c
  String/String/String_Reverse.c
  String/String/String_UTF8Encoder.c
  String/String/String_setChs.c
  String/String/String_Constructor_chs.c
  String/String/String_Join.c
  String/String/String_Right.c
  String/String/String_getChs.c
  String/String/String_setStr.c

  String/StringAry/StringAry_Clear.c
  String/StringAry/StringAry_Destructor.c
  String/StringAry/StringAry_Length.c
  String/StringAry/StringAry_Pop.c
  String/StringAry/StringAry_Remove.c
  String/StringAry/StringAry_get.c
  String/StringAry/StringAry_Contains.c
  String/StringAry/StringAry_Insert.c
  String/StringAry/StringAry_Peak.c
  String/StringAry/StringAry_Push.c
  String/StringAry/StringAry_Search.c
  String/StringAry/StringAry_set.c
)

add_executable(
  CppPockerServer
  
  main.c
  # server.c
  # testserver.c
  PockerServer.c

  ${String_SRCS}
)

target_include_directories(
  CppPockerServer
PUBLIC
  Includes/
)

target_link_libraries (
  CppPockerServer
PRIVATE
  pthread
)

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
