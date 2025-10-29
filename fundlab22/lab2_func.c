#include <stdio.h>
#include "lab2.h"

#if defined(__APPLE__) || defined(__MACH__) 
#define ERRORS_LIST_LENGTH 107

static const char* error_messages[] = {
    "Undefined error: 0",
    "Operation not permitted",
    "No such file or directory",
    "No such process",
    "Interrupted system call",
    "Input/output error",
    "Device not configured",
    "Argument list too long",
    "Exec format error",
    "Bad file descriptor",
    "No child processes",
    "Resource deadlock avoided",
    "Cannot allocate memory",
    "Permission denied",
    "Bad address",
    "Block device required",
    "Resource busy",
    "File exists",
    "Cross-device link",
    "Operation not supported by device",
    "Not a directory",
    "Is a directory",
    "Invalid argument",
    "Too many open files in system",
    "Too many open files",
    "Inappropriate ioctl for device",
    "Text file busy",
    "File too large",
    "No space left on device",
    "Illegal seek",
    "Read-only file system",
    "Too many links",
    "Broken pipe",
    "Numerical argument out of domain",
    "Result too large",
    "Resource temporarily unavailable",
    "Operation now in progress",
    "Operation already in progress",
    "Socket operation on non-socket",
    "Destination address required",
    "Message too long",
    "Protocol wrong type for socket",
    "Protocol not available",
    "Protocol not supported",
    "Socket type not supported",
    "Operation not supported",
    "Protocol family not supported",
    "Address family not supported by protocol family",
    "Address already in use",
    "Cannot assign requested address",
    "Network is down",
    "Network is unreachable",
    "Network dropped connection on reset",
    "Software caused connection abort",
    "Connection reset by peer",
    "No buffer space available",
    "Socket is already connected",
    "Socket is not connected",
    "Cannot send after socket shutdown",
    "Too many references: cannot splice",
    "Operation timed out",
    "Connection refused",
    "Too many levels of symbolic links",
    "File name too long",
    "Host is down",
    "No route to host",
    "Directory not empty",
    "Too many processes",
    "Too many users",
    "Disc quota exceeded",
    "Stale NFS file handle",
    "Too many levels of remote in path",
    "RPC struct is bad",
    "RPC version wrong",
    "RPC prog. not avail",
    "Program version wrong",
    "Bad procedure for program",
    "No locks available",
    "Function not implemented",
    "Inappropriate file type or format",
    "Authentication error",
    "Need authenticator",
    "Device power is off",
    "Device error",
    "Value too large to be stored in data type",
    "Bad executable (or shared library)",
    "Bad CPU type in executable",
    "Shared library version mismatch",
    "Malformed Mach-o file",
    "Operation canceled",
    "Identifier removed",
    "No message of desired type",
    "Illegal byte sequence",
    "Attribute not found",
    "Bad message",
    "EMULTIHOP (Reserved)",
    "No message available on STREAM",
    "ENOLINK (Reserved)",
    "No STREAM resources",
    "Not a STREAM",
    "Protocol error",
    "STREAM ioctl timeout",
    "Operation not supported on socket",
    "Policy not found",
    "State not recoverable",
    "Previous owner died",
    "Interface output queue is full"
};

#elif defined(__linux__) 
#define ERRORS_LIST_LENGTH 134

static const char* error_messages[] = {
    "Success",
    "Operation not permitted",
    "No such file or directory",
    "No such process",
    "Interrupted system call",
    "Input/output error",
    "No such device or address",
    "Argument list too long",
    "Exec format error",
    "Bad file descriptor",
    "No child processes",
    "Resource temporarily unavailable",
    "Cannot allocate memory",
    "Permission denied",
    "Bad address",
    "Block device required",
    "Device or resource busy",
    "File exists",
    "Invalid cross-device link",
    "No such device",
    "Not a directory",
    "Is a directory",
    "Invalid argument",
    "Too many open files in system",
    "Too many open files",
    "Inappropriate ioctl for device",
    "Text file busy",
    "File too large",
    "No space left on device",
    "Illegal seek",
    "Read-only file system",
    "Too many links",
    "Broken pipe",
    "Numerical argument out of domain",
    "Numerical result out of range",
    "Resource deadlock avoided",
    "File name too long",
    "No locks available",
    "Function not implemented",
    "Directory not empty",
    "Too many levels of symbolic links",
    "Unknown error 41",
    "No message of desired type",
    "Identifier removed",
    "Channel number out of range",
    "Level 2 not synchronized",
    "Level 3 halted",
    "Level 3 reset",
    "Link number out of range",
    "Protocol driver not attached",
    "No CSI structure available",
    "Level 2 halted",
    "Invalid exchange",
    "Invalid request descriptor",
    "Exchange full",
    "No anode",
    "Invalid request code",
    "Invalid slot",
    "Unknown error 58",
    "Bad font file format",
    "Device not a stream",
    "No data available",
    "Timer expired",
    "Out of streams resources",
    "Machine is not on the network",
    "Package not installed",
    "Object is remote",
    "Link has been severed",
    "Advertise error",
    "Srmount error",
    "Communication error on send",
    "Protocol error",
    "Multihop attempted",
    "RFS specific error",
    "Bad message",
    "Value too large for defined data type",
    "Name not unique on network",
    "File descriptor in bad state",
    "Remote address changed",
    "Can not access a needed shared library",
    "Accessing a corrupted shared library",
    ".lib section in a.out corrupted",
    "Attempting to link in too many shared libraries",
    "Cannot exec a shared library directly",
    "Invalid or incomplete multibyte or wide character",
    "Interrupted system call should be restarted",
    "Streams pipe error",
    "Too many users",
    "Socket operation on non-socket",
    "Destination address required",
    "Message too long",
    "Protocol wrong type for socket",
    "Protocol not available",
    "Protocol not supported",
    "Socket type not supported",
    "Operation not supported",
    "Protocol family not supported",
    "Address family not supported by protocol",
    "Address already in use",
    "Cannot assign requested address",
    "Network is down",
    "Network is unreachable",
    "Network dropped connection on reset",
    "Software caused connection abort",
    "Connection reset by peer",
    "No buffer space available",
    "Transport endpoint is already connected",
    "Transport endpoint is not connected",
    "Cannot send after transport endpoint shutdown",
    "Too many references: cannot splice",
    "Connection timed out",
    "Connection refused",
    "Host is down",
    "No route to host",
    "Operation already in progress",
    "Operation now in progress",
    "Stale file handle",
    "Structure needs cleaning",
    "Not a XENIX named type file",
    "No XENIX semaphores available",
    "Is a named type file",
    "Remote I/O error",
    "Disk quota exceeded",
    "No medium found",
    "Wrong medium type",
    "Operation canceled",
    "Required key not available",
    "Key has expired",
    "Key has been revoked",
    "Key was rejected by service",
    "Owner died",
    "State not recoverable",
    "Operation not possible due to RF-kill",
    "Memory page has hardware error"
};

#else 
#define ERRORS_LIST_LENGTH 134

#endif


void *memchr(const void *str, int c, size_t n) {
    const unsigned char *s = (const unsigned char *)str;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == (unsigned char)c) {
            return (void *)(s + i);
        }
    }
    return NULL;
}

int memcmp(const void *str1, const void *str2, size_t n) {
    const unsigned char *s1 = (const unsigned char *)str1;
    const unsigned char *s2 = (const unsigned char *)str2;
    for (size_t i = 0; i < n; i++) {
        if (s1[i] > s2[i]) {
            return 1;
        } else if (s1[i] < s2[i]) {
            return -1;
        }
    }
    return 0;
}

void *memcpy(void *dest, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return (void*)d;
}

void *memset(void *str, int c, size_t n) {
    unsigned char *s = (unsigned char *)str;
    for (size_t i = 0; i < n; i++) {
        s[i] = (unsigned char)c;
    }
    return (void*)s;
}

char *strncat(char *dest, const char *src, size_t n) {
    char *end = dest;
    while (*end != '\0') {
        end++;
    }
    size_t i;
    for (i = 0; i < n && src[i] != '\0'; i++) {
        end[i] = src[i];
    }
    end[i] = '\0';
    return dest;
}

char *strchr(const char *str, int c) {
    const char *end = str;
    while (*end != '\0') {
        end++;
    }
    for (const char *i = str; i <= end; i++) {
        if (*i == (unsigned char)c) {
            return (char *)(i);
        }
    }
    return NULL;
}

int strncmp(const char *str1, const char *str2, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if ((unsigned char)str1[i] > (unsigned char)str2[i]) {
            return 1;
        } else if ((unsigned char)str1[i] < (unsigned char)str2[i]) {
            return -1;
        } else if ((unsigned char)str1[i] == '\0' && (unsigned char)str2[i] == '\0') {
            return 0;
        } else if ((unsigned char)str1[i] == '\0' && (unsigned char)str2[i] != '\0') {
            return -1;
        } else if ((unsigned char)str1[i] != '\0' && (unsigned char)str2[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

char *strncpy(char *dest, const char *src, size_t n) {
    size_t i;
    for (i = 0; i < n && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    for (; i < n; i++) {
        dest[i] = '\0';
    }
    return dest;
}

size_t strcspn(const char *str1, const char *str2) {
    for (size_t i = 0; str1[i] != '\0'; i++) {
        for (size_t j = 0; str2[j] != '\0'; j++) {
            if (str1[i] == str2[j]) {
                return i;
            }
        }
    }
    return strlen(str1);    
}

char *strerror(int errnum) {
    if (errnum < 0 || errnum >= ERRORS_LIST_LENGTH) {
        return "Unknown error";
    } else {
        return (char*)error_messages[errnum];
    }
}

size_t strlen(const char *str) {
    size_t len = 0;
    for (size_t i = 0; str[i] != '\0'; i++) {
        len++;
    }
    return len;
}

char *strpbrk(const char *str1, const char *str2) {
    for (size_t i = 0; str1[i] != '\0'; i++) {
        for (size_t j = 0; str2[j] != '\0'; j++) {
            if (str1[i] == str2[j]) {
                return (char *)(str1 + i);
            }
        }
    }
    return NULL;
}

char *strrchr(const char *str, int c) {
    char *res = NULL;
    const char *end = str;
    while (*end != '\0') {
        end++;
    }
    for (const char *i = str; *i != '\0'; i++) {
        if (*i == (char)c) {
            res = (char *)(i);
        }
    }
    if ((char)c == '\0') {
        res = (char *)end;
    }
    return res;
}

char *strstr(const char *haystack, const char *needle) {
    if (*needle == '\0') {
        return (char *)haystack;
    }

    int ok = 0;
    char *res = NULL;

    for (size_t i = 0; haystack[i] != '\0'; i++) {
        if (haystack[i] == needle[0] && !ok) {
            ok = 1;
            res = (char *)(haystack + i);
        }
        
        if (ok) {
            size_t pos = i - (res - haystack);
            if (haystack[i] != needle[pos]) {
                ok = 0;
                res = NULL;
                if (haystack[i] == needle[0]) {
                    ok = 1;
                    res = (char *)(haystack + i);
                }
            } else if (needle[pos + 1] == '\0') {
                return res;
            }
        }
    }
    return NULL;
}

char *strtok(char *str, const char* delim) {
    static char *next = NULL;
    
    if (str != NULL) {
        next = str;
    } 

    if (next == NULL) {
        return NULL;
    }
    
    char *start = next;
    while (*start != '\0') {
        int isDelim = 0;
        for (const char *d = delim; *d != '\0'; d++) {
            if (*start == *d) {
                isDelim = 1;
                break;
            }
        }
        if (!isDelim) {
            break;
        }
        start++;
    }
    
    if (*start == '\0') {
        next = NULL;
        return NULL;
    }
    char *end = start;
    while (*end != '\0') {
        int isDelim = 0;
        for (const char *d = delim; *d != '\0'; d++) {
            if (*end == *d) {
                isDelim = 1;
                break;
            }
        }
        if (isDelim) {
            break;
        }
        end++;
    }
    if (*end == '\0') {
        next = NULL;
    } else {
        *end = '\0';
        next = end + 1;
    }
    
    return start;
}