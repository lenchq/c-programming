#include <stdio.h>

#define N 75
#define DEVELOPER_MODE
#define USER_MODE

int main() {

#ifdef DEVELOPER_MODE && USER_MODE
    printf("Somthing went wrong. ");
#else
#ifdef USER_MODE
#if N > 50
    printf("Size is too big. ");
#else
    printf("Size = %d. ", N);
#endif
#else
#ifdef DEVELOPER_MODE
    printf("Start in devmode. ");
#else
    printf("Somthing went wrong. ");
#endif
#endif
#endif
    return 0;
}
