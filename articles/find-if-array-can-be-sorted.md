## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation** - Counting the number of set bits (`1`s) in an integer's binary representation
- **Sorting Fundamentals** - Understanding how adjacent swaps (like in Bubble Sort) reorder elements within bounds
- **Array Partitioning** - Grouping consecutive elements that share a common property into contiguous segments

---

## 1. Bubble Sort

### Intuition

We can directly simulate the allowed adjacent swaps using bubble sort. Whenever two adjacent elements are out of order (`nums[j] > nums[j + 1]`), they must eventually cross each other for the array to become sorted. If they have the same number of set bits, we swap them; if they have different set-bit counts, they can never cross in any sequence of valid swaps, so we can immediately return `false`.

### Algorithm

1. Let `n` be the length of `nums`.
2. Repeat `n` passes:
   - Iterate `j` from `0` to `n - i - 2`.
   - If `nums[j] > nums[j + 1]`:
     - If `nums[j]` and `nums[j + 1]` have the same number of set bits, swap them.
     - Otherwise, return `false`.
3. If all passes complete without hitting an unswappable inversion, return `true`.

::tabs-start

```python
class Solution:
    def canSortArray(self, nums: List[int]) -> bool:
        n = len(nums)
        for i in range(n):
            for j in range(n - i - 1):
                if nums[j] > nums[j + 1]:
                    if nums[j].bit_count() == nums[j + 1].bit_count():
                        nums[j], nums[j + 1] = nums[j + 1], nums[j]
                    else:
                        return False
        return True
```

```java
public class Solution {
    public boolean canSortArray(int[] nums) {
        int n = nums.length;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    if (Integer.bitCount(nums[j]) == Integer.bitCount(nums[j + 1])) {
                        int tmp = nums[j];
                        nums[j] = nums[j + 1];
                        nums[j + 1] = tmp;
                    } else {
                        return false;
                    }
                }
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canSortArray(vector<int>& nums) {
        auto countBits = [](int x) {
            int bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        int n = nums.size();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    if (countBits(nums[j]) == countBits(nums[j + 1])) {
                        swap(nums[j], nums[j + 1]);
                    } else {
                        return false;
                    }
                }
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums) {
        const countBits = (x) => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    if (countBits(nums[j]) === countBits(nums[j + 1])) {
                        const tmp = nums[j];
                        nums[j] = nums[j + 1];
                        nums[j + 1] = tmp;
                    } else {
                        return false;
                    }
                }
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    private int CountBits(int x) {
        int bits = 0;
        while (x > 0) {
            x &= x - 1;
            bits++;
        }
        return bits;
    }

    public bool CanSortArray(int[] nums) {
        int n = nums.Length;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    if (CountBits(nums[j]) == CountBits(nums[j + 1])) {
                        int tmp = nums[j];
                        nums[j] = nums[j + 1];
                        nums[j + 1] = tmp;
                    } else {
                        return false;
                    }
                }
            }
        }
        return true;
    }
}
```

```go
func canSortArray(nums []int) bool {
    countBits := func(x int) int {
        bits := 0
        for x > 0 {
            x &= x - 1
            bits++
        }
        return bits
    }

    n := len(nums)
    for i := 0; i < n; i++ {
        for j := 0; j < n-i-1; j++ {
            if nums[j] > nums[j+1] {
                if countBits(nums[j]) == countBits(nums[j+1]) {
                    nums[j], nums[j+1] = nums[j+1], nums[j]
                } else {
                    return false
                }
            }
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun canSortArray(nums: IntArray): Boolean {
        val n = nums.size
        for (i in 0 until n) {
            for (j in 0 until n - i - 1) {
                if (nums[j] > nums[j + 1]) {
                    if (Integer.bitCount(nums[j]) == Integer.bitCount(nums[j + 1])) {
                        val tmp = nums[j]
                        nums[j] = nums[j + 1]
                        nums[j + 1] = tmp
                    } else {
                        return false
                    }
                }
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func canSortArray(_ nums: [Int]) -> Bool {
        var nums = nums
        let n = nums.count
        for i in 0..<n {
            for j in 0..<(n - i - 1) {
                if nums[j] > nums[j + 1] {
                    if nums[j].nonzeroBitCount == nums[j + 1].nonzeroBitCount {
                        nums.swapAt(j, j + 1)
                    } else {
                        return false
                    }
                }
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn can_sort_array(nums: Vec<i32>) -> bool {
        let mut nums = nums;
        let n = nums.len();
        for i in 0..n {
            for j in 0..(n - i - 1) {
                if nums[j] > nums[j + 1] {
                    if nums[j].count_ones() == nums[j + 1].count_ones() {
                        nums.swap(j, j + 1);
                    } else {
                        return false;
                    }
                }
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums: number[]): boolean {
        const countBits = (x: number): number => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = 0; j < n - i - 1; j++) {
                if (nums[j] > nums[j + 1]) {
                    if (countBits(nums[j]) === countBits(nums[j + 1])) {
                        const tmp = nums[j];
                        nums[j] = nums[j + 1];
                        nums[j + 1] = tmp;
                    } else {
                        return false;
                    }
                }
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`. Counting set bits takes $O(1)$ time since `nums[i] <= 256` fits in at most $9$ bits.

---

## 2. Sort Segments by Set Bits

### Intuition

Consecutive elements with the same set-bit count form a contiguous segment. Within any single segment, every adjacent swap is valid, so we can rearrange its elements into any order—in particular, ascending order. Because no element can ever cross into a neighboring segment with a different bit count, the array can be sorted if and only if sorting each segment independently results in a globally non-decreasing array.

### Algorithm

1. Initialize `i = 0` and let `n` be the length of `nums`.
2. While `i < n`:
   - Find the maximal contiguous segment `[i, j)` where every element has the same set-bit count as `nums[i]`.
   - Sort the subarray `nums[i..j)` in non-decreasing order.
   - Advance `i = j`.
3. Scan `nums` from index `1` to `n - 1`; if `nums[k - 1] > nums[k]` for any `k`, return `false`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def canSortArray(self, nums: List[int]) -> bool:
        n = len(nums)
        i = 0
        while i < n:
            bits = nums[i].bit_count()
            j = i + 1
            while j < n and nums[j].bit_count() == bits:
                j += 1
            nums[i:j] = sorted(nums[i:j])
            i = j

        for k in range(1, n):
            if nums[k - 1] > nums[k]:
                return False
        return True
```

```java
public class Solution {
    public boolean canSortArray(int[] nums) {
        int n = nums.length;
        int i = 0;
        while (i < n) {
            int bits = Integer.bitCount(nums[i]);
            int j = i + 1;
            while (j < n && Integer.bitCount(nums[j]) == bits) {
                j++;
            }
            Arrays.sort(nums, i, j);
            i = j;
        }

        for (int k = 1; k < n; k++) {
            if (nums[k - 1] > nums[k]) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canSortArray(vector<int>& nums) {
        auto countBits = [](int x) {
            int bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        int n = nums.size();
        int i = 0;
        while (i < n) {
            int bits = countBits(nums[i]);
            int j = i + 1;
            while (j < n && countBits(nums[j]) == bits) {
                j++;
            }
            sort(nums.begin() + i, nums.begin() + j);
            i = j;
        }

        for (int k = 1; k < n; k++) {
            if (nums[k - 1] > nums[k]) {
                return false;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums) {
        const countBits = (x) => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        const n = nums.length;
        let i = 0;
        while (i < n) {
            const bits = countBits(nums[i]);
            let j = i + 1;
            while (j < n && countBits(nums[j]) === bits) {
                j++;
            }
            const segment = nums.slice(i, j).sort((a, b) => a - b);
            for (let k = i; k < j; k++) {
                nums[k] = segment[k - i];
            }
            i = j;
        }

        for (let k = 1; k < n; k++) {
            if (nums[k - 1] > nums[k]) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    private int CountBits(int x) {
        int bits = 0;
        while (x > 0) {
            x &= x - 1;
            bits++;
        }
        return bits;
    }

    public bool CanSortArray(int[] nums) {
        int n = nums.Length;
        int i = 0;
        while (i < n) {
            int bits = CountBits(nums[i]);
            int j = i + 1;
            while (j < n && CountBits(nums[j]) == bits) {
                j++;
            }
            Array.Sort(nums, i, j - i);
            i = j;
        }

        for (int k = 1; k < n; k++) {
            if (nums[k - 1] > nums[k]) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func canSortArray(nums []int) bool {
    countBits := func(x int) int {
        bits := 0
        for x > 0 {
            x &= x - 1
            bits++
        }
        return bits
    }

    n := len(nums)
    i := 0
    for i < n {
        bits := countBits(nums[i])
        j := i + 1
        for j < n && countBits(nums[j]) == bits {
            j++
        }
        sort.Ints(nums[i:j])
        i = j
    }

    for k := 1; k < n; k++ {
        if nums[k-1] > nums[k] {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun canSortArray(nums: IntArray): Boolean {
        val n = nums.size
        var i = 0
        while (i < n) {
            val bits = Integer.bitCount(nums[i])
            var j = i + 1
            while (j < n && Integer.bitCount(nums[j]) == bits) {
                j++
            }
            nums.sort(i, j)
            i = j
        }

        for (k in 1 until n) {
            if (nums[k - 1] > nums[k]) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func canSortArray(_ nums: [Int]) -> Bool {
        var nums = nums
        let n = nums.count
        var i = 0
        while i < n {
            let bits = nums[i].nonzeroBitCount
            var j = i + 1
            while j < n && nums[j].nonzeroBitCount == bits {
                j += 1
            }
            nums[i..<j].sort()
            i = j
        }

        for k in 1..<n {
            if nums[k - 1] > nums[k] {
                return false
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn can_sort_array(nums: Vec<i32>) -> bool {
        let mut nums = nums;
        let n = nums.len();
        let mut i = 0;
        while i < n {
            let bits = nums[i].count_ones();
            let mut j = i + 1;
            while j < n && nums[j].count_ones() == bits {
                j += 1;
            }
            nums[i..j].sort();
            i = j;
        }

        for k in 1..n {
            if nums[k - 1] > nums[k] {
                return false;
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums: number[]): boolean {
        const countBits = (x: number): number => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        const n = nums.length;
        let i = 0;
        while (i < n) {
            const bits = countBits(nums[i]);
            let j = i + 1;
            while (j < n && countBits(nums[j]) === bits) {
                j++;
            }
            const segment = nums.slice(i, j).sort((a, b) => a - b);
            for (let k = i; k < j; k++) {
                nums[k] = segment[k - i];
            }
            i = j;
        }

        for (let k = 1; k < n; k++) {
            if (nums[k - 1] > nums[k]) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Sorting segments uses up to $O(n)$ extra space depending on the language's sort implementation.

---

## 3. Track Segment Maximum (One Pass)

### Intuition

We do not need to actually sort each segment. Once every contiguous segment of equal set-bit counts is sorted internally, the whole array is non-decreasing if and only if every element in each segment is greater than or equal to the maximum element of the previous segment. Tracking only the maximum of the previous segment (`prevMax`) and the maximum of the current segment (`curMax`) lets us check this invariant in a single pass with constant space.

### Algorithm

1. Initialize `prevMax = 0`, `curMax = 0`, and `prevBits = -1`.
2. Iterate through each `num` in `nums`:
   - Compute its set-bit count `bits`.
   - If `bits != prevBits`, a new segment starts: update `prevMax = curMax`, `curMax = num`, and `prevBits = bits`.
   - Otherwise, stay in the current segment and update `curMax = max(curMax, num)`.
   - If `num < prevMax`, return `false`.
3. Return `true` if every element satisfies the check.

::tabs-start

```python
class Solution:
    def canSortArray(self, nums: List[int]) -> bool:
        prevMax = 0
        curMax = 0
        prevBits = -1

        for num in nums:
            bits = num.bit_count()
            if bits != prevBits:
                prevMax = curMax
                curMax = num
                prevBits = bits
            else:
                curMax = max(curMax, num)

            if num < prevMax:
                return False

        return True
```

```java
public class Solution {
    public boolean canSortArray(int[] nums) {
        int prevMax = 0;
        int curMax = 0;
        int prevBits = -1;

        for (int num : nums) {
            int bits = Integer.bitCount(num);
            if (bits != prevBits) {
                prevMax = curMax;
                curMax = num;
                prevBits = bits;
            } else {
                curMax = Math.max(curMax, num);
            }

            if (num < prevMax) {
                return false;
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canSortArray(vector<int>& nums) {
        auto countBits = [](int x) {
            int bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        int prevMax = 0;
        int curMax = 0;
        int prevBits = -1;

        for (int num : nums) {
            int bits = countBits(num);
            if (bits != prevBits) {
                prevMax = curMax;
                curMax = num;
                prevBits = bits;
            } else {
                curMax = max(curMax, num);
            }

            if (num < prevMax) {
                return false;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums) {
        const countBits = (x) => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        let prevMax = 0;
        let curMax = 0;
        let prevBits = -1;

        for (const num of nums) {
            const bits = countBits(num);
            if (bits !== prevBits) {
                prevMax = curMax;
                curMax = num;
                prevBits = bits;
            } else {
                curMax = Math.max(curMax, num);
            }

            if (num < prevMax) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    private int CountBits(int x) {
        int bits = 0;
        while (x > 0) {
            x &= x - 1;
            bits++;
        }
        return bits;
    }

    public bool CanSortArray(int[] nums) {
        int prevMax = 0;
        int curMax = 0;
        int prevBits = -1;

        foreach (int num in nums) {
            int bits = CountBits(num);
            if (bits != prevBits) {
                prevMax = curMax;
                curMax = num;
                prevBits = bits;
            } else {
                curMax = Math.Max(curMax, num);
            }

            if (num < prevMax) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func canSortArray(nums []int) bool {
    countBits := func(x int) int {
        bits := 0
        for x > 0 {
            x &= x - 1
            bits++
        }
        return bits
    }

    prevMax, curMax, prevBits := 0, 0, -1
    for _, num := range nums {
        bits := countBits(num)
        if bits != prevBits {
            prevMax = curMax
            curMax = num
            prevBits = bits
        } else if num > curMax {
            curMax = num
        }

        if num < prevMax {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun canSortArray(nums: IntArray): Boolean {
        var prevMax = 0
        var curMax = 0
        var prevBits = -1

        for (num in nums) {
            val bits = Integer.bitCount(num)
            if (bits != prevBits) {
                prevMax = curMax
                curMax = num
                prevBits = bits
            } else {
                curMax = maxOf(curMax, num)
            }

            if (num < prevMax) {
                return false
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func canSortArray(_ nums: [Int]) -> Bool {
        var prevMax = 0
        var curMax = 0
        var prevBits = -1

        for num in nums {
            let bits = num.nonzeroBitCount
            if bits != prevBits {
                prevMax = curMax
                curMax = num
                prevBits = bits
            } else {
                curMax = max(curMax, num)
            }

            if num < prevMax {
                return false
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn can_sort_array(nums: Vec<i32>) -> bool {
        let mut prev_max = 0;
        let mut cur_max = 0;
        let mut prev_bits = 32;

        for num in nums {
            let bits = num.count_ones();
            if bits != prev_bits {
                prev_max = cur_max;
                cur_max = num;
                prev_bits = bits;
            } else {
                cur_max = cur_max.max(num);
            }

            if num < prev_max {
                return false;
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {boolean}
     */
    canSortArray(nums: number[]): boolean {
        const countBits = (x: number): number => {
            let bits = 0;
            while (x > 0) {
                x &= x - 1;
                bits++;
            }
            return bits;
        };

        let prevMax = 0;
        let curMax = 0;
        let prevBits = -1;

        for (const num of nums) {
            const bits = countBits(num);
            if (bits !== prevBits) {
                prevMax = curMax;
                curMax = num;
                prevBits = bits;
            } else {
                curMax = Math.max(curMax, num);
            }

            if (num < prevMax) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `nums`. Counting set bits takes $O(1)$ time since `nums[i] <= 256` fits in at most $9$ bits.

---

## Common Pitfalls

### Grouping All Equal-Bit-Count Elements Globally

Two elements with the same set-bit count cannot be swapped if an element with a different set-bit count sits between them. Only *contiguous* segments of equal set-bit counts can be reordered freely; non-adjacent elements with the same bit count belong to separate segments.

### Checking Only the First Element of a New Segment

When entering a new segment, comparing only its first element against `prevMax` is insufficient because a smaller element may appear later inside that same segment (for example, `[3, 16, 8, 4, 2]`). Every element in the new segment—or equivalently, the segment's minimum—must be checked against `prevMax`.
