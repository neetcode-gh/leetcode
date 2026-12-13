## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D)** - Precomputing state transitions for each possible starting position to avoid redundant simulation
- **Modular Arithmetic** - Wrapping indices cyclically across a repeated sequence of words or characters
- **String Manipulation** - Joining words with spaces and aligning row endings to word boundaries

---

## 1. Dynamic Programming (Word-Level Transition)

### Intuition

Every row on the screen begins with some word `sentence[i]` (`0 <= i < n`). Because `cols` is fixed, the number of words that fit on a row depends only on which word index `i` starts that row.

Instead of simulating word placement from scratch for all `rows` lines (up to $2 \times 10^4$), we precompute `dp[i]` once for each of the $n$ (`<= 100`) possible starting words: how many words fit on a single line starting from `sentence[i]`. Once `dp` is built, advancing through all `rows` lines takes $O(1)$ per row: add `dp[start]` to `totalWords` and wrap `start = (start + dp[start]) % n`. Finally, `totalWords / n` gives the number of complete sentences fitted on the screen.

### Algorithm

1. Let `n = len(sentence)` and allocate an array `dp` of size `n`.
2. For each starting word index `i` from `0` to `n - 1`:
   - Initialize `col = 0`, `words = 0`, and `idx = i`.
   - While `col + len(sentence[idx % n]) <= cols`:
     - Place the word and a trailing space: `col += len(sentence[idx % n]) + 1`.
     - Increment `words` and `idx`.
   - Store `dp[i] = words`.
3. Initialize `totalWords = 0` and `start = 0`.
4. Repeat `rows` times:
   - Add `dp[start]` to `totalWords`.
   - Update `start = (start + dp[start]) % n`.
5. Return `totalWords // n`.

::tabs-start

```python
class Solution:
    def wordsTyping(self, sentence: List[str], rows: int, cols: int) -> int:
        n = len(sentence)
        dp = [0] * n

        for i in range(n):
            col = 0
            words = 0
            idx = i
            while col + len(sentence[idx % n]) <= cols:
                col += len(sentence[idx % n]) + 1
                words += 1
                idx += 1
            dp[i] = words

        total_words = 0
        start = 0
        for _ in range(rows):
            total_words += dp[start]
            start = (start + dp[start]) % n

        return total_words // n
```

```java
class Solution {
    public int wordsTyping(String[] sentence, int rows, int cols) {
        int n = sentence.length;
        int[] dp = new int[n];

        for (int i = 0; i < n; i++) {
            int col = 0;
            int words = 0;
            int idx = i;
            while (col + sentence[idx % n].length() <= cols) {
                col += sentence[idx % n].length() + 1;
                words++;
                idx++;
            }
            dp[i] = words;
        }

        int totalWords = 0;
        int start = 0;
        for (int r = 0; r < rows; r++) {
            totalWords += dp[start];
            start = (start + dp[start]) % n;
        }

        return totalWords / n;
    }
}
```

```cpp
class Solution {
public:
    int wordsTyping(vector<string>& sentence, int rows, int cols) {
        int n = sentence.size();
        vector<int> dp(n, 0);

        for (int i = 0; i < n; i++) {
            int col = 0;
            int words = 0;
            int idx = i;
            while (col + (int)sentence[idx % n].size() <= cols) {
                col += (int)sentence[idx % n].size() + 1;
                words++;
                idx++;
            }
            dp[i] = words;
        }

        int totalWords = 0;
        int start = 0;
        for (int r = 0; r < rows; r++) {
            totalWords += dp[start];
            start = (start + dp[start]) % n;
        }

        return totalWords / n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence, rows, cols) {
        const n = sentence.length;
        const dp = new Array(n).fill(0);

        for (let i = 0; i < n; i++) {
            let col = 0;
            let words = 0;
            let idx = i;
            while (col + sentence[idx % n].length <= cols) {
                col += sentence[idx % n].length + 1;
                words++;
                idx++;
            }
            dp[i] = words;
        }

        let totalWords = 0;
        let start = 0;
        for (let r = 0; r < rows; r++) {
            totalWords += dp[start];
            start = (start + dp[start]) % n;
        }

        return Math.floor(totalWords / n);
    }
}
```

```csharp
public class Solution {
    public int WordsTyping(string[] sentence, int rows, int cols) {
        int n = sentence.Length;
        int[] dp = new int[n];

        for (int i = 0; i < n; i++) {
            int col = 0;
            int words = 0;
            int idx = i;
            while (col + sentence[idx % n].Length <= cols) {
                col += sentence[idx % n].Length + 1;
                words++;
                idx++;
            }
            dp[i] = words;
        }

        int totalWords = 0;
        int start = 0;
        for (int r = 0; r < rows; r++) {
            totalWords += dp[start];
            start = (start + dp[start]) % n;
        }

        return totalWords / n;
    }
}
```

```go
func wordsTyping(sentence []string, rows int, cols int) int {
    n := len(sentence)
    dp := make([]int, n)

    for i := 0; i < n; i++ {
        col, words, idx := 0, 0, i
        for col+len(sentence[idx%n]) <= cols {
            col += len(sentence[idx%n]) + 1
            words++
            idx++
        }
        dp[i] = words
    }

    totalWords, start := 0, 0
    for r := 0; r < rows; r++ {
        totalWords += dp[start]
        start = (start + dp[start]) % n
    }

    return totalWords / n
}
```

```kotlin
class Solution {
    fun wordsTyping(sentence: Array<String>, rows: Int, cols: Int): Int {
        val n = sentence.size
        val dp = IntArray(n)

        for (i in 0 until n) {
            var col = 0
            var words = 0
            var idx = i
            while (col + sentence[idx % n].length <= cols) {
                col += sentence[idx % n].length + 1
                words++
                idx++
            }
            dp[i] = words
        }

        var totalWords = 0
        var start = 0
        for (r in 0 until rows) {
            totalWords += dp[start]
            start = (start + dp[start]) % n
        }

        return totalWords / n
    }
}
```

```swift
class Solution {
    func wordsTyping(_ sentence: [String], _ rows: Int, _ cols: Int) -> Int {
        let n = sentence.count
        let lengths = sentence.map { $0.count }
        var dp = Array(repeating: 0, count: n)

        for i in 0..<n {
            var col = 0
            var words = 0
            var idx = i
            while col + lengths[idx % n] <= cols {
                col += lengths[idx % n] + 1
                words += 1
                idx += 1
            }
            dp[i] = words
        }

        var totalWords = 0
        var start = 0
        for _ in 0..<rows {
            totalWords += dp[start]
            start = (start + dp[start]) % n
        }

        return totalWords / n
    }
}
```

```rust
impl Solution {
    pub fn words_typing(sentence: Vec<String>, rows: i32, cols: i32) -> i32 {
        let n = sentence.len();
        let cols = cols as usize;
        let mut dp = vec![0usize; n];

        for i in 0..n {
            let mut col = 0;
            let mut words = 0;
            let mut idx = i;
            while col + sentence[idx % n].len() <= cols {
                col += sentence[idx % n].len() + 1;
                words += 1;
                idx += 1;
            }
            dp[i] = words;
        }

        let mut total_words = 0;
        let mut start = 0;
        for _ in 0..rows {
            total_words += dp[start];
            start = (start + dp[start]) % n;
        }

        (total_words / n) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence: string[], rows: number, cols: number): number {
        const n = sentence.length;
        const dp: number[] = new Array(n).fill(0);

        for (let i = 0; i < n; i++) {
            let col = 0;
            let words = 0;
            let idx = i;
            while (col + sentence[idx % n].length <= cols) {
                col += sentence[idx % n].length + 1;
                words++;
                idx++;
            }
            dp[i] = words;
        }

        let totalWords = 0;
        let start = 0;
        for (let r = 0; r < rows; r++) {
            totalWords += dp[start];
            start = (start + dp[start]) % n;
        }

        return Math.floor(totalWords / n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot c + r)$
- Space complexity: $O(n)$

> Where $n$ is the number of words in `sentence`, $r$ is `rows`, and $c$ is `cols`.

---

## 2. String Joining + Cursor Backtracking

### Intuition

Instead of stepping word by word across a wide line, imagine joining the sentence into one cyclic string `s = "word1 word2 ... "` with a trailing space, of total length `L`. We maintain a `cursor` counting how many valid characters from the infinite repetition of `s` have been placed on the screen so far, always positioned at the start of a word.

For each row, we optimistically advance `cursor += cols` in one jump. If `s[cursor % L]` is a space, the row ended cleanly right after a word, so we skip that space (`cursor += 1`) to start the next row at the following word. Otherwise, we landed inside a word (which cannot be split across lines), so we backtrack `cursor` one character at a time until the character immediately before `cursor` is a space (or `cursor` reaches `0`).

### Algorithm

1. Join `sentence` with spaces and append a single trailing space to form string `s` of length `L`.
2. Initialize `cursor = 0`.
3. Repeat `rows` times:
   - Add `cols` to `cursor`.
   - If `s[cursor % L] == ' '`, increment `cursor` by `1`.
   - Otherwise, while `cursor > 0` and `s[(cursor - 1) % L] != ' '`, decrement `cursor` by `1`.
4. Return `cursor // L`.

::tabs-start

```python
class Solution:
    def wordsTyping(self, sentence: List[str], rows: int, cols: int) -> int:
        s = " ".join(sentence) + " "
        n = len(s)
        cursor = 0

        for _ in range(rows):
            cursor += cols
            if s[cursor % n] == " ":
                cursor += 1
            else:
                while cursor > 0 and s[(cursor - 1) % n] != " ":
                    cursor -= 1

        return cursor // n
```

```java
class Solution {
    public int wordsTyping(String[] sentence, int rows, int cols) {
        String s = String.join(" ", sentence) + " ";
        int n = s.length();
        int cursor = 0;

        for (int r = 0; r < rows; r++) {
            cursor += cols;
            if (s.charAt(cursor % n) == ' ') {
                cursor++;
            } else {
                while (cursor > 0 && s.charAt((cursor - 1) % n) != ' ') {
                    cursor--;
                }
            }
        }

        return cursor / n;
    }
}
```

```cpp
class Solution {
public:
    int wordsTyping(vector<string>& sentence, int rows, int cols) {
        string s;
        for (const string& word : sentence) {
            s += word + ' ';
        }
        int n = s.size();
        int cursor = 0;

        for (int r = 0; r < rows; r++) {
            cursor += cols;
            if (s[cursor % n] == ' ') {
                cursor++;
            } else {
                while (cursor > 0 && s[(cursor - 1) % n] != ' ') {
                    cursor--;
                }
            }
        }

        return cursor / n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence, rows, cols) {
        const s = sentence.join(' ') + ' ';
        const n = s.length;
        let cursor = 0;

        for (let r = 0; r < rows; r++) {
            cursor += cols;
            if (s[cursor % n] === ' ') {
                cursor++;
            } else {
                while (cursor > 0 && s[(cursor - 1) % n] !== ' ') {
                    cursor--;
                }
            }
        }

        return Math.floor(cursor / n);
    }
}
```

```csharp
public class Solution {
    public int WordsTyping(string[] sentence, int rows, int cols) {
        string s = string.Join(" ", sentence) + " ";
        int n = s.Length;
        int cursor = 0;

        for (int r = 0; r < rows; r++) {
            cursor += cols;
            if (s[cursor % n] == ' ') {
                cursor++;
            } else {
                while (cursor > 0 && s[(cursor - 1) % n] != ' ') {
                    cursor--;
                }
            }
        }

        return cursor / n;
    }
}
```

```go
func wordsTyping(sentence []string, rows int, cols int) int {
    s := strings.Join(sentence, " ") + " "
    n := len(s)
    cursor := 0

    for r := 0; r < rows; r++ {
        cursor += cols
        if s[cursor%n] == ' ' {
            cursor++
        } else {
            for cursor > 0 && s[(cursor-1)%n] != ' ' {
                cursor--
            }
        }
    }

    return cursor / n
}
```

```kotlin
class Solution {
    fun wordsTyping(sentence: Array<String>, rows: Int, cols: Int): Int {
        val s = sentence.joinToString(" ") + " "
        val n = s.length
        var cursor = 0

        for (r in 0 until rows) {
            cursor += cols
            if (s[cursor % n] == ' ') {
                cursor++
            } else {
                while (cursor > 0 && s[(cursor - 1) % n] != ' ') {
                    cursor--
                }
            }
        }

        return cursor / n
    }
}
```

```swift
class Solution {
    func wordsTyping(_ sentence: [String], _ rows: Int, _ cols: Int) -> Int {
        let chars = Array(sentence.joined(separator: " ") + " ")
        let n = chars.count
        var cursor = 0

        for _ in 0..<rows {
            cursor += cols
            if chars[cursor % n] == " " {
                cursor += 1
            } else {
                while cursor > 0 && chars[(cursor - 1) % n] != " " {
                    cursor -= 1
                }
            }
        }

        return cursor / n
    }
}
```

```rust
impl Solution {
    pub fn words_typing(sentence: Vec<String>, rows: i32, cols: i32) -> i32 {
        let s = format!("{} ", sentence.join(" "));
        let bytes = s.as_bytes();
        let n = bytes.len();
        let cols = cols as usize;
        let mut cursor = 0usize;

        for _ in 0..rows {
            cursor += cols;
            if bytes[cursor % n] == b' ' {
                cursor += 1;
            } else {
                while cursor > 0 && bytes[(cursor - 1) % n] != b' ' {
                    cursor -= 1;
                }
            }
        }

        (cursor / n) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence: string[], rows: number, cols: number): number {
        const s = sentence.join(' ') + ' ';
        const n = s.length;
        let cursor = 0;

        for (let r = 0; r < rows; r++) {
            cursor += cols;
            if (s[cursor % n] === ' ') {
                cursor++;
            } else {
                while (cursor > 0 && s[(cursor - 1) % n] !== ' ') {
                    cursor--;
                }
            }
        }

        return Math.floor(cursor / n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L + r \cdot m)$
- Space complexity: $O(L)$

> Where $L$ is the total length of the joined sentence string, $r$ is `rows`, and $m$ is the maximum length of a word in `sentence` (at most $10$).

---

## 3. Dynamic Programming (Precomputed Shift Array)

### Intuition

Notice that in the cursor backtracking approach, the adjustment we apply after jumping `cursor += cols` depends solely on the position `pos = cursor % L` inside the joined string `s`. If `s[pos]` is a space, the adjustment is `+1`; if `pos` is the start of a word, the adjustment is `0`; otherwise, it is `-k` where `k` is how many characters into the current word `pos` lies.

We can precompute this `shift` array once in a single $O(L)$ DP pass: `shift[0] = 0`, and for each `i >= 1`, `shift[i] = 1` if `s[i] == ' '`, `0` if `s[i - 1] == ' '`, and `shift[i - 1] - 1` otherwise. Then every row takes strictly $O(1)$ time with zero backtracking loops, completely independent of both `cols` and word length.

### Algorithm

1. Join `sentence` with spaces and append a trailing space to form string `s` of length `L`.
2. Allocate an integer array `shift` of size `L` with `shift[0] = 0`.
3. For `i` from `1` to `L - 1`:
   - If `s[i] == ' '`, set `shift[i] = 1`.
   - Else if `s[i - 1] == ' '`, set `shift[i] = 0`.
   - Else set `shift[i] = shift[i - 1] - 1`.
4. Initialize `cursor = 0`. For each of the `rows` rows:
   - Add `cols` to `cursor`.
   - Add `shift[cursor % L]` to `cursor`.
5. Return `cursor // L`.

::tabs-start

```python
class Solution:
    def wordsTyping(self, sentence: List[str], rows: int, cols: int) -> int:
        s = " ".join(sentence) + " "
        n = len(s)
        shift = [0] * n

        for i in range(1, n):
            if s[i] == " ":
                shift[i] = 1
            elif s[i - 1] == " ":
                shift[i] = 0
            else:
                shift[i] = shift[i - 1] - 1

        cursor = 0
        for _ in range(rows):
            cursor += cols
            cursor += shift[cursor % n]

        return cursor // n
```

```java
class Solution {
    public int wordsTyping(String[] sentence, int rows, int cols) {
        String s = String.join(" ", sentence) + " ";
        int n = s.length();
        int[] shift = new int[n];

        for (int i = 1; i < n; i++) {
            if (s.charAt(i) == ' ') {
                shift[i] = 1;
            } else if (s.charAt(i - 1) == ' ') {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        int cursor = 0;
        for (int r = 0; r < rows; r++) {
            cursor += cols;
            cursor += shift[cursor % n];
        }

        return cursor / n;
    }
}
```

```cpp
class Solution {
public:
    int wordsTyping(vector<string>& sentence, int rows, int cols) {
        string s;
        for (const string& word : sentence) {
            s += word + ' ';
        }
        int n = s.size();
        vector<int> shift(n, 0);

        for (int i = 1; i < n; i++) {
            if (s[i] == ' ') {
                shift[i] = 1;
            } else if (s[i - 1] == ' ') {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        int cursor = 0;
        for (int r = 0; r < rows; r++) {
            cursor += cols;
            cursor += shift[cursor % n];
        }

        return cursor / n;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence, rows, cols) {
        const s = sentence.join(' ') + ' ';
        const n = s.length;
        const shift = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            if (s[i] === ' ') {
                shift[i] = 1;
            } else if (s[i - 1] === ' ') {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        let cursor = 0;
        for (let r = 0; r < rows; r++) {
            cursor += cols;
            cursor += shift[cursor % n];
        }

        return Math.floor(cursor / n);
    }
}
```

```csharp
public class Solution {
    public int WordsTyping(string[] sentence, int rows, int cols) {
        string s = string.Join(" ", sentence) + " ";
        int n = s.Length;
        int[] shift = new int[n];

        for (int i = 1; i < n; i++) {
            if (s[i] == ' ') {
                shift[i] = 1;
            } else if (s[i - 1] == ' ') {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        int cursor = 0;
        for (int r = 0; r < rows; r++) {
            cursor += cols;
            cursor += shift[cursor % n];
        }

        return cursor / n;
    }
}
```

```go
func wordsTyping(sentence []string, rows int, cols int) int {
    s := strings.Join(sentence, " ") + " "
    n := len(s)
    shift := make([]int, n)

    for i := 1; i < n; i++ {
        if s[i] == ' ' {
            shift[i] = 1
        } else if s[i-1] == ' ' {
            shift[i] = 0
        } else {
            shift[i] = shift[i-1] - 1
        }
    }

    cursor := 0
    for r := 0; r < rows; r++ {
        cursor += cols
        cursor += shift[cursor%n]
    }

    return cursor / n
}
```

```kotlin
class Solution {
    fun wordsTyping(sentence: Array<String>, rows: Int, cols: Int): Int {
        val s = sentence.joinToString(" ") + " "
        val n = s.length
        val shift = IntArray(n)

        for (i in 1 until n) {
            shift[i] = when {
                s[i] == ' ' -> 1
                s[i - 1] == ' ' -> 0
                else -> shift[i - 1] - 1
            }
        }

        var cursor = 0
        for (r in 0 until rows) {
            cursor += cols
            cursor += shift[cursor % n]
        }

        return cursor / n
    }
}
```

```swift
class Solution {
    func wordsTyping(_ sentence: [String], _ rows: Int, _ cols: Int) -> Int {
        let chars = Array(sentence.joined(separator: " ") + " ")
        let n = chars.count
        var shift = Array(repeating: 0, count: n)

        for i in 1..<n {
            if chars[i] == " " {
                shift[i] = 1
            } else if chars[i - 1] == " " {
                shift[i] = 0
            } else {
                shift[i] = shift[i - 1] - 1
            }
        }

        var cursor = 0
        for _ in 0..<rows {
            cursor += cols
            cursor += shift[cursor % n]
        }

        return cursor / n
    }
}
```

```rust
impl Solution {
    pub fn words_typing(sentence: Vec<String>, rows: i32, cols: i32) -> i32 {
        let s = format!("{} ", sentence.join(" "));
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut shift = vec![0i32; n];

        for i in 1..n {
            if bytes[i] == b' ' {
                shift[i] = 1;
            } else if bytes[i - 1] == b' ' {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        let n_i32 = n as i32;
        let mut cursor = 0i32;
        for _ in 0..rows {
            cursor += cols;
            cursor += shift[(cursor % n_i32) as usize];
        }

        cursor / n_i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} sentence
     * @param {number} rows
     * @param {number} cols
     * @return {number}
     */
    wordsTyping(sentence: string[], rows: number, cols: number): number {
        const s = sentence.join(' ') + ' ';
        const n = s.length;
        const shift: number[] = new Array(n).fill(0);

        for (let i = 1; i < n; i++) {
            if (s[i] === ' ') {
                shift[i] = 1;
            } else if (s[i - 1] === ' ') {
                shift[i] = 0;
            } else {
                shift[i] = shift[i - 1] - 1;
            }
        }

        let cursor = 0;
        for (let r = 0; r < rows; r++) {
            cursor += cols;
            cursor += shift[cursor % n];
        }

        return Math.floor(cursor / n);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L + r)$
- Space complexity: $O(L)$

> Where $L$ is the total length of the joined sentence string and $r$ is `rows`.

---

## Common Pitfalls

### Forgetting the Trailing Space When Joining the Sentence

When concatenating `sentence` into a cyclic string `s`, you must append a trailing space after the last word (`" ".join(sentence) + " "`). Without it, the last word of one repetition runs directly into the first word of the next repetition without a separating space, causing the cursor logic to merge two words into one.

### Simulating Every Row Word by Word Without Caching

With `rows` and `cols` up to $2 \times 10^4$, placing words one by one across every row can take up to $2 \times 10^8$ steps when words are short, leading to a Time Limit Exceeded error. Precomputing row transitions per starting word (or using a joined-string cursor with $O(1)$ shift lookup) keeps runtime well within limits.

### Requiring a Trailing Space Inside the Row Width

A word placed at the end of a row does not need a trailing space to fit on that row. In the word-level DP loop, check `col + len(word) <= cols` before adding `len(word) + 1` to `col`, rather than checking `col + len(word) + 1 <= cols`, which would wrongly reject words that fit exactly at the right edge of the screen.
