/*
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -g -fsanitize=address,undefined -o longestSubstring.out longestSubstringLeet.c && ./longestSubstring.out
 */
// LeetCode 3. Longest Substring Without Repeating Characters
//
// Given a string `s`, return the length of the longest substring (a
// contiguous run of chars) in which no character appears twice.
// Example: "abcabcbb" -> 3   ("abc")
//          "bbbbb"    -> 1   ("b")
//          "pwwkew"   -> 3   ("wke"; "pwke" doesn't count, it isn't contiguous)
//          ""         -> 0
//
// Checking every substring is O(n^2) or worse. Do it in one pass, O(n), with
// a sliding window: two positions, `left` and `right`, bounding a window that
// never contains a repeat. Move `right` forward one char at a time. When the
// new char is already in the window, move `left` to just past its earlier
// copy.
//
// To find "its earlier copy" without scanning, remember the last index where
// each char was seen. Use your hash map from hashMap.c, which this file
// includes: the key is the char as a 1-char string, the value is its index.
//
// Careful: a char's last index can be *before* `left` (it was seen, but it's
// no longer in the window). Try "abba" on paper before you write any code.
//
// LeetCode's limits: 0 <= strlen(s) <= 5 * 10^4, and s holds English
// letters, digits, symbols, and spaces (printable ASCII).
//
// LeetCode's real signature is
// `int lengthOfLongestSubstring(char* s)`.

#define HASHMAP_NO_MAIN
#include "hashMap.c"

int lengthOfLongestSubstring(char *s) {
  // TODO
  (void)s;
  return 0;
}

// ---- Tests ----

// Copies `s` into a heap buffer of exactly strlen(s) + 1 bytes, so ASan
// reports any read past the '\0'.
static char *dup(const char *s) {
  size_t n = strlen(s) + 1;
  char *p = malloc(n);
  assert(p != NULL);
  memcpy(p, s, n);
  return p;
}

// Brute force reference: from every start, extend until a repeat.
// O(n * 95), slow but obviously right.
static int reference(const char *s) {
  size_t n = strlen(s);
  size_t best = 0;
  for (size_t i = 0; i < n; i++) {
    bool seen[256] = {false};
    size_t j = i;
    while (j < n && !seen[(unsigned char)s[j]]) {
      seen[(unsigned char)s[j]] = true;
      j++;
    }
    if (j - i > best) best = j - i;
  }
  return (int)best;
}

static void check(const char *s, int want) {
  char *p = dup(s);
  int got = lengthOfLongestSubstring(p);
  if (got != want) {
    fprintf(stderr, "FAIL \"%.40s%s\": got %d, want %d\n", s,
           strlen(s) > 40 ? "..." : "", got, want);
  }
  assert(got == want);
  assert(strcmp(p, s) == 0);  // must not modify the input
  free(p);
}

int main(void) {
  check("abcabcbb", 3);
  check("bbbbb", 1);
  check("pwwkew", 3);
  check("", 0);

  check(" ", 1);             // a space is a char like any other
  check("au", 2);            // the whole string, no repeat at all
  check("dvdf", 3);          // "vdf": left jumps past the first 'd', not to it
  check("abba", 2);          // the second 'a' was seen, but before `left`
  check("tmmzuxt", 5);       // "mzuxt": the old 't' is outside the window
  check("aab", 2);
  check("abcdefg", 7);
  check("a b!a", 4);         // "b!a" ... and " b!a"

  // Every printable ASCII char once: the answer is all 95.
  {
    char all[96];
    for (int i = 0; i < 95; i++) all[i] = (char)(' ' + i);
    all[95] = '\0';
    check(all, 95);
  }

  // 50,000 chars, the longest allowed, compared with the brute force.
  // Small alphabets make lots of repeats; the full one makes long windows.
  {
    enum { N = 50000 };
    static char buf[N + 1];
    int alphabets[] = {2, 5, 26, 95};
    srand(49);
    for (size_t a = 0; a < sizeof alphabets / sizeof *alphabets; a++) {
      for (int i = 0; i < N; i++)
        buf[i] = (char)(' ' + rand() % alphabets[a]);
      buf[N] = '\0';
      check(buf, reference(buf));
    }
  }

  printf("all tests passed\n");
  return 0;
}
