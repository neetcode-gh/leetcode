## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - The gap between neighbors only makes sense in sorted order, and comparison sorting costs $O(n \log n)$
- **Counting Sort** - Sorting small integer keys in linear time by counting how many numbers have each key
- **Pigeonhole Principle** - Reasoning about how items must spread across buckets to bound the answer

---

## 1. Sorting

### Intuition

The problem asks for the largest difference between neighbors in the sorted array, so the most direct solution is to sort `nums` and scan once, comparing each element with the one before it. If there are fewer than two elements, there are no neighbors and the answer is `0`.

Sorting dominates the running time at $O(n \log n)$, which is fine for the constraints but not linear. The next two approaches avoid the comparison sort.

### Algorithm

1. If `nums` has fewer than two elements, return `0`.
2. Sort `nums`.
3. Set `res = 0`. For each index `i` from `1` to `n - 1`, update `res = max(res, nums[i] - nums[i - 1])`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maximumGap(self, nums: List[int]) -> int:
        if len(nums) < 2:
            return 0

        nums.sort()
        res = 0
        for i in range(1, len(nums)):
            res = max(res, nums[i] - nums[i - 1])
        return res
```

```java
public class Solution {
    public int maximumGap(int[] nums) {
        if (nums.length < 2) {
            return 0;
        }

        Arrays.sort(nums);
        int res = 0;
        for (int i = 1; i < nums.length; i++) {
            res = Math.max(res, nums[i] - nums[i - 1]);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        if (nums.size() < 2) {
            return 0;
        }

        sort(nums.begin(), nums.end());
        int res = 0;
        for (int i = 1; i < nums.size(); i++) {
            res = max(res, nums[i] - nums[i - 1]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums) {
        if (nums.length < 2) {
            return 0;
        }

        nums.sort((a, b) => a - b);
        let res = 0;
        for (let i = 1; i < nums.length; i++) {
            res = Math.max(res, nums[i] - nums[i - 1]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGap(int[] nums) {
        if (nums.Length < 2) {
            return 0;
        }

        Array.Sort(nums);
        int res = 0;
        for (int i = 1; i < nums.Length; i++) {
            res = Math.Max(res, nums[i] - nums[i - 1]);
        }
        return res;
    }
}
```

```go
func maximumGap(nums []int) int {
    if len(nums) < 2 {
        return 0
    }

    sort.Ints(nums)
    res := 0
    for i := 1; i < len(nums); i++ {
        if nums[i]-nums[i-1] > res {
            res = nums[i] - nums[i-1]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumGap(nums: IntArray): Int {
        if (nums.size < 2) {
            return 0
        }

        nums.sort()
        var res = 0
        for (i in 1 until nums.size) {
            res = maxOf(res, nums[i] - nums[i - 1])
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumGap(_ nums: [Int]) -> Int {
        if nums.count < 2 {
            return 0
        }

        let sorted = nums.sorted()
        var res = 0
        for i in 1..<sorted.count {
            res = max(res, sorted[i] - sorted[i - 1])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gap(nums: Vec<i32>) -> i32 {
        if nums.len() < 2 {
            return 0;
        }

        let mut nums = nums;
        nums.sort();
        let mut res = 0;
        for i in 1..nums.len() {
            res = res.max(nums[i] - nums[i - 1]);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums: number[]): number {
        if (nums.length < 2) {
            return 0;
        }

        nums.sort((a, b) => a - b);
        let res = 0;
        for (let i = 1; i < nums.length; i++) {
            res = Math.max(res, nums[i] - nums[i - 1]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the array `nums`.

---

## 2. Radix Sort

### Intuition

Numbers are at most $10^9 < 2^{30}$, so each one fits in four 8-bit digits. Radix sort orders numbers by one digit at a time, from the least significant digit to the most significant, using a stable counting sort for each pass. Because every pass keeps equal digits in their previous order, after the last pass the whole array is sorted.

Each pass has only 256 possible digit values, so a counting sort with 256 counters takes $O(n + 256)$. With four passes the sort is linear in $n$, and then a single scan finds the largest neighbor difference.

### Algorithm

1. If `nums` has fewer than two elements, return `0`. Copy `nums` into `arr`.
2. For each `shift` in `0, 8, 16, 24`:
    - Count how many numbers have each digit `(x >> shift) & 255`.
    - Turn the counts into prefix sums, so `count[d]` is the end position of digit `d`.
    - Walk `arr` from right to left and place each number at `count[d] - 1` in a new array (decrementing the count first), which keeps the pass stable.
    - Replace `arr` with the new array.
3. Scan the sorted `arr` and return the largest `arr[i] - arr[i - 1]`.

::tabs-start

```python
class Solution:
    def maximumGap(self, nums: List[int]) -> int:
        n = len(nums)
        if n < 2:
            return 0

        arr = nums[:]
        for shift in range(0, 32, 8):
            count = [0] * 256
            for x in arr:
                count[(x >> shift) & 255] += 1
            for d in range(1, 256):
                count[d] += count[d - 1]

            out = [0] * n
            for x in reversed(arr):
                d = (x >> shift) & 255
                count[d] -= 1
                out[count[d]] = x
            arr = out

        res = 0
        for i in range(1, n):
            res = max(res, arr[i] - arr[i - 1])
        return res
```

```java
public class Solution {
    public int maximumGap(int[] nums) {
        int n = nums.length;
        if (n < 2) {
            return 0;
        }

        int[] arr = nums.clone();
        for (int shift = 0; shift < 32; shift += 8) {
            int[] count = new int[256];
            for (int x : arr) {
                count[(x >> shift) & 255]++;
            }
            for (int d = 1; d < 256; d++) {
                count[d] += count[d - 1];
            }

            int[] out = new int[n];
            for (int i = n - 1; i >= 0; i--) {
                int d = (arr[i] >> shift) & 255;
                count[d]--;
                out[count[d]] = arr[i];
            }
            arr = out;
        }

        int res = 0;
        for (int i = 1; i < n; i++) {
            res = Math.max(res, arr[i] - arr[i - 1]);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) {
            return 0;
        }

        vector<int> arr = nums;
        for (int shift = 0; shift < 32; shift += 8) {
            vector<int> count(256, 0);
            for (int x : arr) {
                count[(x >> shift) & 255]++;
            }
            for (int d = 1; d < 256; d++) {
                count[d] += count[d - 1];
            }

            vector<int> out(n);
            for (int i = n - 1; i >= 0; i--) {
                int d = (arr[i] >> shift) & 255;
                count[d]--;
                out[count[d]] = arr[i];
            }
            arr = out;
        }

        int res = 0;
        for (int i = 1; i < n; i++) {
            res = max(res, arr[i] - arr[i - 1]);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums) {
        const n = nums.length;
        if (n < 2) {
            return 0;
        }

        let arr = nums.slice();
        for (let shift = 0; shift < 32; shift += 8) {
            const count = new Array(256).fill(0);
            for (const x of arr) {
                count[(x >> shift) & 255]++;
            }
            for (let d = 1; d < 256; d++) {
                count[d] += count[d - 1];
            }

            const out = new Array(n).fill(0);
            for (let i = n - 1; i >= 0; i--) {
                const d = (arr[i] >> shift) & 255;
                count[d]--;
                out[count[d]] = arr[i];
            }
            arr = out;
        }

        let res = 0;
        for (let i = 1; i < n; i++) {
            res = Math.max(res, arr[i] - arr[i - 1]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGap(int[] nums) {
        int n = nums.Length;
        if (n < 2) {
            return 0;
        }

        int[] arr = (int[])nums.Clone();
        for (int shift = 0; shift < 32; shift += 8) {
            int[] count = new int[256];
            foreach (int x in arr) {
                count[(x >> shift) & 255]++;
            }
            for (int d = 1; d < 256; d++) {
                count[d] += count[d - 1];
            }

            int[] output = new int[n];
            for (int i = n - 1; i >= 0; i--) {
                int d = (arr[i] >> shift) & 255;
                count[d]--;
                output[count[d]] = arr[i];
            }
            arr = output;
        }

        int res = 0;
        for (int i = 1; i < n; i++) {
            res = Math.Max(res, arr[i] - arr[i - 1]);
        }
        return res;
    }
}
```

```go
func maximumGap(nums []int) int {
    n := len(nums)
    if n < 2 {
        return 0
    }

    arr := make([]int, n)
    copy(arr, nums)
    for shift := 0; shift < 32; shift += 8 {
        count := make([]int, 256)
        for _, x := range arr {
            count[(x>>shift)&255]++
        }
        for d := 1; d < 256; d++ {
            count[d] += count[d-1]
        }

        out := make([]int, n)
        for i := n - 1; i >= 0; i-- {
            d := (arr[i] >> shift) & 255
            count[d]--
            out[count[d]] = arr[i]
        }
        arr = out
    }

    res := 0
    for i := 1; i < n; i++ {
        if arr[i]-arr[i-1] > res {
            res = arr[i] - arr[i-1]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumGap(nums: IntArray): Int {
        val n = nums.size
        if (n < 2) {
            return 0
        }

        var arr = nums.copyOf()
        for (shift in 0 until 32 step 8) {
            val count = IntArray(256)
            for (x in arr) {
                count[(x shr shift) and 255]++
            }
            for (d in 1 until 256) {
                count[d] += count[d - 1]
            }

            val out = IntArray(n)
            for (i in n - 1 downTo 0) {
                val d = (arr[i] shr shift) and 255
                count[d]--
                out[count[d]] = arr[i]
            }
            arr = out
        }

        var res = 0
        for (i in 1 until n) {
            res = maxOf(res, arr[i] - arr[i - 1])
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumGap(_ nums: [Int]) -> Int {
        let n = nums.count
        if n < 2 {
            return 0
        }

        var arr = nums
        for shift in stride(from: 0, to: 32, by: 8) {
            var count = [Int](repeating: 0, count: 256)
            for x in arr {
                count[(x >> shift) & 255] += 1
            }
            for d in 1..<256 {
                count[d] += count[d - 1]
            }

            var out = [Int](repeating: 0, count: n)
            for i in stride(from: n - 1, through: 0, by: -1) {
                let d = (arr[i] >> shift) & 255
                count[d] -= 1
                out[count[d]] = arr[i]
            }
            arr = out
        }

        var res = 0
        for i in 1..<n {
            res = max(res, arr[i] - arr[i - 1])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gap(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n < 2 {
            return 0;
        }

        let mut arr = nums;
        for shift in (0..32).step_by(8) {
            let mut count = vec![0usize; 256];
            for &x in &arr {
                count[((x >> shift) & 255) as usize] += 1;
            }
            for d in 1..256 {
                count[d] += count[d - 1];
            }

            let mut out = vec![0; n];
            for i in (0..n).rev() {
                let d = ((arr[i] >> shift) & 255) as usize;
                count[d] -= 1;
                out[count[d]] = arr[i];
            }
            arr = out;
        }

        let mut res = 0;
        for i in 1..n {
            res = res.max(arr[i] - arr[i - 1]);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums: number[]): number {
        const n = nums.length;
        if (n < 2) {
            return 0;
        }

        let arr: number[] = nums.slice();
        for (let shift = 0; shift < 32; shift += 8) {
            const count: number[] = new Array(256).fill(0);
            for (const x of arr) {
                count[(x >> shift) & 255]++;
            }
            for (let d = 1; d < 256; d++) {
                count[d] += count[d - 1];
            }

            const out: number[] = new Array(n).fill(0);
            for (let i = n - 1; i >= 0; i--) {
                const d = (arr[i] >> shift) & 255;
                count[d]--;
                out[count[d]] = arr[i];
            }
            arr = out;
        }

        let res = 0;
        for (let i = 1; i < n; i++) {
            res = Math.max(res, arr[i] - arr[i - 1]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums`.

---

## 3. Bucket Method (Pigeonhole)

### Intuition

Let `lo` and `hi` be the smallest and largest values. The `n` sorted values span a distance of `hi - lo` using `n - 1` gaps, so the largest gap is at least the average, `(hi - lo) / (n - 1)`.

Split the range `[lo, hi]` into buckets of width `size = max(1, (hi - lo) / (n - 1))`, rounded down. Two numbers in the same bucket differ by less than `size`, which is at most the average gap and therefore at most the largest gap (when the average gap is below `1`, `size` is `1` and a bucket only holds equal values), so the answer is never realized inside a bucket. It must be between the largest value of one non-empty bucket and the smallest value of the next non-empty bucket.

So each bucket only needs to remember its minimum and maximum. Scan the buckets in order, track the maximum of the previous non-empty bucket, and the best gap is the largest `bucket_min - previous_max`. This avoids sorting entirely.

### Algorithm

1. If `nums` has fewer than two elements, return `0`. Let `lo` and `hi` be the minimum and maximum, and return `0` if they are equal.
2. Set `size = max(1, (hi - lo) / (n - 1))` and `count = (hi - lo) / size + 1`.
3. Create arrays `bucketMin` and `bucketMax` of length `count`, marking every bucket as empty (`-1`).
4. For each number `x`, compute `b = (x - lo) / size` and update the minimum and maximum of bucket `b`.
5. Set `prev = lo` and `res = 0`. For each non-empty bucket in order:
    - Update `res = max(res, bucketMin[b] - prev)`.
    - Set `prev = bucketMax[b]`.
6. Return `res`.

::tabs-start

```python
class Solution:
    def maximumGap(self, nums: List[int]) -> int:
        n = len(nums)
        if n < 2:
            return 0

        lo, hi = min(nums), max(nums)
        if lo == hi:
            return 0

        size = max(1, (hi - lo) // (n - 1))
        count = (hi - lo) // size + 1
        bucket_min = [-1] * count
        bucket_max = [-1] * count

        for x in nums:
            b = (x - lo) // size
            if bucket_min[b] == -1:
                bucket_min[b] = bucket_max[b] = x
            else:
                bucket_min[b] = min(bucket_min[b], x)
                bucket_max[b] = max(bucket_max[b], x)

        res = 0
        prev = lo
        for b in range(count):
            if bucket_min[b] == -1:
                continue
            res = max(res, bucket_min[b] - prev)
            prev = bucket_max[b]
        return res
```

```java
public class Solution {
    public int maximumGap(int[] nums) {
        int n = nums.length;
        if (n < 2) {
            return 0;
        }

        int lo = nums[0], hi = nums[0];
        for (int x : nums) {
            lo = Math.min(lo, x);
            hi = Math.max(hi, x);
        }
        if (lo == hi) {
            return 0;
        }

        int size = Math.max(1, (hi - lo) / (n - 1));
        int count = (hi - lo) / size + 1;
        int[] bucketMin = new int[count];
        int[] bucketMax = new int[count];
        Arrays.fill(bucketMin, -1);
        Arrays.fill(bucketMax, -1);

        for (int x : nums) {
            int b = (x - lo) / size;
            if (bucketMin[b] == -1) {
                bucketMin[b] = x;
                bucketMax[b] = x;
            } else {
                bucketMin[b] = Math.min(bucketMin[b], x);
                bucketMax[b] = Math.max(bucketMax[b], x);
            }
        }

        int res = 0;
        int prev = lo;
        for (int b = 0; b < count; b++) {
            if (bucketMin[b] == -1) {
                continue;
            }
            res = Math.max(res, bucketMin[b] - prev);
            prev = bucketMax[b];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int maximumGap(vector<int>& nums) {
        int n = nums.size();
        if (n < 2) {
            return 0;
        }

        int lo = *min_element(nums.begin(), nums.end());
        int hi = *max_element(nums.begin(), nums.end());
        if (lo == hi) {
            return 0;
        }

        int size = max(1, (hi - lo) / (n - 1));
        int count = (hi - lo) / size + 1;
        vector<int> bucketMin(count, -1);
        vector<int> bucketMax(count, -1);

        for (int x : nums) {
            int b = (x - lo) / size;
            if (bucketMin[b] == -1) {
                bucketMin[b] = x;
                bucketMax[b] = x;
            } else {
                bucketMin[b] = min(bucketMin[b], x);
                bucketMax[b] = max(bucketMax[b], x);
            }
        }

        int res = 0;
        int prev = lo;
        for (int b = 0; b < count; b++) {
            if (bucketMin[b] == -1) {
                continue;
            }
            res = max(res, bucketMin[b] - prev);
            prev = bucketMax[b];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums) {
        const n = nums.length;
        if (n < 2) {
            return 0;
        }

        const lo = Math.min(...nums);
        const hi = Math.max(...nums);
        if (lo === hi) {
            return 0;
        }

        const size = Math.max(1, Math.floor((hi - lo) / (n - 1)));
        const count = Math.floor((hi - lo) / size) + 1;
        const bucketMin = new Array(count).fill(-1);
        const bucketMax = new Array(count).fill(-1);

        for (const x of nums) {
            const b = Math.floor((x - lo) / size);
            if (bucketMin[b] === -1) {
                bucketMin[b] = x;
                bucketMax[b] = x;
            } else {
                bucketMin[b] = Math.min(bucketMin[b], x);
                bucketMax[b] = Math.max(bucketMax[b], x);
            }
        }

        let res = 0;
        let prev = lo;
        for (let b = 0; b < count; b++) {
            if (bucketMin[b] === -1) {
                continue;
            }
            res = Math.max(res, bucketMin[b] - prev);
            prev = bucketMax[b];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MaximumGap(int[] nums) {
        int n = nums.Length;
        if (n < 2) {
            return 0;
        }

        int lo = nums.Min();
        int hi = nums.Max();
        if (lo == hi) {
            return 0;
        }

        int size = Math.Max(1, (hi - lo) / (n - 1));
        int count = (hi - lo) / size + 1;
        int[] bucketMin = new int[count];
        int[] bucketMax = new int[count];
        Array.Fill(bucketMin, -1);
        Array.Fill(bucketMax, -1);

        foreach (int x in nums) {
            int b = (x - lo) / size;
            if (bucketMin[b] == -1) {
                bucketMin[b] = x;
                bucketMax[b] = x;
            } else {
                bucketMin[b] = Math.Min(bucketMin[b], x);
                bucketMax[b] = Math.Max(bucketMax[b], x);
            }
        }

        int res = 0;
        int prev = lo;
        for (int b = 0; b < count; b++) {
            if (bucketMin[b] == -1) {
                continue;
            }
            res = Math.Max(res, bucketMin[b] - prev);
            prev = bucketMax[b];
        }
        return res;
    }
}
```

```go
func maximumGap(nums []int) int {
    n := len(nums)
    if n < 2 {
        return 0
    }

    lo, hi := nums[0], nums[0]
    for _, x := range nums {
        if x < lo {
            lo = x
        }
        if x > hi {
            hi = x
        }
    }
    if lo == hi {
        return 0
    }

    size := (hi - lo) / (n - 1)
    if size < 1 {
        size = 1
    }
    count := (hi-lo)/size + 1
    bucketMin := make([]int, count)
    bucketMax := make([]int, count)
    for b := range bucketMin {
        bucketMin[b] = -1
        bucketMax[b] = -1
    }

    for _, x := range nums {
        b := (x - lo) / size
        if bucketMin[b] == -1 {
            bucketMin[b] = x
            bucketMax[b] = x
        } else {
            if x < bucketMin[b] {
                bucketMin[b] = x
            }
            if x > bucketMax[b] {
                bucketMax[b] = x
            }
        }
    }

    res := 0
    prev := lo
    for b := 0; b < count; b++ {
        if bucketMin[b] == -1 {
            continue
        }
        if bucketMin[b]-prev > res {
            res = bucketMin[b] - prev
        }
        prev = bucketMax[b]
    }
    return res
}
```

```kotlin
class Solution {
    fun maximumGap(nums: IntArray): Int {
        val n = nums.size
        if (n < 2) {
            return 0
        }

        val lo = nums.min()
        val hi = nums.max()
        if (lo == hi) {
            return 0
        }

        val size = maxOf(1, (hi - lo) / (n - 1))
        val count = (hi - lo) / size + 1
        val bucketMin = IntArray(count) { -1 }
        val bucketMax = IntArray(count) { -1 }

        for (x in nums) {
            val b = (x - lo) / size
            if (bucketMin[b] == -1) {
                bucketMin[b] = x
                bucketMax[b] = x
            } else {
                bucketMin[b] = minOf(bucketMin[b], x)
                bucketMax[b] = maxOf(bucketMax[b], x)
            }
        }

        var res = 0
        var prev = lo
        for (b in 0 until count) {
            if (bucketMin[b] == -1) {
                continue
            }
            res = maxOf(res, bucketMin[b] - prev)
            prev = bucketMax[b]
        }
        return res
    }
}
```

```swift
class Solution {
    func maximumGap(_ nums: [Int]) -> Int {
        let n = nums.count
        if n < 2 {
            return 0
        }

        let lo = nums.min()!
        let hi = nums.max()!
        if lo == hi {
            return 0
        }

        let size = max(1, (hi - lo) / (n - 1))
        let count = (hi - lo) / size + 1
        var bucketMin = [Int](repeating: -1, count: count)
        var bucketMax = [Int](repeating: -1, count: count)

        for x in nums {
            let b = (x - lo) / size
            if bucketMin[b] == -1 {
                bucketMin[b] = x
                bucketMax[b] = x
            } else {
                bucketMin[b] = min(bucketMin[b], x)
                bucketMax[b] = max(bucketMax[b], x)
            }
        }

        var res = 0
        var prev = lo
        for b in 0..<count {
            if bucketMin[b] == -1 {
                continue
            }
            res = max(res, bucketMin[b] - prev)
            prev = bucketMax[b]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_gap(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n < 2 {
            return 0;
        }

        let lo = *nums.iter().min().unwrap();
        let hi = *nums.iter().max().unwrap();
        if lo == hi {
            return 0;
        }

        let size = std::cmp::max(1, (hi - lo) / (n as i32 - 1));
        let count = ((hi - lo) / size + 1) as usize;
        let mut bucket_min = vec![-1; count];
        let mut bucket_max = vec![-1; count];

        for &x in &nums {
            let b = ((x - lo) / size) as usize;
            if bucket_min[b] == -1 {
                bucket_min[b] = x;
                bucket_max[b] = x;
            } else {
                bucket_min[b] = bucket_min[b].min(x);
                bucket_max[b] = bucket_max[b].max(x);
            }
        }

        let mut res = 0;
        let mut prev = lo;
        for b in 0..count {
            if bucket_min[b] == -1 {
                continue;
            }
            res = res.max(bucket_min[b] - prev);
            prev = bucket_max[b];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    maximumGap(nums: number[]): number {
        const n = nums.length;
        if (n < 2) {
            return 0;
        }

        const lo = Math.min(...nums);
        const hi = Math.max(...nums);
        if (lo === hi) {
            return 0;
        }

        const size = Math.max(1, Math.floor((hi - lo) / (n - 1)));
        const count = Math.floor((hi - lo) / size) + 1;
        const bucketMin: number[] = new Array(count).fill(-1);
        const bucketMax: number[] = new Array(count).fill(-1);

        for (const x of nums) {
            const b = Math.floor((x - lo) / size);
            if (bucketMin[b] === -1) {
                bucketMin[b] = x;
                bucketMax[b] = x;
            } else {
                bucketMin[b] = Math.min(bucketMin[b], x);
                bucketMax[b] = Math.max(bucketMax[b], x);
            }
        }

        let res = 0;
        let prev = lo;
        for (let b = 0; b < count; b++) {
            if (bucketMin[b] === -1) {
                continue;
            }
            res = Math.max(res, bucketMin[b] - prev);
            prev = bucketMax[b];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Not Handling Fewer Than Two Elements or All-Equal Values

A single element has no neighbor, so the answer is `0`. It also makes `n - 1` zero, so computing the bucket size `(hi - lo) / (n - 1)` would divide by zero. Return `0` early when `n < 2`. When every value is equal the answer is also `0`, and returning early skips building buckets for nothing.

### Taking the Gap Inside a Bucket

In the bucket method, only the differences between consecutive non-empty buckets can be the answer. Comparing `bucketMax - bucketMin` inside a single bucket is wrong, and so is comparing a bucket's minimum with the previous bucket's minimum. Always subtract the previous non-empty bucket's maximum from the current bucket's minimum, and skip empty buckets without resetting `prev`.

### Using a Bucket Size of Zero

When `hi - lo` is smaller than `n - 1`, the integer division `(hi - lo) / (n - 1)` is `0`. Dividing by that size would crash, so keep the width at least `1`. With width `1`, each bucket holds a single value and the scan still finds the correct gap.

### Overflowing the Digit Extraction in Radix Sort

Values reach $10^9$, so a loop that multiplies a power-of-ten divisor until it passes the maximum computes $10^{10}$, which does not fit in 32 bits: undefined behavior in C++ and a panic in Rust debug builds. Extracting 8-bit digits with shifts of `0`, `8`, `16` and `24` covers every value below $2^{32}$, so all values up to $10^9$, without any multiplication. Each pass must stay stable so earlier digits remain ordered.
