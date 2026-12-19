## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Subsequences** - Choosing characters in order without changing their relative positions
- **Dynamic Programming** - Extending the answer for a prefix of the string to the next character
- **Modular Arithmetic** - Keeping counts below $10^9 + 7$, including subtracting safely under a modulus

---

## 1. Dynamic Programming (Group by Ending Character)

### Intuition

Two subsequences are the same only if they spell the same string, so we need to avoid counting duplicates. A clean way is to group the distinct subsequences by their **last character** and keep one counter per letter: `end[c]` is the number of distinct subsequences seen so far that end with `c`.

When we read a new character `c`, every distinct subsequence built so far (any ending) can be extended by `c`, and the single character `c` alone is also new. Every distinct subsequence that ends with `c` after reading this character is one of those extensions, and since those cover all earlier ones ending in `c` as well, the new count for `c` replaces the old one:

`end[c] = (sum of all end[x]) + 1`

For `"aab"`: after the first `a`, `end[a] = 1`. After the second `a`, `end[a] = 1 + 1 = 2` (`"a"`, `"aa"`), not 3, because the old `"a"` is not counted twice. After `b`, `end[b] = 2 + 1 = 3`, and the total is `2 + 3 = 5`.

### Algorithm

1. Create an array `end` of 26 zeros.
2. For each character `c` in `s`:
    - Set `end[c] = (sum of all values in end + 1) % MOD`.
3. Return the sum of `end`, modulo `MOD`.

::tabs-start

```python
class Solution:
    def distinctSubseqII(self, s: str) -> int:
        MOD = 10**9 + 7
        end = [0] * 26

        for ch in s:
            idx = ord(ch) - ord('a')
            end[idx] = (sum(end) + 1) % MOD

        return sum(end) % MOD
```

```java
public class Solution {
    public int distinctSubseqII(String s) {
        final int MOD = 1_000_000_007;
        long[] end = new long[26];

        for (char ch : s.toCharArray()) {
            long total = 1;
            for (long v : end) {
                total += v;
            }
            end[ch - 'a'] = total % MOD;
        }

        long res = 0;
        for (long v : end) {
            res += v;
        }
        return (int) (res % MOD);
    }
}
```

```cpp
class Solution {
public:
    int distinctSubseqII(string s) {
        const int MOD = 1'000'000'007;
        vector<long long> end(26, 0);

        for (char ch : s) {
            long long total = 1;
            for (long long v : end) {
                total += v;
            }
            end[ch - 'a'] = total % MOD;
        }

        long long res = 0;
        for (long long v : end) {
            res += v;
        }
        return (int)(res % MOD);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    distinctSubseqII(s) {
        const MOD = 1000000007;
        const end = new Array(26).fill(0);

        for (const ch of s) {
            let total = 1;
            for (const v of end) {
                total += v;
            }
            end[ch.charCodeAt(0) - 97] = total % MOD;
        }

        let res = 0;
        for (const v of end) {
            res += v;
        }
        return res % MOD;
    }
}
```

```csharp
public class Solution {
    public int DistinctSubseqII(string s) {
        const int MOD = 1_000_000_007;
        long[] end = new long[26];

        foreach (char ch in s) {
            long total = 1;
            foreach (long v in end) {
                total += v;
            }
            end[ch - 'a'] = total % MOD;
        }

        long res = 0;
        foreach (long v in end) {
            res += v;
        }
        return (int)(res % MOD);
    }
}
```

```go
func distinctSubseqII(s string) int {
    const MOD = 1_000_000_007
    end := make([]int, 26)

    for _, ch := range s {
        total := 1
        for _, v := range end {
            total += v
        }
        end[ch-'a'] = total % MOD
    }

    res := 0
    for _, v := range end {
        res += v
    }
    return res % MOD
}
```

```kotlin
class Solution {
    fun distinctSubseqII(s: String): Int {
        val MOD = 1_000_000_007L
        val end = LongArray(26)

        for (ch in s) {
            var total = 1L
            for (v in end) {
                total += v
            }
            end[ch - 'a'] = total % MOD
        }

        var res = 0L
        for (v in end) {
            res += v
        }
        return (res % MOD).toInt()
    }
}
```

```swift
class Solution {
    func distinctSubseqII(_ s: String) -> Int {
        let MOD = 1_000_000_007
        var end = [Int](repeating: 0, count: 26)
        let a = Int(Character("a").asciiValue!)

        for ch in s {
            var total = 1
            for v in end {
                total += v
            }
            end[Int(ch.asciiValue!) - a] = total % MOD
        }

        var res = 0
        for v in end {
            res += v
        }
        return res % MOD
    }
}
```

```rust
impl Solution {
    pub fn distinct_subseq_ii(s: String) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let mut end = [0i64; 26];

        for b in s.bytes() {
            let total: i64 = 1 + end.iter().sum::<i64>();
            end[(b - b'a') as usize] = total % MOD;
        }

        (end.iter().sum::<i64>() % MOD) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    distinctSubseqII(s: string): number {
        const MOD = 1000000007;
        const end: number[] = new Array(26).fill(0);

        for (const ch of s) {
            let total = 1;
            for (const v of end) {
                total += v;
            }
            end[ch.charCodeAt(0) - 97] = total % MOD;
        }

        let res = 0;
        for (const v of end) {
            res += v;
        }
        return res % MOD;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(26 \cdot n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`, and the alphabet has 26 letters.

---

## 2. Dynamic Programming (Subtract the Previous Occurrence)

### Intuition

Let `dp[i]` be the number of distinct subsequences of the first `i` characters, **including the empty one**. Reading character `c = s[i - 1]`, every existing subsequence can either skip `c` or be extended by it, so the count doubles: `2 * dp[i - 1]`.

That doubling overcounts when `c` appeared before. Suppose the previous `c` was at position `j` (1-indexed). The subsequences that were extended with that earlier `c` were exactly the ones built from the first `j - 1` characters, and extending those same strings with the new `c` produces strings we already counted. There are `dp[j - 1]` of them, so we subtract that amount:

`dp[i] = 2 * dp[i - 1] - dp[j - 1]`

If `c` has not appeared before, nothing is subtracted. The empty subsequence is not allowed in the answer, so we return `dp[n] - 1`.

For `"aab"`: `dp = [1, 2, 3, 6]`. At the second `a`, `2 * 2 - dp[0] = 3`. At `b`, `2 * 3 = 6`. The answer is `6 - 1 = 5`.

### Algorithm

1. Create `dp` of size `n + 1` with `dp[0] = 1`, and an array `last` of 26 zeros (`0` means the letter has not been seen).
2. For each position `i` from `1` to `n`, with `c = s[i - 1]`:
    - Set `dp[i] = 2 * dp[i - 1] % MOD`.
    - If `last[c] > 0`, subtract `dp[last[c] - 1]` from `dp[i]` and add `MOD` before taking the modulo, so the value stays non-negative.
    - Set `last[c] = i`.
3. Return `(dp[n] - 1 + MOD) % MOD`.

::tabs-start

```python
class Solution:
    def distinctSubseqII(self, s: str) -> int:
        MOD = 10**9 + 7
        n = len(s)
        dp = [0] * (n + 1)
        dp[0] = 1
        last = [0] * 26

        for i in range(1, n + 1):
            idx = ord(s[i - 1]) - ord('a')
            dp[i] = 2 * dp[i - 1] % MOD
            if last[idx] > 0:
                dp[i] = (dp[i] - dp[last[idx] - 1]) % MOD
            last[idx] = i

        return (dp[n] - 1) % MOD
```

```java
public class Solution {
    public int distinctSubseqII(String s) {
        final int MOD = 1_000_000_007;
        int n = s.length();
        long[] dp = new long[n + 1];
        dp[0] = 1;
        int[] last = new int[26];

        for (int i = 1; i <= n; i++) {
            int idx = s.charAt(i - 1) - 'a';
            dp[i] = 2 * dp[i - 1] % MOD;
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        return (int) ((dp[n] - 1 + MOD) % MOD);
    }
}
```

```cpp
class Solution {
public:
    int distinctSubseqII(string s) {
        const int MOD = 1'000'000'007;
        int n = s.size();
        vector<long long> dp(n + 1, 0);
        dp[0] = 1;
        vector<int> last(26, 0);

        for (int i = 1; i <= n; i++) {
            int idx = s[i - 1] - 'a';
            dp[i] = 2 * dp[i - 1] % MOD;
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        return (int)((dp[n] - 1 + MOD) % MOD);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    distinctSubseqII(s) {
        const MOD = 1000000007;
        const n = s.length;
        const dp = new Array(n + 1).fill(0);
        dp[0] = 1;
        const last = new Array(26).fill(0);

        for (let i = 1; i <= n; i++) {
            const idx = s.charCodeAt(i - 1) - 97;
            dp[i] = (2 * dp[i - 1]) % MOD;
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        return (dp[n] - 1 + MOD) % MOD;
    }
}
```

```csharp
public class Solution {
    public int DistinctSubseqII(string s) {
        const int MOD = 1_000_000_007;
        int n = s.Length;
        long[] dp = new long[n + 1];
        dp[0] = 1;
        int[] last = new int[26];

        for (int i = 1; i <= n; i++) {
            int idx = s[i - 1] - 'a';
            dp[i] = 2 * dp[i - 1] % MOD;
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        return (int)((dp[n] - 1 + MOD) % MOD);
    }
}
```

```go
func distinctSubseqII(s string) int {
    const MOD = 1_000_000_007
    n := len(s)
    dp := make([]int, n+1)
    dp[0] = 1
    last := make([]int, 26)

    for i := 1; i <= n; i++ {
        idx := int(s[i-1] - 'a')
        dp[i] = 2 * dp[i-1] % MOD
        if last[idx] > 0 {
            dp[i] = (dp[i] - dp[last[idx]-1] + MOD) % MOD
        }
        last[idx] = i
    }

    return (dp[n] - 1 + MOD) % MOD
}
```

```kotlin
class Solution {
    fun distinctSubseqII(s: String): Int {
        val MOD = 1_000_000_007L
        val n = s.length
        val dp = LongArray(n + 1)
        dp[0] = 1
        val last = IntArray(26)

        for (i in 1..n) {
            val idx = s[i - 1] - 'a'
            dp[i] = 2 * dp[i - 1] % MOD
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD
            }
            last[idx] = i
        }

        return ((dp[n] - 1 + MOD) % MOD).toInt()
    }
}
```

```swift
class Solution {
    func distinctSubseqII(_ s: String) -> Int {
        let MOD = 1_000_000_007
        let chars = Array(s.utf8)
        let n = chars.count
        var dp = [Int](repeating: 0, count: n + 1)
        dp[0] = 1
        var last = [Int](repeating: 0, count: 26)

        for i in 1...n {
            let idx = Int(chars[i - 1]) - 97
            dp[i] = 2 * dp[i - 1] % MOD
            if last[idx] > 0 {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD
            }
            last[idx] = i
        }

        return (dp[n] - 1 + MOD) % MOD
    }
}
```

```rust
impl Solution {
    pub fn distinct_subseq_ii(s: String) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut dp = vec![0i64; n + 1];
        dp[0] = 1;
        let mut last = [0usize; 26];

        for i in 1..=n {
            let idx = (bytes[i - 1] - b'a') as usize;
            dp[i] = 2 * dp[i - 1] % MOD;
            if last[idx] > 0 {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        ((dp[n] - 1 + MOD) % MOD) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    distinctSubseqII(s: string): number {
        const MOD = 1000000007;
        const n = s.length;
        const dp: number[] = new Array(n + 1).fill(0);
        dp[0] = 1;
        const last: number[] = new Array(26).fill(0);

        for (let i = 1; i <= n; i++) {
            const idx = s.charCodeAt(i - 1) - 97;
            dp[i] = (2 * dp[i - 1]) % MOD;
            if (last[idx] > 0) {
                dp[i] = (dp[i] - dp[last[idx] - 1] + MOD) % MOD;
            }
            last[idx] = i;
        }

        return (dp[n] - 1 + MOD) % MOD;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Counting Duplicate Strings

Doubling the count at every character treats `"a"` from the first `a` and `"a"` from the second `a` as different subsequences. For `"aab"` that gives `7` instead of `5`. Either replace the count for the ending letter (approach 1) or subtract what was already counted (approach 2).

### Negative Values After the Subtraction

Under a modulus, `dp[i] - dp[last - 1]` can come out negative even though the true answer is positive. Add `MOD` before taking the remainder (or rely on a language whose `%` is non-negative), otherwise the result can be wrong or negative.

### Returning the Empty Subsequence

The `dp` array in approach 2 counts the empty subsequence, and the problem only wants non-empty ones. Forgetting to subtract `1` at the end overcounts by one (`"zzz"` would give `4` instead of `3`).
