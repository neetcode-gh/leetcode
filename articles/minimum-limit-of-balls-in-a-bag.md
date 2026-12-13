## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Search** - Searching over a monotonic range of possible answers to minimize a maximum value
- **Integer Division** - Calculating the exact number of split operations required for a bag to meet a size limit
- **64-Bit Integer Arithmetic** - Avoiding overflow when summing operation counts across large arrays

---

## 1. Binary Search

### Intuition

Instead of deciding which bags to split step by step, consider the reverse question: if we want every resulting bag to have at most `mid` balls, how many split operations are needed?

Splitting a bag of size $x$ into bags of size at most `mid` requires $\lceil x / \text{mid} \rceil$ resulting bags, which takes $\lceil x / \text{mid} \rceil - 1 = \lfloor (x - 1) / \text{mid} \rfloor$ operations. Notice that if `mid` is achievable within `maxOperations`, every larger limit is also achievable. Because this feasibility predicate is monotonic over $[1, \max(\text{nums})]$, we can binary search for the smallest valid limit.

### Algorithm

1. Initialize `l = 1`, `r = max(nums)`, and `res = r`.
2. While `l <= r`:
   - Compute `mid = l + (r - l) // 2`.
   - Sum `ops = sum((num - 1) // mid for num in nums)` using a 64-bit integer.
   - If `ops <= maxOperations`, record `res = mid` and search for a smaller limit with `r = mid - 1`.
   - Otherwise, search for a larger limit with `l = mid + 1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minimumSize(self, nums: List[int], maxOperations: int) -> int:
        l, r = 1, max(nums)
        res = r

        while l <= r:
            mid = l + (r - l) // 2
            ops = 0
            for num in nums:
                ops += (num - 1) // mid

            if ops <= maxOperations:
                res = mid
                r = mid - 1
            else:
                l = mid + 1

        return res
```

```java
class Solution {
    public int minimumSize(int[] nums, int maxOperations) {
        int l = 1, r = 0;
        for (int num : nums) {
            r = Math.max(r, num);
        }

        int res = r;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            long ops = 0;
            for (int num : nums) {
                ops += (num - 1) / mid;
            }

            if (ops <= maxOperations) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minimumSize(vector<int>& nums, int maxOperations) {
        int l = 1, r = *max_element(nums.begin(), nums.end());
        int res = r;

        while (l <= r) {
            int mid = l + (r - l) / 2;
            long long ops = 0;
            for (int num : nums) {
                ops += (num - 1) / mid;
            }

            if (ops <= maxOperations) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maxOperations
     * @return {number}
     */
    minimumSize(nums, maxOperations) {
        let l = 1,
            r = 0;
        for (const num of nums) {
            r = Math.max(r, num);
        }

        let res = r;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let ops = 0;
            for (const num of nums) {
                ops += Math.floor((num - 1) / mid);
            }

            if (ops <= maxOperations) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MinimumSize(int[] nums, int maxOperations) {
        int l = 1, r = 0;
        foreach (int num in nums) {
            r = Math.Max(r, num);
        }

        int res = r;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            long ops = 0;
            foreach (int num in nums) {
                ops += (num - 1) / mid;
            }

            if (ops <= maxOperations) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return res;
    }
}
```

```go
func minimumSize(nums []int, maxOperations int) int {
    l, r := 1, 0
    for _, num := range nums {
        if num > r {
            r = num
        }
    }

    res := r
    for l <= r {
        mid := l + (r-l)/2
        var ops int64 = 0
        for _, num := range nums {
            ops += int64((num - 1) / mid)
        }

        if ops <= int64(maxOperations) {
            res = mid
            r = mid - 1
        } else {
            l = mid + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun minimumSize(nums: IntArray, maxOperations: Int): Int {
        var l = 1
        var r = 0
        for (num in nums) {
            if (num > r) r = num
        }

        var res = r
        while (l <= r) {
            val mid = l + (r - l) / 2
            var ops = 0L
            for (num in nums) {
                ops += ((num - 1) / mid).toLong()
            }

            if (ops <= maxOperations.toLong()) {
                res = mid
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minimumSize(_ nums: [Int], _ maxOperations: Int) -> Int {
        var l = 1
        var r = nums.max()!
        var res = r

        while l <= r {
            let mid = l + (r - l) / 2
            var ops = 0
            for num in nums {
                ops += (num - 1) / mid
            }

            if ops <= maxOperations {
                res = mid
                r = mid - 1
            } else {
                l = mid + 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn minimum_size(nums: Vec<i32>, max_operations: i32) -> i32 {
        let mut l = 1;
        let mut r = *nums.iter().max().unwrap();
        let mut res = r;

        while l <= r {
            let mid = l + (r - l) / 2;
            let mut ops: i64 = 0;
            for &num in &nums {
                ops += ((num - 1) / mid) as i64;
            }

            if ops <= max_operations as i64 {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maxOperations
     * @return {number}
     */
    minimumSize(nums: number[], maxOperations: number): number {
        let l = 1,
            r = 0;
        for (const num of nums) {
            r = Math.max(r, num);
        }

        let res = r;
        while (l <= r) {
            const mid = l + Math.floor((r - l) / 2);
            let ops = 0;
            for (const num of nums) {
                ops += Math.floor((num - 1) / mid);
            }

            if (ops <= maxOperations) {
                res = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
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

> Where $n$ is the number of initial bags (`nums.length`) and $m$ is the maximum number of balls in any initial bag.

---

## 2. Binary Search (Optimized Bounds)

### Intuition

We can significantly narrow the initial binary search interval using two mathematical bounds derived from the total number of balls $S = \sum \text{nums}[i]$:

- **Lower bound:** After at most `maxOperations` splits, there are at most $n + \text{maxOperations}$ bags in total. By the pigeonhole principle, the largest bag must hold at least $\lceil S / (n + \text{maxOperations}) \rceil$ balls.
- **Upper bound:** For any candidate limit $x \ge 1$, the required splits satisfy $\sum \lfloor (\text{nums}[i] - 1) / x \rfloor \le (S - n) / x$. Thus choosing $x = \max(1, \lceil (S - n) / \text{maxOperations} \rceil)$ is guaranteed to use at most `maxOperations` splits, so we can cap the upper bound at $\min(\max(\text{nums}), \max(1, \lceil (S - n) / \text{maxOperations} \rceil))$.

Adding an early exit inside the feasibility check whenever `ops > maxOperations` further reduces work on infeasible midpoints.

### Algorithm

1. Compute `total = sum(nums)` (64-bit) and `maxBalls = max(nums)`.
2. Let `n = len(nums)` and set:
   - `l = (total + n + maxOperations - 1) // (n + maxOperations)`
   - `upper = max(1, (total - n + maxOperations - 1) // maxOperations)`
   - `r = min(maxBalls, upper)`
3. While `l < r`:
   - Compute `mid = l + (r - l) // 2`.
   - Sum `(num - 1) // mid` across `nums`, breaking early if `ops > maxOperations`.
   - If `ops <= maxOperations`, set `r = mid`; otherwise, set `l = mid + 1`.
4. Return `l`.

::tabs-start

```python
class Solution:
    def minimumSize(self, nums: List[int], maxOperations: int) -> int:
        n = len(nums)
        total = sum(nums)
        max_balls = max(nums)

        l = (total + n + maxOperations - 1) // (n + maxOperations)
        upper = max(1, (total - n + maxOperations - 1) // maxOperations)
        r = min(max_balls, upper)

        while l < r:
            mid = l + (r - l) // 2
            ops = 0
            for num in nums:
                ops += (num - 1) // mid
                if ops > maxOperations:
                    break

            if ops <= maxOperations:
                r = mid
            else:
                l = mid + 1

        return l
```

```java
class Solution {
    public int minimumSize(int[] nums, int maxOperations) {
        int n = nums.length;
        long total = 0;
        int maxBalls = 0;
        for (int num : nums) {
            total += num;
            maxBalls = Math.max(maxBalls, num);
        }

        long totalBags = (long) n + maxOperations;
        int l = (int) ((total + totalBags - 1) / totalBags);
        long upper = Math.max(1L, (total - n + maxOperations - 1) / maxOperations);
        int r = (int) Math.min(maxBalls, upper);

        while (l < r) {
            int mid = l + (r - l) / 2;
            long ops = 0;
            for (int num : nums) {
                ops += (num - 1) / mid;
                if (ops > maxOperations) {
                    break;
                }
            }

            if (ops <= maxOperations) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```cpp
class Solution {
public:
    int minimumSize(vector<int>& nums, int maxOperations) {
        long long n = nums.size();
        long long total = 0;
        int maxBalls = 0;
        for (int num : nums) {
            total += num;
            maxBalls = max(maxBalls, num);
        }

        long long totalBags = n + maxOperations;
        int l = (int)((total + totalBags - 1) / totalBags);
        long long upper = max(1LL, (total - n + maxOperations - 1) / maxOperations);
        int r = (int)min((long long)maxBalls, upper);

        while (l < r) {
            int mid = l + (r - l) / 2;
            long long ops = 0;
            for (int num : nums) {
                ops += (num - 1) / mid;
                if (ops > maxOperations) {
                    break;
                }
            }

            if (ops <= maxOperations) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maxOperations
     * @return {number}
     */
    minimumSize(nums, maxOperations) {
        const n = nums.length;
        let total = 0,
            maxBalls = 0;
        for (const num of nums) {
            total += num;
            maxBalls = Math.max(maxBalls, num);
        }

        const totalBags = n + maxOperations;
        let l = Math.floor((total + totalBags - 1) / totalBags);
        const upper = Math.max(
            1,
            Math.floor((total - n + maxOperations - 1) / maxOperations),
        );
        let r = Math.min(maxBalls, upper);

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let ops = 0;
            for (const num of nums) {
                ops += Math.floor((num - 1) / mid);
                if (ops > maxOperations) {
                    break;
                }
            }

            if (ops <= maxOperations) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```csharp
public class Solution {
    public int MinimumSize(int[] nums, int maxOperations) {
        long n = nums.Length;
        long total = 0;
        int maxBalls = 0;
        foreach (int num in nums) {
            total += num;
            maxBalls = Math.Max(maxBalls, num);
        }

        long totalBags = n + maxOperations;
        int l = (int)((total + totalBags - 1) / totalBags);
        long upper = Math.Max(1L, (total - n + maxOperations - 1) / maxOperations);
        int r = (int)Math.Min(maxBalls, upper);

        while (l < r) {
            int mid = l + (r - l) / 2;
            long ops = 0;
            foreach (int num in nums) {
                ops += (num - 1) / mid;
                if (ops > maxOperations) {
                    break;
                }
            }

            if (ops <= maxOperations) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

```go
func minimumSize(nums []int, maxOperations int) int {
    n := int64(len(nums))
    var total int64 = 0
    maxBalls := 0
    for _, num := range nums {
        total += int64(num)
        if num > maxBalls {
            maxBalls = num
        }
    }

    maxOps := int64(maxOperations)
    totalBags := n + maxOps
    l := int((total + totalBags - 1) / totalBags)
    upper := (total - n + maxOps - 1) / maxOps
    if upper < 1 {
        upper = 1
    }
    r := maxBalls
    if upper < int64(r) {
        r = int(upper)
    }

    for l < r {
        mid := l + (r-l)/2
        var ops int64 = 0
        for _, num := range nums {
            ops += int64((num - 1) / mid)
            if ops > maxOps {
                break
            }
        }

        if ops <= maxOps {
            r = mid
        } else {
            l = mid + 1
        }
    }

    return l
}
```

```kotlin
class Solution {
    fun minimumSize(nums: IntArray, maxOperations: Int): Int {
        val n = nums.size.toLong()
        var total = 0L
        var maxBalls = 0
        for (num in nums) {
            total += num.toLong()
            if (num > maxBalls) maxBalls = num
        }

        val maxOps = maxOperations.toLong()
        val totalBags = n + maxOps
        var l = ((total + totalBags - 1) / totalBags).toInt()
        val upper = maxOf(1L, (total - n + maxOps - 1) / maxOps)
        var r = minOf(maxBalls.toLong(), upper).toInt()

        while (l < r) {
            val mid = l + (r - l) / 2
            var ops = 0L
            for (num in nums) {
                ops += ((num - 1) / mid).toLong()
                if (ops > maxOps) {
                    break
                }
            }

            if (ops <= maxOps) {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```swift
class Solution {
    func minimumSize(_ nums: [Int], _ maxOperations: Int) -> Int {
        let n = nums.count
        var total = 0
        var maxBalls = 0
        for num in nums {
            total += num
            if num > maxBalls {
                maxBalls = num
            }
        }

        let totalBags = n + maxOperations
        var l = (total + totalBags - 1) / totalBags
        let upper = max(1, (total - n + maxOperations - 1) / maxOperations)
        var r = min(maxBalls, upper)

        while l < r {
            let mid = l + (r - l) / 2
            var ops = 0
            for num in nums {
                ops += (num - 1) / mid
                if ops > maxOperations {
                    break
                }
            }

            if ops <= maxOperations {
                r = mid
            } else {
                l = mid + 1
            }
        }

        return l
    }
}
```

```rust
impl Solution {
    pub fn minimum_size(nums: Vec<i32>, max_operations: i32) -> i32 {
        let n = nums.len() as i64;
        let mut total: i64 = 0;
        let mut max_balls = 0;
        for &num in &nums {
            total += num as i64;
            max_balls = max_balls.max(num);
        }

        let max_ops = max_operations as i64;
        let total_bags = n + max_ops;
        let mut l = ((total + total_bags - 1) / total_bags) as i32;
        let upper = ((total - n + max_ops - 1) / max_ops).max(1);
        let mut r = (max_balls as i64).min(upper) as i32;

        while l < r {
            let mid = l + (r - l) / 2;
            let mut ops: i64 = 0;
            for &num in &nums {
                ops += ((num - 1) / mid) as i64;
                if ops > max_ops {
                    break;
                }
            }

            if ops <= max_ops {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        l
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maxOperations
     * @return {number}
     */
    minimumSize(nums: number[], maxOperations: number): number {
        const n = nums.length;
        let total = 0,
            maxBalls = 0;
        for (const num of nums) {
            total += num;
            maxBalls = Math.max(maxBalls, num);
        }

        const totalBags = n + maxOperations;
        let l = Math.floor((total + totalBags - 1) / totalBags);
        const upper = Math.max(
            1,
            Math.floor((total - n + maxOperations - 1) / maxOperations),
        );
        let r = Math.min(maxBalls, upper);

        while (l < r) {
            const mid = l + Math.floor((r - l) / 2);
            let ops = 0;
            for (const num of nums) {
                ops += Math.floor((num - 1) / mid);
                if (ops > maxOperations) {
                    break;
                }
            }

            if (ops <= maxOperations) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }

        return l;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(1)$

> Where $n$ is the number of initial bags (`nums.length`) and $m$ is the maximum number of balls in any initial bag. Tightening the initial bounds substantially reduces the number of binary search iterations in practice.

---

## Common Pitfalls

### Off-by-One in the Split Formula

Using `num // mid` instead of `(num - 1) // mid` overcounts splits whenever `num` is an exact multiple of `mid`. For example, a bag of `6` balls with limit `3` splits into `3` and `3` in `1` operation (`(6 - 1) // 3 = 1`), not `6 // 3 = 2` operations.

### 32-Bit Integer Overflow When Summing Operations

When `mid = 1`, each bag can contribute up to $10^9 - 1$ operations across $10^5$ bags, reaching nearly $10^{14}$. Accumulating `ops` in a 32-bit signed integer overflows and produces wrong answers; always use a 64-bit integer type (`long`, `long long`, `int64`, `i64`).

### Trying to Simulate Splits with a Max-Heap

Unlike similar distribution problems with small operation budgets, `maxOperations` can be up to $10^9$. Simulating splits one by one with a priority queue takes $O(\text{maxOperations} \log n)$ time and immediately exceeds the time limit.
