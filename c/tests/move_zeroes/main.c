#include <stdio.h>

typedef struct Closure {
    int (*call)(struct Closure*, int);
    int number;
} Closure;

int closure_adder(Closure* closure_state, int second_number) {
    return closure_state->number + second_number;
}

Closure make_adder(int first_number) {

    Closure closure_state = {
        .call = &closure_adder,
        .number = first_number
    };

    return closure_state;
}

int main(void) {
    Closure add5 = make_adder(5);

    int result = add5.call(&add5, 10);

    printf("%d", result);

    return 0;
}
