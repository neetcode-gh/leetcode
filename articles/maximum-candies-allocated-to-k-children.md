## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching over a monotonic answer space to locate the maximum feasible value
- **Integer Division** - Computing how many equal-sized portions can be split from each pile
- **64-Bit Integer Arithmetic** - Preventing overflow when summing portion counts up to $10^{12}$

---

## 1. Binary Search

### Intuition

Every child must receive the same number of candies $x$, all taken from a single original pile. A pile of size $c$ can supply $\lfloor c / x \rfloor$ children, so the total number of children we can serve is $\sum \lfloor c / x \rfloor$.

Notice the monotonicity: if we can give $x$ candies to all $k$ children, we can also give any smaller amount $x' < x$. Conversely, if $x$ candies per child is impossible, any larger amount is also impossible. This lets us binary search over the range $[1, \max(\text{candies})]$ for the largest feasible value of $x$, returning `0` if even `1` candy per child is impossible.

### Algorithm

1. Set the search boundaries `l = 1`, `r = max(candies)`, and initialize `res = 0`.
2. While `l <= r`:
   - Compute the midpoint `mid = l + (r - l) // 2`.
   - Count total available portions `portions = sum(c // mid for c in candies)`.
   - If `portions >= k`, record `res = mid` and search for a larger size by setting `l = mid + 1`.
   - Otherwise, search for a smaller size by setting `r = mid - 1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumCandies(self, candies: List[int], k: int) -> int:
        l, r = 1, max(candies)
        res = 0

        while l <= r:
            mid = l + (r - l) // 2
            portions = 0
            for c in candies:
                portions += c // mid

            if portions >= k:
                res = mid
                l = mid + 1
            else:
                r = mid - 1

        return res
```

```java
class Solution {
    public int maximumCandies(int[] candies, long k) {
        int l = 1, r = 0;
        for (int c : candies) {
            r = Math.max(r, c);
        }

        int res = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            long portions = 0;
            for (int c : candies) {
                portions += c / mid;
            }

            if (portions >= k) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumCandies(vector<int>& candies, long long k) {
        int l = 1, r = *max_element(candies.begin(), candies.end());
        int res = 0;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            long long portions = 0;
            for (int c : candies) {
                portions += c / mid;
            }

            if (portions >= k) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    maximumCandies(candies, k) {
        let l = 1,
            r = 0;
        for (const c of candies) {
            r = Math.max(r, c);
        }

        let res = 0;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let portions = 0;
            for (const c of candies) {
                portions += Math.floor(c / mid);
            }

            if (portions >= k) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumCandies(int[] candies, long k) {
        int l = 1, r = 0;
        foreach (int c in candies) {
            r = Math.Max(r, c);
        }

        int res = 0;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            long portions = 0;
            foreach (int c in candies) {
                portions += c / mid;
            }

            if (portions >= k) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return res;
    }
}
```

```go
func maximumCandies(candies []int, k int64) int {
    l, r := 1, 0
    for _, c := range candies {
        if c > r {
            r = c
        }
    }

    res := 0
    for l <= r {
        mid := l + (r-l)/2
        var portions int64 = 0
        for _, c := range candies {
            portions += int64(c / mid)
        }

        if portions >= k {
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
    fun maximumCandies(candies: IntArray, k: Long): Int {
        var l = 1
        var r = 0
        for (c in candies) {
            if (c > r) r = c
        }

        var res = 0
        while (l <= r) {
            val mid = l + (r - l) / 2
            var portions = 0L
            for (c in candies) {
                portions += (c / mid).toLong()
            }

            if (portions >= k) {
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

```swift
class Solution {
    func maximumCandies(_ candies: [Int], _ k: Int) -> Int {
        var l = 1
        var r = candies.max()!
        var res = 0

        while l <= r {
            let mid = l + (r - l) / 2
            var portions = 0
            for c in candies {
                portions += c / mid
            }

            if portions >= k {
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
    pub fn maximum_candies(candies: Vec<i32>, k: i64) -> i32 {
        let mut l = 1;
        let mut r = *candies.iter().max().unwrap();
        let mut res = 0;

        while l <= r {
            let mid = l + (r - l) / 2;
            let mut portions: i64 = 0;
            for &c in &candies {
                portions += (c / mid) as i64;
            }

            if portions >= k {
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
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    maximumCandies(candies: number[], k: number): number {
        let l = 1,
            r = 0;
        for (const c of candies) {
            r = Math.max(r, c);
        }

        let res = 0;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let portions = 0;
            for (const c of candies) {
                portions += Math.floor(c / mid);
            }

            if (portions >= k) {
                res = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the number of piles (`candies.length`) and $m$ is the maximum number of candies in a single pile.

---

## 2. Binary Search (Optimized Bounds)

### Intuition

We can tighten the search range using the total number of candies $S = \sum \text{candies}[i]$. If $S < k$, it is impossible to give even `1` candy to every child, so we can immediately return `0`.

Otherwise, giving `1` candy per child is guaranteed to work, and no child can ever receive more than $\lfloor S / k \rfloor$ candies or more than the largest pile $m$. Setting the upper bound to $\min(m, \lfloor S / k \rfloor)$ shrinks the binary search space significantly when $k$ is large, and breaking out of the feasibility loop as soon as `portions >= k` avoids scanning unnecessary piles.

### Algorithm

1. Compute `total = sum(candies)` and `maxPile = max(candies)`.
2. If `total < k`, return `0`.
3. Initialize `l = 1` and `r = min(maxPile, total // k)`.
4. While `l < r`:
   - Compute the upper midpoint `mid = l + (r - l + 1) // 2` so `l` always makes progress when `l = mid`.
   - Sum `c // mid` across piles, stopping early if `portions >= k`.
   - If `portions >= k`, set `l = mid`; otherwise, set `r = mid - 1`.
5. Return `l`.

::tabs-start

```python
class Solution:
    def maximumCandies(self, candies: List[int], k: int) -> int:
        total = sum(candies)
        if total < k:
            return 0

        l, r = 1, min(max(candies), total // k)
        while l < r:
            mid = l + (r - l + 1) // 2
            portions = 0
            for c in candies:
                portions += c // mid
                if portions >= k:
                    break

            if portions >= k:
                l = mid
            else:
                r = mid - 1

        return l
```

```java
class Solution {
    public int maximumCandies(int[] candies, long k) {
        long total = 0;
        int maxPile = 0;
        for (int c : candies) {
            total += c;
            maxPile = Math.max(maxPile, c);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int) Math.min(maxPile, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long portions = 0;
            for (int c : candies) {
                portions += c / mid;
                if (portions >= k) {
                    break;
                }
            }

            if (portions >= k) {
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
    int maximumCandies(vector<int>& candies, long long k) {
        long long total = 0;
        int maxPile = 0;
        for (int c : candies) {
            total += c;
            maxPile = max(maxPile, c);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int)min((long long)maxPile, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long long portions = 0;
            for (int c : candies) {
                portions += c / mid;
                if (portions >= k) {
                    break;
                }
            }

            if (portions >= k) {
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
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    maximumCandies(candies, k) {
        let total = 0,
            maxPile = 0;
        for (const c of candies) {
            total += c;
            maxPile = Math.max(maxPile, c);
        }
        if (total < k) {
            return 0;
        }

        let l = 1,
            r = Math.min(maxPile, Math.floor(total / k));
        while (l < r) {
            const mid = l + Math.floor((r - l + 1) / 2);
            let portions = 0;
            for (const c of candies) {
                portions += Math.floor(c / mid);
                if (portions >= k) {
                    break;
                }
            }

            if (portions >= k) {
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
    public int MaximumCandies(int[] candies, long k) {
        long total = 0;
        int maxPile = 0;
        foreach (int c in candies) {
            total += c;
            maxPile = Math.Max(maxPile, c);
        }
        if (total < k) {
            return 0;
        }

        int l = 1, r = (int)Math.Min(maxPile, total / k);
        while (l < r) {
            int mid = l + (r - l + 1) / 2;
            long portions = 0;
            foreach (int c in candies) {
                portions += c / mid;
                if (portions >= k) {
                    break;
                }
            }

            if (portions >= k) {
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
func maximumCandies(candies []int, k int64) int {
    var total int64 = 0
    maxPile := 0
    for _, c := range candies {
        total += int64(c)
        if c > maxPile {
            maxPile = c
        }
    }
    if total < k {
        return 0
    }

    r := maxPile
    if total/k < int64(r) {
        r = int(total / k)
    }
    l := 1

    for l < r {
        mid := l + (r-l+1)/2
        var portions int64 = 0
        for _, c := range candies {
            portions += int64(c / mid)
            if portions >= k {
                break
            }
        }

        if portions >= k {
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
    fun maximumCandies(candies: IntArray, k: Long): Int {
        var total = 0L
        var maxPile = 0
        for (c in candies) {
            total += c.toLong()
            if (c > maxPile) maxPile = c
        }
        if (total < k) {
            return 0
        }

        var l = 1
        var r = minOf(maxPile.toLong(), total / k).toInt()
        while (l < r) {
            val mid = l + (r - l + 1) / 2
            var portions = 0L
            for (c in candies) {
                portions += (c / mid).toLong()
                if (portions >= k) {
                    break
                }
            }

            if (portions >= k) {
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
    func maximumCandies(_ candies: [Int], _ k: Int) -> Int {
        var total = 0
        var maxPile = 0
        for c in candies {
            total += c
            if c > maxPile {
                maxPile = c
            }
        }
        if total < k {
            return 0
        }

        var l = 1
        var r = min(maxPile, total / k)
        while l < r {
            let mid = l + (r - l + 1) / 2
            var portions = 0
            for c in candies {
                portions += c / mid
                if portions >= k {
                    break
                }
            }

            if portions >= k {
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
    pub fn maximum_candies(candies: Vec<i32>, k: i64) -> i32 {
        let mut total: i64 = 0;
        let mut max_pile = 0;
        for &c in &candies {
            total += c as i64;
            max_pile = max_pile.max(c);
        }
        if total < k {
            return 0;
        }

        let mut l = 1;
        let mut r = (max_pile as i64).min(total / k) as i32;
        while l < r {
            let mid = l + (r - l + 1) / 2;
            let mut portions: i64 = 0;
            for &c in &candies {
                portions += (c / mid) as i64;
                if portions >= k {
                    break;
                }
            }

            if portions >= k {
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
     * @param {number[]} candies
     * @param {number} k
     * @return {number}
     */
    maximumCandies(candies: number[], k: number): number {
        let total = 0,
            maxPile = 0;
        for (const c of candies) {
            total += c;
            maxPile = Math.max(maxPile, c);
        }
        if (total < k) {
            return 0;
        }

        let l = 1,
            r = Math.min(maxPile, Math.floor(total / k));
        while (l < r) {
            const mid = l + Math.floor((r - l + 1) / 2);
            let portions = 0;
            for (const c of candies) {
                portions += Math.floor(c / mid);
                if (portions >= k) {
                    break;
                }
            }

            if (portions >= k) {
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

- Time complexity: $O(n \log(\min(m, \lfloor S / k \rfloor)))$
- Space complexity: $O(1)$

> Where $n$ is the number of piles (`candies.length`), $m$ is the maximum pile size, and $S$ is the total number of candies across all piles.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Counting Portions

With up to $10^5$ piles each holding up to $10^7$ candies, both the total sum of candies and the total portion count when `mid = 1` can reach $10^{12}$, which overflows a 32-bit signed integer. Always use a 64-bit integer type (`long`, `long long`, `int64`, `i64`) for `portions` and `total`.

### Division by Zero or Infinite Loop in Binary Search

Starting `l = 0` without using the upper midpoint `(l + r + 1) // 2` can compute `mid = 0` and cause a division-by-zero error, or hang forever when `l = mid` fails to shrink `[l, r]`. Either search `[1, r]` with a separate `res = 0` variable, or use the upper midpoint `l + (r - l + 1) // 2` when updating `l = mid`.

### Using Spread Syntax for `Math.max` on Large Arrays

In JavaScript and TypeScript, `Math.max(...candies)` passes every element as a function argument and can throw a `RangeError: Maximum call stack size exceeded` when `candies.length` is $10^5$. Compute the maximum with a simple loop instead.
