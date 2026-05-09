#include "StringBuilder.h"


#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



typedef struct StringBuilder {
    char* buffer;
    size_t length;
    size_t capacity;
} StringBuilder;

[[nodiscard]] StringBuilder* StringBuilderInit() {
    StringBuilder* sb = malloc(sizeof(StringBuilder));
    sb->capacity = 64; // initial capacity
    sb->length = 0;
    sb->buffer = malloc(sb->capacity);
    assert(sb->buffer != NULL && "unable to allocate string builder");
    sb->buffer[0] = '\0'; // null terminate the string

    return sb;
}
// helper function to append a string to the string builder
void StringBuilderAppendStr(StringBuilder* const sb, const char* const str, size_t str_len) {
    // print memory address of str
    printf("str: %p\n", str);

    // check if builder has enough capacity to hold extra string
    for (int i = 0; str[i] != '\0'; i++) {
        printf("%c", str[i]);
    }
    printf("\n");
    printf("str: %s, str_len: %zu, sb->length: %zu, sb->capacity: %zu\n", str, str_len, sb->length, sb->capacity);
    if (sb->length + str_len + 1 > sb->capacity) {
        // allocate 1.5 times of the current size + the new string length
        sb->capacity = (int)((float)sb->capacity * 1.5) + str_len + 1;
        sb->buffer = realloc(sb->buffer, sb->capacity);
        assert(sb->buffer != NULL && "unable to reallocate string builder");
    }
    printf("    str: %s, str_len: %zu, sb->length: %zu, sb->capacity: %zu\n", str, str_len, sb->length, sb->capacity);
    // append the new string to the buffer
    memcpy(sb->buffer + sb->length, str, str_len); // asan is complaining about this line
    sb->length += str_len;
}
void StringBuilderAppend(StringBuilder* sb, const StringBuilder* other) {
    // append another StringBuilder to this StringBuilder
    StringBuilderAppendStr(sb, other->buffer, other->length);
}

StringBuilder* StringBuilderFromString(const char* str, size_t str_len) {
    // create a new StringBuilder from a non null terminated string
    StringBuilder* sb = StringBuilderInit();
    StringBuilderAppendStr(sb, str, str_len);
    return sb;
}

void StringBuilderFree(StringBuilder* sb) {
    free(sb->buffer);
    free(sb);
}

// convert stringbuilder to a null terminated string
char* StringBuilderToString(StringBuilder* sb) {
    // return a copy of the buffer to the caller, who is responsible for freeing it
    char* result = malloc(sb->length + 1);
    assert(result != NULL && "unable to allocate string for StringBuilderToString");

    memcpy(result, sb->buffer, sb->length);
    result[sb->length] = '\0'; // null terminate the string
    return result;
}
