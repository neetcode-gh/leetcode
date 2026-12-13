## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Traversal & Substrings** - Identifying contiguous substrings by their start and end indices $(i, j)$ with $i \le j$
- **Character Frequency Counting** - Using a fixed-size array of length $26$ to count occurrences of lowercase English letters
- **Combinatorics (Triangular Numbers)** - Counting valid index pairs using $\frac{f(f + 1)}{2}$ and using 64-bit integers to prevent overflow

---

## 1. Brute Force

### Intuition

A substring `s[i..j]` qualifies if and only if its first character `s[i]` equals its last character `s[j]`. By enumerating every possible starting index `i` and every ending index `j >= i`, we can directly check whether `s[i] == s[j]` and increment the answer. Note that starting `j` at `i` naturally includes all single-character substrings.

### Algorithm

1. Initialize `res = 0` and let $n$ be the length of `s`.
2. For each starting index `i` from `0` to `n - 1`:
   - For each ending index `j` from `i` to `n - 1`:
     - If `s[i] == s[j]`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        n = len(s)
        res = 0
        for i in range(n):
            for j in range(i, n):
                if s[i] == s[j]:
                    res += 1
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        int n = s.length();
        long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s.charAt(i) == s.charAt(j)) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        int n = s.size();
        long long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s[i] == s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s) {
        const n = s.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                if (s[i] === s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        int n = s.Length;
        long res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                if (s[i] == s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    n := len(s)
    var res int64
    for i := 0; i < n; i++ {
        for j := i; j < n; j++ {
            if s[i] == s[j] {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val n = s.length
        var res = 0L
        for (i in 0 until n) {
            for (j in i until n) {
                if (s[i] == s[j]) {
                    res++
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        let chars = Array(s.utf8)
        let n = chars.count
        var res = 0
        for i in 0..<n {
            for j in i..<n {
                if chars[i] == chars[j] {
                    res += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let b = s.as_bytes();
        let n = b.len();
        let mut res: i64 = 0;
        for i in 0..n {
            for j in i..n {
                if b[i] == b[j] {
                    res += 1;
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s: string): number {
        const n = s.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i; j < n; j++) {
                if (s[i] === s[j]) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Prefix Count

### Intuition

Instead of checking all pairs of indices, think about how many valid substrings end at the current character `c`. Any earlier occurrence of `c` in the prefix can serve as the starting index, and the current position itself forms a length-$1$ valid substring. Therefore, if we increment the running count of `c` first, the updated `count[c]` equals the exact number of valid substrings ending at this index.

### Algorithm

1. Initialize an array `count` of size $26$ with zeros and a 64-bit counter `res = 0`.
2. Iterate through each character `c` in `s`:
   - Increment `count[c - 'a']` by $1$.
   - Add `count[c - 'a']` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        count = [0] * 26
        res = 0
        for c in s:
            count[ord(c) - ord("a")] += 1
            res += count[ord(c) - ord("a")]
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        long[] count = new long[26];
        long res = 0;
        for (char c : s.toCharArray()) {
            count[c - 'a']++;
            res += count[c - 'a'];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        long long count[26] = {};
        long long res = 0;
        for (char c : s) {
            count[c - 'a']++;
            res += count[c - 'a'];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s) {
        const count = new Array(26).fill(0);
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            count[c]++;
            res += count[c];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        long[] count = new long[26];
        long res = 0;
        foreach (char c in s) {
            count[c - 'a']++;
            res += count[c - 'a'];
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    count := [26]int64{}
    var res int64
    for i := 0; i < len(s); i++ {
        c := s[i] - 'a'
        count[c]++
        res += count[c]
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val count = LongArray(26)
        var res = 0L
        for (c in s) {
            count[c - 'a']++
            res += count[c - 'a']
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        var count = [Int](repeating: 0, count: 26)
        var res = 0
        for c in s.utf8 {
            let idx = Int(c - 97)
            count[idx] += 1
            res += count[idx]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let mut count = [0i64; 26];
        let mut res: i64 = 0;
        for &b in s.as_bytes() {
            let c = (b - b'a') as usize;
            count[c] += 1;
            res += count[c];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s: string): number {
        const count: number[] = new Array(26).fill(0);
        let res = 0;
        for (let i = 0; i < s.length; i++) {
            const c = s.charCodeAt(i) - 97;
            count[c]++;
            res += count[c];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since we have at most $26$ different characters.

---

## 3. Math

### Intuition

Whether two indices form a valid substring depends only on the character at those two positions, not on what lies between them. If a letter appears $f$ times in `s`, we can pick any two distinct occurrences as start and end in $\binom{f}{2} = \frac{f(f - 1)}{2}$ ways, plus $f$ single-character substrings, giving $\frac{f(f - 1)}{2} + f = \frac{f(f + 1)}{2}$ valid substrings for that letter. Summing this formula across all $26$ letters yields the total count.

### Algorithm

1. Initialize an array `count` of size $26$ with zeros.
2. Iterate through `s` and increment `count[c - 'a']` for each character `c`.
3. Initialize a 64-bit accumulator `res = 0`.
4. For each frequency `f` in `count`, add `f * (f + 1) / 2` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        count = [0] * 26
        for c in s:
            count[ord(c) - ord("a")] += 1

        res = 0
        for f in count:
            res += f * (f + 1) // 2
        return res
```

```java
public class Solution {
    public long numberOfSubstrings(String s) {
        long[] count = new long[26];
        for (char c : s.toCharArray()) {
            count[c - 'a']++;
        }

        long res = 0;
        for (long f : count) {
            res += f * (f + 1) / 2;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long numberOfSubstrings(string s) {
        long long count[26] = {};
        for (char c : s) {
            count[c - 'a']++;
        }

        long long res = 0;
        for (long long f : count) {
            res += f * (f + 1) / 2;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s) {
        const count = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            count[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const f of count) {
            res += (f * (f + 1)) / 2;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long NumberOfSubstrings(string s) {
        long[] count = new long[26];
        foreach (char c in s) {
            count[c - 'a']++;
        }

        long res = 0;
        foreach (long f in count) {
            res += f * (f + 1) / 2;
        }
        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int64 {
    count := [26]int64{}
    for i := 0; i < len(s); i++ {
        count[s[i]-'a']++
    }

    var res int64
    for _, f := range count {
        res += f * (f + 1) / 2
    }
    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Long {
        val count = LongArray(26)
        for (c in s) {
            count[c - 'a']++
        }

        var res = 0L
        for (f in count) {
            res += f * (f + 1) / 2
        }
        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        var count = [Int](repeating: 0, count: 26)
        for c in s.utf8 {
            count[Int(c - 97)] += 1
        }

        var res = 0
        for f in count {
            res += f * (f + 1) / 2
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i64 {
        let mut count = [0i64; 26];
        for &b in s.as_bytes() {
            count[(b - b'a') as usize] += 1;
        }

        let mut res: i64 = 0;
        for &f in &count {
            res += f * (f + 1) / 2;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} s
     * @return {number}
     */
    numberOfSubstrings(s: string): number {
        const count: number[] = new Array(26).fill(0);
        for (let i = 0; i < s.length; i++) {
            count[s.charCodeAt(i) - 97]++;
        }

        let res = 0;
        for (const f of count) {
            res += (f * (f + 1)) / 2;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ since we have at most $26$ different characters.

---

## Common Pitfalls

### 32-Bit Integer Overflow

With up to $10^5$ identical characters, the result reaches $\frac{10^5 \cdot (10^5 + 1)}{2} \approx 5 \times 10^9$, which overflows a signed 32-bit integer ($2{,}147{,}483{,}647$). Both `res` and the frequency values `f` must be stored as 64-bit integers (`long`, `long long`, or `int64`) before computing `f * (f + 1) / 2`.

### Missing Single-Character Substrings

Using $\frac{f(f - 1)}{2}$ only counts substrings of length $2$ or more and drops every single-character substring. Be sure to use $\frac{f(f + 1)}{2}$ in the math approach, and in the prefix count approach, increment `count[c]` *before* adding it to `res`.

### Exceeding Time Limit with Nested Loops

Enumerating all $(i, j)$ pairs takes $O(n^2)$ time, which is up to $5 \times 10^9$ iterations for $n = 10^5$ and will time out. Counting frequencies per letter solves the problem in a single $O(n)$ pass.
