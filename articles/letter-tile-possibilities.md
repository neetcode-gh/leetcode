## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring permutations of subsets recursively and undoing choices upon return
- **Frequency Counting** - Representing multisets of uppercase letters with a fixed 26-element array
- **Dynamic Programming & Combinatorics** - Counting interleaved sequences using binomial coefficients

---

## 1. Backtracking (Hash Set)

### Intuition

Because `tiles.length <= 7`, there are at most $\sum_{k=1}^{7} \frac{7!}{(7-k)!} = 13{,}699$ possible ordered tile selections. The most direct approach generates every non-empty sequence by picking unused tiles one by one via backtracking and inserts each formed string into a hash set to automatically discard duplicates caused by identical letters.

### Algorithm

1. Maintain a `used` boolean array of length `n`, a `seen` hash set of strings, and the current string `path`.
2. Define `dfs()`:
    - For each index `i` from `0` to `n - 1`:
        - If `used[i]` is `true`, skip it.
        - Mark `used[i] = true`, append `tiles[i]` to `path`, and insert `path` into `seen`.
        - Recurse with `dfs()`.
        - Remove the last character from `path` and set `used[i] = false`.
3. Call `dfs()` and return `seen.size()`.

::tabs-start

```python
class Solution:
    def numTilePossibilities(self, tiles: str) -> int:
        n = len(tiles)
        used = [False] * n
        seen = set()
        path = []

        def dfs() -> None:
            for i in range(n):
                if used[i]:
                    continue
                used[i] = True
                path.append(tiles[i])
                seen.add("".join(path))
                dfs()
                path.pop()
                used[i] = False

        dfs()
        return len(seen)
```

```java
class Solution {
    public int numTilePossibilities(String tiles) {
        int n = tiles.length();
        boolean[] used = new boolean[n];
        Set<String> seen = new HashSet<>();
        StringBuilder path = new StringBuilder();
        dfs(tiles, used, path, seen);
        return seen.size();
    }

    private void dfs(String tiles, boolean[] used, StringBuilder path, Set<String> seen) {
        for (int i = 0; i < tiles.length(); i++) {
            if (used[i]) {
                continue;
            }
            used[i] = true;
            path.append(tiles.charAt(i));
            seen.add(path.toString());
            dfs(tiles, used, path, seen);
            path.deleteCharAt(path.length() - 1);
            used[i] = false;
        }
    }
}
```

```cpp
class Solution {
public:
    int numTilePossibilities(string tiles) {
        int n = tiles.size();
        vector<bool> used(n, false);
        unordered_set<string> seen;
        string path;

        auto dfs = [&](auto&& self) -> void {
            for (int i = 0; i < n; i++) {
                if (used[i]) {
                    continue;
                }
                used[i] = true;
                path.push_back(tiles[i]);
                seen.insert(path);
                self(self);
                path.pop_back();
                used[i] = false;
            }
        };

        dfs(dfs);
        return seen.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles) {
        const n = tiles.length;
        const used = new Array(n).fill(false);
        const seen = new Set();

        const dfs = path => {
            for (let i = 0; i < n; i++) {
                if (used[i]) continue;
                used[i] = true;
                const next = path + tiles[i];
                seen.add(next);
                dfs(next);
                used[i] = false;
            }
        };

        dfs('');
        return seen.size;
    }
}
```

```csharp
public class Solution {
    public int NumTilePossibilities(string tiles) {
        int n = tiles.Length;
        bool[] used = new bool[n];
        var seen = new HashSet<string>();
        var path = new StringBuilder();

        void Dfs() {
            for (int i = 0; i < n; i++) {
                if (used[i]) continue;
                used[i] = true;
                path.Append(tiles[i]);
                seen.Add(path.ToString());
                Dfs();
                path.Length--;
                used[i] = false;
            }
        }

        Dfs();
        return seen.Count;
    }
}
```

```go
func numTilePossibilities(tiles string) int {
    n := len(tiles)
    used := make([]bool, n)
    seen := make(map[string]struct{})
    path := make([]byte, 0, n)

    var dfs func()
    dfs = func() {
        for i := 0; i < n; i++ {
            if used[i] {
                continue
            }
            used[i] = true
            path = append(path, tiles[i])
            seen[string(path)] = struct{}{}
            dfs()
            path = path[:len(path)-1]
            used[i] = false
        }
    }

    dfs()
    return len(seen)
}
```

```kotlin
class Solution {
    fun numTilePossibilities(tiles: String): Int {
        val n = tiles.length
        val used = BooleanArray(n)
        val seen = HashSet<String>()
        val path = StringBuilder()

        fun dfs() {
            for (i in 0 until n) {
                if (used[i]) continue
                used[i] = true
                path.append(tiles[i])
                seen.add(path.toString())
                dfs()
                path.deleteCharAt(path.length - 1)
                used[i] = false
            }
        }

        dfs()
        return seen.size
    }
}
```

```swift
class Solution {
    func numTilePossibilities(_ tiles: String) -> Int {
        let chars = Array(tiles)
        let n = chars.count
        var used = Array(repeating: false, count: n)
        var seen = Set<String>()
        var path = [Character]()

        func dfs() {
            for i in 0..<n {
                if used[i] { continue }
                used[i] = true
                path.append(chars[i])
                seen.insert(String(path))
                dfs()
                path.removeLast()
                used[i] = false
            }
        }

        dfs()
        return seen.count
    }
}
```

```rust
impl Solution {
    pub fn num_tile_possibilities(tiles: String) -> i32 {
        let chars: Vec<char> = tiles.chars().collect();
        let n = chars.len();
        let mut used = vec![false; n];
        let mut seen = HashSet::new();
        let mut path = String::with_capacity(n);

        fn dfs(
            chars: &[char],
            used: &mut [bool],
            path: &mut String,
            seen: &mut HashSet<String>,
        ) {
            for i in 0..chars.len() {
                if used[i] {
                    continue;
                }
                used[i] = true;
                path.push(chars[i]);
                seen.insert(path.clone());
                dfs(chars, used, path, seen);
                path.pop();
                used[i] = false;
            }
        }

        dfs(&chars, &mut used, &mut path, &mut seen);
        seen.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles: string): number {
        const n = tiles.length;
        const used = new Array<boolean>(n).fill(false);
        const seen = new Set<string>();

        const dfs = (path: string): void => {
            for (let i = 0; i < n; i++) {
                if (used[i]) continue;
                used[i] = true;
                const next = path + tiles[i];
                seen.add(next);
                dfs(next);
                used[i] = false;
            }
        };

        dfs('');
        return seen.size;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot n!)$
- Space complexity: $O(n \cdot n!)$

> Where $n$ is the length of `tiles`. At most $O(n!)$ sequences are generated, each up to length $n$ when copied and stored in the hash set.

---

## 2. Frequency Counting + Backtracking

### Intuition

Two copies of the same letter are interchangeable, so branching on tile indices wastes work exploring identical prefixes and requires a hash set to deduplicate them.

Instead, count how many times each of the 26 uppercase letters appears in `tiles`. At each position in the sequence, we try choosing each distinct letter whose remaining count is positive. Picking a letter forms one new distinct sequence immediately (`+1`) plus every valid continuation returned by the recursive call. Because each position tries each letter at most once, every generated sequence is guaranteed to be unique — no hash set or string construction is needed.

### Algorithm

1. Build an integer frequency array `counts` of size `26` from `tiles`.
2. Define `dfs()`:
    - Initialize `total = 0`.
    - For `i` from `0` to `25`:
        - If `counts[i] > 0`:
            - Decrement `counts[i]`.
            - Add `1 + dfs()` to `total`.
            - Restore `counts[i]`.
    - Return `total`.
3. Return `dfs()`.

::tabs-start

```python
class Solution:
    def numTilePossibilities(self, tiles: str) -> int:
        counts = [0] * 26
        for c in tiles:
            counts[ord(c) - ord("A")] += 1

        def dfs() -> int:
            total = 0
            for i in range(26):
                if counts[i] > 0:
                    counts[i] -= 1
                    total += 1 + dfs()
                    counts[i] += 1
            return total

        return dfs()
```

```java
class Solution {
    public int numTilePossibilities(String tiles) {
        int[] counts = new int[26];
        for (char c : tiles.toCharArray()) {
            counts[c - 'A']++;
        }
        return dfs(counts);
    }

    private int dfs(int[] counts) {
        int total = 0;
        for (int i = 0; i < 26; i++) {
            if (counts[i] > 0) {
                counts[i]--;
                total += 1 + dfs(counts);
                counts[i]++;
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int numTilePossibilities(string tiles) {
        int counts[26] = {0};
        for (char c : tiles) {
            counts[c - 'A']++;
        }

        auto dfs = [&](auto&& self) -> int {
            int total = 0;
            for (int i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    counts[i]--;
                    total += 1 + self(self);
                    counts[i]++;
                }
            }
            return total;
        };

        return dfs(dfs);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles) {
        const counts = new Array(26).fill(0);
        for (const c of tiles) {
            counts[c.charCodeAt(0) - 65]++;
        }

        const dfs = () => {
            let total = 0;
            for (let i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    counts[i]--;
                    total += 1 + dfs();
                    counts[i]++;
                }
            }
            return total;
        };

        return dfs();
    }
}
```

```csharp
public class Solution {
    public int NumTilePossibilities(string tiles) {
        int[] counts = new int[26];
        foreach (char c in tiles) {
            counts[c - 'A']++;
        }

        int Dfs() {
            int total = 0;
            for (int i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    counts[i]--;
                    total += 1 + Dfs();
                    counts[i]++;
                }
            }
            return total;
        }

        return Dfs();
    }
}
```

```go
func numTilePossibilities(tiles string) int {
    var counts [26]int
    for i := 0; i < len(tiles); i++ {
        counts[tiles[i]-'A']++
    }

    var dfs func() int
    dfs = func() int {
        total := 0
        for i := 0; i < 26; i++ {
            if counts[i] > 0 {
                counts[i]--
                total += 1 + dfs()
                counts[i]++
            }
        }
        return total
    }

    return dfs()
}
```

```kotlin
class Solution {
    fun numTilePossibilities(tiles: String): Int {
        val counts = IntArray(26)
        for (c in tiles) {
            counts[c - 'A']++
        }

        fun dfs(): Int {
            var total = 0
            for (i in 0 until 26) {
                if (counts[i] > 0) {
                    counts[i]--
                    total += 1 + dfs()
                    counts[i]++
                }
            }
            return total
        }

        return dfs()
    }
}
```

```swift
class Solution {
    func numTilePossibilities(_ tiles: String) -> Int {
        var counts = Array(repeating: 0, count: 26)
        for b in tiles.utf8 {
            counts[Int(b) - 65] += 1
        }

        func dfs() -> Int {
            var total = 0
            for i in 0..<26 {
                if counts[i] > 0 {
                    counts[i] -= 1
                    total += 1 + dfs()
                    counts[i] += 1
                }
            }
            return total
        }

        return dfs()
    }
}
```

```rust
impl Solution {
    pub fn num_tile_possibilities(tiles: String) -> i32 {
        let mut counts = [0; 26];
        for b in tiles.bytes() {
            counts[(b - b'A') as usize] += 1;
        }

        fn dfs(counts: &mut [i32; 26]) -> i32 {
            let mut total = 0;
            for i in 0..26 {
                if counts[i] > 0 {
                    counts[i] -= 1;
                    total += 1 + dfs(counts);
                    counts[i] += 1;
                }
            }
            total
        }

        dfs(&mut counts)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles: string): number {
        const counts = new Array<number>(26).fill(0);
        for (const c of tiles) {
            counts[c.charCodeAt(0) - 65]++;
        }

        const dfs = (): number => {
            let total = 0;
            for (let i = 0; i < 26; i++) {
                if (counts[i] > 0) {
                    counts[i]--;
                    total += 1 + dfs();
                    counts[i]++;
                }
            }
            return total;
        };

        return dfs();
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n!)$
- Space complexity: $O(n)$

> Where $n$ is the length of `tiles`. The recursion depth is at most $n$, and the frequency array uses $O(1)$ space (26 letters).

---

## 3. Dynamic Programming (Combinatorics)

### Intuition

Instead of enumerating every sequence explicitly, we can count them in polynomial time by processing one distinct letter at a time. Let `dp[length]` be the number of distinct sequences of length `length` that can be formed using the distinct letters seen so far, starting with `dp[0] = 1` (the empty sequence).

When introducing a new letter with frequency `c`, we can insert `take` copies (`1 <= take <= c`) of this letter into any existing sequence of length `length` to produce a sequence of length `length + take`. Choosing which `take` positions out of `length + take` hold the new letter can be done in $\binom{\text{length} + \text{take}}{\text{take}}$ ways. Iterating `length` downward ensures each letter is combined only with states from previous letters, and summing `dp[1..n]` gives all non-empty distinct sequences.

### Algorithm

1. Count the frequency of each uppercase letter in `counts[26]` and precompute factorials `fact[0..n]`.
2. Initialize `dp` of size `n + 1` with `dp[0] = 1`, and set `curLen = 0`.
3. For each frequency `c > 0` in `counts`:
    - For `length` from `curLen` down to `0`:
        - For `take` from `1` to `c`:
            - Compute `ways = fact[length + take] / (fact[take] * fact[length])`.
            - Add `dp[length] * ways` to `dp[length + take]`.
    - Increment `curLen` by `c`.
4. Return the sum of `dp[1]` through `dp[n]`.

::tabs-start

```python
class Solution:
    def numTilePossibilities(self, tiles: str) -> int:
        n = len(tiles)
        counts = [0] * 26
        for c in tiles:
            counts[ord(c) - ord("A")] += 1

        fact = [1] * (n + 1)
        for i in range(1, n + 1):
            fact[i] = fact[i - 1] * i

        dp = [0] * (n + 1)
        dp[0] = 1
        cur_len = 0

        for c in counts:
            if c == 0:
                continue
            for length in range(cur_len, -1, -1):
                if dp[length] == 0:
                    continue
                for take in range(1, c + 1):
                    ways = fact[length + take] // (fact[take] * fact[length])
                    dp[length + take] += dp[length] * ways
            cur_len += c

        return sum(dp[1:])
```

```java
class Solution {
    public int numTilePossibilities(String tiles) {
        int n = tiles.length();
        int[] counts = new int[26];
        for (char c : tiles.toCharArray()) {
            counts[c - 'A']++;
        }

        int[] fact = new int[n + 1];
        fact[0] = 1;
        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        int[] dp = new int[n + 1];
        dp[0] = 1;
        int curLen = 0;

        for (int c : counts) {
            if (c == 0) {
                continue;
            }
            for (int length = curLen; length >= 0; length--) {
                if (dp[length] == 0) {
                    continue;
                }
                for (int take = 1; take <= c; take++) {
                    int ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            curLen += c;
        }

        int total = 0;
        for (int length = 1; length <= n; length++) {
            total += dp[length];
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int numTilePossibilities(string tiles) {
        int n = tiles.size();
        int counts[26] = {0};
        for (char c : tiles) {
            counts[c - 'A']++;
        }

        vector<int> fact(n + 1, 1);
        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        vector<int> dp(n + 1, 0);
        dp[0] = 1;
        int curLen = 0;

        for (int c : counts) {
            if (c == 0) {
                continue;
            }
            for (int length = curLen; length >= 0; length--) {
                if (dp[length] == 0) {
                    continue;
                }
                for (int take = 1; take <= c; take++) {
                    int ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            curLen += c;
        }

        int total = 0;
        for (int length = 1; length <= n; length++) {
            total += dp[length];
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles) {
        const n = tiles.length;
        const counts = new Array(26).fill(0);
        for (const c of tiles) {
            counts[c.charCodeAt(0) - 65]++;
        }

        const fact = new Array(n + 1).fill(1);
        for (let i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        const dp = new Array(n + 1).fill(0);
        dp[0] = 1;
        let curLen = 0;

        for (const c of counts) {
            if (c === 0) continue;
            for (let length = curLen; length >= 0; length--) {
                if (dp[length] === 0) continue;
                for (let take = 1; take <= c; take++) {
                    const ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            curLen += c;
        }

        let total = 0;
        for (let length = 1; length <= n; length++) {
            total += dp[length];
        }
        return total;
    }
}
```

```csharp
public class Solution {
    public int NumTilePossibilities(string tiles) {
        int n = tiles.Length;
        int[] counts = new int[26];
        foreach (char c in tiles) {
            counts[c - 'A']++;
        }

        int[] fact = new int[n + 1];
        fact[0] = 1;
        for (int i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        int[] dp = new int[n + 1];
        dp[0] = 1;
        int curLen = 0;

        foreach (int c in counts) {
            if (c == 0) continue;
            for (int length = curLen; length >= 0; length--) {
                if (dp[length] == 0) continue;
                for (int take = 1; take <= c; take++) {
                    int ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            curLen += c;
        }

        int total = 0;
        for (int length = 1; length <= n; length++) {
            total += dp[length];
        }
        return total;
    }
}
```

```go
func numTilePossibilities(tiles string) int {
    n := len(tiles)
    var counts [26]int
    for i := 0; i < n; i++ {
        counts[tiles[i]-'A']++
    }

    fact := make([]int, n+1)
    fact[0] = 1
    for i := 1; i <= n; i++ {
        fact[i] = fact[i-1] * i
    }

    dp := make([]int, n+1)
    dp[0] = 1
    curLen := 0

    for _, c := range counts {
        if c == 0 {
            continue
        }
        for length := curLen; length >= 0; length-- {
            if dp[length] == 0 {
                continue
            }
            for take := 1; take <= c; take++ {
                ways := fact[length+take] / (fact[take] * fact[length])
                dp[length+take] += dp[length] * ways
            }
        }
        curLen += c
    }

    total := 0
    for length := 1; length <= n; length++ {
        total += dp[length]
    }
    return total
}
```

```kotlin
class Solution {
    fun numTilePossibilities(tiles: String): Int {
        val n = tiles.length
        val counts = IntArray(26)
        for (c in tiles) {
            counts[c - 'A']++
        }

        val fact = IntArray(n + 1)
        fact[0] = 1
        for (i in 1..n) {
            fact[i] = fact[i - 1] * i
        }

        val dp = IntArray(n + 1)
        dp[0] = 1
        var curLen = 0

        for (c in counts) {
            if (c == 0) continue
            for (length in curLen downTo 0) {
                if (dp[length] == 0) continue
                for (take in 1..c) {
                    val ways = fact[length + take] / (fact[take] * fact[length])
                    dp[length + take] += dp[length] * ways
                }
            }
            curLen += c
        }

        var total = 0
        for (length in 1..n) {
            total += dp[length]
        }
        return total
    }
}
```

```swift
class Solution {
    func numTilePossibilities(_ tiles: String) -> Int {
        let n = tiles.utf8.count
        var counts = Array(repeating: 0, count: 26)
        for b in tiles.utf8 {
            counts[Int(b) - 65] += 1
        }

        var fact = Array(repeating: 1, count: n + 1)
        for i in 1...n {
            fact[i] = fact[i - 1] * i
        }

        var dp = Array(repeating: 0, count: n + 1)
        dp[0] = 1
        var curLen = 0

        for c in counts where c > 0 {
            for length in stride(from: curLen, through: 0, by: -1) {
                if dp[length] == 0 { continue }
                for take in 1...c {
                    let ways = fact[length + take] / (fact[take] * fact[length])
                    dp[length + take] += dp[length] * ways
                }
            }
            curLen += c
        }

        var total = 0
        for length in 1...n {
            total += dp[length]
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn num_tile_possibilities(tiles: String) -> i32 {
        let n = tiles.len();
        let mut counts = [0usize; 26];
        for b in tiles.bytes() {
            counts[(b - b'A') as usize] += 1;
        }

        let mut fact = vec![1i32; n + 1];
        for i in 1..=n {
            fact[i] = fact[i - 1] * i as i32;
        }

        let mut dp = vec![0i32; n + 1];
        dp[0] = 1;
        let mut cur_len = 0;

        for c in counts {
            if c == 0 {
                continue;
            }
            for length in (0..=cur_len).rev() {
                if dp[length] == 0 {
                    continue;
                }
                for take in 1..=c {
                    let ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            cur_len += c;
        }

        dp[1..].iter().sum()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} tiles
     * @return {number}
     */
    numTilePossibilities(tiles: string): number {
        const n = tiles.length;
        const counts = new Array<number>(26).fill(0);
        for (const c of tiles) {
            counts[c.charCodeAt(0) - 65]++;
        }

        const fact = new Array<number>(n + 1).fill(1);
        for (let i = 1; i <= n; i++) {
            fact[i] = fact[i - 1] * i;
        }

        const dp = new Array<number>(n + 1).fill(0);
        dp[0] = 1;
        let curLen = 0;

        for (const c of counts) {
            if (c === 0) continue;
            for (let length = curLen; length >= 0; length--) {
                if (dp[length] === 0) continue;
                for (let take = 1; take <= c; take++) {
                    const ways = fact[length + take] / (fact[take] * fact[length]);
                    dp[length + take] += dp[length] * ways;
                }
            }
            curLen += c;
        }

        let total = 0;
        for (let length = 1; length <= n; length++) {
            total += dp[length];
        }
        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `tiles`. Across all distinct letters, $\sum c_i = n$ and each letter updates at most $O(n \cdot c_i)$ states, giving $O(n \sum c_i) = O(n^2)$ total work.

---

## Common Pitfalls

### Counting the Empty String

The problem asks for **non-empty** sequences. In the frequency-counting DFS, adding `1 + dfs()` inside the loop counts only non-empty choices; similarly, in the DP approach, make sure to sum `dp[1..n]` and exclude `dp[0] = 1`.

### Overcounting Duplicate Letters

Treating identical tiles as distinct (for example, choosing the first `'A'` vs. the second `'A'` in `"AAB"`) generates duplicate strings. Either deduplicate using a hash set or branch on distinct letters using a frequency array.

### Updating DP Lengths in Forward Order

In the combinatorics DP approach, iterating `length` upward from `0` to `curLen` causes copies of the current letter to be added multiple times to the same sequence. Always iterate `length` downward from `curLen` to `0`.
