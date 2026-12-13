## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Circular Arrays** - Simulating wrap-around indexing using modulo arithmetic or array extension
- **Sliding Window** - Maintaining a contiguous range of valid elements as the right boundary expands
- **Prefix Sums** - Counting occurrences of a condition within any fixed-length range in $O(1)$ time

---

## 1. Prefix Sum

### Intuition

A circular group of length `k` starting at index `i` is alternating if and only if none of its `k - 1` adjacent pairs have equal values. Instead of rechecking all `k - 1` adjacent pairs for every starting position, we can mark each "bad" adjacent pair where `colors[j % n] == colors[(j + 1) % n]` with a `1` and compute a prefix sum over the first `n + k - 2` adjacent pairs.

With the prefix sum array built, the number of equal adjacent pairs inside the group starting at index `i` is simply `prefix[i + k - 1] - prefix[i]`. Whenever this difference is `0`, the group starting at `i` is a valid alternating group.

### Algorithm

1. Let `n` be the length of `colors`, and create an integer array `prefix` of size `n + k - 1` initialized to `0`.
2. For each adjacent pair index `j` from `0` to `n + k - 3`:
   - Set `prefix[j + 1] = prefix[j] + (1 if colors[j % n] == colors[(j + 1) % n] else 0)`.
3. Initialize `res = 0`.
4. For each starting index `i` from `0` to `n - 1`:
   - If `prefix[i + k - 1] - prefix[i] == 0`, increment `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfAlternatingGroups(self, colors: List[int], k: int) -> int:
        n = len(colors)
        prefix = [0] * (n + k - 1)

        for j in range(n + k - 2):
            bad = 1 if colors[j % n] == colors[(j + 1) % n] else 0
            prefix[j + 1] = prefix[j] + bad

        res = 0
        for i in range(n):
            if prefix[i + k - 1] - prefix[i] == 0:
                res += 1

        return res
```

```java
public class Solution {
    public int numberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.length;
        int[] prefix = new int[n + k - 1];

        for (int j = 0; j < n + k - 2; j++) {
            int bad = colors[j % n] == colors[(j + 1) % n] ? 1 : 0;
            prefix[j + 1] = prefix[j] + bad;
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (prefix[i + k - 1] - prefix[i] == 0) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfAlternatingGroups(vector<int>& colors, int k) {
        int n = colors.size();
        vector<int> prefix(n + k - 1, 0);

        for (int j = 0; j < n + k - 2; j++) {
            int bad = colors[j % n] == colors[(j + 1) % n] ? 1 : 0;
            prefix[j + 1] = prefix[j] + bad;
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (prefix[i + k - 1] - prefix[i] == 0) {
                res++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors, k) {
        const n = colors.length;
        const prefix = new Array(n + k - 1).fill(0);

        for (let j = 0; j < n + k - 2; j++) {
            const bad = colors[j % n] === colors[(j + 1) % n] ? 1 : 0;
            prefix[j + 1] = prefix[j] + bad;
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (prefix[i + k - 1] - prefix[i] === 0) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.Length;
        int[] prefix = new int[n + k - 1];

        for (int j = 0; j < n + k - 2; j++) {
            int bad = colors[j % n] == colors[(j + 1) % n] ? 1 : 0;
            prefix[j + 1] = prefix[j] + bad;
        }

        int res = 0;
        for (int i = 0; i < n; i++) {
            if (prefix[i + k - 1] - prefix[i] == 0) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func numberOfAlternatingGroups(colors []int, k int) int {
    n := len(colors)
    prefix := make([]int, n+k-1)

    for j := 0; j < n+k-2; j++ {
        bad := 0
        if colors[j%n] == colors[(j+1)%n] {
            bad = 1
        }
        prefix[j+1] = prefix[j] + bad
    }

    res := 0
    for i := 0; i < n; i++ {
        if prefix[i+k-1]-prefix[i] == 0 {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfAlternatingGroups(colors: IntArray, k: Int): Int {
        val n = colors.size
        val prefix = IntArray(n + k - 1)

        for (j in 0 until n + k - 2) {
            val bad = if (colors[j % n] == colors[(j + 1) % n]) 1 else 0
            prefix[j + 1] = prefix[j] + bad
        }

        var res = 0
        for (i in 0 until n) {
            if (prefix[i + k - 1] - prefix[i] == 0) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfAlternatingGroups(_ colors: [Int], _ k: Int) -> Int {
        let n = colors.count
        var prefix = Array(repeating: 0, count: n + k - 1)

        for j in 0..<(n + k - 2) {
            let bad = colors[j % n] == colors[(j + 1) % n] ? 1 : 0
            prefix[j + 1] = prefix[j] + bad
        }

        var res = 0
        for i in 0..<n {
            if prefix[i + k - 1] - prefix[i] == 0 {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_alternating_groups(colors: Vec<i32>, k: i32) -> i32 {
        let n = colors.len();
        let k = k as usize;
        let mut prefix = vec![0; n + k - 1];

        for j in 0..(n + k - 2) {
            let bad = if colors[j % n] == colors[(j + 1) % n] { 1 } else { 0 };
            prefix[j + 1] = prefix[j] + bad;
        }

        let mut res = 0;
        for i in 0..n {
            if prefix[i + k - 1] - prefix[i] == 0 {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors: number[], k: number): number {
        const n = colors.length;
        const prefix: number[] = new Array(n + k - 1).fill(0);

        for (let j = 0; j < n + k - 2; j++) {
            const bad = colors[j % n] === colors[(j + 1) % n] ? 1 : 0;
            prefix[j + 1] = prefix[j] + bad;
        }

        let res = 0;
        for (let i = 0; i < n; i++) {
            if (prefix[i + k - 1] - prefix[i] === 0) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(n + k)$

> Where $n$ is the length of `colors` and $k$ is the required group size. Since $k \le n$, both time and space complexity are $O(n)$.

---

## 2. Sliding Window (Extended Array)

### Intuition

To eliminate circular wrap-around logic, we can linearize the circle by appending the first `k - 1` elements of `colors` to the end of a new array `extended` of length `n + k - 1`. Every circular group of size `k` now corresponds to a standard contiguous subarray of length `k` in `extended`.

We then slide a window `[l, r]` across `extended` where every adjacent pair inside the window alternates. Whenever `extended[r] == extended[r - 1]`, no alternating subarray can include both indices, so we jump the left pointer directly to `r`. Once the window reaches size `k`, we record a valid group and advance `l` by `1` to maintain the window size.

### Algorithm

1. Build an array `extended` of length `n + k - 1` containing all elements of `colors` followed by the first `k - 1` elements of `colors`.
2. Initialize `l = 0` and `res = 0`.
3. Iterate `r` from `1` to `n + k - 2`:
   - If `extended[r] == extended[r - 1]`, reset `l = r`.
   - If `r - l + 1 > k`, increment `l`.
   - If `r - l + 1 == k`, increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfAlternatingGroups(self, colors: List[int], k: int) -> int:
        extended = colors + colors[:k - 1]
        l = 0
        res = 0

        for r in range(1, len(extended)):
            if extended[r] == extended[r - 1]:
                l = r
            if r - l + 1 > k:
                l += 1
            if r - l + 1 == k:
                res += 1

        return res
```

```java
public class Solution {
    public int numberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.length;
        int[] extended = new int[n + k - 1];
        for (int i = 0; i < n; i++) {
            extended[i] = colors[i];
        }
        for (int i = 0; i < k - 1; i++) {
            extended[n + i] = colors[i];
        }

        int l = 0, res = 0;
        for (int r = 1; r < extended.length; r++) {
            if (extended[r] == extended[r - 1]) {
                l = r;
            }
            if (r - l + 1 > k) {
                l++;
            }
            if (r - l + 1 == k) {
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfAlternatingGroups(vector<int>& colors, int k) {
        int n = colors.size();
        vector<int> extended(n + k - 1);
        for (int i = 0; i < n; i++) {
            extended[i] = colors[i];
        }
        for (int i = 0; i < k - 1; i++) {
            extended[n + i] = colors[i];
        }

        int l = 0, res = 0;
        for (int r = 1; r < (int)extended.size(); r++) {
            if (extended[r] == extended[r - 1]) {
                l = r;
            }
            if (r - l + 1 > k) {
                l++;
            }
            if (r - l + 1 == k) {
                res++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors, k) {
        const n = colors.length;
        const extended = new Array(n + k - 1);
        for (let i = 0; i < n; i++) {
            extended[i] = colors[i];
        }
        for (let i = 0; i < k - 1; i++) {
            extended[n + i] = colors[i];
        }

        let l = 0;
        let res = 0;
        for (let r = 1; r < extended.length; r++) {
            if (extended[r] === extended[r - 1]) {
                l = r;
            }
            if (r - l + 1 > k) {
                l++;
            }
            if (r - l + 1 === k) {
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.Length;
        int[] extended = new int[n + k - 1];
        for (int i = 0; i < n; i++) {
            extended[i] = colors[i];
        }
        for (int i = 0; i < k - 1; i++) {
            extended[n + i] = colors[i];
        }

        int l = 0, res = 0;
        for (int r = 1; r < extended.Length; r++) {
            if (extended[r] == extended[r - 1]) {
                l = r;
            }
            if (r - l + 1 > k) {
                l++;
            }
            if (r - l + 1 == k) {
                res++;
            }
        }

        return res;
    }
}
```

```go
func numberOfAlternatingGroups(colors []int, k int) int {
    n := len(colors)
    extended := make([]int, n+k-1)
    copy(extended, colors)
    copy(extended[n:], colors[:k-1])

    l, res := 0, 0
    for r := 1; r < len(extended); r++ {
        if extended[r] == extended[r-1] {
            l = r
        }
        if r-l+1 > k {
            l++
        }
        if r-l+1 == k {
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfAlternatingGroups(colors: IntArray, k: Int): Int {
        val n = colors.size
        val extended = IntArray(n + k - 1)
        for (i in 0 until n) {
            extended[i] = colors[i]
        }
        for (i in 0 until k - 1) {
            extended[n + i] = colors[i]
        }

        var l = 0
        var res = 0
        for (r in 1 until extended.size) {
            if (extended[r] == extended[r - 1]) {
                l = r
            }
            if (r - l + 1 > k) {
                l++
            }
            if (r - l + 1 == k) {
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfAlternatingGroups(_ colors: [Int], _ k: Int) -> Int {
        let extended = colors + colors[0..<(k - 1)]
        var l = 0
        var res = 0

        for r in 1..<extended.count {
            if extended[r] == extended[r - 1] {
                l = r
            }
            if r - l + 1 > k {
                l += 1
            }
            if r - l + 1 == k {
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_alternating_groups(colors: Vec<i32>, k: i32) -> i32 {
        let n = colors.len();
        let k = k as usize;
        let mut extended = Vec::with_capacity(n + k - 1);
        extended.extend_from_slice(&colors);
        extended.extend_from_slice(&colors[..k - 1]);

        let mut l = 0;
        let mut res = 0;
        for r in 1..extended.len() {
            if extended[r] == extended[r - 1] {
                l = r;
            }
            if r - l + 1 > k {
                l += 1;
            }
            if r - l + 1 == k {
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors: number[], k: number): number {
        const n = colors.length;
        const extended: number[] = new Array(n + k - 1);
        for (let i = 0; i < n; i++) {
            extended[i] = colors[i];
        }
        for (let i = 0; i < k - 1; i++) {
            extended[n + i] = colors[i];
        }

        let l = 0;
        let res = 0;
        for (let r = 1; r < extended.length; r++) {
            if (extended[r] === extended[r - 1]) {
                l = r;
            }
            if (r - l + 1 > k) {
                l++;
            }
            if (r - l + 1 === k) {
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(n + k)$

> Where $n$ is the length of `colors` and $k$ is the required group size. Since $k \le n$, both time and space complexity are $O(n)$.

---

## 3. Sliding Window (Space Optimized)

### Intuition

We do not need to allocate an extended array at all. We only ever compare each element with its immediate predecessor and track the length of the current alternating run `altLen`.

As we iterate virtual index `i` from `1` to `n + k - 2`, we wrap indices past `n - 1` back to the start using `idx = i < n ? i : i - n`. Whenever the current element differs from `lastColor`, we increment `altLen`, and if `altLen >= k`, the length-`k` suffix ending at `i` is a valid alternating group. Whenever the current element equals `lastColor`, we reset `altLen` to `1`.

### Algorithm

1. Initialize `n = colors.length`, `res = 0`, `altLen = 1`, and `lastColor = colors[0]`.
2. Iterate `i` from `1` to `n + k - 2`:
   - Compute `idx = i < n ? i : i - n`.
   - If `colors[idx] == lastColor`, reset `altLen = 1`.
   - Otherwise, increment `altLen`; if `altLen >= k`, increment `res`.
   - Update `lastColor = colors[idx]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numberOfAlternatingGroups(self, colors: List[int], k: int) -> int:
        n = len(colors)
        res = 0
        alt_len = 1
        last_color = colors[0]

        for i in range(1, n + k - 1):
            idx = i if i < n else i - n
            if colors[idx] == last_color:
                alt_len = 1
            else:
                alt_len += 1
                if alt_len >= k:
                    res += 1
            last_color = colors[idx]

        return res
```

```java
public class Solution {
    public int numberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.length;
        int res = 0;
        int altLen = 1;
        int lastColor = colors[0];

        for (int i = 1; i < n + k - 1; i++) {
            int idx = i < n ? i : i - n;
            if (colors[idx] == lastColor) {
                altLen = 1;
            } else {
                altLen++;
                if (altLen >= k) {
                    res++;
                }
            }
            lastColor = colors[idx];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numberOfAlternatingGroups(vector<int>& colors, int k) {
        int n = colors.size();
        int res = 0;
        int altLen = 1;
        int lastColor = colors[0];

        for (int i = 1; i < n + k - 1; i++) {
            int idx = i < n ? i : i - n;
            if (colors[idx] == lastColor) {
                altLen = 1;
            } else {
                altLen++;
                if (altLen >= k) {
                    res++;
                }
            }
            lastColor = colors[idx];
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors, k) {
        const n = colors.length;
        let res = 0;
        let altLen = 1;
        let lastColor = colors[0];

        for (let i = 1; i < n + k - 1; i++) {
            const idx = i < n ? i : i - n;
            if (colors[idx] === lastColor) {
                altLen = 1;
            } else {
                altLen++;
                if (altLen >= k) {
                    res++;
                }
            }
            lastColor = colors[idx];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumberOfAlternatingGroups(int[] colors, int k) {
        int n = colors.Length;
        int res = 0;
        int altLen = 1;
        int lastColor = colors[0];

        for (int i = 1; i < n + k - 1; i++) {
            int idx = i < n ? i : i - n;
            if (colors[idx] == lastColor) {
                altLen = 1;
            } else {
                altLen++;
                if (altLen >= k) {
                    res++;
                }
            }
            lastColor = colors[idx];
        }

        return res;
    }
}
```

```go
func numberOfAlternatingGroups(colors []int, k int) int {
    n := len(colors)
    res := 0
    altLen := 1
    lastColor := colors[0]

    for i := 1; i < n+k-1; i++ {
        idx := i
        if idx >= n {
            idx -= n
        }
        if colors[idx] == lastColor {
            altLen = 1
        } else {
            altLen++
            if altLen >= k {
                res++
            }
        }
        lastColor = colors[idx]
    }

    return res
}
```

```kotlin
class Solution {
    fun numberOfAlternatingGroups(colors: IntArray, k: Int): Int {
        val n = colors.size
        var res = 0
        var altLen = 1
        var lastColor = colors[0]

        for (i in 1 until n + k - 1) {
            val idx = if (i < n) i else i - n
            if (colors[idx] == lastColor) {
                altLen = 1
            } else {
                altLen++
                if (altLen >= k) {
                    res++
                }
            }
            lastColor = colors[idx]
        }

        return res
    }
}
```

```swift
class Solution {
    func numberOfAlternatingGroups(_ colors: [Int], _ k: Int) -> Int {
        let n = colors.count
        var res = 0
        var altLen = 1
        var lastColor = colors[0]

        for i in 1..<(n + k - 1) {
            let idx = i < n ? i : i - n
            if colors[idx] == lastColor {
                altLen = 1
            } else {
                altLen += 1
                if altLen >= k {
                    res += 1
                }
            }
            lastColor = colors[idx]
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn number_of_alternating_groups(colors: Vec<i32>, k: i32) -> i32 {
        let n = colors.len();
        let k = k as usize;
        let mut res = 0;
        let mut alt_len = 1;
        let mut last_color = colors[0];

        for i in 1..(n + k - 1) {
            let idx = if i < n { i } else { i - n };
            if colors[idx] == last_color {
                alt_len = 1;
            } else {
                alt_len += 1;
                if alt_len >= k {
                    res += 1;
                }
            }
            last_color = colors[idx];
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} colors
     * @param {number} k
     * @return {number}
     */
    numberOfAlternatingGroups(colors: number[], k: number): number {
        const n = colors.length;
        let res = 0;
        let altLen = 1;
        let lastColor = colors[0];

        for (let i = 1; i < n + k - 1; i++) {
            const idx = i < n ? i : i - n;
            if (colors[idx] === lastColor) {
                altLen = 1;
            } else {
                altLen++;
                if (altLen >= k) {
                    res++;
                }
            }
            lastColor = colors[idx];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + k)$
- Space complexity: $O(1)$

> Where $n$ is the length of `colors` and $k$ is the required group size. Since $k \le n$, the time complexity is $O(n)$.

---

## Common Pitfalls

### Double-Counting Wrap-Around Groups

Iterating up to `2 * n` instead of `n + k - 1` causes groups starting near the beginning of the array to be counted twice. A group starting at the last index `n - 1` needs `k - 1` elements from the front of the array, so the virtual traversal must stop after index `n + k - 2`.

### Requiring the First and Last Elements of a Group to Differ

Only adjacent pairs inside the ordered length-`k` group must alternate; the group's own first and last elements do not need to be different. For example, `[0, 1, 0]` is a valid alternating group of size `3` even though both endpoints are `0`.
