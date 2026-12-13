## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Interval Dynamic Programming** - Solving problems on subarrays or substrings by combining optimal solutions of smaller sub-intervals
- **String Periodicity** - Detecting whether a string is formed by repeating a smaller pattern (using string doubling or KMP)
- **KMP Failure Function (LPS Array)** - Computing the longest proper prefix that is also a suffix in linear time

---

## 1. Dynamic Programming (Top-Down)

### Intuition

For any substring `s[i..j]`, there are three ways to obtain its shortest valid encoding:

1. Leave it unencoded as `s[i..j]`. Note that any encoded form `k[...]` has length at least `4`, so substrings of length `4` or less can never be shortened by encoding.
2. Split it at some index `k` (`i <= k < j`) and concatenate the shortest encodings of `s[i..k]` and `s[k + 1..j]`.
3. Collapse the entire substring if it consists of a repeating pattern `pattern` repeated `cnt` times, forming `cnt[encode(pattern)]`.

To detect the shortest repeating period of a substring `sub`, we can search for `sub` inside `sub + sub` starting at index `1`. If the first match occurs at index `pos < len(sub)`, then `sub` is made of `len(sub) / pos` copies of `sub[0..pos - 1]`, and we recursively encode that base pattern. Memoizing results by `(i, j)` ensures each substring is solved only once.

### Algorithm

1. Create an `n x n` memoization table `memo` to cache the shortest encoding of every substring `s[i..j]`.
2. Define a recursive function `dfs(i, j)`:
   - If `memo[i][j]` is already computed, return it.
   - Let `sub = s[i..j]` and `length = j - i + 1`. If `length <= 4`, cache and return `sub`.
   - Initialize `best = sub`.
   - For each split point `k` from `i` to `j - 1`:
     - Compute `left = dfs(i, k)` and `right = dfs(k + 1, j)`.
     - If `len(left) + len(right) < len(best)`, update `best = left + right`.
   - Find the first occurrence `pos` of `sub` inside `sub + sub` starting from index `1`.
   - If `pos < length`, construct `candidate = str(length // pos) + "[" + dfs(i, i + pos - 1) + "]"` and update `best` if `candidate` is shorter.
   - Store `memo[i][j] = best` and return `best`.
3. Return `dfs(0, n - 1)`.

::tabs-start

```python
class Solution:
    def encode(self, s: str) -> str:
        n = len(s)
        memo = [[""] * n for _ in range(n)]

        def dfs(i: int, j: int) -> str:
            if memo[i][j]:
                return memo[i][j]

            sub = s[i : j + 1]
            length = j - i + 1
            if length <= 4:
                memo[i][j] = sub
                return sub

            best = sub
            for k in range(i, j):
                left = dfs(i, k)
                right = dfs(k + 1, j)
                if len(left) + len(right) < len(best):
                    best = left + right

            pos = (sub + sub).find(sub, 1)
            if pos < length:
                candidate = f"{length // pos}[{dfs(i, i + pos - 1)}]"
                if len(candidate) < len(best):
                    best = candidate

            memo[i][j] = best
            return best

        return dfs(0, n - 1)
```

```java
class Solution {
    public String encode(String s) {
        int n = s.length();
        String[][] memo = new String[n][n];
        return dfs(s, 0, n - 1, memo);
    }

    private String dfs(String s, int i, int j, String[][] memo) {
        if (memo[i][j] != null) {
            return memo[i][j];
        }

        String sub = s.substring(i, j + 1);
        int len = j - i + 1;
        if (len <= 4) {
            memo[i][j] = sub;
            return sub;
        }

        String best = sub;
        for (int k = i; k < j; k++) {
            String left = dfs(s, i, k, memo);
            String right = dfs(s, k + 1, j, memo);
            if (left.length() + right.length() < best.length()) {
                best = left + right;
            }
        }

        int pos = (sub + sub).indexOf(sub, 1);
        if (pos < len) {
            String candidate = (len / pos) + "[" + dfs(s, i, i + pos - 1, memo) + "]";
            if (candidate.length() < best.length()) {
                best = candidate;
            }
        }

        memo[i][j] = best;
        return best;
    }
}
```

```cpp
class Solution {
public:
    string encode(string s) {
        int n = s.size();
        vector<vector<string>> memo(n, vector<string>(n));
        return dfs(s, 0, n - 1, memo);
    }

private:
    string dfs(const string& s, int i, int j, vector<vector<string>>& memo) {
        if (!memo[i][j].empty()) {
            return memo[i][j];
        }

        int len = j - i + 1;
        string sub = s.substr(i, len);
        if (len <= 4) {
            return memo[i][j] = sub;
        }

        string best = sub;
        for (int k = i; k < j; k++) {
            string left = dfs(s, i, k, memo);
            string right = dfs(s, k + 1, j, memo);
            if (left.size() + right.size() < best.size()) {
                best = left + right;
            }
        }

        int pos = (sub + sub).find(sub, 1);
        if (pos < len) {
            string candidate = to_string(len / pos) + "[" + dfs(s, i, i + pos - 1, memo) + "]";
            if (candidate.size() < best.size()) {
                best = candidate;
            }
        }

        return memo[i][j] = best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s) {
        const n = s.length;
        const memo = Array.from({ length: n }, () => Array(n).fill(''));

        const dfs = (i, j) => {
            if (memo[i][j]) return memo[i][j];

            const len = j - i + 1;
            const sub = s.substring(i, j + 1);
            if (len <= 4) {
                memo[i][j] = sub;
                return sub;
            }

            let best = sub;
            for (let k = i; k < j; k++) {
                const left = dfs(i, k);
                const right = dfs(k + 1, j);
                if (left.length + right.length < best.length) {
                    best = left + right;
                }
            }

            const pos = (sub + sub).indexOf(sub, 1);
            if (pos < len) {
                const candidate =
                    Math.floor(len / pos) + '[' + dfs(i, i + pos - 1) + ']';
                if (candidate.length < best.length) {
                    best = candidate;
                }
            }

            memo[i][j] = best;
            return best;
        };

        return dfs(0, n - 1);
    }
}
```

```csharp
public class Solution {
    public string Encode(string s) {
        int n = s.Length;
        string[,] memo = new string[n, n];
        return Dfs(s, 0, n - 1, memo);
    }

    private string Dfs(string s, int i, int j, string[,] memo) {
        if (memo[i, j] != null) {
            return memo[i, j];
        }

        int len = j - i + 1;
        string sub = s.Substring(i, len);
        if (len <= 4) {
            memo[i, j] = sub;
            return sub;
        }

        string best = sub;
        for (int k = i; k < j; k++) {
            string left = Dfs(s, i, k, memo);
            string right = Dfs(s, k + 1, j, memo);
            if (left.Length + right.Length < best.Length) {
                best = left + right;
            }
        }

        int pos = (sub + sub).IndexOf(sub, 1);
        if (pos < len) {
            string candidate = (len / pos) + "[" + Dfs(s, i, i + pos - 1, memo) + "]";
            if (candidate.Length < best.Length) {
                best = candidate;
            }
        }

        memo[i, j] = best;
        return best;
    }
}
```

```go
func encode(s string) string {
    n := len(s)
    memo := make([][]string, n)
    for i := range memo {
        memo[i] = make([]string, n)
    }

    var dfs func(i, j int) string
    dfs = func(i, j int) string {
        if memo[i][j] != "" {
            return memo[i][j]
        }

        length := j - i + 1
        sub := s[i : j+1]
        if length <= 4 {
            memo[i][j] = sub
            return sub
        }

        best := sub
        for k := i; k < j; k++ {
            left := dfs(i, k)
            right := dfs(k+1, j)
            if len(left)+len(right) < len(best) {
                best = left + right
            }
        }

        doubled := sub + sub
        pos := strings.Index(doubled[1:], sub) + 1
        if pos < length {
            candidate := strconv.Itoa(length/pos) + "[" + dfs(i, i+pos-1) + "]"
            if len(candidate) < len(best) {
                best = candidate
            }
        }

        memo[i][j] = best
        return best
    }

    return dfs(0, n-1)
}
```

```kotlin
class Solution {
    fun encode(s: String): String {
        val n = s.length
        val memo = Array(n) { arrayOfNulls<String>(n) }

        fun dfs(i: Int, j: Int): String {
            memo[i][j]?.let { return it }

            val len = j - i + 1
            val sub = s.substring(i, j + 1)
            if (len <= 4) {
                memo[i][j] = sub
                return sub
            }

            var best = sub
            for (k in i until j) {
                val left = dfs(i, k)
                val right = dfs(k + 1, j)
                if (left.length + right.length < best.length) {
                    best = left + right
                }
            }

            val pos = (sub + sub).indexOf(sub, 1)
            if (pos < len) {
                val candidate = "${len / pos}[${dfs(i, i + pos - 1)}]"
                if (candidate.length < best.length) {
                    best = candidate
                }
            }

            memo[i][j] = best
            return best
        }

        return dfs(0, n - 1)
    }
}
```

```swift
class Solution {
    func encode(_ s: String) -> String {
        let chars = Array(s)
        let n = chars.count
        var memo = Array(repeating: Array(repeating: "", count: n), count: n)

        func findPeriod(_ i: Int, _ j: Int) -> Int {
            let len = j - i + 1
            for p in 1...(len / 2) where len % p == 0 {
                var ok = true
                for offset in p..<len {
                    if chars[i + offset] != chars[i + offset - p] {
                        ok = false
                        break
                    }
                }
                if ok { return p }
            }
            return len
        }

        func dfs(_ i: Int, _ j: Int) -> String {
            if !memo[i][j].isEmpty {
                return memo[i][j]
            }

            let len = j - i + 1
            let sub = String(chars[i...j])
            if len <= 4 {
                memo[i][j] = sub
                return sub
            }

            var best = sub
            for k in i..<j {
                let left = dfs(i, k)
                let right = dfs(k + 1, j)
                if left.count + right.count < best.count {
                    best = left + right
                }
            }

            let pos = findPeriod(i, j)
            if pos < len {
                let candidate = "\(len / pos)[\(dfs(i, i + pos - 1))]"
                if candidate.count < best.count {
                    best = candidate
                }
            }

            memo[i][j] = best
            return best
        }

        return dfs(0, n - 1)
    }
}
```

```rust
impl Solution {
    pub fn encode(s: String) -> String {
        let n = s.len();
        let mut memo = vec![vec![String::new(); n]; n];

        fn dfs(s: &str, i: usize, j: usize, memo: &mut Vec<Vec<String>>) -> String {
            if !memo[i][j].is_empty() {
                return memo[i][j].clone();
            }

            let len = j - i + 1;
            let sub = &s[i..=j];
            if len <= 4 {
                memo[i][j] = sub.to_string();
                return memo[i][j].clone();
            }

            let mut best = sub.to_string();
            for k in i..j {
                let left = dfs(s, i, k, memo);
                let right = dfs(s, k + 1, j, memo);
                if left.len() + right.len() < best.len() {
                    best = format!("{}{}", left, right);
                }
            }

            let doubled = format!("{}{}", sub, sub);
            let pos = doubled[1..].find(sub).unwrap() + 1;
            if pos < len {
                let pattern = dfs(s, i, i + pos - 1, memo);
                let candidate = format!("{}[{}]", len / pos, pattern);
                if candidate.len() < best.len() {
                    best = candidate;
                }
            }

            memo[i][j] = best.clone();
            best
        }

        dfs(&s, 0, n - 1, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s: string): string {
        const n = s.length;
        const memo: string[][] = Array.from({ length: n }, () =>
            Array(n).fill('')
        );

        const dfs = (i: number, j: number): string => {
            if (memo[i][j]) return memo[i][j];

            const len = j - i + 1;
            const sub = s.substring(i, j + 1);
            if (len <= 4) {
                memo[i][j] = sub;
                return sub;
            }

            let best = sub;
            for (let k = i; k < j; k++) {
                const left = dfs(i, k);
                const right = dfs(k + 1, j);
                if (left.length + right.length < best.length) {
                    best = left + right;
                }
            }

            const pos = (sub + sub).indexOf(sub, 1);
            if (pos < len) {
                const candidate =
                    Math.floor(len / pos) + '[' + dfs(i, i + pos - 1) + ']';
                if (candidate.length < best.length) {
                    best = candidate;
                }
            }

            memo[i][j] = best;
            return best;
        };

        return dfs(0, n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^4)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of the string `s`. There are $O(n^2)$ substring states `(i, j)`. For each state, checking all split points and string searching on `sub + sub` can take up to $O(n^2)$ work in the worst case due to string copies and naive substring matching. Storing up to $O(n^2)$ encoded strings each of length at most $n$ requires $O(n^3)$ space.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Because the optimal encoding of `s[i..j]` only depends on strictly shorter substrings (`s[i..k]`, `s[k + 1..j]`, and `s[i..i + pos - 1]`), we can eliminate recursion by filling the DP table in increasing order of substring length `length = 1` up to `n`.

When we reach a substring `s[i..j]` of length `length`, all smaller subproblems are already finalized in `dp`, so we can directly inspect split lengths and collapse candidates iteratively.

### Algorithm

1. Initialize an `n x n` table `dp` of strings.
2. Loop `length` from `1` to `n`:
   - Loop starting index `i` from `0` to `n - length`, and set `j = i + length - 1`.
   - Set `sub = s[i..j]` and `dp[i][j] = sub`.
   - If `length <= 4`, skip further checks since encoding cannot shorten it.
   - For each split point `k` from `i` to `j - 1`:
     - If `len(dp[i][k]) + len(dp[k + 1][j]) < len(dp[i][j])`, set `dp[i][j] = dp[i][k] + dp[k + 1][j]`.
   - Find the first index `pos` of `sub` inside `sub + sub` starting at `1`.
   - If `pos < length`, build `candidate = str(length // pos) + "[" + dp[i][i + pos - 1] + "]"` and update `dp[i][j]` if `candidate` is shorter.
3. Return `dp[0][n - 1]`.

::tabs-start

```python
class Solution:
    def encode(self, s: str) -> str:
        n = len(s)
        dp = [[""] * n for _ in range(n)]

        for length in range(1, n + 1):
            for i in range(n - length + 1):
                j = i + length - 1
                sub = s[i : j + 1]
                dp[i][j] = sub
                if length <= 4:
                    continue

                for k in range(i, j):
                    if len(dp[i][k]) + len(dp[k + 1][j]) < len(dp[i][j]):
                        dp[i][j] = dp[i][k] + dp[k + 1][j]

                pos = (sub + sub).find(sub, 1)
                if pos < length:
                    candidate = f"{length // pos}[{dp[i][i + pos - 1]}]"
                    if len(candidate) < len(dp[i][j]):
                        dp[i][j] = candidate

        return dp[0][n - 1]
```

```java
class Solution {
    public String encode(String s) {
        int n = s.length();
        String[][] dp = new String[n][n];

        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                String sub = s.substring(i, j + 1);
                dp[i][j] = sub;
                if (len <= 4) {
                    continue;
                }

                for (int k = i; k < j; k++) {
                    if (dp[i][k].length() + dp[k + 1][j].length() < dp[i][j].length()) {
                        dp[i][j] = dp[i][k] + dp[k + 1][j];
                    }
                }

                int pos = (sub + sub).indexOf(sub, 1);
                if (pos < len) {
                    String candidate = (len / pos) + "[" + dp[i][i + pos - 1] + "]";
                    if (candidate.length() < dp[i][j].length()) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```cpp
class Solution {
public:
    string encode(string s) {
        int n = s.size();
        vector<vector<string>> dp(n, vector<string>(n));

        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                string sub = s.substr(i, len);
                dp[i][j] = sub;
                if (len <= 4) {
                    continue;
                }

                for (int k = i; k < j; k++) {
                    if (dp[i][k].size() + dp[k + 1][j].size() < dp[i][j].size()) {
                        dp[i][j] = dp[i][k] + dp[k + 1][j];
                    }
                }

                int pos = (sub + sub).find(sub, 1);
                if (pos < len) {
                    string candidate = to_string(len / pos) + "[" + dp[i][i + pos - 1] + "]";
                    if (candidate.size() < dp[i][j].size()) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s) {
        const n = s.length;
        const dp = Array.from({ length: n }, () => Array(n).fill(''));

        for (let len = 1; len <= n; len++) {
            for (let i = 0; i + len - 1 < n; i++) {
                const j = i + len - 1;
                const sub = s.substring(i, j + 1);
                dp[i][j] = sub;
                if (len <= 4) continue;

                for (let k = i; k < j; k++) {
                    if (
                        dp[i][k].length + dp[k + 1][j].length <
                        dp[i][j].length
                    ) {
                        dp[i][j] = dp[i][k] + dp[k + 1][j];
                    }
                }

                const pos = (sub + sub).indexOf(sub, 1);
                if (pos < len) {
                    const candidate =
                        Math.floor(len / pos) + '[' + dp[i][i + pos - 1] + ']';
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```csharp
public class Solution {
    public string Encode(string s) {
        int n = s.Length;
        string[,] dp = new string[n, n];

        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                string sub = s.Substring(i, len);
                dp[i, j] = sub;
                if (len <= 4) {
                    continue;
                }

                for (int k = i; k < j; k++) {
                    if (dp[i, k].Length + dp[k + 1, j].Length < dp[i, j].Length) {
                        dp[i, j] = dp[i, k] + dp[k + 1, j];
                    }
                }

                int pos = (sub + sub).IndexOf(sub, 1);
                if (pos < len) {
                    string candidate = (len / pos) + "[" + dp[i, i + pos - 1] + "]";
                    if (candidate.Length < dp[i, j].Length) {
                        dp[i, j] = candidate;
                    }
                }
            }
        }

        return dp[0, n - 1];
    }
}
```

```go
func encode(s string) string {
    n := len(s)
    dp := make([][]string, n)
    for i := range dp {
        dp[i] = make([]string, n)
    }

    for length := 1; length <= n; length++ {
        for i := 0; i+length-1 < n; i++ {
            j := i + length - 1
            sub := s[i : j+1]
            dp[i][j] = sub
            if length <= 4 {
                continue
            }

            for k := i; k < j; k++ {
                if len(dp[i][k])+len(dp[k+1][j]) < len(dp[i][j]) {
                    dp[i][j] = dp[i][k] + dp[k+1][j]
                }
            }

            doubled := sub + sub
            pos := strings.Index(doubled[1:], sub) + 1
            if pos < length {
                candidate := strconv.Itoa(length/pos) + "[" + dp[i][i+pos-1] + "]"
                if len(candidate) < len(dp[i][j]) {
                    dp[i][j] = candidate
                }
            }
        }
    }

    return dp[0][n-1]
}
```

```kotlin
class Solution {
    fun encode(s: String): String {
        val n = s.length
        val dp = Array(n) { Array(n) { "" } }

        for (len in 1..n) {
            for (i in 0..n - len) {
                val j = i + len - 1
                val sub = s.substring(i, j + 1)
                dp[i][j] = sub
                if (len <= 4) continue

                for (k in i until j) {
                    if (dp[i][k].length + dp[k + 1][j].length < dp[i][j].length) {
                        dp[i][j] = dp[i][k] + dp[k + 1][j]
                    }
                }

                val pos = (sub + sub).indexOf(sub, 1)
                if (pos < len) {
                    val candidate = "${len / pos}[${dp[i][i + pos - 1]}]"
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate
                    }
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```swift
class Solution {
    func encode(_ s: String) -> String {
        let chars = Array(s)
        let n = chars.count
        var dp = Array(repeating: Array(repeating: "", count: n), count: n)

        func findPeriod(_ i: Int, _ j: Int) -> Int {
            let len = j - i + 1
            for p in 1...(len / 2) where len % p == 0 {
                var ok = true
                for offset in p..<len {
                    if chars[i + offset] != chars[i + offset - p] {
                        ok = false
                        break
                    }
                }
                if ok { return p }
            }
            return len
        }

        for len in 1...n {
            for i in 0...(n - len) {
                let j = i + len - 1
                dp[i][j] = String(chars[i...j])
                if len <= 4 { continue }

                for k in i..<j {
                    if dp[i][k].count + dp[k + 1][j].count < dp[i][j].count {
                        dp[i][j] = dp[i][k] + dp[k + 1][j]
                    }
                }

                let pos = findPeriod(i, j)
                if pos < len {
                    let candidate = "\(len / pos)[\(dp[i][i + pos - 1])]"
                    if candidate.count < dp[i][j].count {
                        dp[i][j] = candidate
                    }
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```rust
impl Solution {
    pub fn encode(s: String) -> String {
        let n = s.len();
        let mut dp = vec![vec![String::new(); n]; n];

        for len in 1..=n {
            for i in 0..=n - len {
                let j = i + len - 1;
                let sub = &s[i..=j];
                dp[i][j] = sub.to_string();
                if len <= 4 {
                    continue;
                }

                for k in i..j {
                    if dp[i][k].len() + dp[k + 1][j].len() < dp[i][j].len() {
                        dp[i][j] = format!("{}{}", dp[i][k], dp[k + 1][j]);
                    }
                }

                let doubled = format!("{}{}", sub, sub);
                let pos = doubled[1..].find(sub).unwrap() + 1;
                if pos < len {
                    let candidate = format!("{}[{}]", len / pos, dp[i][i + pos - 1]);
                    if candidate.len() < dp[i][j].len() {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        dp[0][n - 1].clone()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s: string): string {
        const n = s.length;
        const dp: string[][] = Array.from({ length: n }, () =>
            Array(n).fill('')
        );

        for (let len = 1; len <= n; len++) {
            for (let i = 0; i + len - 1 < n; i++) {
                const j = i + len - 1;
                const sub = s.substring(i, j + 1);
                dp[i][j] = sub;
                if (len <= 4) continue;

                for (let k = i; k < j; k++) {
                    if (
                        dp[i][k].length + dp[k + 1][j].length <
                        dp[i][j].length
                    ) {
                        dp[i][j] = dp[i][k] + dp[k + 1][j];
                    }
                }

                const pos = (sub + sub).indexOf(sub, 1);
                if (pos < len) {
                    const candidate =
                        Math.floor(len / pos) + '[' + dp[i][i + pos - 1] + ']';
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^4)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of the string `s`. Each of the $O(n^2)$ states performs up to $O(n)$ splits and a substring search on `sub + sub`, which takes up to $O(n^2)$ time in the worst case.

---

## 3. Dynamic Programming (Bottom-Up + KMP)

### Intuition

We can tighten the worst-case time complexity from $O(n^4)$ to $O(n^3)$ with two improvements:

1. **KMP Prefix Function for Periodicity**: For a fixed starting index `i`, running the KMP failure function (`lps`) once across the suffix `s[i..n - 1]` gives the longest prefix-suffix match for every substring `s[i..j]` simultaneously in $O(n)$ time ($O(n^2)$ total across all `i`). For `s[i..j]` of length `L`, let `p = L - lps[L - 1]`. The string repeats a smaller period if and only if `lps[L - 1] > 0` and `L % p == 0`, in which case `p` is the shortest period.
2. **Deferred String Concatenation**: Inside the split loop over `k`, only compare integer lengths `len(dp[i][k]) + len(dp[k + 1][j])` and record the best split index `bestK`. We then perform at most one string concatenation per `(i, j)` cell instead of concatenating repeatedly during the inner loop.

### Algorithm

1. Precompute an `n x n` table `period` where `period[i][j]` is the shortest repeating period of `s[i..j]` (or `j - i + 1` if non-periodic):
   - For each start index `i` from `0` to `n - 1`, run KMP on `s[i..n - 1]` to compute `lps`.
   - For each offset `idx` from `0` to `n - 1 - i`, let `L = idx + 1` and `p = L - lps[idx]`. Set `period[i][i + idx] = p` if `lps[idx] > 0` and `L % p == 0`, else `L`.
2. Fill the `n x n` table `dp` by increasing substring length `length` from `1` to `n`:
   - If `length <= 4`, set `dp[i][j] = s[i..j]` and continue.
   - Track `bestLen = length` and `bestK = -1`. Loop `k` from `i` to `j - 1`; if `len(dp[i][k]) + len(dp[k + 1][j]) < bestLen`, update `bestLen` and `bestK`.
   - Build `dp[i][j]` once: `dp[i][bestK] + dp[bestK + 1][j]` if `bestK != -1`, otherwise `s[i..j]`.
   - Let `p = period[i][j]`. If `p < length`, form `candidate = str(length // p) + "[" + dp[i][i + p - 1] + "]"` and replace `dp[i][j]` if `candidate` is shorter.
3. Return `dp[0][n - 1]`.

::tabs-start

```python
class Solution:
    def encode(self, s: str) -> str:
        n = len(s)
        period = [[0] * n for _ in range(n)]

        for i in range(n):
            m = n - i
            lps = [0] * m
            period[i][i] = 1
            k = 0
            for idx in range(1, m):
                while k > 0 and s[i + idx] != s[i + k]:
                    k = lps[k - 1]
                if s[i + idx] == s[i + k]:
                    k += 1
                lps[idx] = k
                length = idx + 1
                p = length - k
                period[i][i + idx] = p if k > 0 and length % p == 0 else length

        dp = [[""] * n for _ in range(n)]
        for length in range(1, n + 1):
            for i in range(n - length + 1):
                j = i + length - 1
                if length <= 4:
                    dp[i][j] = s[i : j + 1]
                    continue

                best_len = length
                best_k = -1
                for k in range(i, j):
                    cur_len = len(dp[i][k]) + len(dp[k + 1][j])
                    if cur_len < best_len:
                        best_len = cur_len
                        best_k = k

                dp[i][j] = (
                    dp[i][best_k] + dp[best_k + 1][j]
                    if best_k != -1
                    else s[i : j + 1]
                )

                p = period[i][j]
                if p < length:
                    candidate = f"{length // p}[{dp[i][i + p - 1]}]"
                    if len(candidate) < len(dp[i][j]):
                        dp[i][j] = candidate

        return dp[0][n - 1]
```

```java
class Solution {
    public String encode(String s) {
        int n = s.length();
        int[][] period = new int[n][n];

        for (int i = 0; i < n; i++) {
            int m = n - i;
            int[] lps = new int[m];
            period[i][i] = 1;
            int k = 0;
            for (int idx = 1; idx < m; idx++) {
                while (k > 0 && s.charAt(i + idx) != s.charAt(i + k)) {
                    k = lps[k - 1];
                }
                if (s.charAt(i + idx) == s.charAt(i + k)) {
                    k++;
                }
                lps[idx] = k;
                int len = idx + 1;
                int p = len - k;
                period[i][i + idx] = (k > 0 && len % p == 0) ? p : len;
            }
        }

        String[][] dp = new String[n][n];
        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                if (len <= 4) {
                    dp[i][j] = s.substring(i, j + 1);
                    continue;
                }

                int bestLen = len;
                int bestK = -1;
                for (int k = i; k < j; k++) {
                    int curLen = dp[i][k].length() + dp[k + 1][j].length();
                    if (curLen < bestLen) {
                        bestLen = curLen;
                        bestK = k;
                    }
                }

                dp[i][j] = (bestK != -1)
                    ? dp[i][bestK] + dp[bestK + 1][j]
                    : s.substring(i, j + 1);

                int p = period[i][j];
                if (p < len) {
                    String candidate = (len / p) + "[" + dp[i][i + p - 1] + "]";
                    if (candidate.length() < dp[i][j].length()) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```cpp
class Solution {
public:
    string encode(string s) {
        int n = s.size();
        vector<vector<int>> period(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++) {
            int m = n - i;
            vector<int> lps(m, 0);
            period[i][i] = 1;
            int k = 0;
            for (int idx = 1; idx < m; idx++) {
                while (k > 0 && s[i + idx] != s[i + k]) {
                    k = lps[k - 1];
                }
                if (s[i + idx] == s[i + k]) {
                    k++;
                }
                lps[idx] = k;
                int len = idx + 1;
                int p = len - k;
                period[i][i + idx] = (k > 0 && len % p == 0) ? p : len;
            }
        }

        vector<vector<string>> dp(n, vector<string>(n));
        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                if (len <= 4) {
                    dp[i][j] = s.substr(i, len);
                    continue;
                }

                int bestLen = len;
                int bestK = -1;
                for (int k = i; k < j; k++) {
                    int curLen = dp[i][k].size() + dp[k + 1][j].size();
                    if (curLen < bestLen) {
                        bestLen = curLen;
                        bestK = k;
                    }
                }

                dp[i][j] = (bestK != -1)
                    ? dp[i][bestK] + dp[bestK + 1][j]
                    : s.substr(i, len);

                int p = period[i][j];
                if (p < len) {
                    string candidate = to_string(len / p) + "[" + dp[i][i + p - 1] + "]";
                    if (candidate.size() < dp[i][j].size()) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s) {
        const n = s.length;
        const period = Array.from({ length: n }, () => new Int32Array(n));

        for (let i = 0; i < n; i++) {
            const m = n - i;
            const lps = new Int32Array(m);
            period[i][i] = 1;
            let k = 0;
            for (let idx = 1; idx < m; idx++) {
                while (k > 0 && s[i + idx] !== s[i + k]) {
                    k = lps[k - 1];
                }
                if (s[i + idx] === s[i + k]) {
                    k++;
                }
                lps[idx] = k;
                const len = idx + 1;
                const p = len - k;
                period[i][i + idx] = k > 0 && len % p === 0 ? p : len;
            }
        }

        const dp = Array.from({ length: n }, () => Array(n).fill(''));
        for (let len = 1; len <= n; len++) {
            for (let i = 0; i + len - 1 < n; i++) {
                const j = i + len - 1;
                if (len <= 4) {
                    dp[i][j] = s.substring(i, j + 1);
                    continue;
                }

                let bestLen = len;
                let bestK = -1;
                for (let k = i; k < j; k++) {
                    const curLen = dp[i][k].length + dp[k + 1][j].length;
                    if (curLen < bestLen) {
                        bestLen = curLen;
                        bestK = k;
                    }
                }

                dp[i][j] =
                    bestK !== -1
                        ? dp[i][bestK] + dp[bestK + 1][j]
                        : s.substring(i, j + 1);

                const p = period[i][j];
                if (p < len) {
                    const candidate =
                        Math.floor(len / p) + '[' + dp[i][i + p - 1] + ']';
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

```csharp
public class Solution {
    public string Encode(string s) {
        int n = s.Length;
        int[,] period = new int[n, n];

        for (int i = 0; i < n; i++) {
            int m = n - i;
            int[] lps = new int[m];
            period[i, i] = 1;
            int k = 0;
            for (int idx = 1; idx < m; idx++) {
                while (k > 0 && s[i + idx] != s[i + k]) {
                    k = lps[k - 1];
                }
                if (s[i + idx] == s[i + k]) {
                    k++;
                }
                lps[idx] = k;
                int len = idx + 1;
                int p = len - k;
                period[i, i + idx] = (k > 0 && len % p == 0) ? p : len;
            }
        }

        string[,] dp = new string[n, n];
        for (int len = 1; len <= n; len++) {
            for (int i = 0; i + len - 1 < n; i++) {
                int j = i + len - 1;
                if (len <= 4) {
                    dp[i, j] = s.Substring(i, len);
                    continue;
                }

                int bestLen = len;
                int bestK = -1;
                for (int k = i; k < j; k++) {
                    int curLen = dp[i, k].Length + dp[k + 1, j].Length;
                    if (curLen < bestLen) {
                        bestLen = curLen;
                        bestK = k;
                    }
                }

                dp[i, j] = (bestK != -1)
                    ? dp[i, bestK] + dp[bestK + 1, j]
                    : s.Substring(i, len);

                int p = period[i, j];
                if (p < len) {
                    string candidate = (len / p) + "[" + dp[i, i + p - 1] + "]";
                    if (candidate.Length < dp[i, j].Length) {
                        dp[i, j] = candidate;
                    }
                }
            }
        }

        return dp[0, n - 1];
    }
}
```

```go
func encode(s string) string {
    n := len(s)
    period := make([][]int, n)
    for i := range period {
        period[i] = make([]int, n)
    }

    for i := 0; i < n; i++ {
        m := n - i
        lps := make([]int, m)
        period[i][i] = 1
        k := 0
        for idx := 1; idx < m; idx++ {
            for k > 0 && s[i+idx] != s[i+k] {
                k = lps[k-1]
            }
            if s[i+idx] == s[i+k] {
                k++
            }
            lps[idx] = k
            length := idx + 1
            p := length - k
            if k > 0 && length%p == 0 {
                period[i][i+idx] = p
            } else {
                period[i][i+idx] = length
            }
        }
    }

    dp := make([][]string, n)
    for i := range dp {
        dp[i] = make([]string, n)
    }

    for length := 1; length <= n; length++ {
        for i := 0; i+length-1 < n; i++ {
            j := i + length - 1
            if length <= 4 {
                dp[i][j] = s[i : j+1]
                continue
            }

            bestLen := length
            bestK := -1
            for k := i; k < j; k++ {
                curLen := len(dp[i][k]) + len(dp[k+1][j])
                if curLen < bestLen {
                    bestLen = curLen
                    bestK = k
                }
            }

            if bestK != -1 {
                dp[i][j] = dp[i][bestK] + dp[bestK+1][j]
            } else {
                dp[i][j] = s[i : j+1]
            }

            p := period[i][j]
            if p < length {
                candidate := strconv.Itoa(length/p) + "[" + dp[i][i+p-1] + "]"
                if len(candidate) < len(dp[i][j]) {
                    dp[i][j] = candidate
                }
            }
        }
    }

    return dp[0][n-1]
}
```

```kotlin
class Solution {
    fun encode(s: String): String {
        val n = s.length
        val period = Array(n) { IntArray(n) }

        for (i in 0 until n) {
            val m = n - i
            val lps = IntArray(m)
            period[i][i] = 1
            var k = 0
            for (idx in 1 until m) {
                while (k > 0 && s[i + idx] != s[i + k]) {
                    k = lps[k - 1]
                }
                if (s[i + idx] == s[i + k]) {
                    k++
                }
                lps[idx] = k
                val len = idx + 1
                val p = len - k
                period[i][i + idx] = if (k > 0 && len % p == 0) p else len
            }
        }

        val dp = Array(n) { Array(n) { "" } }
        for (len in 1..n) {
            for (i in 0..n - len) {
                val j = i + len - 1
                if (len <= 4) {
                    dp[i][j] = s.substring(i, j + 1)
                    continue
                }

                var bestLen = len
                var bestK = -1
                for (k in i until j) {
                    val curLen = dp[i][k].length + dp[k + 1][j].length
                    if (curLen < bestLen) {
                        bestLen = curLen
                        bestK = k
                    }
                }

                dp[i][j] = if (bestK != -1) {
                    dp[i][bestK] + dp[bestK + 1][j]
                } else {
                    s.substring(i, j + 1)
                }

                val p = period[i][j]
                if (p < len) {
                    val candidate = "${len / p}[${dp[i][i + p - 1]}]"
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate
                    }
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```swift
class Solution {
    func encode(_ s: String) -> String {
        let chars = Array(s)
        let n = chars.count
        var period = Array(repeating: Array(repeating: 0, count: n), count: n)

        for i in 0..<n {
            let m = n - i
            var lps = Array(repeating: 0, count: m)
            period[i][i] = 1
            var k = 0
            if m > 1 {
                for idx in 1..<m {
                    while k > 0 && chars[i + idx] != chars[i + k] {
                        k = lps[k - 1]
                    }
                    if chars[i + idx] == chars[i + k] {
                        k += 1
                    }
                    lps[idx] = k
                    let len = idx + 1
                    let p = len - k
                    period[i][i + idx] = (k > 0 && len % p == 0) ? p : len
                }
            }
        }

        var dp = Array(repeating: Array(repeating: "", count: n), count: n)
        for len in 1...n {
            for i in 0...(n - len) {
                let j = i + len - 1
                if len <= 4 {
                    dp[i][j] = String(chars[i...j])
                    continue
                }

                var bestLen = len
                var bestK = -1
                for k in i..<j {
                    let curLen = dp[i][k].count + dp[k + 1][j].count
                    if curLen < bestLen {
                        bestLen = curLen
                        bestK = k
                    }
                }

                dp[i][j] = bestK != -1
                    ? dp[i][bestK] + dp[bestK + 1][j]
                    : String(chars[i...j])

                let p = period[i][j]
                if p < len {
                    let candidate = "\(len / p)[\(dp[i][i + p - 1])]"
                    if candidate.count < dp[i][j].count {
                        dp[i][j] = candidate
                    }
                }
            }
        }

        return dp[0][n - 1]
    }
}
```

```rust
impl Solution {
    pub fn encode(s: String) -> String {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut period = vec![vec![0usize; n]; n];

        for i in 0..n {
            let m = n - i;
            let mut lps = vec![0usize; m];
            period[i][i] = 1;
            let mut k = 0usize;
            for idx in 1..m {
                while k > 0 && bytes[i + idx] != bytes[i + k] {
                    k = lps[k - 1];
                }
                if bytes[i + idx] == bytes[i + k] {
                    k += 1;
                }
                lps[idx] = k;
                let len = idx + 1;
                let p = len - k;
                period[i][i + idx] = if k > 0 && len % p == 0 { p } else { len };
            }
        }

        let mut dp = vec![vec![String::new(); n]; n];
        for len in 1..=n {
            for i in 0..=n - len {
                let j = i + len - 1;
                if len <= 4 {
                    dp[i][j] = s[i..=j].to_string();
                    continue;
                }

                let mut best_len = len;
                let mut best_k: Option<usize> = None;
                for k in i..j {
                    let cur_len = dp[i][k].len() + dp[k + 1][j].len();
                    if cur_len < best_len {
                        best_len = cur_len;
                        best_k = Some(k);
                    }
                }

                dp[i][j] = match best_k {
                    Some(k) => format!("{}{}", dp[i][k], dp[k + 1][j]),
                    None => s[i..=j].to_string(),
                };

                let p = period[i][j];
                if p < len {
                    let candidate = format!("{}[{}]", len / p, dp[i][i + p - 1]);
                    if candidate.len() < dp[i][j].len() {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        dp[0][n - 1].clone()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    encode(s: string): string {
        const n = s.length;
        const period: Int32Array[] = Array.from(
            { length: n },
            () => new Int32Array(n)
        );

        for (let i = 0; i < n; i++) {
            const m = n - i;
            const lps = new Int32Array(m);
            period[i][i] = 1;
            let k = 0;
            for (let idx = 1; idx < m; idx++) {
                while (k > 0 && s[i + idx] !== s[i + k]) {
                    k = lps[k - 1];
                }
                if (s[i + idx] === s[i + k]) {
                    k++;
                }
                lps[idx] = k;
                const len = idx + 1;
                const p = len - k;
                period[i][i + idx] = k > 0 && len % p === 0 ? p : len;
            }
        }

        const dp: string[][] = Array.from({ length: n }, () =>
            Array(n).fill('')
        );
        for (let len = 1; len <= n; len++) {
            for (let i = 0; i + len - 1 < n; i++) {
                const j = i + len - 1;
                if (len <= 4) {
                    dp[i][j] = s.substring(i, j + 1);
                    continue;
                }

                let bestLen = len;
                let bestK = -1;
                for (let k = i; k < j; k++) {
                    const curLen = dp[i][k].length + dp[k + 1][j].length;
                    if (curLen < bestLen) {
                        bestLen = curLen;
                        bestK = k;
                    }
                }

                dp[i][j] =
                    bestK !== -1
                        ? dp[i][bestK] + dp[bestK + 1][j]
                        : s.substring(i, j + 1);

                const p = period[i][j];
                if (p < len) {
                    const candidate =
                        Math.floor(len / p) + '[' + dp[i][i + p - 1] + ']';
                    if (candidate.length < dp[i][j].length) {
                        dp[i][j] = candidate;
                    }
                }
            }
        }

        return dp[0][n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^3)$
- Space complexity: $O(n^3)$

> Where $n$ is the length of the string `s`. Precomputing all shortest periods with KMP takes $O(n^2)$ time. The interval DP evaluates $O(n^2)$ states, each scanning up to $O(n)$ split points with $O(1)$ integer comparisons and building at most two strings of length $O(n)$, totaling $O(n^3)$ time.

---

## Common Pitfalls

### Encoding the Raw Pattern Instead of Its Optimal Sub-Encoding

When collapsing a repeating substring `s[i..j]` with period `p`, using the raw substring `s[i..i + p - 1]` inside the brackets misses nested encodings like `"2[2[abbb]c]"`. Always wrap `dp[i][i + p - 1]` inside the brackets rather than the unencoded slice.

### Forgetting That Encoding May Not Shorten the String

The encoding `"4[a]"` has length `4`, which is no shorter than `"aaaa"`, and `"2[ab]"` has length `5`, which is longer than `"abab"`. Always initialize `dp[i][j]` with the raw substring `s[i..j]` and only replace it when a split or collapsed candidate is strictly shorter.

### Searching From Index 0 in `sub + sub`

When using `(sub + sub).indexOf(sub, 1)` to detect repeating periods, starting the search at index `0` will always immediately match at `0` and trigger a division-by-zero error or invalid period. Always begin the search at index `1` and verify `pos < len(sub)`.
