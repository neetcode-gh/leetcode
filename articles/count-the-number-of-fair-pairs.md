## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Recognizing when pair sums are invariant to array order
- **Binary Search (Lower & Upper Bound)** - Counting elements inside a target range $[L, R]$ in $O(\log n)$ time
- **Two Pointers** - Counting pairs whose sum does not exceed a given limit in linear time
- **64-Bit Integer Arithmetic** - Preventing overflow when counting up to $n(n - 1) / 2$ pairs

---

## 1. Sorting + Binary Search

### Intuition

Because addition is commutative (`nums[i] + nums[j] == nums[j] + nums[i]`), the condition `i < j` simply means we must choose two distinct indices without double-counting the same pair. Sorting `nums` does not change which pairs of elements satisfy `lower <= a + b <= upper`, so we can sort the array first.

Once `nums` is sorted, for each fixed index `i`, any valid partner index `j > i` must satisfy:

`lower - nums[i] <= nums[j] <= upper - nums[i]`

Since the subarray `nums[i + 1 .. n - 1]` is sorted, all valid indices `j` form a contiguous range `[left, right)` that we can locate with two binary searches.

### Algorithm

1. Sort `nums` in ascending order and initialize a 64-bit counter `res = 0`.
2. Define a helper `lowerBound(nums, start, target)` that returns the first index `>= start` where `nums[idx] >= target` (or `nums.length` if none exists).
3. For each index `i` from `0` to `n - 1`:
    - Find `left = lowerBound(nums, i + 1, lower - nums[i])`, the first index where `nums[i] + nums[j] >= lower`.
    - Find `right = lowerBound(nums, i + 1, upper - nums[i] + 1)`, the first index where `nums[i] + nums[j] > upper`.
    - Add `right - left` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countFairPairs(self, nums: List[int], lower: int, upper: int) -> int:
        nums.sort()
        n = len(nums)

        def lower_bound(start: int, target: int) -> int:
            l, r = start, n
            while l < r:
                mid = (l + r) // 2
                if nums[mid] < target:
                    l = mid + 1
                else:
                    r = mid
            return l

        res = 0
        for i in range(n):
            left = lower_bound(i + 1, lower - nums[i])
            right = lower_bound(i + 1, upper - nums[i] + 1)
            res += right - left

        return res
```

```java
public class Solution {
    public long countFairPairs(int[] nums, int lower, int upper) {
        Arrays.sort(nums);
        int n = nums.length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            int left = lowerBound(nums, i + 1, (long) lower - nums[i]);
            int right = lowerBound(nums, i + 1, (long) upper - nums[i] + 1);
            res += right - left;
        }

        return res;
    }

    private int lowerBound(int[] nums, int start, long target) {
        int l = start, r = nums.length;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (nums[mid] < target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }
}
```

```cpp
class Solution {
public:
    long long countFairPairs(vector<int>& nums, int lower, int upper) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        long long res = 0;

        for (int i = 0; i < n; i++) {
            int left = lowerBound(nums, i + 1, (long long)lower - nums[i]);
            int right = lowerBound(nums, i + 1, (long long)upper - nums[i] + 1);
            res += right - left;
        }

        return res;
    }

private:
    int lowerBound(const vector<int>& nums, int start, long long target) {
        int l = start, r = nums.size();
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (nums[mid] < target) {
                l = mid + 1;
            } else {
                r = mid;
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
     * @param {number} lower
     * @param {number} upper
     * @return {number}
     */
    countFairPairs(nums, lower, upper) {
        nums.sort((a, b) => a - b);
        const n = nums.length;

        const lowerBound = (start, target) => {
            let l = start;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (nums[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            return l;
        };

        let res = 0;
        for (let i = 0; i < n; i++) {
            const left = lowerBound(i + 1, lower - nums[i]);
            const right = lowerBound(i + 1, upper - nums[i] + 1);
            res += right - left;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountFairPairs(int[] nums, int lower, int upper) {
        Array.Sort(nums);
        int n = nums.Length;
        long res = 0;

        for (int i = 0; i < n; i++) {
            int left = LowerBound(nums, i + 1, (long)lower - nums[i]);
            int right = LowerBound(nums, i + 1, (long)upper - nums[i] + 1);
            res += right - left;
        }

        return res;
    }

    private int LowerBound(int[] nums, int start, long target) {
        int l = start, r = nums.Length;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (nums[mid] < target) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return l;
    }
}
```

```go
func countFairPairs(nums []int, lower int, upper int) int64 {
    sort.Ints(nums)
    n := len(nums)

    lowerBound := func(start int, target int64) int {
        l, r := start, n
        for l < r {
            mid := l + (r-l)/2
            if int64(nums[mid]) < target {
                l = mid + 1
            } else {
                r = mid
            }
        }
        return l
    }

    var res int64 = 0
    for i := 0; i < n; i++ {
        left := lowerBound(i+1, int64(lower)-int64(nums[i]))
        right := lowerBound(i+1, int64(upper)-int64(nums[i])+1)
        res += int64(right - left)
    }

    return res
}
```

```kotlin
class Solution {
    fun countFairPairs(nums: IntArray, lower: Int, upper: Int): Long {
        nums.sort()
        val n = nums.size
        var res = 0L

        for (i in 0 until n) {
            val left = lowerBound(nums, i + 1, lower.toLong() - nums[i])
            val right = lowerBound(nums, i + 1, upper.toLong() - nums[i] + 1)
            res += right - left
        }

        return res
    }

    private fun lowerBound(nums: IntArray, start: Int, target: Long): Int {
        var l = start
        var r = nums.size
        while (l < r) {
            val mid = l + (r - l) / 2
            if (nums[mid].toLong() < target) {
                l = mid + 1
            } else {
                r = mid
            }
        }
        return l
    }
}
```

```swift
class Solution {
    func countFairPairs(_ nums: [Int], _ lower: Int, _ upper: Int) -> Int {
        let sorted = nums.sorted()
        let n = sorted.count

        func lowerBound(_ start: Int, _ target: Int) -> Int {
            var l = start
            var r = n
            while l < r {
                let mid = l + (r - l) / 2
                if sorted[mid] < target {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            return l
        }

        var res = 0
        for i in 0..<n {
            let left = lowerBound(i + 1, lower - sorted[i])
            let right = lowerBound(i + 1, upper - sorted[i] + 1)
            res += right - left
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_fair_pairs(mut nums: Vec<i32>, lower: i32, upper: i32) -> i64 {
        nums.sort_unstable();
        let n = nums.len();

        let lower_bound = |start: usize, target: i64| -> usize {
            let (mut l, mut r) = (start, n);
            while l < r {
                let mid = l + (r - l) / 2;
                if (nums[mid] as i64) < target {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            l
        };

        let mut res: i64 = 0;
        for i in 0..n {
            let left = lower_bound(i + 1, lower as i64 - nums[i] as i64);
            let right = lower_bound(i + 1, upper as i64 - nums[i] as i64 + 1);
            res += (right - left) as i64;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} lower
     * @param {number} upper
     * @return {number}
     */
    countFairPairs(nums: number[], lower: number, upper: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;

        const lowerBound = (start: number, target: number): number => {
            let l = start;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (nums[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            return l;
        };

        let res = 0;
        for (let i = 0; i < n; i++) {
            const left = lowerBound(i + 1, lower - nums[i]);
            const right = lowerBound(i + 1, upper - nums[i] + 1);
            res += right - left;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm

> Where $n$ is the length of `nums`.

---

## 2. Sorting + Two Pointers

### Intuition

Instead of directly counting pairs with sums in the closed interval `[lower, upper]`, we can rewrite the count as the difference of two simpler prefix counts:

`count(lower <= sum <= upper) = count(sum <= upper) - count(sum <= lower - 1)`

After sorting `nums`, counting pairs whose sum is at most `limit` takes only $O(n)$ time with two pointers. When `nums[l] + nums[r] <= limit`, every index `k` between `l + 1` and `r` also forms a valid pair with `l`, so we add `r - l` in one step and advance `l`. Otherwise, `nums[r]` is too large even for the smallest remaining element, so we decrement `r`.

### Algorithm

1. Sort `nums` in ascending order.
2. Define a helper `countAtMost(nums, limit)`:
    - Initialize `l = 0`, `r = n - 1`, and a 64-bit accumulator `count = 0`.
    - While `l < r`:
        - If `nums[l] + nums[r] <= limit`, add `r - l` to `count` and increment `l`.
        - Otherwise, decrement `r`.
    - Return `count`.
3. Return `countAtMost(nums, upper) - countAtMost(nums, lower - 1)`.

::tabs-start

```python
class Solution:
    def countFairPairs(self, nums: List[int], lower: int, upper: int) -> int:
        nums.sort()

        def count_at_most(limit: int) -> int:
            l, r = 0, len(nums) - 1
            count = 0
            while l < r:
                if nums[l] + nums[r] <= limit:
                    count += r - l
                    l += 1
                else:
                    r -= 1
            return count

        return count_at_most(upper) - count_at_most(lower - 1)
```

```java
public class Solution {
    public long countFairPairs(int[] nums, int lower, int upper) {
        Arrays.sort(nums);
        return countAtMost(nums, upper) - countAtMost(nums, (long) lower - 1);
    }

    private long countAtMost(int[] nums, long limit) {
        int l = 0, r = nums.length - 1;
        long count = 0;
        while (l < r) {
            if ((long) nums[l] + nums[r] <= limit) {
                count += r - l;
                l++;
            } else {
                r--;
            }
        }
        return count;
    }
}
```

```cpp
class Solution {
public:
    long long countFairPairs(vector<int>& nums, int lower, int upper) {
        sort(nums.begin(), nums.end());
        return countAtMost(nums, upper) - countAtMost(nums, (long long)lower - 1);
    }

private:
    long long countAtMost(const vector<int>& nums, long long limit) {
        int l = 0, r = (int)nums.size() - 1;
        long long count = 0;
        while (l < r) {
            if ((long long)nums[l] + nums[r] <= limit) {
                count += r - l;
                l++;
            } else {
                r--;
            }
        }
        return count;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} lower
     * @param {number} upper
     * @return {number}
     */
    countFairPairs(nums, lower, upper) {
        nums.sort((a, b) => a - b);

        const countAtMost = (limit) => {
            let l = 0;
            let r = nums.length - 1;
            let count = 0;
            while (l < r) {
                if (nums[l] + nums[r] <= limit) {
                    count += r - l;
                    l++;
                } else {
                    r--;
                }
            }
            return count;
        };

        return countAtMost(upper) - countAtMost(lower - 1);
    }
}
```

```csharp
public class Solution {
    public long CountFairPairs(int[] nums, int lower, int upper) {
        Array.Sort(nums);
        return CountAtMost(nums, upper) - CountAtMost(nums, (long)lower - 1);
    }

    private long CountAtMost(int[] nums, long limit) {
        int l = 0, r = nums.Length - 1;
        long count = 0;
        while (l < r) {
            if ((long)nums[l] + nums[r] <= limit) {
                count += r - l;
                l++;
            } else {
                r--;
            }
        }
        return count;
    }
}
```

```go
func countFairPairs(nums []int, lower int, upper int) int64 {
    sort.Ints(nums)

    countAtMost := func(limit int64) int64 {
        l, r := 0, len(nums)-1
        var count int64 = 0
        for l < r {
            if int64(nums[l])+int64(nums[r]) <= limit {
                count += int64(r - l)
                l++
            } else {
                r--
            }
        }
        return count
    }

    return countAtMost(int64(upper)) - countAtMost(int64(lower)-1)
}
```

```kotlin
class Solution {
    fun countFairPairs(nums: IntArray, lower: Int, upper: Int): Long {
        nums.sort()
        return countAtMost(nums, upper.toLong()) - countAtMost(nums, lower.toLong() - 1)
    }

    private fun countAtMost(nums: IntArray, limit: Long): Long {
        var l = 0
        var r = nums.size - 1
        var count = 0L
        while (l < r) {
            if (nums[l].toLong() + nums[r] <= limit) {
                count += r - l
                l++
            } else {
                r--
            }
        }
        return count
    }
}
```

```swift
class Solution {
    func countFairPairs(_ nums: [Int], _ lower: Int, _ upper: Int) -> Int {
        let sorted = nums.sorted()

        func countAtMost(_ limit: Int) -> Int {
            var l = 0
            var r = sorted.count - 1
            var count = 0
            while l < r {
                if sorted[l] + sorted[r] <= limit {
                    count += r - l
                    l += 1
                } else {
                    r -= 1
                }
            }
            return count
        }

        return countAtMost(upper) - countAtMost(lower - 1)
    }
}
```

```rust
impl Solution {
    pub fn count_fair_pairs(mut nums: Vec<i32>, lower: i32, upper: i32) -> i64 {
        if nums.len() < 2 {
            return 0;
        }
        nums.sort_unstable();

        let count_at_most = |limit: i64| -> i64 {
            let (mut l, mut r) = (0usize, nums.len() - 1);
            let mut count: i64 = 0;
            while l < r {
                if nums[l] as i64 + nums[r] as i64 <= limit {
                    count += (r - l) as i64;
                    l += 1;
                } else {
                    r -= 1;
                }
            }
            count
        };

        count_at_most(upper as i64) - count_at_most(lower as i64 - 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} lower
     * @param {number} upper
     * @return {number}
     */
    countFairPairs(nums: number[], lower: number, upper: number): number {
        nums.sort((a, b) => a - b);

        const countAtMost = (limit: number): number => {
            let l = 0;
            let r = nums.length - 1;
            let count = 0;
            while (l < r) {
                if (nums[l] + nums[r] <= limit) {
                    count += r - l;
                    l++;
                } else {
                    r--;
                }
            }
            return count;
        };

        return countAtMost(upper) - countAtMost(lower - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### 32-Bit Integer Overflow in the Pair Count or Target Bounds

When `n = 100,000` and all pairs qualify, the total number of fair pairs is $100{,}000 \times 99{,}999 / 2 = 4{,}999{,}950{,}000$, which overflows a 32-bit signed integer. Similarly, `upper - nums[i] + 1` or `nums[l] + nums[r]` can exceed 32-bit bounds near `±10^9`, so always use 64-bit integers (`long`, `long long`, `int64`, `i64`) for the answer and sum/bound calculations.

### Double-Counting Pairs or Pairing an Index with Itself

In the binary search approach, searching the entire array `[0, n)` instead of `[i + 1, n)` counts `(i, j)` and `(j, i)` twice and can accidentally pair `nums[i]` with itself. Starting each binary search at `i + 1` guarantees every pair has two distinct indices and is counted exactly once.

### Using Lexicographic Sort in JavaScript or TypeScript

Calling `nums.sort()` without a comparator in JavaScript or TypeScript sorts numbers as strings (for example, `[-10, -2, 10, 2]` instead of `[-10, -2, 2, 10]`). Always pass `(a, b) => a - b` when sorting numeric arrays.
