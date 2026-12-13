## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sliding Window** - Expanding and shrinking a contiguous window while tracking character frequencies
- **Prefix Sums & Binary Search** - Computing character counts over any substring in $O(1)$ time and finding the earliest valid endpoint
- **Subarray Counting** - Counting all valid extensions of a minimal valid window in $O(1)$ time

---

## 1. Prefix Sum + Binary Search

### Intuition

If a substring `s[l..r]` contains at least one `'a'`, one `'b'`, and one `'c'`, then every longer substring starting at `l` and ending at `r, r + 1, ..., n - 1` also contains all three characters. This monotonicity lets us fix each starting index `l` and binary search for the smallest ending index `r` where `s[l..r]` contains all three letters.

Using prefix sums of the frequencies of `'a'`, `'b'`, and `'c'`, we can check whether `s[l..mid]` contains all three characters in $O(1)$ time. Once we find the earliest valid endpoint `firstValid`, there are `n - firstValid` valid substrings starting at `l`.

### Algorithm

1. Let `n` be the length of `s`. Build three prefix count arrays `prefA`, `prefB`, and `prefC` of size `n + 1`, where `prefX[i + 1]` stores the count of character `X` in `s[0..i]`.
2. Initialize `res = 0`.
3. For each starting index `l` from `0` to `n - 1`:
   - Binary search `lo = l`, `hi = n - 1`, with `firstValid = n`.
   - At `mid = lo + (hi - lo) / 2`, check if `prefA[mid + 1] > prefA[l]`, `prefB[mid + 1] > prefB[l]`, and `prefC[mid + 1] > prefC[l]`.
   - If all three hold, set `firstValid = mid` and search left (`hi = mid - 1`); otherwise search right (`lo = mid + 1`).
   - Add `n - firstValid` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        n = len(s)
        pref_a = [0] * (n + 1)
        pref_b = [0] * (n + 1)
        pref_c = [0] * (n + 1)

        for i, ch in enumerate(s):
            pref_a[i + 1] = pref_a[i] + (1 if ch == 'a' else 0)
            pref_b[i + 1] = pref_b[i] + (1 if ch == 'b' else 0)
            pref_c[i + 1] = pref_c[i] + (1 if ch == 'c' else 0)

        res = 0
        for l in range(n):
            lo, hi = l, n - 1
            first_valid = n
            while lo <= hi:
                mid = (lo + hi) // 2
                if (
                    pref_a[mid + 1] > pref_a[l]
                    and pref_b[mid + 1] > pref_b[l]
                    and pref_c[mid + 1] > pref_c[l]
                ):
                    first_valid = mid
                    hi = mid - 1
                else:
                    lo = mid + 1
            res += n - first_valid

        return res
```

```java
public class Solution {
    public int numberOfSubstrings(String s) {
        int n = s.length();
        int[] prefA = new int[n + 1];
        int[] prefB = new int[n + 1];
        int[] prefC = new int[n + 1];

        for (int i = 0; i < n; i++) {
            char ch = s.charAt(i);
            prefA[i + 1] = prefA[i] + (ch == 'a' ? 1 : 0);
            prefB[i + 1] = prefB[i] + (ch == 'b' ? 1 : 0);
            prefC[i + 1] = prefC[i] + (ch == 'c' ? 1 : 0);
        }

        int res = 0;
        for (int l = 0; l < n; l++) {
            int lo = l, hi = n - 1, firstValid = n;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]) {
                    firstValid = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += n - firstValid;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        vector<int> prefA(n + 1, 0), prefB(n + 1, 0), prefC(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefA[i + 1] = prefA[i] + (s[i] == 'a');
            prefB[i + 1] = prefB[i] + (s[i] == 'b');
            prefC[i + 1] = prefC[i] + (s[i] == 'c');
        }

        int res = 0;
        for (int l = 0; l < n; l++) {
            int lo = l, hi = n - 1, firstValid = n;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]) {
                    firstValid = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += n - firstValid;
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
        const prefA = new Array(n + 1).fill(0);
        const prefB = new Array(n + 1).fill(0);
        const prefC = new Array(n + 1).fill(0);

        for (let i = 0; i < n; i++) {
            prefA[i + 1] = prefA[i] + (s[i] === 'a' ? 1 : 0);
            prefB[i + 1] = prefB[i] + (s[i] === 'b' ? 1 : 0);
            prefC[i + 1] = prefC[i] + (s[i] === 'c' ? 1 : 0);
        }

        let res = 0;
        for (let l = 0; l < n; l++) {
            let lo = l;
            let hi = n - 1;
            let firstValid = n;
            while (lo <= hi) {
                const mid = (lo + hi) >> 1;
                if (
                    prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]
                ) {
                    firstValid = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += n - firstValid;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubstrings(string s) {
        int n = s.Length;
        int[] prefA = new int[n + 1];
        int[] prefB = new int[n + 1];
        int[] prefC = new int[n + 1];

        for (int i = 0; i < n; i++) {
            prefA[i + 1] = prefA[i] + (s[i] == 'a' ? 1 : 0);
            prefB[i + 1] = prefB[i] + (s[i] == 'b' ? 1 : 0);
            prefC[i + 1] = prefC[i] + (s[i] == 'c' ? 1 : 0);
        }

        int res = 0;
        for (int l = 0; l < n; l++) {
            int lo = l, hi = n - 1, firstValid = n;
            while (lo <= hi) {
                int mid = lo + (hi - lo) / 2;
                if (prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]) {
                    firstValid = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += n - firstValid;
        }

        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int {
    n := len(s)
    prefA := make([]int, n+1)
    prefB := make([]int, n+1)
    prefC := make([]int, n+1)

    for i := 0; i < n; i++ {
        prefA[i+1] = prefA[i]
        prefB[i+1] = prefB[i]
        prefC[i+1] = prefC[i]
        if s[i] == 'a' {
            prefA[i+1]++
        } else if s[i] == 'b' {
            prefB[i+1]++
        } else {
            prefC[i+1]++
        }
    }

    res := 0
    for l := 0; l < n; l++ {
        lo, hi, firstValid := l, n-1, n
        for lo <= hi {
            mid := lo + (hi-lo)/2
            if prefA[mid+1] > prefA[l] &&
                prefB[mid+1] > prefB[l] &&
                prefC[mid+1] > prefC[l] {
                firstValid = mid
                hi = mid - 1
            } else {
                lo = mid + 1
            }
        }
        res += n - firstValid
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Int {
        val n = s.length
        val prefA = IntArray(n + 1)
        val prefB = IntArray(n + 1)
        val prefC = IntArray(n + 1)

        for (i in 0 until n) {
            prefA[i + 1] = prefA[i] + if (s[i] == 'a') 1 else 0
            prefB[i + 1] = prefB[i] + if (s[i] == 'b') 1 else 0
            prefC[i + 1] = prefC[i] + if (s[i] == 'c') 1 else 0
        }

        var res = 0
        for (l in 0 until n) {
            var lo = l
            var hi = n - 1
            var firstValid = n
            while (lo <= hi) {
                val mid = lo + (hi - lo) / 2
                if (prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]) {
                    firstValid = mid
                    hi = mid - 1
                } else {
                    lo = mid + 1
                }
            }
            res += n - firstValid
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var prefA = Array(repeating: 0, count: n + 1)
        var prefB = Array(repeating: 0, count: n + 1)
        var prefC = Array(repeating: 0, count: n + 1)

        for i in 0..<n {
            prefA[i + 1] = prefA[i] + (bytes[i] == 97 ? 1 : 0)
            prefB[i + 1] = prefB[i] + (bytes[i] == 98 ? 1 : 0)
            prefC[i + 1] = prefC[i] + (bytes[i] == 99 ? 1 : 0)
        }

        var res = 0
        for l in 0..<n {
            var lo = l
            var hi = n - 1
            var firstValid = n
            while lo <= hi {
                let mid = lo + (hi - lo) / 2
                if prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l] {
                    firstValid = mid
                    hi = mid - 1
                } else {
                    lo = mid + 1
                }
            }
            res += n - firstValid
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut pref_a = vec![0; n + 1];
        let mut pref_b = vec![0; n + 1];
        let mut pref_c = vec![0; n + 1];

        for i in 0..n {
            pref_a[i + 1] = pref_a[i] + i32::from(bytes[i] == b'a');
            pref_b[i + 1] = pref_b[i] + i32::from(bytes[i] == b'b');
            pref_c[i + 1] = pref_c[i] + i32::from(bytes[i] == b'c');
        }

        let mut res = 0;
        for l in 0..n {
            let (mut lo, mut hi) = (l, n - 1);
            let mut first_valid = n;
            while lo <= hi {
                let mid = lo + (hi - lo) / 2;
                if pref_a[mid + 1] > pref_a[l]
                    && pref_b[mid + 1] > pref_b[l]
                    && pref_c[mid + 1] > pref_c[l]
                {
                    first_valid = mid;
                    if mid == 0 {
                        break;
                    }
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += (n - first_valid) as i32;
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
        const prefA: number[] = new Array(n + 1).fill(0);
        const prefB: number[] = new Array(n + 1).fill(0);
        const prefC: number[] = new Array(n + 1).fill(0);

        for (let i = 0; i < n; i++) {
            prefA[i + 1] = prefA[i] + (s[i] === 'a' ? 1 : 0);
            prefB[i + 1] = prefB[i] + (s[i] === 'b' ? 1 : 0);
            prefC[i + 1] = prefC[i] + (s[i] === 'c' ? 1 : 0);
        }

        let res = 0;
        for (let l = 0; l < n; l++) {
            let lo = l;
            let hi = n - 1;
            let firstValid = n;
            while (lo <= hi) {
                const mid = (lo + hi) >> 1;
                if (
                    prefA[mid + 1] > prefA[l] &&
                    prefB[mid + 1] > prefB[l] &&
                    prefC[mid + 1] > prefC[l]
                ) {
                    firstValid = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            res += n - firstValid;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the string `s`.

---

## 2. Sliding Window

### Intuition

Notice that as the starting index `l` increases, the earliest valid ending index `r` never decreases. Instead of binary searching for `r` from scratch at every `l`, we can maintain a sliding window `[l, r]` with a 3-element frequency array for `'a'`, `'b'`, and `'c'`.

Whenever the current window `[l, r]` contains all three characters, every extension `[l, r], [l, r + 1], ..., [l, n - 1]` is valid—giving `n - r` valid substrings starting at `l`. We add `n - r` to our answer and shrink the window from the left until one of the three characters drops to count `0`.

### Algorithm

1. Initialize a frequency array `count` of length `3` filled with `0`, `l = 0`, and `res = 0`.
2. Iterate `r` from `0` to `n - 1`:
   - Increment `count[s[r] - 'a']`.
   - While `count[0] > 0`, `count[1] > 0`, and `count[2] > 0`:
     - Add `n - r` to `res`.
     - Decrement `count[s[l] - 'a']` and increment `l`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        n = len(s)
        count = [0, 0, 0]
        l = 0
        res = 0

        for r in range(n):
            count[ord(s[r]) - ord('a')] += 1
            while count[0] > 0 and count[1] > 0 and count[2] > 0:
                res += n - r
                count[ord(s[l]) - ord('a')] -= 1
                l += 1

        return res
```

```java
public class Solution {
    public int numberOfSubstrings(String s) {
        int n = s.length();
        int[] count = new int[3];
        int l = 0, res = 0;

        for (int r = 0; r < n; r++) {
            count[s.charAt(r) - 'a']++;
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r;
                count[s.charAt(l) - 'a']--;
                l++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        int count[3] = {0, 0, 0};
        int l = 0, res = 0;

        for (int r = 0; r < n; r++) {
            count[s[r] - 'a']++;
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r;
                count[s[l] - 'a']--;
                l++;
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
        const count = [0, 0, 0];
        let l = 0;
        let res = 0;

        for (let r = 0; r < n; r++) {
            count[s.charCodeAt(r) - 97]++;
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r;
                count[s.charCodeAt(l) - 97]--;
                l++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubstrings(string s) {
        int n = s.Length;
        int[] count = new int[3];
        int l = 0, res = 0;

        for (int r = 0; r < n; r++) {
            count[s[r] - 'a']++;
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r;
                count[s[l] - 'a']--;
                l++;
            }
        }

        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int {
    n := len(s)
    count := [3]int{}
    l, res := 0, 0

    for r := 0; r < n; r++ {
        count[s[r]-'a']++
        for count[0] > 0 && count[1] > 0 && count[2] > 0 {
            res += n - r
            count[s[l]-'a']--
            l++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Int {
        val n = s.length
        val count = IntArray(3)
        var l = 0
        var res = 0

        for (r in 0 until n) {
            count[s[r] - 'a']++
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r
                count[s[l] - 'a']--
                l++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        let bytes = Array(s.utf8)
        let n = bytes.count
        var count = [0, 0, 0]
        var l = 0
        var res = 0

        for r in 0..<n {
            count[Int(bytes[r]) - 97] += 1
            while count[0] > 0 && count[1] > 0 && count[2] > 0 {
                res += n - r
                count[Int(bytes[l]) - 97] -= 1
                l += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i32 {
        let bytes = s.as_bytes();
        let n = bytes.len();
        let mut count = [0; 3];
        let mut l = 0;
        let mut res = 0;

        for r in 0..n {
            count[(bytes[r] - b'a') as usize] += 1;
            while count[0] > 0 && count[1] > 0 && count[2] > 0 {
                res += (n - r) as i32;
                count[(bytes[l] - b'a') as usize] -= 1;
                l += 1;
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
        const count: number[] = [0, 0, 0];
        let l = 0;
        let res = 0;

        for (let r = 0; r < n; r++) {
            count[s.charCodeAt(r) - 97]++;
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                res += n - r;
                count[s.charCodeAt(l) - 97]--;
                l++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`. Both pointers `l` and `r` traverse the string at most once.

---

## 3. Last Seen Position Tracking

### Intuition

Instead of counting substrings by their left endpoint, we can count them by their right endpoint `r`. Track the most recent index where `'a'`, `'b'`, and `'c'` appeared at or before `r` in an array `last = [-1, -1, -1]`.

Let `minPos = min(last[0], last[1], last[2])`. The shortest substring ending at `r` that contains all three characters starts at `minPos`, so every starting index in `0, 1, ..., minPos` produces a valid substring ending at `r`. That gives `minPos + 1` valid substrings ending at `r`—which automatically evaluates to `0` when any character has not been seen yet (`minPos == -1`).

### Algorithm

1. Initialize `last = [-1, -1, -1]` and `res = 0`.
2. Iterate `r` from `0` to `n - 1`:
   - Set `last[s[r] - 'a'] = r`.
   - Add `min(last[0], last[1], last[2]) + 1` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfSubstrings(self, s: str) -> int:
        last = [-1, -1, -1]
        res = 0

        for r, ch in enumerate(s):
            last[ord(ch) - ord('a')] = r
            res += min(last) + 1

        return res
```

```java
public class Solution {
    public int numberOfSubstrings(String s) {
        int[] last = {-1, -1, -1};
        int res = 0;

        for (int r = 0; r < s.length(); r++) {
            last[s.charAt(r) - 'a'] = r;
            res += Math.min(last[0], Math.min(last[1], last[2])) + 1;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfSubstrings(string s) {
        int last[3] = {-1, -1, -1};
        int res = 0;

        for (int r = 0; r < (int)s.size(); r++) {
            last[s[r] - 'a'] = r;
            res += min({last[0], last[1], last[2]}) + 1;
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
        const last = [-1, -1, -1];
        let res = 0;

        for (let r = 0; r < s.length; r++) {
            last[s.charCodeAt(r) - 97] = r;
            res += Math.min(last[0], last[1], last[2]) + 1;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfSubstrings(string s) {
        int[] last = { -1, -1, -1 };
        int res = 0;

        for (int r = 0; r < s.Length; r++) {
            last[s[r] - 'a'] = r;
            res += Math.Min(last[0], Math.Min(last[1], last[2])) + 1;
        }

        return res;
    }
}
```

```go
func numberOfSubstrings(s string) int {
    last := [3]int{-1, -1, -1}
    res := 0

    for r := 0; r < len(s); r++ {
        last[s[r]-'a'] = r
        minPos := last[0]
        if last[1] < minPos {
            minPos = last[1]
        }
        if last[2] < minPos {
            minPos = last[2]
        }
        res += minPos + 1
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfSubstrings(s: String): Int {
        val last = intArrayOf(-1, -1, -1)
        var res = 0

        for (r in s.indices) {
            last[s[r] - 'a'] = r
            res += minOf(last[0], last[1], last[2]) + 1
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfSubstrings(_ s: String) -> Int {
        var last = [-1, -1, -1]
        var res = 0

        for (r, byte) in s.utf8.enumerated() {
            last[Int(byte) - 97] = r
            res += min(last[0], min(last[1], last[2])) + 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_substrings(s: String) -> i32 {
        let mut last = [-1; 3];
        let mut res = 0;

        for (r, b) in s.bytes().enumerate() {
            last[(b - b'a') as usize] = r as i32;
            res += last[0].min(last[1]).min(last[2]) + 1;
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
        const last: number[] = [-1, -1, -1];
        let res = 0;

        for (let r = 0; r < s.length; r++) {
            last[s.charCodeAt(r) - 97] = r;
            res += Math.min(last[0], last[1], last[2]) + 1;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the string `s`.

---

## Common Pitfalls

### Adding Only `1` Instead of `n - r` When the Window Is Valid

In the sliding window approach, incrementing `res` by `1` when `[l, r]` becomes valid misses all longer substrings `[l, r + 1]`, `[l, r + 2]`, ..., `[l, n - 1]`. Because shrinking `l` moves on from starting index `l` permanently, you must add `n - r` before advancing `l`.

### Using `0` Instead of `-1` to Initialize `last`

Initializing `last = [0, 0, 0]` in the last-seen-position approach incorrectly treats all three characters as already present at index `0`, overcounting early substrings before all three letters have actually appeared. Starting with `-1` ensures `min(last) + 1 == 0` until all three characters are seen.
