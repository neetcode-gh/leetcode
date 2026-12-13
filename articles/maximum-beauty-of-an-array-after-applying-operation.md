## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Reordering elements when subsequence order does not matter
- **Binary Search** - Finding the farthest index within a value range in a sorted array
- **Sliding Window** - Maintaining a valid contiguous window on a sorted array in linear time
- **Difference Arrays (Line Sweep)** - Counting maximum interval overlap without sorting

---

## 1. Sorting + Binary Search

### Intuition

Because beauty is defined over any subsequence, the original order of elements in `nums` does not matter.
Each element `x` can be changed to any integer in the closed interval `[x - k, x + k]`.
A group of elements can all become the same target value if and only if their intervals share a common point, which holds precisely when the difference between the largest and smallest elements in the group is at most `2 * k`.
After sorting `nums`, any optimal group forms a contiguous subarray `[i, j]` satisfying `nums[j] <= nums[i] + 2 * k`.
For each starting index `i`, we can binary search for the rightmost index `j` that satisfies this bound.

### Algorithm

1. Sort `nums` in non-decreasing order and initialize `res = 0`.
2. For each starting index `i` from `0` to `n - 1`:
    - Set `target = nums[i] + 2 * k`.
    - Run binary search over `[i, n - 1]` to find the largest index `j` with `nums[j] <= target`.
    - Update `res = max(res, j - i + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, nums: List[int], k: int) -> int:
        nums.sort()
        n = len(nums)
        res = 0

        for i in range(n):
            target = nums[i] + 2 * k
            l, r = i, n - 1
            best = i
            while l <= r:
                mid = l + (r - l) // 2
                if nums[mid] <= target:
                    best = mid
                    l = mid + 1
                else:
                    r = mid - 1
            res = max(res, best - i + 1)

        return res
```

```java
public class Solution {
    public int maximumBeauty(int[] nums, int k) {
        Arrays.sort(nums);
        int n = nums.length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            int target = nums[i] + 2 * k;
            int l = i, r = n - 1, best = i;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (nums[mid] <= target) {
                    best = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            res = Math.max(res, best - i + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumBeauty(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            int target = nums[i] + 2 * k;
            int l = i, r = n - 1, best = i;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (nums[mid] <= target) {
                    best = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            res = max(res, best - i + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums, k) {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            const target = nums[i] + 2 * k;
            let l = i;
            let r = n - 1;
            let best = i;
            while (l <= r) {
                const mid = l + Math.floor((r - l) / 2);
                if (nums[mid] <= target) {
                    best = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            res = Math.max(res, best - i + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumBeauty(int[] nums, int k) {
        Array.Sort(nums);
        int n = nums.Length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            int target = nums[i] + 2 * k;
            int l = i, r = n - 1, best = i;
            while (l <= r) {
                int mid = l + (r - l) / 2;
                if (nums[mid] <= target) {
                    best = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            res = Math.Max(res, best - i + 1);
        }

        return res;
    }
}
```

```go
func maximumBeauty(nums []int, k int) int {
    sort.Ints(nums)
    n := len(nums)
    res := 0

    for i := 0; i < n; i++ {
        target := nums[i] + 2*k
        l, r, best := i, n-1, i
        for l <= r {
            mid := l + (r-l)/2
            if nums[mid] <= target {
                best = mid
                l = mid + 1
            } else {
                r = mid - 1
            }
        }
        if best-i+1 > res {
            res = best - i + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumBeauty(nums: IntArray, k: Int): Int {
        nums.sort()
        val n = nums.size
        var res = 0

        for (i in 0 until n) {
            val target = nums[i] + 2 * k
            var l = i
            var r = n - 1
            var best = i
            while (l <= r) {
                val mid = l + (r - l) / 2
                if (nums[mid] <= target) {
                    best = mid
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
            res = maxOf(res, best - i + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ nums: [Int], _ k: Int) -> Int {
        let sortedNums = nums.sorted()
        let n = sortedNums.count
        var res = 0

        for i in 0..<n {
            let target = sortedNums[i] + 2 * k
            var l = i
            var r = n - 1
            var best = i
            while l <= r {
                let mid = l + (r - l) / 2
                if sortedNums[mid] <= target {
                    best = mid
                    l = mid + 1
                } else {
                    r = mid - 1
                }
            }
            res = max(res, best - i + 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(nums: Vec<i32>, k: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let n = nums.len();
        let mut res = 0usize;

        for i in 0..n {
            let target = nums[i] + 2 * k;
            let (mut l, mut r, mut best) = (i, n - 1, i);
            while l <= r {
                let mid = l + (r - l) / 2;
                if nums[mid] <= target {
                    best = mid;
                    l = mid + 1;
                } else if mid == 0 {
                    break;
                } else {
                    r = mid - 1;
                }
            }
            res = res.max(best - i + 1);
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums: number[], k: number): number {
        nums.sort((a, b) => a - b);
        const n = nums.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            const target = nums[i] + 2 * k;
            let l = i;
            let r = n - 1;
            let best = i;
            while (l <= r) {
                const mid = l + Math.floor((r - l) / 2);
                if (nums[mid] <= target) {
                    best = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }
            res = Math.max(res, best - i + 1);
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

## 2. Sorting + Sliding Window

### Intuition

After sorting `nums`, as the right pointer `r` moves rightward, the minimum valid left pointer `l` satisfying `nums[r] - nums[l] <= 2 * k` also moves monotonically to the right.
Instead of running a binary search for every index, we can maintain a single sliding window `[l, r]`.
Whenever the spread `nums[r] - nums[l]` exceeds `2 * k`, we advance `l` until the window becomes valid again, then record its length `r - l + 1`.

### Algorithm

1. Sort `nums` in non-decreasing order.
2. Initialize `l = 0` and `res = 0`.
3. For each `r` from `0` to `n - 1`:
    - While `nums[r] - nums[l] > 2 * k`, increment `l`.
    - Update `res = max(res, r - l + 1)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, nums: List[int], k: int) -> int:
        nums.sort()
        l = 0
        res = 0

        for r in range(len(nums)):
            while nums[r] - nums[l] > 2 * k:
                l += 1
            res = max(res, r - l + 1)

        return res
```

```java
public class Solution {
    public int maximumBeauty(int[] nums, int k) {
        Arrays.sort(nums);
        int l = 0, res = 0;

        for (int r = 0; r < nums.length; r++) {
            while (nums[r] - nums[l] > 2 * k) {
                l++;
            }
            res = Math.max(res, r - l + 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumBeauty(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int l = 0, res = 0;

        for (int r = 0; r < (int)nums.size(); r++) {
            while (nums[r] - nums[l] > 2 * k) {
                l++;
            }
            res = max(res, r - l + 1);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums, k) {
        nums.sort((a, b) => a - b);
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            while (nums[r] - nums[l] > 2 * k) {
                l++;
            }
            res = Math.max(res, r - l + 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumBeauty(int[] nums, int k) {
        Array.Sort(nums);
        int l = 0, res = 0;

        for (int r = 0; r < nums.Length; r++) {
            while (nums[r] - nums[l] > 2 * k) {
                l++;
            }
            res = Math.Max(res, r - l + 1);
        }

        return res;
    }
}
```

```go
func maximumBeauty(nums []int, k int) int {
    sort.Ints(nums)
    l, res := 0, 0

    for r := 0; r < len(nums); r++ {
        for nums[r]-nums[l] > 2*k {
            l++
        }
        if r-l+1 > res {
            res = r - l + 1
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumBeauty(nums: IntArray, k: Int): Int {
        nums.sort()
        var l = 0
        var res = 0

        for (r in nums.indices) {
            while (nums[r] - nums[l] > 2 * k) {
                l++
            }
            res = maxOf(res, r - l + 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ nums: [Int], _ k: Int) -> Int {
        let sortedNums = nums.sorted()
        var l = 0
        var res = 0

        for r in 0..<sortedNums.count {
            while sortedNums[r] - sortedNums[l] > 2 * k {
                l += 1
            }
            res = max(res, r - l + 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(nums: Vec<i32>, k: i32) -> i32 {
        let mut nums = nums;
        nums.sort_unstable();
        let mut l = 0usize;
        let mut res = 0usize;

        for r in 0..nums.len() {
            while nums[r] - nums[l] > 2 * k {
                l += 1;
            }
            res = res.max(r - l + 1);
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums: number[], k: number): number {
        nums.sort((a, b) => a - b);
        let l = 0;
        let res = 0;

        for (let r = 0; r < nums.length; r++) {
            while (nums[r] - nums[l] > 2 * k) {
                l++;
            }
            res = Math.max(res, r - l + 1);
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

## 3. Line Sweep (Difference Array)

### Intuition

We can view each element `x` as an interval `[x - k, x + k]` on the number line, and the answer is the maximum number of overlapping intervals at any integer coordinate.
Every interval contains its center `x`, which lies in `[0, maxVal]`.
If a set of intervals overlaps at some coordinate below `0`, those intervals must also overlap at `0`; symmetrically, any overlap above `maxVal` also occurs at `maxVal`.
Therefore, we can clamp every interval to `[max(0, x - k), min(maxVal, x + k)]`, mark its start (`+1`) and one-past-end (`-1`) in a difference array, and sweep from `0` to `maxVal` to find the maximum prefix sum in linear time without sorting.

### Algorithm

1. Find `maxVal`, the maximum element in `nums`.
2. Create an integer array `diff` of size `maxVal + 2` initialized to `0`.
3. For each `x` in `nums`:
    - Increment `diff[max(0, x - k)]` by `1`.
    - Decrement `diff[min(maxVal, x + k) + 1]` by `1`.
4. Initialize `cur = 0` and `res = 0`. Sweep `i` from `0` to `maxVal`:
    - Add `diff[i]` to `cur`.
    - Update `res = max(res, cur)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maximumBeauty(self, nums: List[int], k: int) -> int:
        maxVal = max(nums)
        diff = [0] * (maxVal + 2)

        for x in nums:
            diff[max(0, x - k)] += 1
            diff[min(maxVal, x + k) + 1] -= 1

        cur = 0
        res = 0
        for i in range(maxVal + 1):
            cur += diff[i]
            res = max(res, cur)

        return res
```

```java
public class Solution {
    public int maximumBeauty(int[] nums, int k) {
        int maxVal = 0;
        for (int x : nums) {
            maxVal = Math.max(maxVal, x);
        }

        int[] diff = new int[maxVal + 2];
        for (int x : nums) {
            diff[Math.max(0, x - k)]++;
            diff[Math.min(maxVal, x + k) + 1]--;
        }

        int cur = 0, res = 0;
        for (int i = 0; i <= maxVal; i++) {
            cur += diff[i];
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumBeauty(vector<int>& nums, int k) {
        int maxVal = 0;
        for (int x : nums) {
            maxVal = max(maxVal, x);
        }

        vector<int> diff(maxVal + 2, 0);
        for (int x : nums) {
            diff[max(0, x - k)]++;
            diff[min(maxVal, x + k) + 1]--;
        }

        int cur = 0, res = 0;
        for (int i = 0; i <= maxVal; i++) {
            cur += diff[i];
            res = max(res, cur);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums, k) {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const diff = new Int32Array(maxVal + 2);
        for (const x of nums) {
            diff[Math.max(0, x - k)]++;
            diff[Math.min(maxVal, x + k) + 1]--;
        }

        let cur = 0;
        let res = 0;
        for (let i = 0; i <= maxVal; i++) {
            cur += diff[i];
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumBeauty(int[] nums, int k) {
        int maxVal = 0;
        foreach (int x in nums) {
            if (x > maxVal) {
                maxVal = x;
            }
        }

        int[] diff = new int[maxVal + 2];
        foreach (int x in nums) {
            diff[Math.Max(0, x - k)]++;
            diff[Math.Min(maxVal, x + k) + 1]--;
        }

        int cur = 0, res = 0;
        for (int i = 0; i <= maxVal; i++) {
            cur += diff[i];
            res = Math.Max(res, cur);
        }

        return res;
    }
}
```

```go
func maximumBeauty(nums []int, k int) int {
    maxVal := 0
    for _, x := range nums {
        if x > maxVal {
            maxVal = x
        }
    }

    diff := make([]int, maxVal+2)
    for _, x := range nums {
        left := x - k
        if left < 0 {
            left = 0
        }
        right := x + k
        if right > maxVal {
            right = maxVal
        }
        diff[left]++
        diff[right+1]--
    }

    cur, res := 0, 0
    for i := 0; i <= maxVal; i++ {
        cur += diff[i]
        if cur > res {
            res = cur
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumBeauty(nums: IntArray, k: Int): Int {
        var maxVal = 0
        for (x in nums) {
            if (x > maxVal) maxVal = x
        }

        val diff = IntArray(maxVal + 2)
        for (x in nums) {
            diff[maxOf(0, x - k)]++
            diff[minOf(maxVal, x + k) + 1]--
        }

        var cur = 0
        var res = 0
        for (i in 0..maxVal) {
            cur += diff[i]
            res = maxOf(res, cur)
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumBeauty(_ nums: [Int], _ k: Int) -> Int {
        var maxVal = 0
        for x in nums {
            if x > maxVal { maxVal = x }
        }

        var diff = Array(repeating: 0, count: maxVal + 2)
        for x in nums {
            diff[max(0, x - k)] += 1
            diff[min(maxVal, x + k) + 1] -= 1
        }

        var cur = 0
        var res = 0
        for i in 0...maxVal {
            cur += diff[i]
            res = max(res, cur)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_beauty(nums: Vec<i32>, k: i32) -> i32 {
        let max_val = *nums.iter().max().unwrap_or(&0);
        let mut diff = vec![0i32; (max_val as usize) + 2];

        for &x in &nums {
            let left = (x - k).max(0) as usize;
            let right = (x + k).min(max_val) as usize + 1;
            diff[left] += 1;
            diff[right] -= 1;
        }

        let mut cur = 0;
        let mut res = 0;
        for i in 0..=(max_val as usize) {
            cur += diff[i];
            res = res.max(cur);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {number}
     */
    maximumBeauty(nums: number[], k: number): number {
        let maxVal = 0;
        for (const x of nums) {
            if (x > maxVal) maxVal = x;
        }

        const diff = new Int32Array(maxVal + 2);
        for (const x of nums) {
            diff[Math.max(0, x - k)]++;
            diff[Math.min(maxVal, x + k) + 1]--;
        }

        let cur = 0;
        let res = 0;
        for (let i = 0; i <= maxVal; i++) {
            cur += diff[i];
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `nums` and $m$ is the maximum value in `nums`.

---

## Common Pitfalls

### Using `k` Instead of `2 * k` as the Window Spread

Two values `a` and `b` (with `a <= b`) can meet in the middle when `a` increases by up to `k` and `b` decreases by up to `k`, so the maximum allowed gap between them is `2 * k`, not `k`. Checking `nums[r] - nums[l] > k` misses valid overlaps like `nums = [0, 10]` with `k = 5`.

### Lexicographical Sorting in JavaScript and TypeScript

Calling `nums.sort()` without a comparator in JavaScript or TypeScript sorts numbers as strings (for example, placing `10` before `2`), breaking both binary search and sliding window conditions. Always pass `(a, b) => a - b` when sorting numeric arrays.
