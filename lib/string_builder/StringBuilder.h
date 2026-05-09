#ifndef INCLUDE_STRING_BUILDER_STRINGBUILDER_H_
#define INCLUDE_STRING_BUILDER_STRINGBUILDER_H_

// forward declaration of StringBuilder
#include <stddef.h>
typedef struct StringBuilder StringBuilder;



//////////////////////////////////////////////////////////////////////////
/// \brief A StringBuilder is a mutable string that can be built incrementally.
//////////////////////////////////////////////////////////////////////////
StringBuilder* StringBuilderInit();


//////////////////////////////////////////////////////////////////////////
/// \brief Append a string to the string builder.
///
/// \param sb The string builder to append to.
/// \param str The string to append.
//////////////////////////////////////////////////////////////////////////
void StringBuilderAppendStr(StringBuilder* sb, const char* str, size_t str_len);

//////////////////////////////////////////////////////////////////////////
/// \brief Append another string builder to this string builder.
/// 
/// \param sb The string builder to append to.
/// \param other The string builder to append.
//////////////////////////////////////////////////////////////////////////
void StringBuilderAppend(StringBuilder* sb, const StringBuilder* other);


//////////////////////////////////////////////////////////////////////////
/// \brief Create a string builder from a null terminated string.
///
/// \param str The string to create the string builder from.
///
/// \return A new string builder containing the string.
//////////////////////////////////////////////////////////////////////////
StringBuilder* StringBuilderFromString(const char* str, size_t str_len);



//////////////////////////////////////////////////////////////////////////
/// \brief Free the memory used by the string builder.
///
/// \param sb The string builder to free.
//////////////////////////////////////////////////////////////////////////
void StringBuilderFree(StringBuilder* sb);


//////////////////////////////////////////////////////////////////////////
/// \brief Convert the string builder to a null terminated string.
///
/// \param sb The string builder to convert.
/// \param output A pointer to a char* that will be set to the null terminated string. The caller is responsible for freeing the memory used by the output string.
//////////////////////////////////////////////////////////////////////////
char* StringBuilderToString(StringBuilder* sb);

#endif  // INCLUDE_STRING_BUILDER_STRINGBUILDER_H_
