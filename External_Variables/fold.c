#include <stdio.h>
#include <string.h>

#define MAXLINE 1000   /* maximum input line size */
int max;               /* maximum length seen so far */
char line[MAXLINE];    /* current input line */
char longest[MAXLINE]; /* longest line saved here */
int get_line(void);
void copy(void);
void fold(void);
int num_col;
/* print longest input line; specialized version */
int main() {
  int len;
  extern int max;
  extern char longest[];
  max = 0;
  while ((len = get_line()) > 0)
    if (len > max) {
      max = len;
      copy();
      fold();
    }
  if (max > 0) { /* there was a line */
    printf("%s", longest);
  }
  return 0;
}

/* getline: specialized version */
int get_line(void) {
  int c, i;
  extern char line[];
  for (i = 0; i < MAXLINE - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
    line[i] = c;
  if (c == '\n') {
    line[i] = c;
    ++i;
  }
  line[i] = '\0';
  return i;
}
/* copy: specialized version */
void copy(void) {
  int i;
  extern char line[], longest[];
  i = 0;
  while ((longest[i] = line[i]) != '\0')
    ++i;
}

void fold(void) {
  extern char longest[];
  int array_size = strlen(longest);
  int line_counter = 0;
  int hasBlank = 0;
  char next_char;
  char curr_char;

  printf("Array size: %d\n", array_size);

  for (int j = 0; j < array_size; ++j) {
    ++line_counter;

    printf("Line counter: %d\n", line_counter);
    printf("Array size: %d\n", array_size);
    printf("Index at the start: %d\n", j);
    if (line_counter == 40 && longest[j] == ' ') {
      longest[j] = '\n';
      line_counter = 0;
    } else if (line_counter == 40 && longest[j] != ' ') {
      if (array_size > 41) {
        int index = j;
        while (longest[index] != ' ') {
          if (longest[index + 1] == ' ') {
            ++index;
            hasBlank = 1;
            break;
          } else if (longest[index] == ' ') {
            hasBlank = 1;
            break;
          }
          --index;
        }
        if (hasBlank == 1) {
          longest[index] = '\n';
          line_counter = 0;
        } else if (hasBlank == 0) {
          printf("Has Blanks: %d\n", hasBlank);
          curr_char = longest[j];
          for (int n = index; n < array_size; n++) {
            next_char = longest[n + 1];
            longest[n + 1] = curr_char;
            printf("Current character: %c\n", curr_char);
            curr_char = next_char;
            printf("N index: %d\n", n);
            printf("Next character: %c\n", next_char);
          }
          longest[index] = '\n';
          line_counter = 0;
        }
      }
    }
    printf("Index: %d\n", j);
  }
}
