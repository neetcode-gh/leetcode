## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Palindromes & String Slicing** - Reducing the problem to finding the longest palindromic prefix of a string
- **Rolling Hash (Rabin-Karp)** - Computing forward and reverse polynomial hashes incrementally in $O(1)$ per character
- **KMP Algorithm (Prefix Function / LPS Array)** - Finding the longest proper prefix that is also a suffix in $O(n)$ time

---

## 1. Rolling Hash (Rabin-Karp)

### Intuition

To make `s` a palindrome by adding the fewest characters to the front, we want to keep the **longest palindromic prefix** `s[0..longest - 1]` untouched and prepend the reverse of the remaining suffix `s[longest..]`. A prefix is a palindrome if and only if reading it forward produces the same string as reading it backward. Using polynomial rolling hashes, we can maintain both the forward hash and the reverse hash of `s[0..i]` in $O(1)$ time per character. Using two independent `(base, mod)` pairs makes hash collisions practically impossible while keeping auxiliary space $O(1)$ beyond the output string.

### Algorithm

1. Initialize two rolling hash pairs `(base1, mod1) = (29, 10^9 + 7)` and `(base2, mod2) = (31, 10^9 + 9)`, with `fwd1 = rev1 = fwd2 = rev2 = 0`, `pow1 = pow2 = 1`, and `longest = 0`.
2. Iterate `i` from `0` to `len(s) - 1`:
   - Convert `s[i]` to a 1-based integer `val = s[i] - 'a' + 1` (mapping `'a'` to `1` prevents leading-zero collisions).
   - Update both forward hashes: `fwd = (fwd * base + val) % mod`.
   - Update both reverse hashes: `rev = (rev + val * pow) % mod`, then `pow = (pow * base) % mod`.
   - If `fwd1 == rev1` and `fwd2 == rev2`, update `longest = i + 1`.
3. Reverse the suffix `s[longest..]` and prepend it to `s`.

::tabs-start

```python
class Solution:
    def shortestPalindrome(self, s: str) -> str:
        base1, mod1 = 29, 10**9 + 7
        base2, mod2 = 31, 10**9 + 9
        fwd1 = rev1 = fwd2 = rev2 = 0
        pow1 = pow2 = 1
        longest = 0

        for i, ch in enumerate(s):
            val = ord(ch) - ord('a') + 1
            fwd1 = (fwd1 * base1 + val) % mod1
            rev1 = (rev1 + val * pow1) % mod1
            pow1 = (pow1 * base1) % mod1

            fwd2 = (fwd2 * base2 + val) % mod2
            rev2 = (rev2 + val * pow2) % mod2
            pow2 = (pow2 * base2) % mod2

            if fwd1 == rev1 and fwd2 == rev2:
                longest = i + 1

        return s[longest:][::-1] + s
```

```java
public class Solution {
    public String shortestPalindrome(String s) {
        long base1 = 29, mod1 = 1_000_000_007L;
        long base2 = 31, mod2 = 1_000_000_009L;
        long fwd1 = 0, rev1 = 0, pow1 = 1;
        long fwd2 = 0, rev2 = 0, pow2 = 1;
        int longest = 0;

        for (int i = 0; i < s.length(); i++) {
            long val = s.charAt(i) - 'a' + 1;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if (fwd1 == rev1 && fwd2 == rev2) {
                longest = i + 1;
            }
        }

        String suffix = s.substring(longest);
        return new StringBuilder(suffix).reverse().toString() + s;
    }
}
```

```cpp
class Solution {
public:
    string shortestPalindrome(string s) {
        const long long base1 = 29, mod1 = 1000000007LL;
        const long long base2 = 31, mod2 = 1000000009LL;
        long long fwd1 = 0, rev1 = 0, pow1 = 1;
        long long fwd2 = 0, rev2 = 0, pow2 = 1;
        int longest = 0;

        for (int i = 0; i < static_cast<int>(s.size()); i++) {
            long long val = s[i] - 'a' + 1;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if (fwd1 == rev1 && fwd2 == rev2) {
                longest = i + 1;
            }
        }

        string suffix = s.substr(longest);
        reverse(suffix.begin(), suffix.end());
        return suffix + s;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    shortestPalindrome(s) {
        const base1 = 29, mod1 = 1000000007;
        const base2 = 31, mod2 = 1000000009;
        let fwd1 = 0, rev1 = 0, pow1 = 1;
        let fwd2 = 0, rev2 = 0, pow2 = 1;
        let longest = 0;

        for (let i = 0; i < s.length; i++) {
            const val = s.charCodeAt(i) - 96;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if (fwd1 === rev1 && fwd2 === rev2) {
                longest = i + 1;
            }
        }

        const prefix = s.slice(longest).split('').reverse().join('');
        return prefix + s;
    }
}
```

```csharp
public class Solution {
    public string ShortestPalindrome(string s) {
        long base1 = 29, mod1 = 1000000007L;
        long base2 = 31, mod2 = 1000000009L;
        long fwd1 = 0, rev1 = 0, pow1 = 1;
        long fwd2 = 0, rev2 = 0, pow2 = 1;
        int longest = 0;

        for (int i = 0; i < s.Length; i++) {
            long val = s[i] - 'a' + 1;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if (fwd1 == rev1 && fwd2 == rev2) {
                longest = i + 1;
            }
        }

        char[] suffix = s.Substring(longest).ToCharArray();
        Array.Reverse(suffix);
        return new string(suffix) + s;
    }
}
```

```go
func shortestPalindrome(s string) string {
    const base1, mod1 int64 = 29, 1000000007
    const base2, mod2 int64 = 31, 1000000009
    var fwd1, rev1, fwd2, rev2 int64
    var pow1, pow2 int64 = 1, 1
    longest := 0

    for i := 0; i < len(s); i++ {
        val := int64(s[i]-'a') + 1
        fwd1 = (fwd1*base1 + val) % mod1
        rev1 = (rev1 + val*pow1) % mod1
        pow1 = (pow1 * base1) % mod1

        fwd2 = (fwd2*base2 + val) % mod2
        rev2 = (rev2 + val*pow2) % mod2
        pow2 = (pow2 * base2) % mod2

        if fwd1 == rev1 && fwd2 == rev2 {
            longest = i + 1
        }
    }

    suffix := []byte(s[longest:])
    for i, j := 0, len(suffix)-1; i < j; i, j = i+1, j-1 {
        suffix[i], suffix[j] = suffix[j], suffix[i]
    }
    return string(suffix) + s
}
```

```kotlin
class Solution {
    fun shortestPalindrome(s: String): String {
        val base1 = 29L
        val mod1 = 1_000_000_007L
        val base2 = 31L
        val mod2 = 1_000_000_009L
        var fwd1 = 0L
        var rev1 = 0L
        var pow1 = 1L
        var fwd2 = 0L
        var rev2 = 0L
        var pow2 = 1L
        var longest = 0

        for (i in s.indices) {
            val v = (s[i] - 'a' + 1).toLong()
            fwd1 = (fwd1 * base1 + v) % mod1
            rev1 = (rev1 + v * pow1) % mod1
            pow1 = (pow1 * base1) % mod1

            fwd2 = (fwd2 * base2 + v) % mod2
            rev2 = (rev2 + v * pow2) % mod2
            pow2 = (pow2 * base2) % mod2

            if (fwd1 == rev1 && fwd2 == rev2) {
                longest = i + 1
            }
        }

        return s.substring(longest).reversed() + s
    }
}
```

```swift
class Solution {
    func shortestPalindrome(_ s: String) -> String {
        let bytes = Array(s.utf8)
        let base1: Int64 = 29, mod1: Int64 = 1_000_000_007
        let base2: Int64 = 31, mod2: Int64 = 1_000_000_009
        var fwd1: Int64 = 0, rev1: Int64 = 0, pow1: Int64 = 1
        var fwd2: Int64 = 0, rev2: Int64 = 0, pow2: Int64 = 1
        var longest = 0

        for i in 0..<bytes.count {
            let val = Int64(bytes[i] - 96)
            fwd1 = (fwd1 * base1 + val) % mod1
            rev1 = (rev1 + val * pow1) % mod1
            pow1 = (pow1 * base1) % mod1

            fwd2 = (fwd2 * base2 + val) % mod2
            rev2 = (rev2 + val * pow2) % mod2
            pow2 = (pow2 * base2) % mod2

            if fwd1 == rev1 && fwd2 == rev2 {
                longest = i + 1
            }
        }

        let prefix = String(decoding: bytes[longest...].reversed(), as: UTF8.self)
        return prefix + s
    }
}
```

```rust
impl Solution {
    pub fn shortest_palindrome(s: String) -> String {
        let bytes = s.as_bytes();
        let (base1, mod1): (u64, u64) = (29, 1_000_000_007);
        let (base2, mod2): (u64, u64) = (31, 1_000_000_009);
        let (mut fwd1, mut rev1, mut pow1): (u64, u64, u64) = (0, 0, 1);
        let (mut fwd2, mut rev2, mut pow2): (u64, u64, u64) = (0, 0, 1);
        let mut longest = 0;

        for (i, &b) in bytes.iter().enumerate() {
            let val = (b - b'a' + 1) as u64;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if fwd1 == rev1 && fwd2 == rev2 {
                longest = i + 1;
            }
        }

        let prefix: String = s[longest..].chars().rev().collect();
        format!("{}{}", prefix, s)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    shortestPalindrome(s: string): string {
        const base1 = 29, mod1 = 1000000007;
        const base2 = 31, mod2 = 1000000009;
        let fwd1 = 0, rev1 = 0, pow1 = 1;
        let fwd2 = 0, rev2 = 0, pow2 = 1;
        let longest = 0;

        for (let i = 0; i < s.length; i++) {
            const val = s.charCodeAt(i) - 96;
            fwd1 = (fwd1 * base1 + val) % mod1;
            rev1 = (rev1 + val * pow1) % mod1;
            pow1 = (pow1 * base1) % mod1;

            fwd2 = (fwd2 * base2 + val) % mod2;
            rev2 = (rev2 + val * pow2) % mod2;
            pow2 = (pow2 * base2) % mod2;

            if (fwd1 === rev1 && fwd2 === rev2) {
                longest = i + 1;
            }
        }

        const prefix = s.slice(longest).split('').reverse().join('');
        return prefix + s;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for building the output string ($O(1)$ auxiliary space).

> Where $n$ is the length of the string `s`.

---

## 2. KMP (Prefix Function)

### Intuition

For a deterministic, collision-free $O(n)$ solution, we can reduce the longest palindromic prefix to a classic KMP prefix-function query. Consider the combined string `combined = s + "#" + reverse(s)`, where `#` is a sentinel character that never appears in `s`. Any prefix of `combined` that also equals a suffix of `combined` cannot cross the `#` separator, so it must be a prefix of `s` that matches a suffix of `reverse(s)` — which is precisely a palindromic prefix of `s`. Therefore, the last entry of the KMP LPS (Longest Prefix Suffix) array of `combined` gives the exact length of the longest palindromic prefix of `s`.

### Algorithm

1. Compute `rev = reverse(s)` and form `combined = s + "#" + rev`.
2. Build the KMP prefix-function array `lps` of length `len(combined)` initialized to zeros:
   - For `i` from `1` to `len(combined) - 1`:
     - Start with `j = lps[i - 1]`.
     - While `j > 0` and `combined[i] != combined[j]`, fall back to `j = lps[j - 1]`.
     - If `combined[i] == combined[j]`, increment `j`.
     - Set `lps[i] = j`.
3. Let `longest = lps[len(combined) - 1]`. Prepend `rev[0 .. len(s) - longest - 1]` to `s` and return the result.

::tabs-start

```python
class Solution:
    def shortestPalindrome(self, s: str) -> str:
        rev = s[::-1]
        combined = s + "#" + rev
        lps = [0] * len(combined)

        for i in range(1, len(combined)):
            j = lps[i - 1]
            while j > 0 and combined[i] != combined[j]:
                j = lps[j - 1]
            if combined[i] == combined[j]:
                j += 1
            lps[i] = j

        return rev[:len(s) - lps[-1]] + s
```

```java
public class Solution {
    public String shortestPalindrome(String s) {
        String rev = new StringBuilder(s).reverse().toString();
        String combined = s + "#" + rev;
        int[] lps = new int[combined.length()];

        for (int i = 1; i < combined.length(); i++) {
            int j = lps[i - 1];
            while (j > 0 && combined.charAt(i) != combined.charAt(j)) {
                j = lps[j - 1];
            }
            if (combined.charAt(i) == combined.charAt(j)) {
                j++;
            }
            lps[i] = j;
        }

        return rev.substring(0, s.length() - lps[lps.length - 1]) + s;
    }
}
```

```cpp
class Solution {
public:
    string shortestPalindrome(string s) {
        string rev(s.rbegin(), s.rend());
        string combined = s + "#" + rev;
        vector<int> lps(combined.size(), 0);

        for (int i = 1; i < static_cast<int>(combined.size()); i++) {
            int j = lps[i - 1];
            while (j > 0 && combined[i] != combined[j]) {
                j = lps[j - 1];
            }
            if (combined[i] == combined[j]) {
                j++;
            }
            lps[i] = j;
        }

        return rev.substr(0, s.size() - lps.back()) + s;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    shortestPalindrome(s) {
        const rev = s.split('').reverse().join('');
        const combined = s + '#' + rev;
        const lps = new Array(combined.length).fill(0);

        for (let i = 1; i < combined.length; i++) {
            let j = lps[i - 1];
            while (j > 0 && combined[i] !== combined[j]) {
                j = lps[j - 1];
            }
            if (combined[i] === combined[j]) {
                j++;
            }
            lps[i] = j;
        }

        return rev.slice(0, s.length - lps[lps.length - 1]) + s;
    }
}
```

```csharp
public class Solution {
    public string ShortestPalindrome(string s) {
        char[] chars = s.ToCharArray();
        Array.Reverse(chars);
        string rev = new string(chars);
        string combined = s + "#" + rev;
        int[] lps = new int[combined.Length];

        for (int i = 1; i < combined.Length; i++) {
            int j = lps[i - 1];
            while (j > 0 && combined[i] != combined[j]) {
                j = lps[j - 1];
            }
            if (combined[i] == combined[j]) {
                j++;
            }
            lps[i] = j;
        }

        return rev.Substring(0, s.Length - lps[lps.Length - 1]) + s;
    }
}
```

```go
func shortestPalindrome(s string) string {
    chars := []byte(s)
    for i, j := 0, len(chars)-1; i < j; i, j = i+1, j-1 {
        chars[i], chars[j] = chars[j], chars[i]
    }
    rev := string(chars)
    combined := s + "#" + rev
    lps := make([]int, len(combined))

    for i := 1; i < len(combined); i++ {
        j := lps[i-1]
        for j > 0 && combined[i] != combined[j] {
            j = lps[j-1]
        }
        if combined[i] == combined[j] {
            j++
        }
        lps[i] = j
    }

    return rev[:len(s)-lps[len(lps)-1]] + s
}
```

```kotlin
class Solution {
    fun shortestPalindrome(s: String): String {
        val rev = s.reversed()
        val combined = s + "#" + rev
        val lps = IntArray(combined.length)

        for (i in 1 until combined.length) {
            var j = lps[i - 1]
            while (j > 0 && combined[i] != combined[j]) {
                j = lps[j - 1]
            }
            if (combined[i] == combined[j]) {
                j++
            }
            lps[i] = j
        }

        return rev.substring(0, s.length - lps.last()) + s
    }
}
```

```swift
class Solution {
    func shortestPalindrome(_ s: String) -> String {
        let bytes = Array(s.utf8)
        let rev = Array(bytes.reversed())
        let combined = bytes + [UInt8(35)] + rev
        var lps = Array(repeating: 0, count: combined.count)

        for i in 1..<combined.count {
            var j = lps[i - 1]
            while j > 0 && combined[i] != combined[j] {
                j = lps[j - 1]
            }
            if combined[i] == combined[j] {
                j += 1
            }
            lps[i] = j
        }

        return String(decoding: rev.prefix(bytes.count - lps.last!), as: UTF8.self) + s
    }
}
```

```rust
impl Solution {
    pub fn shortest_palindrome(s: String) -> String {
        let rev: String = s.chars().rev().collect();
        let combined = format!("{}#{}", s, rev);
        let bytes = combined.as_bytes();
        let mut lps = vec![0; bytes.len()];

        for i in 1..bytes.len() {
            let mut j = lps[i - 1];
            while j > 0 && bytes[i] != bytes[j] {
                j = lps[j - 1];
            }
            if bytes[i] == bytes[j] {
                j += 1;
            }
            lps[i] = j;
        }

        format!("{}{}", &rev[..s.len() - lps[lps.len() - 1]], s)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {string}
     */
    shortestPalindrome(s: string): string {
        const rev = s.split('').reverse().join('');
        const combined = s + '#' + rev;
        const lps = new Array<number>(combined.length).fill(0);

        for (let i = 1; i < combined.length; i++) {
            let j = lps[i - 1];
            while (j > 0 && combined[i] !== combined[j]) {
                j = lps[j - 1];
            }
            if (combined[i] === combined[j]) {
                j++;
            }
            lps[i] = j;
        }

        return rev.slice(0, s.length - lps[lps.length - 1]) + s;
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

### Omitting the Separator Character in KMP

Concatenating `s + reverse(s)` directly without a separator like `#` allows the matched prefix-suffix to exceed `len(s)` (for example, `"aaaa"` becomes `"aaaaaaaa"` with `lps[-1] = 7 > 4`), causing negative slice indices or wrong answers. Always insert a sentinel character not in the input alphabet between `s` and `reverse(s)`.

### Mapping `'a'` to `0` in Rolling Hash

Assigning `'a' -> 0` makes `"a"`, `"aa"`, and `"aaa"` all hash to `0`, causing false palindromic prefix matches on strings like `"aab"`. Always map `'a'` to `1` (and `'z'` to `26`) so every character contributes a non-zero digit.

### Falling Back to $O(n^2)$ Prefix Checking

Checking whether every prefix `s[0..i]` is a palindrome (or using naive two-pointer recursion without linear-time matching) degrades to $O(n^2)$ on inputs of length up to $50{,}000$ such as `"a" * 49999 + "b"` or alternating strings, resulting in Time Limit Exceeded. Use rolling hash or KMP to stay strictly $O(n)$.
