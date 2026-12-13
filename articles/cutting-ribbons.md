## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search on Answer** - Searching over a monotonic range of candidate lengths rather than array indices
- **Integer Division & Overflow Prevention** - Using 64-bit integers when summing piece counts or total ribbon lengths
- **Upper-Mid Binary Search** - Selecting the upper midpoint `(l + r + 1) / 2` to avoid infinite loops when setting `l = mid`

---

## 1. Binary Search

### Intuition

If it is possible to cut at least `k` ribbons of length `x`, then it is also possible to cut at least `k` ribbons of any length smaller than `x`. Conversely, if length `x` cannot yield `k` pieces, no length larger than `x` can either. Because this feasibility predicate is monotonic across candidate lengths in `[1, max(ribbons)]`, we can binary search for the largest feasible length.

### Algorithm

1. Find `maxLen`, the maximum length in `ribbons`.
2. Initialize `l = 1`, `r = maxLen`, and `res = 0`.
3. While `l <= r`:
    - Compute `mid = l + (r - l) // 2`.
    - Count how many pieces of length `mid` can be cut by summing `ribbon // mid` across all ribbons (stopping early once the count reaches `k`).
    - If the count is at least `k`, update `res = mid` and search higher by setting `l = mid + 1`.
    - Otherwise, search lower by setting `r = mid - 1`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxLength(self, ribbons: List[int], k: int) -> int:
        def can_cut(length: int) -> bool:
            pieces = 0
            for ribbon in ribbons:
                pieces += ribbon // length
                if pieces >= k:
                    return True
            return False

        l, r = 1, max(ribbons)
        res = 0

        while l <= r:
            mid = l + (r - l) // 2
            if can_cut(mid):
                res = mid
                l = mid + 1
            else:
                r = mid - 1

        return res
```

```java
class Solution {
    public int maxLength(int[] ribbons, int k) {
        int maxLen = 0;
        for (int ribbon : ribbons) {
            maxLen = Math.max(maxLen, ribbon);
        }

        int l = 1, r = maxLen, res = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (canCut(ribbons, mid, k)) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return res;
    }

    private boolean canCut(int[] ribbons, int length, int k) {
        long pieces = 0;
        for (int ribbon : ribbons) {
            pieces += ribbon / length;
            if (pieces >= k) {
                return true;
            }
        }
        return false;
    }
}
```

```cpp
class Solution {
public:
    int maxLength(vector<int>& ribbons, int k) {
        int maxLen = *max_element(ribbons.begin(), ribbons.end());
        int l = 1, r = maxLen, res = 0;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (canCut(ribbons, mid, k)) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return res;
    }

private:
    bool canCut(vector<int>& ribbons, int length, int k) {
        long long pieces = 0;
        for (int ribbon : ribbons) {
            pieces += ribbon / length;
            if (pieces >= k) {
                return true;
            }
        }
        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ribbons
     * @param {number} k
     * @return {number}
     */
    maxLength(ribbons, k) {
        let maxLen = 0;
        for (const ribbon of ribbons) {
            if (ribbon > maxLen) {
                maxLen = ribbon;
            }
        }

        let l = 1,
            r = maxLen,
            res = 0;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            if (this.canCut(ribbons, mid, k)) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return res;
    }

    /**
     * @param {number[]} ribbons
     * @param {number} length
     * @param {number} k
     * @return {boolean}
     */
    canCut(ribbons, length, k) {
        let pieces = 0;
        for (const ribbon of ribbons) {
            pieces += Math.floor(ribbon / length);
            if (pieces >= k) {
                return true;
            }
        }
        return false;
    }
}
```

```csharp
public class Solution {
    public int MaxLength(int[] ribbons, int k) {
        int maxLen = 0;
        foreach (int ribbon in ribbons) {
            maxLen = Math.Max(maxLen, ribbon);
        }

        int l = 1, r = maxLen, res = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (CanCut(ribbons, mid, k)) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return res;
    }

    private bool CanCut(int[] ribbons, int length, int k) {
        long pieces = 0;
        foreach (int ribbon in ribbons) {
            pieces += ribbon / length;
            if (pieces >= k) {
                return true;
            }
        }
        return false;
    }
}
```

```go
func maxLength(ribbons []int, k int) int {
    maxLen := 0
    for _, ribbon := range ribbons {
        if ribbon > maxLen {
            maxLen = ribbon
        }
    }

    canCut := func(length int) bool {
        var pieces int64 = 0
        for _, ribbon := range ribbons {
            pieces += int64(ribbon / length)
            if pieces >= int64(k) {
                return true
            }
        }
        return false
    }

    l, r, res := 1, maxLen, 0
    for l <= r {
        mid := l + (r-l)/2
        if canCut(mid) {
            res = mid
            l = mid + 1
        } else {
            r = mid - 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maxLength(ribbons: IntArray, k: Int): Int {
        var maxLen = 0
        for (ribbon in ribbons) {
            maxLen = maxOf(maxLen, ribbon)
        }

        var l = 1
        var r = maxLen
        var res = 0
        while (l <= r) {
            val mid = l + (r - l) / 2
            if (canCut(ribbons, mid, k)) {
                res = mid
                l = mid + 1
            } else {
                r = mid - 1
            }
        }
        return res
    }

    private fun canCut(ribbons: IntArray, length: Int, k: Int): Boolean {
        var pieces = 0L
        for (ribbon in ribbons) {
            pieces += ribbon / length
            if (pieces >= k) {
                return true
            }
        }
        return false
    }
}
```

```swift
class Solution {
    func maxLength(_ ribbons: [Int], _ k: Int) -> Int {
        var maxLen = 0
        for ribbon in ribbons {
            maxLen = max(maxLen, ribbon)
        }

        func canCut(_ length: Int) -> Bool {
            var pieces = 0
            for ribbon in ribbons {
                pieces += ribbon / length
                if pieces >= k {
                    return true
                }
            }
            return false
        }

        var l = 1
        var r = maxLen
        var res = 0
        while l <= r {
            let mid = l + (r - l) / 2
            if canCut(mid) {
                res = mid
                l = mid + 1
            } else {
                r = mid - 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn max_length(ribbons: Vec<i32>, k: i32) -> i32 {
        let max_len = *ribbons.iter().max().unwrap();
        let (mut l, mut r, mut res) = (1, max_len, 0);

        while l <= r {
            let mid = l + (r - l) / 2;
            let mut pieces: i64 = 0;
            for &ribbon in &ribbons {
                pieces += (ribbon / mid) as i64;
                if pieces >= k as i64 {
                    break;
                }
            }
            if pieces >= k as i64 {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ribbons
     * @param {number} k
     * @return {number}
     */
    maxLength(ribbons: number[], k: number): number {
        let maxLen = 0;
        for (const ribbon of ribbons) {
            if (ribbon > maxLen) {
                maxLen = ribbon;
            }
        }

        let l = 1,
            r = maxLen,
            res = 0;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            if (this.canCut(ribbons, mid, k)) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return res;
    }

    /**
     * @param {number[]} ribbons
     * @param {number} length
     * @param {number} k
     * @return {boolean}
     */
    canCut(ribbons: number[], length: number, k: number): boolean {
        let pieces = 0;
        for (const ribbon of ribbons) {
            pieces += Math.floor(ribbon / length);
            if (pieces >= k) {
                return true;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log M)$
- Space complexity: $O(1)$

> Where $n$ is the length of `ribbons` and $M$ is the maximum value in `ribbons`.

---

## 2. Binary Search (Tighter Upper Bound)

### Intuition

We can tighten the upper bound using the total ribbon length $S = \sum \text{ribbons}[i]$. If $S < k$, it is impossible to obtain even `k` pieces of length `1`, so we can return `0` immediately. Otherwise, since `k` pieces of length `x` require at least $k \cdot x \le S$ total length, the optimal length can never exceed $\min(\max(\text{ribbons}), \lfloor S / k \rfloor)$. Searching `[1, r]` with the upper midpoint `(l + r + 1) // 2` converges directly on the maximum feasible length.

### Algorithm

1. Compute the 64-bit sum `total` and maximum value `maxLen` of `ribbons`.
2. If `total < k`, return `0`.
3. Set `l = 1` and `r = min(maxLen, total // k)`.
4. While `l < r`:
    - Compute the upper midpoint `mid = l + (r - l + 1) // 2`.
    - Check if at least `k` pieces of length `mid` can be cut.
    - If possible, set `l = mid`; otherwise set `r = mid - 1`.
5. Return `l`.

::tabs-start

```python
class Solution:
    def maxLength(self, ribbons: List[int], k: int) -> int:
        total = sum(ribbons)
        if total < k:
            return 0

        l, r = 1, min(max(ribbons), total // k)
        while l < r:
            mid = l + (r - l + 1) // 2
            pieces = 0
            for ribbon in ribbons:
                pieces += ribbon // mid
                if pieces >= k:
                    break
            if pieces >= k:
                l = mid
            else:
                r = mid - 1

        return l
```

```java
class Solution {
    public int maxLength(int[] ribbons, int k) {
        long total = 0;
        int maxLen = 0;
        for (int ribbon : ribbons) {
            total += ribbon;
            maxLen = Math.max(maxLen, ribbon);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int) Math.min(maxLen, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long pieces = 0;
            for (int ribbon : ribbons) {
                pieces += ribbon / mid;
                if (pieces >= k) {
                    break;
                }
            }
            if (pieces >= k) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }
}
```

```cpp
class Solution {
public:
    int maxLength(vector<int>& ribbons, int k) {
        long long total = 0;
        int maxLen = 0;
        for (int ribbon : ribbons) {
            total += ribbon;
            maxLen = max(maxLen, ribbon);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int)min((long long)maxLen, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long long pieces = 0;
            for (int ribbon : ribbons) {
                pieces += ribbon / mid;
                if (pieces >= k) {
                    break;
                }
            }
            if (pieces >= k) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ribbons
     * @param {number} k
     * @return {number}
     */
    maxLength(ribbons, k) {
        let total = 0,
            maxLen = 0;
        for (const ribbon of ribbons) {
            total += ribbon;
            if (ribbon > maxLen) {
                maxLen = ribbon;
            }
        }
        if (total < k) {
            return 0;
        }

        let l = 1,
            r = Math.min(maxLen, Math.floor(total / k));
        while (l < r) {
            const mid = l + Math.floor((r - l + 1) / 2);
            let pieces = 0;
            for (const ribbon of ribbons) {
                pieces += Math.floor(ribbon / mid);
                if (pieces >= k) {
                    break;
                }
            }
            if (pieces >= k) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }
}
```

```csharp
public class Solution {
    public int MaxLength(int[] ribbons, int k) {
        long total = 0;
        int maxLen = 0;
        foreach (int ribbon in ribbons) {
            total += ribbon;
            maxLen = Math.Max(maxLen, ribbon);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int)Math.Min(maxLen, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long pieces = 0;
            foreach (int ribbon in ribbons) {
                pieces += ribbon / mid;
                if (pieces >= k) {
                    break;
                }
            }
            if (pieces >= k) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }
}
```

```go
func maxLength(ribbons []int, k int) int {
    var total int64 = 0
    maxLen := 0
    for _, ribbon := range ribbons {
        total += int64(ribbon)
        if ribbon > maxLen {
            maxLen = ribbon
        }
    }
    if total < int64(k) {
        return 0
    }

    r := int(total / int64(k))
    if maxLen < r {
        r = maxLen
    }
    l := 1
    for l < r {
        mid := l + (r-l+1)/2
        var pieces int64 = 0
        for _, ribbon := range ribbons {
            pieces += int64(ribbon / mid)
            if pieces >= int64(k) {
                break
            }
        }
        if pieces >= int64(k) {
            l = mid
        } else {
            r = mid - 1
        }
    }
    return l
}
```

```kotlin
class Solution {
    fun maxLength(ribbons: IntArray, k: Int): Int {
        var total = 0L
        var maxLen = 0
        for (ribbon in ribbons) {
            total += ribbon
            maxLen = maxOf(maxLen, ribbon)
        }
        if (total < k) {
            return 0
        }

        var l = 1
        var r = minOf(maxLen.toLong(), total / k).toInt()
        while (l < r) {
            val mid = l + (r - l + 1) / 2
            var pieces = 0L
            for (ribbon in ribbons) {
                pieces += ribbon / mid
                if (pieces >= k) {
                    break
                }
            }
            if (pieces >= k) {
                l = mid
            } else {
                r = mid - 1
            }
        }
        return l
    }
}
```

```swift
class Solution {
    func maxLength(_ ribbons: [Int], _ k: Int) -> Int {
        var total = 0
        var maxLen = 0
        for ribbon in ribbons {
            total += ribbon
            maxLen = max(maxLen, ribbon)
        }
        if total < k {
            return 0
        }

        var l = 1
        var r = min(maxLen, total / k)
        while l < r {
            let mid = l + (r - l + 1) / 2
            var pieces = 0
            for ribbon in ribbons {
                pieces += ribbon / mid
                if pieces >= k {
                    break
                }
            }
            if pieces >= k {
                l = mid
            } else {
                r = mid - 1
            }
        }
        return l
    }
}
```

```rust
impl Solution {
    pub fn max_length(ribbons: Vec<i32>, k: i32) -> i32 {
        let mut total: i64 = 0;
        let mut max_len = 0;
        for &ribbon in &ribbons {
            total += ribbon as i64;
            max_len = max_len.max(ribbon);
        }
        if total < k as i64 {
            return 0;
        }

        let mut l = 1;
        let mut r = (max_len as i64).min(total / k as i64) as i32;
        while l < r {
            let mid = l + (r - l + 1) / 2;
            let mut pieces: i64 = 0;
            for &ribbon in &ribbons {
                pieces += (ribbon / mid) as i64;
                if pieces >= k as i64 {
                    break;
                }
            }
            if pieces >= k as i64 {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ribbons
     * @param {number} k
     * @return {number}
     */
    maxLength(ribbons: number[], k: number): number {
        let total = 0,
            maxLen = 0;
        for (const ribbon of ribbons) {
            total += ribbon;
            if (ribbon > maxLen) {
                maxLen = ribbon;
            }
        }
        if (total < k) {
            return 0;
        }

        let l = 1,
            r = Math.min(maxLen, Math.floor(total / k));
        while (l < r) {
            const mid = l + Math.floor((r - l + 1) / 2);
            let pieces = 0;
            for (const ribbon of ribbons) {
                pieces += Math.floor(ribbon / mid);
                if (pieces >= k) {
                    break;
                }
            }
            if (pieces >= k) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log(\min(M, S / k)))$
- Space complexity: $O(1)$

> Where $n$ is the length of `ribbons`, $M$ is the maximum value in `ribbons`, and $S$ is the sum of all elements in `ribbons`.

---

## Common Pitfalls

### Division by Zero or Infinite Loop in Binary Search

If the binary search starts at `l = 0` and uses the lower midpoint `(l + r) // 2`, `mid` can become `0` and trigger a division-by-zero error when computing `ribbon // mid`. Similarly, setting `l = mid` with a lower midpoint causes an infinite loop when `r == l + 1`. Always either keep `l = 1` with `l = mid + 1`, or use the upper midpoint `l + (r - l + 1) // 2` whenever assigning `l = mid`.

### 32-Bit Integer Overflow When Summing Lengths or Pieces

With up to $10^5$ ribbons each of length up to $10^5$, both the sum of all ribbon lengths and the total number of pieces at `length = 1` can reach $10^{10}$, which overflows a 32-bit signed integer. Use a 64-bit integer type (`long`, `long long`, `int64`, `i64`) for the running sum and piece count, or break out of the counting loop as soon as `pieces >= k`.
