#include <stdio.h>
#define MAXLINE 1000   /* maximum input line size */
int max;               /* maximum length seen so far */
char line[MAXLINE];    /* current input line */
char longest[MAXLINE]; /* longest line saved here */
int start_comment;
int get_line(void);
void copy(void);
void uncomment(void);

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
    }
  if (max > 0) /* there was a line */
    printf("%s", longest);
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
  while ((longest[i] = line[i]) != '\0') {
    uncomment();
    ++i;
  }
}

void uncomment(void) {
  extern char line[];
  int array_size = sizeof(line) / sizeof(line[0]);
  extern int start_comment;
  // int end_comment_idx;
  int start_comment_idx;
  int num_stars = 0;
  int size_comment = 0;
  char curr_char;
  char next_char;

  start_comment = 0;

  for (int i = 0; i < array_size - 1; ++i) {
    if (line[i] != '/' && line[i + 1] != '*') {
      continue;
    } else {
      start_comment_idx = i;
      start_comment = 1;
      num_stars++;
      size_comment = size_comment + 2;
      printf("Starter comment size: %d and number of stars: %d\n", size_comment, num_stars);

      for (int k = start_comment_idx + 2; k < array_size; ++k) {
        if (line[k] == '*') {
          num_stars++;
          printf("Start of the comment: %d and number of stars: %d\n", start_comment_idx, num_stars);
        } else {
          break;
        }
      }

      int d = i;
      printf("Index: %d\n", d);
      while (start_comment == 1) {
        if (line[d + 1] == '*' && line[d + 1 + num_stars] == '/') {
          start_comment = 0;
          // end_comment_idx = i + 1 + num_stars;
          size_comment = size_comment + 1 + num_stars;
          printf("Comment size, number of stars %d and break: %d\n", num_stars, size_comment);
          break;
        } else {
          size_comment++;
          // printf("Comment size: %d and current character index: %c and number of stars: %d\n", size_comment, line[d], num_stars);
          // printf("Current character index: %d and character: %c\n", d, line[d]);
          d++;
        }
      }

      curr_char = line[i];
      for (int j = i; j < array_size - size_comment; j++) {
        next_char = line[j + size_comment];
        line[j] = next_char;
        curr_char = next_char;
        printf("%c", line[j]);
      }
      size_comment = 0;
    }
  }
}
