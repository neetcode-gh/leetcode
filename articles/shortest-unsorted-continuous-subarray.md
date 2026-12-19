## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Comparing an array with its sorted copy to see which positions are out of place
- **Arrays** - Scanning from both ends and tracking positions of interest
- **Running Maximum and Minimum** - Keeping the largest value seen so far from the left and the smallest from the right

---

## 1. Sort and Compare

### Intuition

If the array were sorted, every element would sit at its final position. So we can sort a copy of `nums` and compare it with the original. Every position where the two differ holds the wrong value, and the subarray we must sort has to cover all of those positions.

The first mismatch from the left and the last mismatch from the right mark the ends of the shortest subarray. Everything before the first mismatch and after the last one is already in its final place. If there is no mismatch, the array is already sorted and the answer is `0`.

### Algorithm

1. Make a sorted copy `sorted_nums` of `nums`.
2. Set `left = n` and `right = -1`.
3. For each index `i` from `0` to `n - 1`:
    - If `nums[i] != sorted_nums[i]`, set `left = min(left, i)` and `right = max(right, i)`.
4. If `right == -1`, return `0`. Otherwise return `right - left + 1`.

::tabs-start

```python
class Solution:
    def findUnsortedSubarray(self, nums: List[int]) -> int:
        sorted_nums = sorted(nums)
        left, right = len(nums), -1

        for i in range(len(nums)):
            if nums[i] != sorted_nums[i]:
                left = min(left, i)
                right = max(right, i)

        return 0 if right == -1 else right - left + 1
```

```java
public class Solution {
    public int findUnsortedSubarray(int[] nums) {
        int n = nums.length;
        int[] sorted = nums.clone();
        Arrays.sort(sorted);
        int left = n, right = -1;

        for (int i = 0; i < n; i++) {
            if (nums[i] != sorted[i]) {
                left = Math.min(left, i);
                right = Math.max(right, i);
            }
        }

        return right == -1 ? 0 : right - left + 1;
    }
}
```

```cpp
class Solution {
public:
    int findUnsortedSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> sorted_nums = nums;
        sort(sorted_nums.begin(), sorted_nums.end());
        int left = n, right = -1;

        for (int i = 0; i < n; i++) {
            if (nums[i] != sorted_nums[i]) {
                left = min(left, i);
                right = max(right, i);
            }
        }

        return right == -1 ? 0 : right - left + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findUnsortedSubarray(nums) {
        const n = nums.length;
        const sorted = [...nums].sort((a, b) => a - b);
        let left = n,
            right = -1;

        for (let i = 0; i < n; i++) {
            if (nums[i] !== sorted[i]) {
                left = Math.min(left, i);
                right = Math.max(right, i);
            }
        }

        return right === -1 ? 0 : right - left + 1;
    }
}
```

```csharp
public class Solution {
    public int FindUnsortedSubarray(int[] nums) {
        int n = nums.Length;
        int[] sorted = (int[])nums.Clone();
        Array.Sort(sorted);
        int left = n, right = -1;

        for (int i = 0; i < n; i++) {
            if (nums[i] != sorted[i]) {
                left = Math.Min(left, i);
                right = Math.Max(right, i);
            }
        }

        return right == -1 ? 0 : right - left + 1;
    }
}
```

```go
func findUnsortedSubarray(nums []int) int {
    n := len(nums)
    sorted := make([]int, n)
    copy(sorted, nums)
    sort.Ints(sorted)
    left, right := n, -1

    for i := 0; i < n; i++ {
        if nums[i] != sorted[i] {
            if i < left {
                left = i
            }
            if i > right {
                right = i
            }
        }
    }

    if right == -1 {
        return 0
    }
    return right - left + 1
}
```

```kotlin
class Solution {
    fun findUnsortedSubarray(nums: IntArray): Int {
        val n = nums.size
        val sorted = nums.sortedArray()
        var left = n
        var right = -1

        for (i in 0 until n) {
            if (nums[i] != sorted[i]) {
                left = minOf(left, i)
                right = maxOf(right, i)
            }
        }

        return if (right == -1) 0 else right - left + 1
    }
}
```

```swift
class Solution {
    func findUnsortedSubarray(_ nums: [Int]) -> Int {
        let n = nums.count
        let sorted = nums.sorted()
        var left = n
        var right = -1

        for i in 0..<n {
            if nums[i] != sorted[i] {
                left = min(left, i)
                right = max(right, i)
            }
        }

        return right == -1 ? 0 : right - left + 1
    }
}
```

```rust
impl Solution {
    pub fn find_unsorted_subarray(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut sorted = nums.clone();
        sorted.sort();
        let mut left = n as i32;
        let mut right = -1;

        for i in 0..n {
            if nums[i] != sorted[i] {
                left = left.min(i as i32);
                right = right.max(i as i32);
            }
        }

        if right == -1 {
            0
        } else {
            right - left + 1
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findUnsortedSubarray(nums: number[]): number {
        const n = nums.length;
        const sorted = [...nums].sort((a, b) => a - b);
        let left = n,
            right = -1;

        for (let i = 0; i < n; i++) {
            if (nums[i] !== sorted[i]) {
                left = Math.min(left, i);
                right = Math.max(right, i);
            }
        }

        return right === -1 ? 0 : right - left + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums`.

---

## 2. Two Passes with Running Maximum and Minimum

### Intuition

We can find the two ends without sorting. Scan from the left while keeping the largest value seen so far. In a sorted array, each element is at least that maximum. If `nums[i]` is smaller than the maximum, then `nums[i]` is out of place, because something bigger sits before it. The last index where this happens is the right end of the subarray.

The same idea works from the other side. Scan from the right while keeping the smallest value seen so far. If `nums[i]` is larger than that minimum, something smaller sits after it, so `nums[i]` is out of place. The last such index we meet, which is the leftmost one, is the left end.

For `[2,6,4,8,10,9,15]`, the left-to-right pass flags indices `2` (`4 < 6`) and `5` (`9 < 10`), so the right end is `5`. The right-to-left pass flags indices `4` (`10 > 9`) and `1` (`6 > 4`), so the left end is `1`. The subarray covers indices `1` through `5`, which has length `5`.

### Algorithm

1. Set `left = 0` and `right = -1`.
2. Scan from left to right with `max_seen = nums[0]`:
    - If `nums[i] < max_seen`, set `right = i`.
    - Otherwise, set `max_seen = nums[i]`.
3. Scan from right to left with `min_seen = nums[n - 1]`:
    - If `nums[i] > min_seen`, set `left = i`.
    - Otherwise, set `min_seen = nums[i]`.
4. Return `right - left + 1`. When the array is already sorted, `right` stays `-1` and the result is `0`.

::tabs-start

```python
class Solution:
    def findUnsortedSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        left, right = 0, -1

        max_seen = nums[0]
        for i in range(1, n):
            if nums[i] < max_seen:
                right = i
            else:
                max_seen = nums[i]

        min_seen = nums[n - 1]
        for i in range(n - 2, -1, -1):
            if nums[i] > min_seen:
                left = i
            else:
                min_seen = nums[i]

        return right - left + 1
```

```java
public class Solution {
    public int findUnsortedSubarray(int[] nums) {
        int n = nums.length;
        int left = 0, right = -1;

        int maxSeen = nums[0];
        for (int i = 1; i < n; i++) {
            if (nums[i] < maxSeen) {
                right = i;
            } else {
                maxSeen = nums[i];
            }
        }

        int minSeen = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] > minSeen) {
                left = i;
            } else {
                minSeen = nums[i];
            }
        }

        return right - left + 1;
    }
}
```

```cpp
class Solution {
public:
    int findUnsortedSubarray(vector<int>& nums) {
        int n = nums.size();
        int left = 0, right = -1;

        int maxSeen = nums[0];
        for (int i = 1; i < n; i++) {
            if (nums[i] < maxSeen) {
                right = i;
            } else {
                maxSeen = nums[i];
            }
        }

        int minSeen = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] > minSeen) {
                left = i;
            } else {
                minSeen = nums[i];
            }
        }

        return right - left + 1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findUnsortedSubarray(nums) {
        const n = nums.length;
        let left = 0,
            right = -1;

        let maxSeen = nums[0];
        for (let i = 1; i < n; i++) {
            if (nums[i] < maxSeen) {
                right = i;
            } else {
                maxSeen = nums[i];
            }
        }

        let minSeen = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            if (nums[i] > minSeen) {
                left = i;
            } else {
                minSeen = nums[i];
            }
        }

        return right - left + 1;
    }
}
```

```csharp
public class Solution {
    public int FindUnsortedSubarray(int[] nums) {
        int n = nums.Length;
        int left = 0, right = -1;

        int maxSeen = nums[0];
        for (int i = 1; i < n; i++) {
            if (nums[i] < maxSeen) {
                right = i;
            } else {
                maxSeen = nums[i];
            }
        }

        int minSeen = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] > minSeen) {
                left = i;
            } else {
                minSeen = nums[i];
            }
        }

        return right - left + 1;
    }
}
```

```go
func findUnsortedSubarray(nums []int) int {
    n := len(nums)
    left, right := 0, -1

    maxSeen := nums[0]
    for i := 1; i < n; i++ {
        if nums[i] < maxSeen {
            right = i
        } else {
            maxSeen = nums[i]
        }
    }

    minSeen := nums[n-1]
    for i := n - 2; i >= 0; i-- {
        if nums[i] > minSeen {
            left = i
        } else {
            minSeen = nums[i]
        }
    }

    return right - left + 1
}
```

```kotlin
class Solution {
    fun findUnsortedSubarray(nums: IntArray): Int {
        val n = nums.size
        var left = 0
        var right = -1

        var maxSeen = nums[0]
        for (i in 1 until n) {
            if (nums[i] < maxSeen) {
                right = i
            } else {
                maxSeen = nums[i]
            }
        }

        var minSeen = nums[n - 1]
        for (i in n - 2 downTo 0) {
            if (nums[i] > minSeen) {
                left = i
            } else {
                minSeen = nums[i]
            }
        }

        return right - left + 1
    }
}
```

```swift
class Solution {
    func findUnsortedSubarray(_ nums: [Int]) -> Int {
        let n = nums.count
        var left = 0
        var right = -1

        var maxSeen = nums[0]
        for i in 1..<n {
            if nums[i] < maxSeen {
                right = i
            } else {
                maxSeen = nums[i]
            }
        }

        var minSeen = nums[n - 1]
        for i in stride(from: n - 2, through: 0, by: -1) {
            if nums[i] > minSeen {
                left = i
            } else {
                minSeen = nums[i]
            }
        }

        return right - left + 1
    }
}
```

```rust
impl Solution {
    pub fn find_unsorted_subarray(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut left = 0;
        let mut right = -1;

        let mut max_seen = nums[0];
        for i in 1..n {
            if nums[i] < max_seen {
                right = i as i32;
            } else {
                max_seen = nums[i];
            }
        }

        let mut min_seen = nums[n - 1];
        for i in (0..n - 1).rev() {
            if nums[i] > min_seen {
                left = i as i32;
            } else {
                min_seen = nums[i];
            }
        }

        right - left + 1
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    findUnsortedSubarray(nums: number[]): number {
        const n = nums.length;
        let left = 0,
            right = -1;

        let maxSeen = nums[0];
        for (let i = 1; i < n; i++) {
            if (nums[i] < maxSeen) {
                right = i;
            } else {
                maxSeen = nums[i];
            }
        }

        let minSeen = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            if (nums[i] > minSeen) {
                left = i;
            } else {
                minSeen = nums[i];
            }
        }

        return right - left + 1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Flagging Equal Values as Out of Place

Equal neighbors are already in a valid non-decreasing order. Flagging an element when `nums[i] <= max_seen` (or `>= min_seen`) marks duplicates as out of place and gives a result that is too long. Only a strictly smaller value after the maximum, or a strictly larger value before the minimum, counts.

### Forgetting the Already Sorted Case

If the array is sorted, no index is ever flagged. The answer must be `0`, not `1`. Starting from `left = 0` and `right = -1` makes the final formula produce `0` naturally. With the sort-and-compare version, check for "no mismatch" explicitly.

### Stopping at the First Descent

Finding the first place where `nums[i] > nums[i + 1]` is not enough. A small value later in the array can belong far to the left of that descent, and a large value earlier can belong far to the right of the last one. That is why the ends must be found with the running maximum and minimum rather than adjacent comparisons.
