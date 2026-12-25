#include <criterion/criterion.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//  do not allocate memory for the output
//  instead, assign the result to the pointer `result`
//  `result` has room for `strlen(sentence) + 1` bytes

void spin_words(const char *sentence, char *result) {
  size_t l = 0, r = 0, i = 0;

  printf("\n----\n");
  while (sentence[r] != '\0') {
    // printf("%c\n", sentence[r]);

    // Move r forward to space or \0
    while (sentence[r] != ' ' && sentence[r] != '\0') {
      r += 1;
    }
    printf("\nmoved  to: r = %zu l = %zu c = %c \n", r, l, sentence[r]);

    if (r - l >= 5) {
      // Write from r to l
      // printf("")
      int pr = r;
      while (pr > l) {
        pr -= 1;
        result[i] = sentence[pr];
        i += 1;
        printf("\npr = %d l = %zu\n", pr, l);
      }
      // place '\0' or ' '
      result[i] = sentence[r];
      i += 1;
    } else {
      // Write from l to r
      while (l <= r) {
        result[i] = sentence[l];
        l += 1;
        i += 1;
      }
      // Skip space
    }

    if (sentence[r] == '\0') {
      break;
    }
    r += 1;
  }
  result[i] = '\0';
  printf("result: %s", result);
  // printf("\ni: %zu", i);
  printf("\n----\n");
  // *result = '\0';
}

static void tester(const char *sentence, const char *result);

Test(should_pass_all_the_tests_provided, Example_Tests) {
  tester("Welcome", "emocleW");
  tester("spam", "spam");
  tester("This is a test", "This is a test");
  tester("This is another test", "This is rehtona test");
}

static void tester(const char *sentence, const char *expected) {
  const size_t mem_size = strlen(sentence) + 1;
  char *submitted = memset(malloc(mem_size), '@', mem_size);
  spin_words(sentence, submitted);

  cr_assert_str_eq(submitted, expected,
                   "Sentence:  \"%s\"\nSubmitted: \"%s\"\nExpected:  \"%s\"",
                   sentence, submitted, expected);
  free(submitted);
}
