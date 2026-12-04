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
  int j;
  int stop_index = 0;
  int consecutive_blanks = 0;

  for (j = 0; j < array_size; ++j) {
    ++line_counter;
    printf("J: %d\n", j);
    printf("Line counter: %d\n", line_counter);

    if (line_counter == 40 && longest[j] == ' ') {
      printf("If activated\n");
      int curr_ind = j;
      while (longest[curr_ind] == ' ') {
        ++consecutive_blanks;
        ++curr_ind;
      }
      if (consecutive_blanks <= 1) {
        longest[j] = '\n';
        line_counter = 0;
      } else {
        longest[j + consecutive_blanks] = '\n';
        line_counter = 0;
        consecutive_blanks = 0;
        j = j + consecutive_blanks;
      }
    } else if (line_counter == 40 && longest[j] != ' ') {
      printf("Else activated\n");
      if (array_size > 41) {
        int index = j;
        while (index != stop_index) {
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
        printf("Stop index: %d\n", stop_index);
        printf("Has Blank: %d\n", hasBlank);
        if (hasBlank == 1) {
          longest[index] = '\n';
          line_counter = 0;
          stop_index = index + 1;
          j = index;
          printf("Stop: %d\n", stop_index);
        } else if (hasBlank == 0) {
          printf("Has Blanks: %d\n", hasBlank);
          curr_char = longest[j + 1];
          for (int n = j + 1; n < array_size; n++) {
            next_char = longest[n + 1];
            longest[n + 1] = curr_char;
            curr_char = next_char;
          }
          longest[j + 1] = '\n';
          line_counter = 0;
          stop_index = j + 2;
          ++j;
        }
        printf("New J: %d\n", j);
      }
      hasBlank = 0;
    }
  }
}
