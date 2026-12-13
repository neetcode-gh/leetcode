## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Matrix Traversal & Submatrices** - Sliding a fixed-size $r \times c$ window across an $R \times C$ matrix while staying within bounds
- **Hash Maps (Bijection / Two-Way Mapping)** - Enforcing a one-to-one mapping between two sets of symbols using paired hash maps
- **Character & ASCII Indexing** - Distinguishing digit characters from lowercase letters and mapping `'a'`–`'z'` to array indices `0`–`25`

---

## 1. Hash Map

### Intuition

Because both matrices have dimensions at most $50 \times 50$, we can check every valid top-left corner `(r, c)` where `pattern` fits inside `board`. Scanning `r` in ascending order and then `c` in ascending order guarantees that the first matching submatrix we find has the smallest row and then the smallest column. To validate a candidate submatrix, literal digits in `pattern` must equal the corresponding digit in `board`, while letters require a one-to-one mapping to digits—tracked with two hash maps (`letterToDigit` and `digitToLetter`) so each letter maps consistently to one digit and no two distinct letters share a digit.

### Algorithm

1. Let `R`, `C` be the dimensions of `board` and `pr`, `pc` be the dimensions of `pattern`.
2. Define a helper `matches(r, c)` that creates empty maps `letterToDigit` and `digitToLetter`, then iterates over every `(i, j)` in `pattern`:
    - Let `ch = pattern[i][j]` and `v = board[r + i][c + j]`.
    - If `ch` is a digit character, return `false` if `v` does not equal its numeric value; otherwise continue.
    - If `ch` is not in `letterToDigit` and `v` is not in `digitToLetter`, record `letterToDigit[ch] = v` and `digitToLetter[v] = ch`.
    - Otherwise, if `letterToDigit` does not map `ch` to `v`, return `false`.
    - Return `true` after all cells match.
3. Iterate `r` from `0` to `R - pr` and `c` from `0` to `C - pc`. If `matches(r, c)` returns `true`, immediately return `[r, c]`.
4. If no submatrix matches, return `[-1, -1]`.

::tabs-start

```python
class Solution:
    def findPattern(self, board: List[List[int]], pattern: List[str]) -> List[int]:
        R, C = len(board), len(board[0])
        pr, pc = len(pattern), len(pattern[0])

        def matches(r, c):
            letterToDigit, digitToLetter = {}, {}
            for i in range(pr):
                for j in range(pc):
                    ch, v = pattern[i][j], board[r + i][c + j]
                    if ch.isdigit():
                        if v != int(ch):
                            return False
                        continue
                    if ch not in letterToDigit and v not in digitToLetter:
                        letterToDigit[ch] = v
                        digitToLetter[v] = ch
                    elif letterToDigit.get(ch) != v:
                        return False
            return True

        for r in range(R - pr + 1):
            for c in range(C - pc + 1):
                if matches(r, c):
                    return [r, c]
        return [-1, -1]
```

```java
public class Solution {
    public int[] findPattern(int[][] board, String[] pattern) {
        int R = board.length, C = board[0].length;
        int pr = pattern.length, pc = pattern[0].length();

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (matches(board, pattern, r, c)) {
                    return new int[] { r, c };
                }
            }
        }
        return new int[] { -1, -1 };
    }

    private boolean matches(int[][] board, String[] pattern, int r, int c) {
        Map<Character, Integer> letterToDigit = new HashMap<>();
        Map<Integer, Character> digitToLetter = new HashMap<>();
        for (int i = 0; i < pattern.length; i++) {
            for (int j = 0; j < pattern[0].length(); j++) {
                char ch = pattern[i].charAt(j);
                int v = board[r + i][c + j];
                if (Character.isDigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                if (!letterToDigit.containsKey(ch) && !digitToLetter.containsKey(v)) {
                    letterToDigit.put(ch, v);
                    digitToLetter.put(v, ch);
                } else if (!Integer.valueOf(v).equals(letterToDigit.get(ch))) {
                    return false;
                }
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findPattern(vector<vector<int>>& board, vector<string>& pattern) {
        int R = board.size(), C = board[0].size();
        int pr = pattern.size(), pc = pattern[0].size();

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (matches(board, pattern, r, c)) {
                    return {r, c};
                }
            }
        }
        return {-1, -1};
    }

private:
    bool matches(vector<vector<int>>& board, vector<string>& pattern, int r, int c) {
        unordered_map<char, int> letterToDigit;
        unordered_map<int, char> digitToLetter;
        for (int i = 0; i < pattern.size(); i++) {
            for (int j = 0; j < pattern[0].size(); j++) {
                char ch = pattern[i][j];
                int v = board[r + i][c + j];
                if (isdigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                if (!letterToDigit.count(ch) && !digitToLetter.count(v)) {
                    letterToDigit[ch] = v;
                    digitToLetter[v] = ch;
                } else if (!letterToDigit.count(ch) || letterToDigit[ch] != v) {
                    return false;
                }
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} board
     * @param {string[]} pattern
     * @return {number[]}
     */
    findPattern(board, pattern) {
        const R = board.length;
        const C = board[0].length;
        const pr = pattern.length;
        const pc = pattern[0].length;
        const isDigit = (ch) => ch >= '0' && ch <= '9';

        const matches = (r, c) => {
            const letterToDigit = new Map();
            const digitToLetter = new Map();
            for (let i = 0; i < pr; i++) {
                for (let j = 0; j < pc; j++) {
                    const ch = pattern[i][j];
                    const v = board[r + i][c + j];
                    if (isDigit(ch)) {
                        if (v !== Number(ch)) {
                            return false;
                        }
                        continue;
                    }
                    if (!letterToDigit.has(ch) && !digitToLetter.has(v)) {
                        letterToDigit.set(ch, v);
                        digitToLetter.set(v, ch);
                    } else if (letterToDigit.get(ch) !== v) {
                        return false;
                    }
                }
            }
            return true;
        };

        for (let r = 0; r + pr <= R; r++) {
            for (let c = 0; c + pc <= C; c++) {
                if (matches(r, c)) {
                    return [r, c];
                }
            }
        }
        return [-1, -1];
    }
}
```

```csharp
public class Solution {
    public int[] FindPattern(int[][] board, string[] pattern) {
        int R = board.Length, C = board[0].Length;
        int pr = pattern.Length, pc = pattern[0].Length;

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (Matches(board, pattern, r, c)) {
                    return new int[] { r, c };
                }
            }
        }
        return new int[] { -1, -1 };
    }

    private bool Matches(int[][] board, string[] pattern, int r, int c) {
        Dictionary<char, int> letterToDigit = new Dictionary<char, int>();
        Dictionary<int, char> digitToLetter = new Dictionary<int, char>();
        for (int i = 0; i < pattern.Length; i++) {
            for (int j = 0; j < pattern[0].Length; j++) {
                char ch = pattern[i][j];
                int v = board[r + i][c + j];
                if (char.IsDigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                if (!letterToDigit.ContainsKey(ch) && !digitToLetter.ContainsKey(v)) {
                    letterToDigit[ch] = v;
                    digitToLetter[v] = ch;
                } else if (!letterToDigit.TryGetValue(ch, out int d) || d != v) {
                    return false;
                }
            }
        }
        return true;
    }
}
```

```go
func findPattern(board [][]int, pattern []string) []int {
    R, C := len(board), len(board[0])
    pr, pc := len(pattern), len(pattern[0])

    matches := func(r, c int) bool {
        letterToDigit := map[byte]int{}
        digitToLetter := map[int]byte{}
        for i := 0; i < pr; i++ {
            for j := 0; j < pc; j++ {
                ch, v := pattern[i][j], board[r+i][c+j]
                if ch >= '0' && ch <= '9' {
                    if v != int(ch-'0') {
                        return false
                    }
                    continue
                }
                d, seenLetter := letterToDigit[ch]
                _, seenDigit := digitToLetter[v]
                if !seenLetter && !seenDigit {
                    letterToDigit[ch] = v
                    digitToLetter[v] = ch
                } else if !seenLetter || d != v {
                    return false
                }
            }
        }
        return true
    }

    for r := 0; r+pr <= R; r++ {
        for c := 0; c+pc <= C; c++ {
            if matches(r, c) {
                return []int{r, c}
            }
        }
    }
    return []int{-1, -1}
}
```

```kotlin
class Solution {
    fun findPattern(board: Array<IntArray>, pattern: Array<String>): IntArray {
        val R = board.size
        val C = board[0].size
        val pr = pattern.size
        val pc = pattern[0].length

        fun matches(r: Int, c: Int): Boolean {
            val letterToDigit = HashMap<Char, Int>()
            val digitToLetter = HashMap<Int, Char>()
            for (i in 0 until pr) {
                for (j in 0 until pc) {
                    val ch = pattern[i][j]
                    val v = board[r + i][c + j]
                    if (ch.isDigit()) {
                        if (v != ch - '0') {
                            return false
                        }
                        continue
                    }
                    if (ch !in letterToDigit && v !in digitToLetter) {
                        letterToDigit[ch] = v
                        digitToLetter[v] = ch
                    } else if (letterToDigit[ch] != v) {
                        return false
                    }
                }
            }
            return true
        }

        for (r in 0..R - pr) {
            for (c in 0..C - pc) {
                if (matches(r, c)) {
                    return intArrayOf(r, c)
                }
            }
        }
        return intArrayOf(-1, -1)
    }
}
```

```swift
class Solution {
    func findPattern(_ board: [[Int]], _ pattern: [String]) -> [Int] {
        let R = board.count
        let C = board[0].count
        let pat = pattern.map { Array($0) }
        let pr = pat.count
        let pc = pat[0].count

        func matches(_ r: Int, _ c: Int) -> Bool {
            var letterToDigit = [Character: Int]()
            var digitToLetter = [Int: Character]()
            for i in 0..<pr {
                for j in 0..<pc {
                    let ch = pat[i][j]
                    let v = board[r + i][c + j]
                    if let d = ch.wholeNumberValue {
                        if v != d {
                            return false
                        }
                        continue
                    }
                    if letterToDigit[ch] == nil && digitToLetter[v] == nil {
                        letterToDigit[ch] = v
                        digitToLetter[v] = ch
                    } else if letterToDigit[ch] != v {
                        return false
                    }
                }
            }
            return true
        }

        if pr > R || pc > C {
            return [-1, -1]
        }
        for r in 0...(R - pr) {
            for c in 0...(C - pc) {
                if matches(r, c) {
                    return [r, c]
                }
            }
        }
        return [-1, -1]
    }
}
```

```rust
use std::collections::{HashMap, HashSet};

impl Solution {
    pub fn find_pattern(board: Vec<Vec<i32>>, pattern: Vec<String>) -> Vec<i32> {
        let (rows, cols) = (board.len(), board[0].len());
        let pat: Vec<&[u8]> = pattern.iter().map(|s| s.as_bytes()).collect();
        let (pr, pc) = (pat.len(), pat[0].len());

        let matches = |r: usize, c: usize| -> bool {
            let mut letter_to_digit: HashMap<u8, i32> = HashMap::new();
            let mut digit_to_letter: HashMap<i32, u8> = HashMap::new();
            for i in 0..pr {
                for j in 0..pc {
                    let (ch, v) = (pat[i][j], board[r + i][c + j]);
                    if ch.is_ascii_digit() {
                        if v != (ch - b'0') as i32 {
                            return false;
                        }
                        continue;
                    }
                    if !letter_to_digit.contains_key(&ch) && !digit_to_letter.contains_key(&v) {
                        letter_to_digit.insert(ch, v);
                        digit_to_letter.insert(v, ch);
                    } else if letter_to_digit.get(&ch) != Some(&v) {
                        return false;
                    }
                }
            }
            true
        };

        if pr > rows || pc > cols {
            return vec![-1, -1];
        }
        for r in 0..=rows - pr {
            for c in 0..=cols - pc {
                if matches(r, c) {
                    return vec![r as i32, c as i32];
                }
            }
        }
        vec![-1, -1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} board
     * @param {string[]} pattern
     * @return {number[]}
     */
    findPattern(board: number[][], pattern: string[]): number[] {
        const R = board.length;
        const C = board[0].length;
        const pr = pattern.length;
        const pc = pattern[0].length;
        const isDigit = (ch: string): boolean => ch >= '0' && ch <= '9';

        const matches = (r: number, c: number): boolean => {
            const letterToDigit = new Map<string, number>();
            const digitToLetter = new Map<number, string>();
            for (let i = 0; i < pr; i++) {
                for (let j = 0; j < pc; j++) {
                    const ch = pattern[i][j];
                    const v = board[r + i][c + j];
                    if (isDigit(ch)) {
                        if (v !== Number(ch)) {
                            return false;
                        }
                        continue;
                    }
                    if (!letterToDigit.has(ch) && !digitToLetter.has(v)) {
                        letterToDigit.set(ch, v);
                        digitToLetter.set(v, ch);
                    } else if (letterToDigit.get(ch) !== v) {
                        return false;
                    }
                }
            }
            return true;
        };

        for (let r = 0; r + pr <= R; r++) {
            for (let c = 0; c + pc <= C; c++) {
                if (matches(r, c)) {
                    return [r, c];
                }
            }
        }
        return [-1, -1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R * C * r * c)$
- Space complexity: $O(1)$, since at most $26$ letters and $10$ digits are stored.

> Where $R \times C$ is the size of $board$ and $r \times c$ is the size of $pattern$.

---

## 2. Array

### Intuition

Since `pattern` only contains lowercase English letters (`'a'`–`'z'`) and `board` only contains single digits (`0`–`9`), the two hash maps in `matches` hold at most $26$ letters and $10$ digits. Replacing them with fixed-size integer arrays initialized to `-1` avoids hashing and dynamic allocation overhead on every candidate position while preserving the exact same matching logic.

### Algorithm

1. Let `R`, `C` be the dimensions of `board` and `pr`, `pc` be the dimensions of `pattern`.
2. In `matches(r, c)`, initialize `letterToDigit` of size `26` and `digitToLetter` of size `10`, both filled with `-1` to mark unmapped entries.
3. For each cell `(i, j)` in `pattern`, let `ch = pattern[i][j]` and `v = board[r + i][c + j]`:
    - If `ch` is a digit, return `false` if `v` does not equal its numeric value; otherwise continue.
    - Compute `x = ch - 'a'`. If `letterToDigit[x] == -1` and `digitToLetter[v] == -1`, set `letterToDigit[x] = v` and `digitToLetter[v] = x`.
    - Otherwise, if `letterToDigit[x] != v`, return `false`.
4. Scan all valid top-left positions `(r, c)` with `0 <= r <= R - pr` and `0 <= c <= C - pc` in row-major order, returning the first `[r, c]` where `matches(r, c)` is `true`, or `[-1, -1]` if none match.

::tabs-start

```python
class Solution:
    def findPattern(self, board: List[List[int]], pattern: List[str]) -> List[int]:
        R, C = len(board), len(board[0])
        pr, pc = len(pattern), len(pattern[0])

        def matches(r, c):
            letterToDigit = [-1] * 26
            digitToLetter = [-1] * 10
            for i in range(pr):
                for j in range(pc):
                    ch, v = pattern[i][j], board[r + i][c + j]
                    if ch.isdigit():
                        if v != int(ch):
                            return False
                        continue
                    x = ord(ch) - ord('a')
                    if letterToDigit[x] == -1 and digitToLetter[v] == -1:
                        letterToDigit[x] = v
                        digitToLetter[v] = x
                    elif letterToDigit[x] != v:
                        return False
            return True

        for r in range(R - pr + 1):
            for c in range(C - pc + 1):
                if matches(r, c):
                    return [r, c]
        return [-1, -1]
```

```java
public class Solution {
    public int[] findPattern(int[][] board, String[] pattern) {
        int R = board.length, C = board[0].length;
        int pr = pattern.length, pc = pattern[0].length();

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (matches(board, pattern, r, c)) {
                    return new int[] { r, c };
                }
            }
        }
        return new int[] { -1, -1 };
    }

    private boolean matches(int[][] board, String[] pattern, int r, int c) {
        int[] letterToDigit = new int[26];
        int[] digitToLetter = new int[10];
        Arrays.fill(letterToDigit, -1);
        Arrays.fill(digitToLetter, -1);
        for (int i = 0; i < pattern.length; i++) {
            for (int j = 0; j < pattern[0].length(); j++) {
                char ch = pattern[i].charAt(j);
                int v = board[r + i][c + j];
                if (Character.isDigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                int x = ch - 'a';
                if (letterToDigit[x] == -1 && digitToLetter[v] == -1) {
                    letterToDigit[x] = v;
                    digitToLetter[v] = x;
                } else if (letterToDigit[x] != v) {
                    return false;
                }
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findPattern(vector<vector<int>>& board, vector<string>& pattern) {
        int R = board.size(), C = board[0].size();
        int pr = pattern.size(), pc = pattern[0].size();

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (matches(board, pattern, r, c)) {
                    return {r, c};
                }
            }
        }
        return {-1, -1};
    }

private:
    bool matches(vector<vector<int>>& board, vector<string>& pattern, int r, int c) {
        vector<int> letterToDigit(26, -1), digitToLetter(10, -1);
        for (int i = 0; i < pattern.size(); i++) {
            for (int j = 0; j < pattern[0].size(); j++) {
                char ch = pattern[i][j];
                int v = board[r + i][c + j];
                if (isdigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                int x = ch - 'a';
                if (letterToDigit[x] == -1 && digitToLetter[v] == -1) {
                    letterToDigit[x] = v;
                    digitToLetter[v] = x;
                } else if (letterToDigit[x] != v) {
                    return false;
                }
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} board
     * @param {string[]} pattern
     * @return {number[]}
     */
    findPattern(board, pattern) {
        const R = board.length;
        const C = board[0].length;
        const pr = pattern.length;
        const pc = pattern[0].length;
        const isDigit = (ch) => ch >= '0' && ch <= '9';

        const matches = (r, c) => {
            const letterToDigit = new Array(26).fill(-1);
            const digitToLetter = new Array(10).fill(-1);
            for (let i = 0; i < pr; i++) {
                for (let j = 0; j < pc; j++) {
                    const ch = pattern[i][j];
                    const v = board[r + i][c + j];
                    if (isDigit(ch)) {
                        if (v !== Number(ch)) {
                            return false;
                        }
                        continue;
                    }
                    const x = ch.charCodeAt(0) - 97;
                    if (letterToDigit[x] === -1 && digitToLetter[v] === -1) {
                        letterToDigit[x] = v;
                        digitToLetter[v] = x;
                    } else if (letterToDigit[x] !== v) {
                        return false;
                    }
                }
            }
            return true;
        };

        for (let r = 0; r + pr <= R; r++) {
            for (let c = 0; c + pc <= C; c++) {
                if (matches(r, c)) {
                    return [r, c];
                }
            }
        }
        return [-1, -1];
    }
}
```

```csharp
public class Solution {
    public int[] FindPattern(int[][] board, string[] pattern) {
        int R = board.Length, C = board[0].Length;
        int pr = pattern.Length, pc = pattern[0].Length;

        for (int r = 0; r + pr <= R; r++) {
            for (int c = 0; c + pc <= C; c++) {
                if (Matches(board, pattern, r, c)) {
                    return new int[] { r, c };
                }
            }
        }
        return new int[] { -1, -1 };
    }

    private bool Matches(int[][] board, string[] pattern, int r, int c) {
        int[] letterToDigit = new int[26];
        int[] digitToLetter = new int[10];
        Array.Fill(letterToDigit, -1);
        Array.Fill(digitToLetter, -1);
        for (int i = 0; i < pattern.Length; i++) {
            for (int j = 0; j < pattern[0].Length; j++) {
                char ch = pattern[i][j];
                int v = board[r + i][c + j];
                if (char.IsDigit(ch)) {
                    if (v != ch - '0') {
                        return false;
                    }
                    continue;
                }
                int x = ch - 'a';
                if (letterToDigit[x] == -1 && digitToLetter[v] == -1) {
                    letterToDigit[x] = v;
                    digitToLetter[v] = x;
                } else if (letterToDigit[x] != v) {
                    return false;
                }
            }
        }
        return true;
    }
}
```

```go
func findPattern(board [][]int, pattern []string) []int {
    R, C := len(board), len(board[0])
    pr, pc := len(pattern), len(pattern[0])

    matches := func(r, c int) bool {
        var letterToDigit [26]int
        var digitToLetter [10]int
        for k := range letterToDigit {
            letterToDigit[k] = -1
        }
        for k := range digitToLetter {
            digitToLetter[k] = -1
        }
        for i := 0; i < pr; i++ {
            for j := 0; j < pc; j++ {
                ch, v := pattern[i][j], board[r+i][c+j]
                if ch >= '0' && ch <= '9' {
                    if v != int(ch-'0') {
                        return false
                    }
                    continue
                }
                x := int(ch - 'a')
                if letterToDigit[x] == -1 && digitToLetter[v] == -1 {
                    letterToDigit[x] = v
                    digitToLetter[v] = x
                } else if letterToDigit[x] != v {
                    return false
                }
            }
        }
        return true
    }

    for r := 0; r+pr <= R; r++ {
        for c := 0; c+pc <= C; c++ {
            if matches(r, c) {
                return []int{r, c}
            }
        }
    }
    return []int{-1, -1}
}
```

```kotlin
class Solution {
    fun findPattern(board: Array<IntArray>, pattern: Array<String>): IntArray {
        val R = board.size
        val C = board[0].size
        val pr = pattern.size
        val pc = pattern[0].length

        fun matches(r: Int, c: Int): Boolean {
            val letterToDigit = IntArray(26) { -1 }
            val digitToLetter = IntArray(10) { -1 }
            for (i in 0 until pr) {
                for (j in 0 until pc) {
                    val ch = pattern[i][j]
                    val v = board[r + i][c + j]
                    if (ch.isDigit()) {
                        if (v != ch - '0') {
                            return false
                        }
                        continue
                    }
                    val x = ch - 'a'
                    if (letterToDigit[x] == -1 && digitToLetter[v] == -1) {
                        letterToDigit[x] = v
                        digitToLetter[v] = x
                    } else if (letterToDigit[x] != v) {
                        return false
                    }
                }
            }
            return true
        }

        for (r in 0..R - pr) {
            for (c in 0..C - pc) {
                if (matches(r, c)) {
                    return intArrayOf(r, c)
                }
            }
        }
        return intArrayOf(-1, -1)
    }
}
```

```swift
class Solution {
    func findPattern(_ board: [[Int]], _ pattern: [String]) -> [Int] {
        let R = board.count
        let C = board[0].count
        let pat = pattern.map { Array($0.utf8).map { Int($0) } }
        let pr = pat.count
        let pc = pat[0].count

        func matches(_ r: Int, _ c: Int) -> Bool {
            var letterToDigit = [Int](repeating: -1, count: 26)
            var digitToLetter = [Int](repeating: -1, count: 10)
            for i in 0..<pr {
                for j in 0..<pc {
                    let ch = pat[i][j]
                    let v = board[r + i][c + j]
                    if ch >= 48 && ch <= 57 {
                        if v != ch - 48 {
                            return false
                        }
                        continue
                    }
                    let x = ch - 97
                    if letterToDigit[x] == -1 && digitToLetter[v] == -1 {
                        letterToDigit[x] = v
                        digitToLetter[v] = x
                    } else if letterToDigit[x] != v {
                        return false
                    }
                }
            }
            return true
        }

        if pr > R || pc > C {
            return [-1, -1]
        }
        for r in 0...(R - pr) {
            for c in 0...(C - pc) {
                if matches(r, c) {
                    return [r, c]
                }
            }
        }
        return [-1, -1]
    }
}
```

```rust
impl Solution {
    pub fn find_pattern(board: Vec<Vec<i32>>, pattern: Vec<String>) -> Vec<i32> {
        let (rows, cols) = (board.len(), board[0].len());
        let pat: Vec<&[u8]> = pattern.iter().map(|s| s.as_bytes()).collect();
        let (pr, pc) = (pat.len(), pat[0].len());

        let matches = |r: usize, c: usize| -> bool {
            let mut letter_to_digit = [-1i32; 26];
            let mut digit_to_letter = [-1i32; 10];
            for i in 0..pr {
                for j in 0..pc {
                    let (ch, v) = (pat[i][j], board[r + i][c + j]);
                    if ch.is_ascii_digit() {
                        if v != (ch - b'0') as i32 {
                            return false;
                        }
                        continue;
                    }
                    let x = (ch - b'a') as usize;
                    if letter_to_digit[x] == -1 && digit_to_letter[v as usize] == -1 {
                        letter_to_digit[x] = v;
                        digit_to_letter[v as usize] = x as i32;
                    } else if letter_to_digit[x] != v {
                        return false;
                    }
                }
            }
            true
        };

        if pr > rows || pc > cols {
            return vec![-1, -1];
        }
        for r in 0..=rows - pr {
            for c in 0..=cols - pc {
                if matches(r, c) {
                    return vec![r as i32, c as i32];
                }
            }
        }
        vec![-1, -1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} board
     * @param {string[]} pattern
     * @return {number[]}
     */
    findPattern(board: number[][], pattern: string[]): number[] {
        const R = board.length;
        const C = board[0].length;
        const pr = pattern.length;
        const pc = pattern[0].length;
        const isDigit = (ch: string): boolean => ch >= '0' && ch <= '9';

        const matches = (r: number, c: number): boolean => {
            const letterToDigit: number[] = new Array(26).fill(-1);
            const digitToLetter: number[] = new Array(10).fill(-1);
            for (let i = 0; i < pr; i++) {
                for (let j = 0; j < pc; j++) {
                    const ch = pattern[i][j];
                    const v = board[r + i][c + j];
                    if (isDigit(ch)) {
                        if (v !== Number(ch)) {
                            return false;
                        }
                        continue;
                    }
                    const x = ch.charCodeAt(0) - 97;
                    if (letterToDigit[x] === -1 && digitToLetter[v] === -1) {
                        letterToDigit[x] = v;
                        digitToLetter[v] = x;
                    } else if (letterToDigit[x] !== v) {
                        return false;
                    }
                }
            }
            return true;
        };

        for (let r = 0; r + pr <= R; r++) {
            for (let c = 0; c + pc <= C; c++) {
                if (matches(r, c)) {
                    return [r, c];
                }
            }
        }
        return [-1, -1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(R * C * r * c)$
- Space complexity: $O(1)$

> Where $R \times C$ is the size of $board$ and $r \times c$ is the size of $pattern$.

---

## Common Pitfalls

### Checking Only One Direction of the Mapping

Tracking only `letterToDigit` allows two distinct letters to map to the same digit (for instance, mapping both `'a'` and `'b'` to `2`). Always maintain the reverse lookup `digitToLetter` so that each digit can be claimed by at most one letter.

### Initializing Fixed Lookup Arrays to Zero

Both `0` (a valid board digit) and `0` (the index for `'a'`) are valid mapped values. Initializing `letterToDigit` or `digitToLetter` to `0` causes false collisions whenever `'a'` or digit `0` appears; always use `-1` as the unmapped sentinel.

### Incorrect Loop Bounds or Unsigned Underflow When Pattern Exceeds Board

Valid top-left corners span `0 <= r <= R - pr` and `0 <= c <= C - pc`, inclusive; using strict `<` skips the last valid row or column. In addition, `pattern` can be larger than `board`, so languages with unsigned lengths (such as Rust) or inclusive ranges (such as Swift) must guard against `pr > R || pc > C` before subtracting.
