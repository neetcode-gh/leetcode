## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Maintaining character frequency invariants over contiguous substrings in linear time
- **Character Frequency Arrays** - Indexing lowercase English letters into a fixed-size array of length `26`
- **Enumerating Fixed Constraints** - Fixing a small bounded parameter (the number of distinct letters, at most `26`) to turn an unconstrained search into linear scans

---

## 1. Variable-Length Sliding Window

### Intuition

At first glance, finding all substrings where every present letter appears exactly `count` times seems hard to express as a single sliding window because expanding the window can fix one letter's deficit while creating an excess for another. The key observation is that `s` only contains lowercase English letters, so any valid substring has between `1` and `26` distinct letters.

If we fix the number of distinct letters to `targetUnique`, then a valid substring must have length `targetUnique * count`, at most `targetUnique` distinct letters, and every letter's frequency at most `count`. By the pigeonhole principle, whenever a window satisfies both upper bounds and reaches length `targetUnique * count`, it must contain **exact** counts of `count` for all `targetUnique` letters. Maintaining both invariants with a shrinking left pointer finds every valid substring of that length in a single pass.

### Algorithm

1. Count `maxUnique`, the number of distinct characters in `s` (at most `26`).
2. Initialize `res = 0`.
3. For each `targetUnique` from `1` to `maxUnique`:
    - Compute `targetLen = targetUnique * count`. If `targetLen > n`, stop early since larger `targetUnique` values cannot fit.
    - Initialize `freq[26]` to zeros, `distinct = 0`, and `left = 0`.
    - For `right` from `0` to `n - 1`:
        - Let `c = s[right] - 'a'`. If `freq[c] == 0`, increment `distinct`. Increment `freq[c]`.
        - While `distinct > targetUnique` or `freq[c] > count`:
            - Let `leftChar = s[left] - 'a'`. Decrement `freq[leftChar]`, and if it becomes `0`, decrement `distinct`. Increment `left`.
        - If `right - left + 1 == targetLen`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def equalCountSubstrings(self, s: str, count: int) -> int:
        n = len(s)
        max_unique = len(set(s))
        res = 0

        for target_unique in range(1, max_unique + 1):
            target_len = target_unique * count
            if target_len > n:
                break

            freq = [0] * 26
            distinct = 0
            left = 0

            for right, ch in enumerate(s):
                c = ord(ch) - 97
                if freq[c] == 0:
                    distinct += 1
                freq[c] += 1

                while distinct > target_unique or freq[c] > count:
                    left_char = ord(s[left]) - 97
                    freq[left_char] -= 1
                    if freq[left_char] == 0:
                        distinct -= 1
                    left += 1

                if right - left + 1 == target_len:
                    res += 1

        return res
```

```java
class Solution {
    public int equalCountSubstrings(String s, int count) {
        int n = s.length();
        boolean[] seen = new boolean[26];
        int maxUnique = 0;
        for (int i = 0; i < n; i++) {
            int idx = s.charAt(i) - 'a';
            if (!seen[idx]) {
                seen[idx] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int targetUnique = 1; targetUnique <= maxUnique; targetUnique++) {
            int targetLen = targetUnique * count;
            if (targetLen > n) {
                break;
            }

            int[] freq = new int[26];
            int distinct = 0;
            int left = 0;

            for (int right = 0; right < n; right++) {
                int c = s.charAt(right) - 'a';
                if (freq[c] == 0) {
                    distinct++;
                }
                freq[c]++;

                while (distinct > targetUnique || freq[c] > count) {
                    int leftChar = s.charAt(left) - 'a';
                    freq[leftChar]--;
                    if (freq[leftChar] == 0) {
                        distinct--;
                    }
                    left++;
                }

                if (right - left + 1 == targetLen) {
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
    int equalCountSubstrings(string s, int count) {
        int n = s.size();
        bool seen[26] = {false};
        int maxUnique = 0;
        for (char ch : s) {
            if (!seen[ch - 'a']) {
                seen[ch - 'a'] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int targetUnique = 1; targetUnique <= maxUnique; targetUnique++) {
            int targetLen = targetUnique * count;
            if (targetLen > n) {
                break;
            }

            int freq[26] = {0};
            int distinct = 0;
            int left = 0;

            for (int right = 0; right < n; right++) {
                int c = s[right] - 'a';
                if (freq[c] == 0) {
                    distinct++;
                }
                freq[c]++;

                while (distinct > targetUnique || freq[c] > count) {
                    int leftChar = s[left] - 'a';
                    if (--freq[leftChar] == 0) {
                        distinct--;
                    }
                    left++;
                }

                if (right - left + 1 == targetLen) {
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
     * @param {number} count
     * @return {number}
     */
    equalCountSubstrings(s, count) {
        const n = s.length;
        const maxUnique = new Set(s).size;
        let res = 0;

        for (let targetUnique = 1; targetUnique <= maxUnique; targetUnique++) {
            const targetLen = targetUnique * count;
            if (targetLen > n) {
                break;
            }

            const freq = new Int32Array(26);
            let distinct = 0;
            let left = 0;

            for (let right = 0; right < n; right++) {
                const c = s.charCodeAt(right) - 97;
                if (freq[c] === 0) {
                    distinct++;
                }
                freq[c]++;

                while (distinct > targetUnique || freq[c] > count) {
                    const leftChar = s.charCodeAt(left) - 97;
                    freq[leftChar]--;
                    if (freq[leftChar] === 0) {
                        distinct--;
                    }
                    left++;
                }

                if (right - left + 1 === targetLen) {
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
    public int EqualCountSubstrings(string s, int count) {
        int n = s.Length;
        bool[] seen = new bool[26];
        int maxUnique = 0;
        foreach (char ch in s) {
            if (!seen[ch - 'a']) {
                seen[ch - 'a'] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int targetUnique = 1; targetUnique <= maxUnique; targetUnique++) {
            int targetLen = targetUnique * count;
            if (targetLen > n) {
                break;
            }

            int[] freq = new int[26];
            int distinct = 0;
            int left = 0;

            for (int right = 0; right < n; right++) {
                int c = s[right] - 'a';
                if (freq[c] == 0) {
                    distinct++;
                }
                freq[c]++;

                while (distinct > targetUnique || freq[c] > count) {
                    int leftChar = s[left] - 'a';
                    freq[leftChar]--;
                    if (freq[leftChar] == 0) {
                        distinct--;
                    }
                    left++;
                }

                if (right - left + 1 == targetLen) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func equalCountSubstrings(s string, count int) int {
    n := len(s)
    var seen [26]bool
    maxUnique := 0
    for i := 0; i < n; i++ {
        idx := s[i] - 'a'
        if !seen[idx] {
            seen[idx] = true
            maxUnique++
        }
    }

    res := 0
    for targetUnique := 1; targetUnique <= maxUnique; targetUnique++ {
        targetLen := targetUnique * count
        if targetLen > n {
            break
        }

        var freq [26]int
        distinct := 0
        left := 0

        for right := 0; right < n; right++ {
            c := s[right] - 'a'
            if freq[c] == 0 {
                distinct++
            }
            freq[c]++

            for distinct > targetUnique || freq[c] > count {
                leftChar := s[left] - 'a'
                freq[leftChar]--
                if freq[leftChar] == 0 {
                    distinct--
                }
                left++
            }

            if right-left+1 == targetLen {
                res++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun equalCountSubstrings(s: String, count: Int): Int {
        val n = s.length
        val seen = BooleanArray(26)
        var maxUnique = 0
        for (ch in s) {
            val idx = ch - 'a'
            if (!seen[idx]) {
                seen[idx] = true
                maxUnique++
            }
        }

        var res = 0
        for (targetUnique in 1..maxUnique) {
            val targetLen = targetUnique * count
            if (targetLen > n) {
                break
            }

            val freq = IntArray(26)
            var distinct = 0
            var left = 0

            for (right in 0 until n) {
                val c = s[right] - 'a'
                if (freq[c] == 0) {
                    distinct++
                }
                freq[c]++

                while (distinct > targetUnique || freq[c] > count) {
                    val leftChar = s[left] - 'a'
                    freq[leftChar]--
                    if (freq[leftChar] == 0) {
                        distinct--
                    }
                    left++
                }

                if (right - left + 1 == targetLen) {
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
    func equalCountSubstrings(_ s: String, _ count: Int) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var seen = [Bool](repeating: false, count: 26)
        var maxUnique = 0
        for b in bytes {
            let idx = Int(b - 97)
            if !seen[idx] {
                seen[idx] = true
                maxUnique += 1
            }
        }

        var res = 0
        for targetUnique in 1...maxUnique {
            let targetLen = targetUnique * count
            if targetLen > n {
                break
            }

            var freq = [Int](repeating: 0, count: 26)
            var distinct = 0
            var left = 0

            for right in 0..<n {
                let c = Int(bytes[right] - 97)
                if freq[c] == 0 {
                    distinct += 1
                }
                freq[c] += 1

                while distinct > targetUnique || freq[c] > count {
                    let leftChar = Int(bytes[left] - 97)
                    freq[leftChar] -= 1
                    if freq[leftChar] == 0 {
                        distinct -= 1
                    }
                    left += 1
                }

                if right - left + 1 == targetLen {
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
    pub fn equal_count_substrings(s: String, count: i32) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let count = count as usize;

        let mut seen = [false; 26];
        let mut max_unique = 0;
        for &b in bytes {
            let idx = (b - b'a') as usize;
            if !seen[idx] {
                seen[idx] = true;
                max_unique += 1;
            }
        }

        let mut res = 0;
        for target_unique in 1..=max_unique {
            let target_len = target_unique * count;
            if target_len > n {
                break;
            }

            let mut freq = [0usize; 26];
            let mut distinct = 0;
            let mut left = 0;

            for right in 0..n {
                let c = (bytes[right] - b'a') as usize;
                if freq[c] == 0 {
                    distinct += 1;
                }
                freq[c] += 1;

                while distinct > target_unique || freq[c] > count {
                    let left_char = (bytes[left] - b'a') as usize;
                    freq[left_char] -= 1;
                    if freq[left_char] == 0 {
                        distinct -= 1;
                    }
                    left += 1;
                }

                if right - left + 1 == target_len {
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
     * @param {number} count
     * @return {number}
     */
    equalCountSubstrings(s: string, count: number): number {
        const n = s.length;
        const maxUnique = new Set(s).size;
        let res = 0;

        for (let targetUnique = 1; targetUnique <= maxUnique; targetUnique++) {
            const targetLen = targetUnique * count;
            if (targetLen > n) {
                break;
            }

            const freq = new Int32Array(26);
            let distinct = 0;
            let left = 0;

            for (let right = 0; right < n; right++) {
                const c = s.charCodeAt(right) - 97;
                if (freq[c] === 0) {
                    distinct++;
                }
                freq[c]++;

                while (distinct > targetUnique || freq[c] > count) {
                    const leftChar = s.charCodeAt(left) - 97;
                    freq[leftChar]--;
                    if (freq[leftChar] === 0) {
                        distinct--;
                    }
                    left++;
                }

                if (right - left + 1 === targetLen) {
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

- Time complexity: $O(|\Sigma| \cdot n)$
- Space complexity: $O(|\Sigma|)$

> Where $n$ is the length of `s` and $|\Sigma| \le 26$ is the number of distinct lowercase letters in `s`. Since $|\Sigma|$ is bounded by `26`, this simplifies to $O(n)$ time and $O(1)$ space.

---

## 2. Fixed-Length Sliding Window

### Intuition

Since every valid substring with `distinct` unique letters has an exact length of `width = distinct * count`, we do not even need a shrinking `while` loop. We can slide a fixed-size window of length `width` across `s` and track `exact` — the number of letters whose current frequency in the window equals `count`.

Whenever a full window of length `width` has `exact == distinct`, those `distinct` letters already account for all `distinct * count` characters in the window. No other letter can appear, so the window is guaranteed to be valid.

### Algorithm

1. Count `maxUnique`, the number of distinct characters in `s`.
2. Initialize `res = 0`.
3. For each `distinct` from `1` to `maxUnique`:
    - Let `width = distinct * count`. If `width > n`, stop early.
    - Initialize `freq[26]` to zeros and `exact = 0`.
    - For `i` from `0` to `n - 1`:
        - Let `x = s[i] - 'a'`. If `freq[x] == count`, decrement `exact`; increment `freq[x]`; if `freq[x] == count`, increment `exact`.
        - If `i >= width`:
            - Let `y = s[i - width] - 'a'`. If `freq[y] == count`, decrement `exact`; decrement `freq[y]`; if `freq[y] == count`, increment `exact`.
        - If `i + 1 >= width` and `exact == distinct`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def equalCountSubstrings(self, s: str, count: int) -> int:
        n = len(s)
        max_unique = len(set(s))
        res = 0

        for distinct in range(1, max_unique + 1):
            width = distinct * count
            if width > n:
                break

            freq = [0] * 26
            exact = 0

            for i, ch in enumerate(s):
                x = ord(ch) - 97
                if freq[x] == count:
                    exact -= 1
                freq[x] += 1
                if freq[x] == count:
                    exact += 1

                if i >= width:
                    y = ord(s[i - width]) - 97
                    if freq[y] == count:
                        exact -= 1
                    freq[y] -= 1
                    if freq[y] == count:
                        exact += 1

                if i + 1 >= width and exact == distinct:
                    res += 1

        return res
```

```java
class Solution {
    public int equalCountSubstrings(String s, int count) {
        int n = s.length();
        boolean[] seen = new boolean[26];
        int maxUnique = 0;
        for (int i = 0; i < n; i++) {
            int idx = s.charAt(i) - 'a';
            if (!seen[idx]) {
                seen[idx] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int distinct = 1; distinct <= maxUnique; distinct++) {
            int width = distinct * count;
            if (width > n) {
                break;
            }

            int[] freq = new int[26];
            int exact = 0;

            for (int i = 0; i < n; i++) {
                int x = s.charAt(i) - 'a';
                if (freq[x] == count) {
                    exact--;
                }
                freq[x]++;
                if (freq[x] == count) {
                    exact++;
                }

                if (i >= width) {
                    int y = s.charAt(i - width) - 'a';
                    if (freq[y] == count) {
                        exact--;
                    }
                    freq[y]--;
                    if (freq[y] == count) {
                        exact++;
                    }
                }

                if (i + 1 >= width && exact == distinct) {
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
    int equalCountSubstrings(string s, int count) {
        int n = s.size();
        bool seen[26] = {false};
        int maxUnique = 0;
        for (char ch : s) {
            if (!seen[ch - 'a']) {
                seen[ch - 'a'] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int distinct = 1; distinct <= maxUnique; distinct++) {
            int width = distinct * count;
            if (width > n) {
                break;
            }

            int freq[26] = {0};
            int exact = 0;

            for (int i = 0; i < n; i++) {
                int x = s[i] - 'a';
                if (freq[x] == count) {
                    exact--;
                }
                freq[x]++;
                if (freq[x] == count) {
                    exact++;
                }

                if (i >= width) {
                    int y = s[i - width] - 'a';
                    if (freq[y] == count) {
                        exact--;
                    }
                    freq[y]--;
                    if (freq[y] == count) {
                        exact++;
                    }
                }

                if (i + 1 >= width && exact == distinct) {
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
     * @param {number} count
     * @return {number}
     */
    equalCountSubstrings(s, count) {
        const n = s.length;
        const maxUnique = new Set(s).size;
        let res = 0;

        for (let distinct = 1; distinct <= maxUnique; distinct++) {
            const width = distinct * count;
            if (width > n) {
                break;
            }

            const freq = new Int32Array(26);
            let exact = 0;

            for (let i = 0; i < n; i++) {
                const x = s.charCodeAt(i) - 97;
                if (freq[x] === count) {
                    exact--;
                }
                freq[x]++;
                if (freq[x] === count) {
                    exact++;
                }

                if (i >= width) {
                    const y = s.charCodeAt(i - width) - 97;
                    if (freq[y] === count) {
                        exact--;
                    }
                    freq[y]--;
                    if (freq[y] === count) {
                        exact++;
                    }
                }

                if (i + 1 >= width && exact === distinct) {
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
    public int EqualCountSubstrings(string s, int count) {
        int n = s.Length;
        bool[] seen = new bool[26];
        int maxUnique = 0;
        foreach (char ch in s) {
            if (!seen[ch - 'a']) {
                seen[ch - 'a'] = true;
                maxUnique++;
            }
        }

        int res = 0;
        for (int distinct = 1; distinct <= maxUnique; distinct++) {
            int width = distinct * count;
            if (width > n) {
                break;
            }

            int[] freq = new int[26];
            int exact = 0;

            for (int i = 0; i < n; i++) {
                int x = s[i] - 'a';
                if (freq[x] == count) {
                    exact--;
                }
                freq[x]++;
                if (freq[x] == count) {
                    exact++;
                }

                if (i >= width) {
                    int y = s[i - width] - 'a';
                    if (freq[y] == count) {
                        exact--;
                    }
                    freq[y]--;
                    if (freq[y] == count) {
                        exact++;
                    }
                }

                if (i + 1 >= width && exact == distinct) {
                    res++;
                }
            }
        }

        return res;
    }
}
```

```go
func equalCountSubstrings(s string, count int) int {
    n := len(s)
    var seen [26]bool
    maxUnique := 0
    for i := 0; i < n; i++ {
        idx := s[i] - 'a'
        if !seen[idx] {
            seen[idx] = true
            maxUnique++
        }
    }

    res := 0
    for distinct := 1; distinct <= maxUnique; distinct++ {
        width := distinct * count
        if width > n {
            break
        }

        var freq [26]int
        exact := 0

        for i := 0; i < n; i++ {
            x := s[i] - 'a'
            if freq[x] == count {
                exact--
            }
            freq[x]++
            if freq[x] == count {
                exact++
            }

            if i >= width {
                y := s[i-width] - 'a'
                if freq[y] == count {
                    exact--
                }
                freq[y]--
                if freq[y] == count {
                    exact++
                }
            }

            if i+1 >= width && exact == distinct {
                res++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun equalCountSubstrings(s: String, count: Int): Int {
        val n = s.length
        val seen = BooleanArray(26)
        var maxUnique = 0
        for (ch in s) {
            val idx = ch - 'a'
            if (!seen[idx]) {
                seen[idx] = true
                maxUnique++
            }
        }

        var res = 0
        for (distinct in 1..maxUnique) {
            val width = distinct * count
            if (width > n) {
                break
            }

            val freq = IntArray(26)
            var exact = 0

            for (i in 0 until n) {
                val x = s[i] - 'a'
                if (freq[x] == count) {
                    exact--
                }
                freq[x]++
                if (freq[x] == count) {
                    exact++
                }

                if (i >= width) {
                    val y = s[i - width] - 'a'
                    if (freq[y] == count) {
                        exact--
                    }
                    freq[y]--
                    if (freq[y] == count) {
                        exact++
                    }
                }

                if (i + 1 >= width && exact == distinct) {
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
    func equalCountSubstrings(_ s: String, _ count: Int) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var seen = [Bool](repeating: false, count: 26)
        var maxUnique = 0
        for b in bytes {
            let idx = Int(b - 97)
            if !seen[idx] {
                seen[idx] = true
                maxUnique += 1
            }
        }

        var res = 0
        for distinct in 1...maxUnique {
            let width = distinct * count
            if width > n {
                break
            }

            var freq = [Int](repeating: 0, count: 26)
            var exact = 0

            for i in 0..<n {
                let x = Int(bytes[i] - 97)
                if freq[x] == count {
                    exact -= 1
                }
                freq[x] += 1
                if freq[x] == count {
                    exact += 1
                }

                if i >= width {
                    let y = Int(bytes[i - width] - 97)
                    if freq[y] == count {
                        exact -= 1
                    }
                    freq[y] -= 1
                    if freq[y] == count {
                        exact += 1
                    }
                }

                if i + 1 >= width && exact == distinct {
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
    pub fn equal_count_substrings(s: String, count: i32) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let count = count as usize;

        let mut seen = [false; 26];
        let mut max_unique = 0;
        for &b in bytes {
            let idx = (b - b'a') as usize;
            if !seen[idx] {
                seen[idx] = true;
                max_unique += 1;
            }
        }

        let mut res = 0;
        for distinct in 1..=max_unique {
            let width = distinct * count;
            if width > n {
                break;
            }

            let mut freq = [0usize; 26];
            let mut exact = 0;

            for i in 0..n {
                let x = (bytes[i] - b'a') as usize;
                if freq[x] == count {
                    exact -= 1;
                }
                freq[x] += 1;
                if freq[x] == count {
                    exact += 1;
                }

                if i >= width {
                    let y = (bytes[i - width] - b'a') as usize;
                    if freq[y] == count {
                        exact -= 1;
                    }
                    freq[y] -= 1;
                    if freq[y] == count {
                        exact += 1;
                    }
                }

                if i + 1 >= width && exact == distinct {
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
     * @param {number} count
     * @return {number}
     */
    equalCountSubstrings(s: string, count: number): number {
        const n = s.length;
        const maxUnique = new Set(s).size;
        let res = 0;

        for (let distinct = 1; distinct <= maxUnique; distinct++) {
            const width = distinct * count;
            if (width > n) {
                break;
            }

            const freq = new Int32Array(26);
            let exact = 0;

            for (let i = 0; i < n; i++) {
                const x = s.charCodeAt(i) - 97;
                if (freq[x] === count) {
                    exact--;
                }
                freq[x]++;
                if (freq[x] === count) {
                    exact++;
                }

                if (i >= width) {
                    const y = s.charCodeAt(i - width) - 97;
                    if (freq[y] === count) {
                        exact--;
                    }
                    freq[y]--;
                    if (freq[y] === count) {
                        exact++;
                    }
                }

                if (i + 1 >= width && exact === distinct) {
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

- Time complexity: $O(|\Sigma| \cdot n)$
- Space complexity: $O(|\Sigma|)$

> Where $n$ is the length of `s` and $|\Sigma| \le 26$ is the number of distinct lowercase letters in `s`. Since $|\Sigma|$ is bounded by `26`, this simplifies to $O(n)$ time and $O(1)$ space.

---

## Common Pitfalls

### Forgetting to Decrement `exact` When a Count Moves Away From `count`

In the fixed-length sliding window, a letter stops matching `count` both when its frequency rises from `count` to `count + 1` and when its frequency drops from `count` to `count - 1`. Checking only whether the new frequency equals `count` without checking the previous frequency before modifying `freq[x]` causes `exact` to drift and overcount valid substrings.

### Checking Validity Before the Window Reaches Full Length

In the fixed-length window, you must wait until `i + 1 >= width` before checking `exact == distinct`. Even though `exact` cannot reach `distinct` before `width` characters have been processed, checking the full-window condition explicitly prevents subtle bugs if the validation check is ever altered.

### Scanning All 26 Frequencies at Every Index

Checking all `26` buckets inside the inner loop adds another factor of `26`, turning $O(26 \cdot n)$ into $O(26^2 \cdot n)$ (over $2 \times 10^7$ operations when `n = 30000`). Maintaining the `exact` counter (or the variable-length window invariants) keeps each window step strictly $O(1)$.
