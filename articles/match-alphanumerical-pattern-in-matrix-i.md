## 1. Hash Map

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
