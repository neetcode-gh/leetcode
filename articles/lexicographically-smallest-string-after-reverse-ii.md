## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings and Lexicographic Comparison** - Comparing two strings of equal length by their first differing character
- **Z-Function** - Computing, for every position, how long a match with a fixed string's prefix extends
- **Polynomial Rolling Hash** - Comparing substrings in $O(1)$ and finding the longest common prefix with binary search
- **Binary Search** - Locating the first position where two hashed strings differ

---

## 1. Brute Force

### Intuition

There are only two kinds of moves: reverse the first `k` characters or reverse the last `k` characters, for `k` from `1` to `n`. That gives at most `2n` candidate strings. We can build each one, compare it with the best so far, and keep the smaller one.

Building a candidate costs $O(n)$ and comparing it costs $O(n)$, so this is quadratic. It is correct, but too slow once `n` grows large.

### Algorithm

1. Start with `res` equal to the whole string reversed (this is the candidate for `k = n`).
2. For each `k` from `1` to `n`:
    - Build `front` by reversing the first `k` characters of `s`.
    - Build `back` by reversing the last `k` characters of `s`.
    - Replace `res` with whichever of `front` and `back` is smaller than `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def lexSmallest(self, s: str) -> str:
        n = len(s)
        res = s[::-1]

        for k in range(1, n + 1):
            res = min(res, s[:k][::-1] + s[k:])
            res = min(res, s[:n - k] + s[n - k:][::-1])

        return res
```

```java
public class Solution {
    public String lexSmallest(String s) {
        int n = s.length();
        String res = new StringBuilder(s).reverse().toString();

        for (int k = 1; k <= n; k++) {
            String front = new StringBuilder(s.substring(0, k)).reverse() + s.substring(k);
            String back = s.substring(0, n - k) + new StringBuilder(s.substring(n - k)).reverse();
            if (front.compareTo(res) < 0) {
                res = front;
            }
            if (back.compareTo(res) < 0) {
                res = back;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    string lexSmallest(string s) {
        int n = s.size();
        string res = string(s.rbegin(), s.rend());

        for (int k = 1; k <= n; k++) {
            string front = s;
            reverse(front.begin(), front.begin() + k);
            string back = s;
            reverse(back.begin() + (n - k), back.end());
            res = min(res, min(front, back));
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    lexSmallest(s) {
        const n = s.length;
        const rev = str => str.split('').reverse().join('');
        let res = rev(s);

        for (let k = 1; k <= n; k++) {
            const front = rev(s.slice(0, k)) + s.slice(k);
            const back = s.slice(0, n - k) + rev(s.slice(n - k));
            if (front < res) {
                res = front;
            }
            if (back < res) {
                res = back;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public string LexSmallest(string s) {
        int n = s.Length;
        string res = Rev(s);

        for (int k = 1; k <= n; k++) {
            string front = Rev(s.Substring(0, k)) + s.Substring(k);
            string back = s.Substring(0, n - k) + Rev(s.Substring(n - k));
            if (string.CompareOrdinal(front, res) < 0) {
                res = front;
            }
            if (string.CompareOrdinal(back, res) < 0) {
                res = back;
            }
        }

        return res;
    }

    private string Rev(string str) {
        char[] chars = str.ToCharArray();
        Array.Reverse(chars);
        return new string(chars);
    }
}
```

```go
func lexSmallest(s string) string {
    n := len(s)
    rev := func(str string) string {
        b := []byte(str)
        for i, j := 0, len(b)-1; i < j; i, j = i+1, j-1 {
            b[i], b[j] = b[j], b[i]
        }
        return string(b)
    }
    res := rev(s)

    for k := 1; k <= n; k++ {
        front := rev(s[:k]) + s[k:]
        back := s[:n-k] + rev(s[n-k:])
        if front < res {
            res = front
        }
        if back < res {
            res = back
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun lexSmallest(s: String): String {
        val n = s.length
        var res = s.reversed()

        for (k in 1..n) {
            val front = s.substring(0, k).reversed() + s.substring(k)
            val back = s.substring(0, n - k) + s.substring(n - k).reversed()
            if (front < res) {
                res = front
            }
            if (back < res) {
                res = back
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func lexSmallest(_ s: String) -> String {
        let chars = Array(s)
        let n = chars.count
        var res = String(chars.reversed())

        for k in 1...n {
            let front = String(chars[0..<k].reversed() + chars[k...])
            let back = String(chars[0..<(n - k)] + chars[(n - k)...].reversed())
            if front < res {
                res = front
            }
            if back < res {
                res = back
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn lex_smallest(s: String) -> String {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut res: Vec<u8> = bytes.iter().rev().cloned().collect();

        for k in 1..=n {
            let mut front = bytes.to_vec();
            front[..k].reverse();
            let mut back = bytes.to_vec();
            back[n - k..].reverse();
            if front < res {
                res = front;
            }
            if back < res {
                res = back;
            }
        }

        String::from_utf8(res).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    lexSmallest(s: string): string {
        const n = s.length;
        const rev = (str: string): string => str.split('').reverse().join('');
        let res = rev(s);

        for (let k = 1; k <= n; k++) {
            const front = rev(s.slice(0, k)) + s.slice(k);
            const back = s.slice(0, n - k) + rev(s.slice(n - k));
            if (front < res) {
                res = front;
            }
            if (back < res) {
                res = back;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Z-Function and Rolling Hash

### Intuition

Let `t` be `s` reversed. Every candidate is one of two shapes:

- Reverse the **last** `n - p` characters: the result is `s[:p] + t[:n - p]` for `p` from `0` to `n - 1`.
- Reverse the **first** `k` characters: the result is `t[n - k:] + s[k:]` for `k` from `1` to `n`.

The goal is to find the best candidate of each shape without building any of them, then return the smaller of the two winners.

**Best suffix reversal.** Two candidates `p < q` share the prefix `s[:p]`. After that, the first one continues with `t` and the second with `s[p:q]` followed by `t`. So we compare `t` against `s[p:]` for `q - p` characters, and if they match, we compare `t[q - p:]` against `t`. Both comparisons are answered in $O(1)$ by the Z-function of `t` and the Z-function of `t + "#" + s`. Scanning `q` from left to right while keeping the best `p` finds the winner in linear time.

**Best prefix reversal.** The result starts with the reversed prefix, so we want it to start with as many copies of the smallest letter of `s` as possible. That only happens when `k` ends a longest run of the smallest letter, so only the ends of the longest runs of the smallest letter are candidates. There can be $O(n)$ of them, as in `"ababab"`, but each comparison below costs only $O(\log n)$. To compare two of them, `j < k`, we need the longest common prefix of two substrings of `s + t`. A polynomial hash with binary search finds the first difference in $O(\log n)$, and the comparison continues on the other side of that point.

The answer is the smaller of the best suffix result and the best prefix result.

### Algorithm

1. Let `t` be `s` reversed. Compute the Z-function of `t` and of `t + "#" + s`.
2. Scan `q` from `1` to `n - 1`, keeping `bestSuffix` (starting at `0`):
    - Let `p = bestSuffix`. Use the Z-values to compare candidate `q` with candidate `p` in $O(1)$.
    - If `q` is smaller, set `bestSuffix = q`.
3. Find the smallest letter of `s`, and collect the end positions of its longest runs in `ends`.
4. Build prefix hashes of `s + t`.
5. Scan the positions in `ends`, keeping `bestPrefix` (starting at the first one):
    - Compare `bestPrefix` with the next end using hash-based longest common prefix queries.
    - If the new end gives a smaller string, set `bestPrefix` to it.
6. Build `s[:bestSuffix] + t[:n - bestSuffix]` and `t[n - bestPrefix:] + s[bestPrefix:]`, and return the smaller one.

::tabs-start

```python
class Solution:
    def lexSmallest(self, s: str) -> str:
        n = len(s)
        t = s[::-1]

        def z_function(w):
            z = [0] * len(w)
            z[0] = len(w)
            left = right = 0
            for i in range(1, len(w)):
                if i < right:
                    z[i] = min(right - i, z[i - left])
                while i + z[i] < len(w) and w[z[i]] == w[i + z[i]]:
                    z[i] += 1
                if i + z[i] > right:
                    left, right = i, i + z[i]
            return z

        zt = z_function(t)
        zs = z_function(t + "#" + s)[n + 1:]
        best_suffix = 0
        for q in range(1, n):
            p = best_suffix
            same = min(zs[p], q - p)
            if same < q - p:
                if s[p + same] < t[same]:
                    best_suffix = q
                continue
            same = min(zt[q - p], n - q)
            if same < n - q and t[same] < t[q - p + same]:
                best_suffix = q

        low = min(s)
        ends = []
        longest = run = 0
        for i, ch in enumerate(s):
            run = run + 1 if ch == low else 0
            if run and (i + 1 == n or s[i + 1] != low):
                if run > longest:
                    longest, ends = run, [i + 1]
                elif run == longest:
                    ends.append(i + 1)

        u = s + t
        mod = (1 << 61) - 1
        base = 131
        h = [0] * (2 * n + 1)
        pw = [1] * (2 * n + 1)
        for i, ch in enumerate(u):
            h[i + 1] = (h[i] * base + ord(ch)) % mod
            pw[i + 1] = pw[i] * base % mod

        def lcp(i, j, limit):
            lo, hi = 0, limit
            diff = h[i] - h[j]
            while lo < hi:
                mid = (lo + hi + 1) // 2
                if (h[i + mid] - h[j + mid] - diff * pw[mid]) % mod == 0:
                    lo = mid
                else:
                    hi = mid - 1
            return lo

        best_prefix = ends[0]
        for k in ends[1:]:
            j = best_prefix
            same = lcp(2 * n - j, 2 * n - k, j)
            if same < j:
                if t[n - k + same] < t[n - j + same]:
                    best_prefix = k
                continue
            same = lcp(j, 2 * n - k + j, k - j)
            if same < k - j and t[n - k + j + same] < s[j + same]:
                best_prefix = k

        by_suffix = s[:best_suffix] + t[:n - best_suffix]
        by_prefix = t[n - best_prefix:] + s[best_prefix:]
        return min(by_suffix, by_prefix)
```

```java
class Solution {
    private static final long MOD1 = 1_000_000_007L;
    private static final long MOD2 = 1_000_000_009L;
    private long[] h1, h2, pw1, pw2;

    public String lexSmallest(String s) {
        int n = s.length();
        String t = new StringBuilder(s).reverse().toString();

        int[] zt = zFunction(t);
        int[] zst = zFunction(t + "#" + s);
        int bestSuffix = 0;
        for (int q = 1; q < n; q++) {
            int p = bestSuffix;
            int same = Math.min(zst[n + 1 + p], q - p);
            if (same < q - p) {
                if (s.charAt(p + same) < t.charAt(same)) {
                    bestSuffix = q;
                }
                continue;
            }
            same = Math.min(zt[q - p], n - q);
            if (same < n - q && t.charAt(same) < t.charAt(q - p + same)) {
                bestSuffix = q;
            }
        }

        char low = 'z';
        for (int i = 0; i < n; i++) {
            low = (char) Math.min(low, s.charAt(i));
        }
        List<Integer> ends = new ArrayList<>();
        int longest = 0;
        int run = 0;
        for (int i = 0; i < n; i++) {
            run = s.charAt(i) == low ? run + 1 : 0;
            if (run > 0 && (i + 1 == n || s.charAt(i + 1) != low)) {
                if (run > longest) {
                    longest = run;
                    ends.clear();
                }
                if (run == longest) {
                    ends.add(i + 1);
                }
            }
        }

        String u = s + t;
        h1 = new long[2 * n + 1];
        h2 = new long[2 * n + 1];
        pw1 = new long[2 * n + 1];
        pw2 = new long[2 * n + 1];
        pw1[0] = pw2[0] = 1;
        for (int i = 0; i < 2 * n; i++) {
            h1[i + 1] = (h1[i] * 131 + u.charAt(i)) % MOD1;
            h2[i + 1] = (h2[i] * 137 + u.charAt(i)) % MOD2;
            pw1[i + 1] = pw1[i] * 131 % MOD1;
            pw2[i + 1] = pw2[i] * 137 % MOD2;
        }

        int bestPrefix = ends.get(0);
        for (int e = 1; e < ends.size(); e++) {
            int k = ends.get(e);
            int j = bestPrefix;
            int same = lcp(2 * n - j, 2 * n - k, j);
            if (same < j) {
                if (t.charAt(n - k + same) < t.charAt(n - j + same)) {
                    bestPrefix = k;
                }
                continue;
            }
            same = lcp(j, 2 * n - k + j, k - j);
            if (same < k - j && t.charAt(n - k + j + same) < s.charAt(j + same)) {
                bestPrefix = k;
            }
        }

        String bySuffix = s.substring(0, bestSuffix) + t.substring(0, n - bestSuffix);
        String byPrefix = t.substring(n - bestPrefix) + s.substring(bestPrefix);
        return bySuffix.compareTo(byPrefix) <= 0 ? bySuffix : byPrefix;
    }

    private int[] zFunction(String w) {
        int m = w.length();
        int[] z = new int[m];
        z[0] = m;
        int left = 0, right = 0;
        for (int i = 1; i < m; i++) {
            if (i < right) {
                z[i] = Math.min(right - i, z[i - left]);
            }
            while (i + z[i] < m && w.charAt(z[i]) == w.charAt(i + z[i])) {
                z[i]++;
            }
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    private boolean sameHash(int i, int j, int len) {
        long a1 = ((h1[i + len] - h1[i] * pw1[len]) % MOD1 + MOD1) % MOD1;
        long b1 = ((h1[j + len] - h1[j] * pw1[len]) % MOD1 + MOD1) % MOD1;
        if (a1 != b1) {
            return false;
        }
        long a2 = ((h2[i + len] - h2[i] * pw2[len]) % MOD2 + MOD2) % MOD2;
        long b2 = ((h2[j + len] - h2[j] * pw2[len]) % MOD2 + MOD2) % MOD2;
        return a2 == b2;
    }

    private int lcp(int i, int j, int limit) {
        int lo = 0, hi = limit;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (sameHash(i, j, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

```cpp
class Solution {
    static constexpr long long MOD1 = 1'000'000'007LL;
    static constexpr long long MOD2 = 1'000'000'009LL;
    vector<long long> h1, h2, pw1, pw2;

    vector<int> zFunction(const string& w) {
        int m = w.size();
        vector<int> z(m, 0);
        z[0] = m;
        int left = 0, right = 0;
        for (int i = 1; i < m; i++) {
            if (i < right) {
                z[i] = min(right - i, z[i - left]);
            }
            while (i + z[i] < m && w[z[i]] == w[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    long long substringHash(const vector<long long>& h, const vector<long long>& pw, long long mod, int i, int len) {
        return ((h[i + len] - h[i] * pw[len]) % mod + mod) % mod;
    }

    bool sameHash(int i, int j, int len) {
        return substringHash(h1, pw1, MOD1, i, len) == substringHash(h1, pw1, MOD1, j, len) &&
               substringHash(h2, pw2, MOD2, i, len) == substringHash(h2, pw2, MOD2, j, len);
    }

    int lcp(int i, int j, int limit) {
        int lo = 0, hi = limit;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (sameHash(i, j, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }

public:
    string lexSmallest(string s) {
        int n = s.size();
        string t(s.rbegin(), s.rend());

        vector<int> zt = zFunction(t);
        vector<int> zst = zFunction(t + "#" + s);
        int bestSuffix = 0;
        for (int q = 1; q < n; q++) {
            int p = bestSuffix;
            int same = min(zst[n + 1 + p], q - p);
            if (same < q - p) {
                if (s[p + same] < t[same]) {
                    bestSuffix = q;
                }
                continue;
            }
            same = min(zt[q - p], n - q);
            if (same < n - q && t[same] < t[q - p + same]) {
                bestSuffix = q;
            }
        }

        char low = *min_element(s.begin(), s.end());
        vector<int> ends;
        int longest = 0, run = 0;
        for (int i = 0; i < n; i++) {
            run = s[i] == low ? run + 1 : 0;
            if (run > 0 && (i + 1 == n || s[i + 1] != low)) {
                if (run > longest) {
                    longest = run;
                    ends.clear();
                }
                if (run == longest) {
                    ends.push_back(i + 1);
                }
            }
        }

        string u = s + t;
        h1.assign(2 * n + 1, 0);
        h2.assign(2 * n + 1, 0);
        pw1.assign(2 * n + 1, 1);
        pw2.assign(2 * n + 1, 1);
        for (int i = 0; i < 2 * n; i++) {
            h1[i + 1] = (h1[i] * 131 + u[i]) % MOD1;
            h2[i + 1] = (h2[i] * 137 + u[i]) % MOD2;
            pw1[i + 1] = pw1[i] * 131 % MOD1;
            pw2[i + 1] = pw2[i] * 137 % MOD2;
        }

        int bestPrefix = ends[0];
        for (size_t e = 1; e < ends.size(); e++) {
            int k = ends[e];
            int j = bestPrefix;
            int same = lcp(2 * n - j, 2 * n - k, j);
            if (same < j) {
                if (t[n - k + same] < t[n - j + same]) {
                    bestPrefix = k;
                }
                continue;
            }
            same = lcp(j, 2 * n - k + j, k - j);
            if (same < k - j && t[n - k + j + same] < s[j + same]) {
                bestPrefix = k;
            }
        }

        string bySuffix = s.substr(0, bestSuffix) + t.substr(0, n - bestSuffix);
        string byPrefix = t.substr(n - bestPrefix) + s.substr(bestPrefix);
        return min(bySuffix, byPrefix);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    lexSmallest(s) {
        const n = s.length;
        const t = s.split('').reverse().join('');

        const zt = this.zFunction(t);
        const zst = this.zFunction(t + '#' + s);
        let bestSuffix = 0;
        for (let q = 1; q < n; q++) {
            const p = bestSuffix;
            let same = Math.min(zst[n + 1 + p], q - p);
            if (same < q - p) {
                if (s[p + same] < t[same]) {
                    bestSuffix = q;
                }
                continue;
            }
            same = Math.min(zt[q - p], n - q);
            if (same < n - q && t[same] < t[q - p + same]) {
                bestSuffix = q;
            }
        }

        let low = 'z';
        for (const ch of s) {
            if (ch < low) {
                low = ch;
            }
        }
        let ends = [];
        let longest = 0;
        let run = 0;
        for (let i = 0; i < n; i++) {
            run = s[i] === low ? run + 1 : 0;
            if (run > 0 && (i + 1 === n || s[i + 1] !== low)) {
                if (run > longest) {
                    longest = run;
                    ends = [];
                }
                if (run === longest) {
                    ends.push(i + 1);
                }
            }
        }

        const hasher = new PairHasher(s + t);
        let bestPrefix = ends[0];
        for (let e = 1; e < ends.length; e++) {
            const k = ends[e];
            const j = bestPrefix;
            let same = hasher.lcp(2 * n - j, 2 * n - k, j);
            if (same < j) {
                if (t[n - k + same] < t[n - j + same]) {
                    bestPrefix = k;
                }
                continue;
            }
            same = hasher.lcp(j, 2 * n - k + j, k - j);
            if (same < k - j && t[n - k + j + same] < s[j + same]) {
                bestPrefix = k;
            }
        }

        const bySuffix = s.slice(0, bestSuffix) + t.slice(0, n - bestSuffix);
        const byPrefix = t.slice(n - bestPrefix) + s.slice(bestPrefix);
        return bySuffix <= byPrefix ? bySuffix : byPrefix;
    }

    /**
     * @param {string} w
     * @return {number[]}
     */
    zFunction(w) {
        const m = w.length;
        const z = new Array(m).fill(0);
        z[0] = m;
        let left = 0;
        let right = 0;
        for (let i = 1; i < m; i++) {
            if (i < right) {
                z[i] = Math.min(right - i, z[i - left]);
            }
            while (i + z[i] < m && w[z[i]] === w[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }
}

class PairHasher {
    /**
     * @param {string} u
     */
    constructor(u) {
        this.mods = [1_000_000_007, 1_000_000_009];
        this.bases = [131, 137];
        this.h = this.mods.map(() => new Array(u.length + 1).fill(0));
        this.pw = this.mods.map(() => new Array(u.length + 1).fill(1));
        for (let r = 0; r < 2; r++) {
            const mod = this.mods[r];
            const base = this.bases[r];
            for (let i = 0; i < u.length; i++) {
                this.h[r][i + 1] =
                    (this.h[r][i] * base + u.charCodeAt(i)) % mod;
                this.pw[r][i + 1] = (this.pw[r][i] * base) % mod;
            }
        }
    }

    /**
     * @param {number} a
     * @param {number} b
     * @param {number} mod
     * @return {number}
     */
    mulMod(a, b, mod) {
        return (((a * (b >>> 16)) % mod) * 65536 + a * (b & 65535)) % mod;
    }

    /**
     * @param {number} i
     * @param {number} j
     * @param {number} len
     * @return {boolean}
     */
    same(i, j, len) {
        for (let r = 0; r < 2; r++) {
            const mod = this.mods[r];
            const h = this.h[r];
            const p = this.pw[r][len];
            const a = (h[i + len] - this.mulMod(h[i], p, mod) + mod) % mod;
            const b = (h[j + len] - this.mulMod(h[j], p, mod) + mod) % mod;
            if (a !== b) {
                return false;
            }
        }
        return true;
    }

    /**
     * @param {number} i
     * @param {number} j
     * @param {number} limit
     * @return {number}
     */
    lcp(i, j, limit) {
        let lo = 0;
        let hi = limit;
        while (lo < hi) {
            const mid = (lo + hi + 1) >> 1;
            if (this.same(i, j, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

```csharp
public class Solution {
    private const long MOD1 = 1_000_000_007L;
    private const long MOD2 = 1_000_000_009L;
    private long[] h1, h2, pw1, pw2;

    public string LexSmallest(string s) {
        int n = s.Length;
        char[] chars = s.ToCharArray();
        Array.Reverse(chars);
        string t = new string(chars);

        int[] zt = ZFunction(t);
        int[] zst = ZFunction(t + "#" + s);
        int bestSuffix = 0;
        for (int q = 1; q < n; q++) {
            int p = bestSuffix;
            int same = Math.Min(zst[n + 1 + p], q - p);
            if (same < q - p) {
                if (s[p + same] < t[same]) {
                    bestSuffix = q;
                }
                continue;
            }
            same = Math.Min(zt[q - p], n - q);
            if (same < n - q && t[same] < t[q - p + same]) {
                bestSuffix = q;
            }
        }

        char low = 'z';
        foreach (char c in s) {
            if (c < low) {
                low = c;
            }
        }
        List<int> ends = new List<int>();
        int longest = 0, run = 0;
        for (int i = 0; i < n; i++) {
            run = s[i] == low ? run + 1 : 0;
            if (run > 0 && (i + 1 == n || s[i + 1] != low)) {
                if (run > longest) {
                    longest = run;
                    ends.Clear();
                }
                if (run == longest) {
                    ends.Add(i + 1);
                }
            }
        }

        string u = s + t;
        h1 = new long[2 * n + 1];
        h2 = new long[2 * n + 1];
        pw1 = new long[2 * n + 1];
        pw2 = new long[2 * n + 1];
        pw1[0] = pw2[0] = 1;
        for (int i = 0; i < 2 * n; i++) {
            h1[i + 1] = (h1[i] * 131 + u[i]) % MOD1;
            h2[i + 1] = (h2[i] * 137 + u[i]) % MOD2;
            pw1[i + 1] = pw1[i] * 131 % MOD1;
            pw2[i + 1] = pw2[i] * 137 % MOD2;
        }

        int bestPrefix = ends[0];
        for (int e = 1; e < ends.Count; e++) {
            int k = ends[e];
            int j = bestPrefix;
            int same = Lcp(2 * n - j, 2 * n - k, j);
            if (same < j) {
                if (t[n - k + same] < t[n - j + same]) {
                    bestPrefix = k;
                }
                continue;
            }
            same = Lcp(j, 2 * n - k + j, k - j);
            if (same < k - j && t[n - k + j + same] < s[j + same]) {
                bestPrefix = k;
            }
        }

        string bySuffix = s.Substring(0, bestSuffix) + t.Substring(0, n - bestSuffix);
        string byPrefix = t.Substring(n - bestPrefix) + s.Substring(bestPrefix);
        return string.CompareOrdinal(bySuffix, byPrefix) <= 0 ? bySuffix : byPrefix;
    }

    private int[] ZFunction(string w) {
        int m = w.Length;
        int[] z = new int[m];
        z[0] = m;
        int left = 0, right = 0;
        for (int i = 1; i < m; i++) {
            if (i < right) {
                z[i] = Math.Min(right - i, z[i - left]);
            }
            while (i + z[i] < m && w[z[i]] == w[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }

    private bool SameHash(int i, int j, int len) {
        long a1 = ((h1[i + len] - h1[i] * pw1[len]) % MOD1 + MOD1) % MOD1;
        long b1 = ((h1[j + len] - h1[j] * pw1[len]) % MOD1 + MOD1) % MOD1;
        if (a1 != b1) {
            return false;
        }
        long a2 = ((h2[i + len] - h2[i] * pw2[len]) % MOD2 + MOD2) % MOD2;
        long b2 = ((h2[j + len] - h2[j] * pw2[len]) % MOD2 + MOD2) % MOD2;
        return a2 == b2;
    }

    private int Lcp(int i, int j, int limit) {
        int lo = 0, hi = limit;
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (SameHash(i, j, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

```go
func lexSmallest(s string) string {
    n := len(s)
    tb := []byte(s)
    for i, j := 0, n-1; i < j; i, j = i+1, j-1 {
        tb[i], tb[j] = tb[j], tb[i]
    }
    t := string(tb)

    zt := zFunction(t)
    zst := zFunction(t + "#" + s)
    bestSuffix := 0
    for q := 1; q < n; q++ {
        p := bestSuffix
        same := min(zst[n+1+p], q-p)
        if same < q-p {
            if s[p+same] < t[same] {
                bestSuffix = q
            }
            continue
        }
        same = min(zt[q-p], n-q)
        if same < n-q && t[same] < t[q-p+same] {
            bestSuffix = q
        }
    }

    low := byte('z')
    for i := 0; i < n; i++ {
        low = min(low, s[i])
    }
    ends := []int{}
    longest, run := 0, 0
    for i := 0; i < n; i++ {
        if s[i] == low {
            run++
        } else {
            run = 0
        }
        if run > 0 && (i+1 == n || s[i+1] != low) {
            if run > longest {
                longest = run
                ends = ends[:0]
            }
            if run == longest {
                ends = append(ends, i+1)
            }
        }
    }

    hasher := newPairHasher(s + t)
    bestPrefix := ends[0]
    for _, k := range ends[1:] {
        j := bestPrefix
        same := hasher.lcp(2*n-j, 2*n-k, j)
        if same < j {
            if t[n-k+same] < t[n-j+same] {
                bestPrefix = k
            }
            continue
        }
        same = hasher.lcp(j, 2*n-k+j, k-j)
        if same < k-j && t[n-k+j+same] < s[j+same] {
            bestPrefix = k
        }
    }

    bySuffix := s[:bestSuffix] + t[:n-bestSuffix]
    byPrefix := t[n-bestPrefix:] + s[bestPrefix:]
    if bySuffix <= byPrefix {
        return bySuffix
    }
    return byPrefix
}

func zFunction(w string) []int {
    m := len(w)
    z := make([]int, m)
    z[0] = m
    left, right := 0, 0
    for i := 1; i < m; i++ {
        if i < right {
            z[i] = min(right-i, z[i-left])
        }
        for i+z[i] < m && w[z[i]] == w[i+z[i]] {
            z[i]++
        }
        if i+z[i] > right {
            left, right = i, i+z[i]
        }
    }
    return z
}

type pairHasher struct {
    mods  [2]int
    h, pw [2][]int
}

func newPairHasher(u string) *pairHasher {
    ph := &pairHasher{mods: [2]int{1_000_000_007, 1_000_000_009}}
    bases := [2]int{131, 137}
    for r := 0; r < 2; r++ {
        ph.h[r] = make([]int, len(u)+1)
        ph.pw[r] = make([]int, len(u)+1)
        ph.pw[r][0] = 1
        for i := 0; i < len(u); i++ {
            ph.h[r][i+1] = (ph.h[r][i]*bases[r] + int(u[i])) % ph.mods[r]
            ph.pw[r][i+1] = ph.pw[r][i] * bases[r] % ph.mods[r]
        }
    }
    return ph
}

func (ph *pairHasher) same(i, j, length int) bool {
    for r := 0; r < 2; r++ {
        mod, h, p := ph.mods[r], ph.h[r], ph.pw[r][length]
        a := ((h[i+length]-h[i]*p)%mod + mod) % mod
        b := ((h[j+length]-h[j]*p)%mod + mod) % mod
        if a != b {
            return false
        }
    }
    return true
}

func (ph *pairHasher) lcp(i, j, limit int) int {
    lo, hi := 0, limit
    for lo < hi {
        mid := (lo + hi + 1) / 2
        if ph.same(i, j, mid) {
            lo = mid
        } else {
            hi = mid - 1
        }
    }
    return lo
}
```

```kotlin
class Solution {
    private val mod1 = 1_000_000_007L
    private val mod2 = 1_000_000_009L
    private lateinit var h1: LongArray
    private lateinit var h2: LongArray
    private lateinit var pw1: LongArray
    private lateinit var pw2: LongArray

    fun lexSmallest(s: String): String {
        val n = s.length
        val t = s.reversed()

        val zt = zFunction(t)
        val zst = zFunction(t + "#" + s)
        var bestSuffix = 0
        for (q in 1 until n) {
            val p = bestSuffix
            var same = minOf(zst[n + 1 + p], q - p)
            if (same < q - p) {
                if (s[p + same] < t[same]) {
                    bestSuffix = q
                }
                continue
            }
            same = minOf(zt[q - p], n - q)
            if (same < n - q && t[same] < t[q - p + same]) {
                bestSuffix = q
            }
        }

        val low = s.min()
        val ends = mutableListOf<Int>()
        var longest = 0
        var run = 0
        for (i in 0 until n) {
            run = if (s[i] == low) run + 1 else 0
            if (run > 0 && (i + 1 == n || s[i + 1] != low)) {
                if (run > longest) {
                    longest = run
                    ends.clear()
                }
                if (run == longest) {
                    ends.add(i + 1)
                }
            }
        }

        val u = s + t
        h1 = LongArray(2 * n + 1)
        h2 = LongArray(2 * n + 1)
        pw1 = LongArray(2 * n + 1) { 1L }
        pw2 = LongArray(2 * n + 1) { 1L }
        for (i in 0 until 2 * n) {
            h1[i + 1] = (h1[i] * 131 + u[i].code) % mod1
            h2[i + 1] = (h2[i] * 137 + u[i].code) % mod2
            pw1[i + 1] = pw1[i] * 131 % mod1
            pw2[i + 1] = pw2[i] * 137 % mod2
        }

        var bestPrefix = ends[0]
        for (e in 1 until ends.size) {
            val k = ends[e]
            val j = bestPrefix
            var same = lcp(2 * n - j, 2 * n - k, j)
            if (same < j) {
                if (t[n - k + same] < t[n - j + same]) {
                    bestPrefix = k
                }
                continue
            }
            same = lcp(j, 2 * n - k + j, k - j)
            if (same < k - j && t[n - k + j + same] < s[j + same]) {
                bestPrefix = k
            }
        }

        val bySuffix = s.substring(0, bestSuffix) + t.substring(0, n - bestSuffix)
        val byPrefix = t.substring(n - bestPrefix) + s.substring(bestPrefix)
        return if (bySuffix <= byPrefix) bySuffix else byPrefix
    }

    private fun zFunction(w: String): IntArray {
        val m = w.length
        val z = IntArray(m)
        z[0] = m
        var left = 0
        var right = 0
        for (i in 1 until m) {
            if (i < right) {
                z[i] = minOf(right - i, z[i - left])
            }
            while (i + z[i] < m && w[z[i]] == w[i + z[i]]) {
                z[i]++
            }
            if (i + z[i] > right) {
                left = i
                right = i + z[i]
            }
        }
        return z
    }

    private fun sameHash(i: Int, j: Int, len: Int): Boolean {
        val a1 = ((h1[i + len] - h1[i] * pw1[len]) % mod1 + mod1) % mod1
        val b1 = ((h1[j + len] - h1[j] * pw1[len]) % mod1 + mod1) % mod1
        if (a1 != b1) {
            return false
        }
        val a2 = ((h2[i + len] - h2[i] * pw2[len]) % mod2 + mod2) % mod2
        val b2 = ((h2[j + len] - h2[j] * pw2[len]) % mod2 + mod2) % mod2
        return a2 == b2
    }

    private fun lcp(i: Int, j: Int, limit: Int): Int {
        var lo = 0
        var hi = limit
        while (lo < hi) {
            val mid = (lo + hi + 1) / 2
            if (sameHash(i, j, mid)) {
                lo = mid
            } else {
                hi = mid - 1
            }
        }
        return lo
    }
}
```

```swift
class Solution {
    private let mods = [1_000_000_007, 1_000_000_009]
    private var h: [[Int]] = []
    private var pw: [[Int]] = []

    func lexSmallest(_ s: String) -> String {
        let a = Array(s.utf8)
        let n = a.count
        let t = Array(a.reversed())

        let zt = zFunction(t)
        let zst = zFunction(t + [UInt8(ascii: "#")] + a)
        var bestSuffix = 0
        for q in stride(from: 1, to: n, by: 1) {
            let p = bestSuffix
            var same = min(zst[n + 1 + p], q - p)
            if same < q - p {
                if a[p + same] < t[same] {
                    bestSuffix = q
                }
                continue
            }
            same = min(zt[q - p], n - q)
            if same < n - q && t[same] < t[q - p + same] {
                bestSuffix = q
            }
        }

        let low = a.min()!
        var ends: [Int] = []
        var longest = 0
        var run = 0
        for i in 0..<n {
            run = a[i] == low ? run + 1 : 0
            if run > 0 && (i + 1 == n || a[i + 1] != low) {
                if run > longest {
                    longest = run
                    ends.removeAll()
                }
                if run == longest {
                    ends.append(i + 1)
                }
            }
        }

        let u = a + t
        let bases = [131, 137]
        h = Array(repeating: Array(repeating: 0, count: 2 * n + 1), count: 2)
        pw = Array(repeating: Array(repeating: 1, count: 2 * n + 1), count: 2)
        for r in 0..<2 {
            for i in 0..<(2 * n) {
                h[r][i + 1] = (h[r][i] * bases[r] + Int(u[i])) % mods[r]
                pw[r][i + 1] = pw[r][i] * bases[r] % mods[r]
            }
        }

        var bestPrefix = ends[0]
        for k in ends.dropFirst() {
            let j = bestPrefix
            var same = lcp(2 * n - j, 2 * n - k, j)
            if same < j {
                if t[n - k + same] < t[n - j + same] {
                    bestPrefix = k
                }
                continue
            }
            same = lcp(j, 2 * n - k + j, k - j)
            if same < k - j && t[n - k + j + same] < a[j + same] {
                bestPrefix = k
            }
        }

        let bySuffix = Array(a[0..<bestSuffix]) + Array(t[0..<(n - bestSuffix)])
        let byPrefix = Array(t[(n - bestPrefix)...]) + Array(a[bestPrefix...])
        let best = bySuffix.lexicographicallyPrecedes(byPrefix) ? bySuffix : byPrefix
        return String(decoding: best, as: UTF8.self)
    }

    private func zFunction(_ w: [UInt8]) -> [Int] {
        let m = w.count
        var z = Array(repeating: 0, count: m)
        z[0] = m
        var left = 0
        var right = 0
        for i in stride(from: 1, to: m, by: 1) {
            if i < right {
                z[i] = min(right - i, z[i - left])
            }
            while i + z[i] < m && w[z[i]] == w[i + z[i]] {
                z[i] += 1
            }
            if i + z[i] > right {
                left = i
                right = i + z[i]
            }
        }
        return z
    }

    private func sameHash(_ i: Int, _ j: Int, _ len: Int) -> Bool {
        for r in 0..<2 {
            let mod = mods[r]
            let a = ((h[r][i + len] - h[r][i] * pw[r][len]) % mod + mod) % mod
            let b = ((h[r][j + len] - h[r][j] * pw[r][len]) % mod + mod) % mod
            if a != b {
                return false
            }
        }
        return true
    }

    private func lcp(_ i: Int, _ j: Int, _ limit: Int) -> Int {
        var lo = 0
        var hi = limit
        while lo < hi {
            let mid = (lo + hi + 1) / 2
            if sameHash(i, j, mid) {
                lo = mid
            } else {
                hi = mid - 1
            }
        }
        return lo
    }
}
```

```rust
const MODS: [i64; 2] = [1_000_000_007, 1_000_000_009];
const BASES: [i64; 2] = [131, 137];

struct PairHasher {
    h: [Vec<i64>; 2],
    pw: [Vec<i64>; 2],
}

impl PairHasher {
    fn new(u: &[u8]) -> Self {
        let mut h = [vec![0i64; u.len() + 1], vec![0i64; u.len() + 1]];
        let mut pw = [vec![1i64; u.len() + 1], vec![1i64; u.len() + 1]];
        for r in 0..2 {
            for i in 0..u.len() {
                h[r][i + 1] = (h[r][i] * BASES[r] + u[i] as i64) % MODS[r];
                pw[r][i + 1] = pw[r][i] * BASES[r] % MODS[r];
            }
        }
        PairHasher { h, pw }
    }

    fn same(&self, i: usize, j: usize, len: usize) -> bool {
        (0..2).all(|r| {
            let (h, p, m) = (&self.h[r], self.pw[r][len], MODS[r]);
            let a = ((h[i + len] - h[i] * p) % m + m) % m;
            let b = ((h[j + len] - h[j] * p) % m + m) % m;
            a == b
        })
    }

    fn lcp(&self, i: usize, j: usize, limit: usize) -> usize {
        let (mut lo, mut hi) = (0, limit);
        while lo < hi {
            let mid = (lo + hi + 1) / 2;
            if self.same(i, j, mid) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        lo
    }
}

fn z_function(w: &[u8]) -> Vec<usize> {
    let m = w.len();
    let mut z = vec![0usize; m];
    z[0] = m;
    let (mut left, mut right) = (0, 0);
    for i in 1..m {
        if i < right {
            z[i] = (right - i).min(z[i - left]);
        }
        while i + z[i] < m && w[z[i]] == w[i + z[i]] {
            z[i] += 1;
        }
        if i + z[i] > right {
            left = i;
            right = i + z[i];
        }
    }
    z
}

impl Solution {
    pub fn lex_smallest(s: String) -> String {
        let a = s.as_bytes();
        let n = a.len();
        let t: Vec<u8> = a.iter().rev().copied().collect();

        let zt = z_function(&t);
        let zst = z_function(&[&t[..], b"#", a].concat());
        let mut best_suffix = 0;
        for q in 1..n {
            let p = best_suffix;
            let same = zst[n + 1 + p].min(q - p);
            if same < q - p {
                if a[p + same] < t[same] {
                    best_suffix = q;
                }
                continue;
            }
            let same = zt[q - p].min(n - q);
            if same < n - q && t[same] < t[q - p + same] {
                best_suffix = q;
            }
        }

        let low = *a.iter().min().unwrap();
        let mut ends: Vec<usize> = Vec::new();
        let (mut longest, mut run) = (0, 0);
        for i in 0..n {
            run = if a[i] == low { run + 1 } else { 0 };
            if run > 0 && (i + 1 == n || a[i + 1] != low) {
                if run > longest {
                    longest = run;
                    ends.clear();
                }
                if run == longest {
                    ends.push(i + 1);
                }
            }
        }

        let hasher = PairHasher::new(&[a, &t[..]].concat());
        let mut best_prefix = ends[0];
        for &k in &ends[1..] {
            let j = best_prefix;
            let same = hasher.lcp(2 * n - j, 2 * n - k, j);
            if same < j {
                if t[n - k + same] < t[n - j + same] {
                    best_prefix = k;
                }
                continue;
            }
            let same = hasher.lcp(j, 2 * n - k + j, k - j);
            if same < k - j && t[n - k + j + same] < a[j + same] {
                best_prefix = k;
            }
        }

        let by_suffix = [&a[..best_suffix], &t[..n - best_suffix]].concat();
        let by_prefix = [&t[n - best_prefix..], &a[best_prefix..]].concat();
        String::from_utf8(by_suffix.min(by_prefix)).unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    lexSmallest(s: string): string {
        const n = s.length;
        const t = s.split('').reverse().join('');

        const zt = this.zFunction(t);
        const zst = this.zFunction(t + '#' + s);
        let bestSuffix = 0;
        for (let q = 1; q < n; q++) {
            const p = bestSuffix;
            let same = Math.min(zst[n + 1 + p], q - p);
            if (same < q - p) {
                if (s[p + same] < t[same]) {
                    bestSuffix = q;
                }
                continue;
            }
            same = Math.min(zt[q - p], n - q);
            if (same < n - q && t[same] < t[q - p + same]) {
                bestSuffix = q;
            }
        }

        let low = 'z';
        for (const ch of s) {
            if (ch < low) {
                low = ch;
            }
        }
        let ends: number[] = [];
        let longest = 0;
        let run = 0;
        for (let i = 0; i < n; i++) {
            run = s[i] === low ? run + 1 : 0;
            if (run > 0 && (i + 1 === n || s[i + 1] !== low)) {
                if (run > longest) {
                    longest = run;
                    ends = [];
                }
                if (run === longest) {
                    ends.push(i + 1);
                }
            }
        }

        const hasher = new PairHasher(s + t);
        let bestPrefix = ends[0];
        for (let e = 1; e < ends.length; e++) {
            const k = ends[e];
            const j = bestPrefix;
            let same = hasher.lcp(2 * n - j, 2 * n - k, j);
            if (same < j) {
                if (t[n - k + same] < t[n - j + same]) {
                    bestPrefix = k;
                }
                continue;
            }
            same = hasher.lcp(j, 2 * n - k + j, k - j);
            if (same < k - j && t[n - k + j + same] < s[j + same]) {
                bestPrefix = k;
            }
        }

        const bySuffix = s.slice(0, bestSuffix) + t.slice(0, n - bestSuffix);
        const byPrefix = t.slice(n - bestPrefix) + s.slice(bestPrefix);
        return bySuffix <= byPrefix ? bySuffix : byPrefix;
    }

    private zFunction(w: string): number[] {
        const m = w.length;
        const z = new Array(m).fill(0);
        z[0] = m;
        let left = 0;
        let right = 0;
        for (let i = 1; i < m; i++) {
            if (i < right) {
                z[i] = Math.min(right - i, z[i - left]);
            }
            while (i + z[i] < m && w[z[i]] === w[i + z[i]]) {
                z[i]++;
            }
            if (i + z[i] > right) {
                left = i;
                right = i + z[i];
            }
        }
        return z;
    }
}

class PairHasher {
    private mods = [1_000_000_007, 1_000_000_009];
    private bases = [131, 137];
    private h: number[][];
    private pw: number[][];

    constructor(u: string) {
        this.h = this.mods.map(() => new Array(u.length + 1).fill(0));
        this.pw = this.mods.map(() => new Array(u.length + 1).fill(1));
        for (let r = 0; r < 2; r++) {
            const mod = this.mods[r];
            const base = this.bases[r];
            for (let i = 0; i < u.length; i++) {
                this.h[r][i + 1] =
                    (this.h[r][i] * base + u.charCodeAt(i)) % mod;
                this.pw[r][i + 1] = (this.pw[r][i] * base) % mod;
            }
        }
    }

    private mulMod(a: number, b: number, mod: number): number {
        return (((a * (b >>> 16)) % mod) * 65536 + a * (b & 65535)) % mod;
    }

    private same(i: number, j: number, len: number): boolean {
        for (let r = 0; r < 2; r++) {
            const mod = this.mods[r];
            const h = this.h[r];
            const p = this.pw[r][len];
            const a = (h[i + len] - this.mulMod(h[i], p, mod) + mod) % mod;
            const b = (h[j + len] - this.mulMod(h[j], p, mod) + mod) % mod;
            if (a !== b) {
                return false;
            }
        }
        return true;
    }

    lcp(i: number, j: number, limit: number): number {
        let lo = 0;
        let hi = limit;
        while (lo < hi) {
            const mid = (lo + hi + 1) >> 1;
            if (this.same(i, j, mid)) {
                lo = mid;
            } else {
                hi = mid - 1;
            }
        }
        return lo;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Skipping the Required Operation

The operation must be done exactly once, even when `s` is already the smallest possible string. Reversing a single character (`k = 1`) leaves the string unchanged, so `s` itself is always reachable. Do not return `s` as a shortcut, though, because a different `k` may produce something smaller, as in `"zxy"`, whose answer is `"xzy"`.

### Missing the Whole-String Reversal

Reversing all `n` characters is both the first-`n` and the last-`n` case. Counting it in only one family is fine, but leaving it out of both loses a valid candidate, such as `s = "cba"`, whose answer is `"abc"`.

### Comparing Candidates by Building Strings

Building every candidate and comparing it takes $O(n)$ each, which is quadratic overall. Compare candidates implicitly using the Z-function and hashes instead, and build only the two final strings.

### Trusting a Single Hash Without Care

A rolling hash can collide, which would make two different substrings look equal and corrupt the comparison. Use a large modulus, or two moduli, and a base that is not tiny so collisions are extremely unlikely.
