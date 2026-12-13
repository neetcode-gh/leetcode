## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering elements so minimum and maximum values sit at the array boundaries
- **Greedy Algorithms** - Recognizing that reducing the range always targets extreme values
- **Sliding Window** - Evaluating fixed-size contiguous windows over a sorted array

---

## 1. Sorting

### Intuition

Changing an element to any value lets us effectively remove it from affecting the array's range, because we can set it equal to any remaining element. To minimize the difference between the largest and smallest values, it is always optimal to change elements at the two extremes rather than elements in the middle.

If the array has at most $4$ elements, we can change up to $3$ of them to match the remaining element, giving a difference of `0`. Otherwise, after sorting `nums`, removing $3$ extreme elements leaves a contiguous subarray of length $n - 3$. There are only $4$ ways to split our $3$ moves between the smallest and largest ends:

- Change the $3$ largest elements: range is `nums[n - 4] - nums[0]`
- Change the $1$ smallest and $2$ largest elements: range is `nums[n - 3] - nums[1]`
- Change the $2$ smallest and $1$ largest elements: range is `nums[n - 2] - nums[2]`
- Change the $3$ smallest elements: range is `nums[n - 1] - nums[3]`

Taking the minimum over these $4$ choices yields the answer.

### Algorithm

1. If `nums.length <= 4`, return `0`.
2. Sort `nums` in ascending order.
3. Initialize `res` to a large value (such as `nums[n - 1] - nums[0]`).
4. For `i` from `0` to `3`, update `res = min(res, nums[n - 4 + i] - nums[i])`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def minDifference(self, nums: List[int]) -> int:
        n = len(nums)
        if n <= 4:
            return 0

        nums.sort()
        res = nums[-1] - nums[0]
        for i in range(4):
            res = min(res, nums[n - 4 + i] - nums[i])
        return res
```

```java
public class Solution {
    public int minDifference(int[] nums) {
        int n = nums.length;
        if (n <= 4) {
            return 0;
        }

        Arrays.sort(nums);
        int res = Integer.MAX_VALUE;
        for (int i = 0; i < 4; i++) {
            res = Math.min(res, nums[n - 4 + i] - nums[i]);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minDifference(vector<int>& nums) {
        int n = nums.size();
        if (n <= 4) {
            return 0;
        }

        sort(nums.begin(), nums.end());
        int res = INT_MAX;
        for (int i = 0; i < 4; i++) {
            res = min(res, nums[n - 4 + i] - nums[i]);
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
    minDifference(nums) {
        const n = nums.length;
        if (n <= 4) {
            return 0;
        }

        nums.sort((a, b) => a - b);
        let res = Infinity;
        for (let i = 0; i < 4; i++) {
            res = Math.min(res, nums[n - 4 + i] - nums[i]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinDifference(int[] nums) {
        int n = nums.Length;
        if (n <= 4) {
            return 0;
        }

        Array.Sort(nums);
        int res = int.MaxValue;
        for (int i = 0; i < 4; i++) {
            res = Math.Min(res, nums[n - 4 + i] - nums[i]);
        }
        return res;
    }
}
```

```go
func minDifference(nums []int) int {
    n := len(nums)
    if n <= 4 {
        return 0
    }

    sort.Ints(nums)
    res := math.MaxInt
    for i := 0; i < 4; i++ {
        if diff := nums[n-4+i] - nums[i]; diff < res {
            res = diff
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minDifference(nums: IntArray): Int {
        val n = nums.size
        if (n <= 4) {
            return 0
        }

        nums.sort()
        var res = Int.MAX_VALUE
        for (i in 0..3) {
            res = minOf(res, nums[n - 4 + i] - nums[i])
        }
        return res
    }
}
```

```swift
class Solution {
    func minDifference(_ nums: [Int]) -> Int {
        let n = nums.count
        if n <= 4 {
            return 0
        }

        let sorted = nums.sorted()
        var res = Int.max
        for i in 0..<4 {
            res = min(res, sorted[n - 4 + i] - sorted[i])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_difference(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        if n <= 4 {
            return 0;
        }

        let mut nums = nums;
        nums.sort_unstable();
        let mut res = i32::MAX;
        for i in 0..4 {
            res = res.min(nums[n - 4 + i] - nums[i]);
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
    minDifference(nums: number[]): number {
        const n = nums.length;
        if (n <= 4) {
            return 0;
        }

        nums.sort((a, b) => a - b);
        let res = Infinity;
        for (let i = 0; i < 4; i++) {
            res = Math.min(res, nums[n - 4 + i] - nums[i]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the input array `nums`.

---

## 2. Tracking Four Extremes (One Pass)

### Intuition

The four candidate differences only ever depend on the $4$ smallest values and the $4$ largest values in `nums`. Sorting the entire array does unnecessary work on all the middle elements.

Instead, we can scan `nums` once and maintain two sorted arrays of fixed size $4$: `smallest` holding the $4$ smallest values in ascending order, and `largest` holding the $4$ largest values in ascending order. Once the single pass completes, `smallest[i]` is the $(i + 1)$-th smallest element and `largest[i]` is the $(4 - i)$-th largest element, so the four candidate ranges are simply `largest[i] - smallest[i]` for `i = 0, 1, 2, 3`.

### Algorithm

1. If `nums.length <= 4`, return `0`.
2. Initialize `smallest` of length `4` with $+\infty$ and `largest` of length `4` with $-\infty$.
3. For each value `num` in `nums`:
    - If `num < smallest[3]`, place `num` at `smallest[3]` and shift it left while it is smaller than its predecessor so `smallest` stays sorted.
    - If `num > largest[0]`, place `num` at `largest[0]` and shift it right while it is larger than its successor so `largest` stays sorted.
4. Compute and return the minimum of `largest[i] - smallest[i]` for `i` from `0` to `3`.

::tabs-start

```python
class Solution:
    def minDifference(self, nums: List[int]) -> int:
        if len(nums) <= 4:
            return 0

        smallest = [float('inf')] * 4
        largest = [float('-inf')] * 4

        for num in nums:
            if num < smallest[3]:
                smallest[3] = num
                j = 3
                while j > 0 and smallest[j] < smallest[j - 1]:
                    smallest[j], smallest[j - 1] = smallest[j - 1], smallest[j]
                    j -= 1

            if num > largest[0]:
                largest[0] = num
                j = 0
                while j < 3 and largest[j] > largest[j + 1]:
                    largest[j], largest[j + 1] = largest[j + 1], largest[j]
                    j += 1

        res = largest[0] - smallest[0]
        for i in range(1, 4):
            res = min(res, largest[i] - smallest[i])
        return res
```

```java
public class Solution {
    public int minDifference(int[] nums) {
        if (nums.length <= 4) {
            return 0;
        }

        int[] smallest = {Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE, Integer.MAX_VALUE};
        int[] largest = {Integer.MIN_VALUE, Integer.MIN_VALUE, Integer.MIN_VALUE, Integer.MIN_VALUE};

        for (int num : nums) {
            if (num < smallest[3]) {
                smallest[3] = num;
                int j = 3;
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    int tmp = smallest[j];
                    smallest[j] = smallest[j - 1];
                    smallest[j - 1] = tmp;
                    j--;
                }
            }

            if (num > largest[0]) {
                largest[0] = num;
                int j = 0;
                while (j < 3 && largest[j] > largest[j + 1]) {
                    int tmp = largest[j];
                    largest[j] = largest[j + 1];
                    largest[j + 1] = tmp;
                    j++;
                }
            }
        }

        int res = Integer.MAX_VALUE;
        for (int i = 0; i < 4; i++) {
            res = Math.min(res, largest[i] - smallest[i]);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minDifference(vector<int>& nums) {
        if (nums.size() <= 4) {
            return 0;
        }

        int smallest[4] = {INT_MAX, INT_MAX, INT_MAX, INT_MAX};
        int largest[4] = {INT_MIN, INT_MIN, INT_MIN, INT_MIN};

        for (int num : nums) {
            if (num < smallest[3]) {
                smallest[3] = num;
                int j = 3;
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    swap(smallest[j], smallest[j - 1]);
                    j--;
                }
            }

            if (num > largest[0]) {
                largest[0] = num;
                int j = 0;
                while (j < 3 && largest[j] > largest[j + 1]) {
                    swap(largest[j], largest[j + 1]);
                    j++;
                }
            }
        }

        int res = INT_MAX;
        for (int i = 0; i < 4; i++) {
            res = min(res, largest[i] - smallest[i]);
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
    minDifference(nums) {
        if (nums.length <= 4) {
            return 0;
        }

        const smallest = [Infinity, Infinity, Infinity, Infinity];
        const largest = [-Infinity, -Infinity, -Infinity, -Infinity];

        for (const num of nums) {
            if (num < smallest[3]) {
                smallest[3] = num;
                let j = 3;
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    [smallest[j], smallest[j - 1]] = [
                        smallest[j - 1],
                        smallest[j],
                    ];
                    j--;
                }
            }

            if (num > largest[0]) {
                largest[0] = num;
                let j = 0;
                while (j < 3 && largest[j] > largest[j + 1]) {
                    [largest[j], largest[j + 1]] = [
                        largest[j + 1],
                        largest[j],
                    ];
                    j++;
                }
            }
        }

        let res = Infinity;
        for (let i = 0; i < 4; i++) {
            res = Math.min(res, largest[i] - smallest[i]);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinDifference(int[] nums) {
        if (nums.Length <= 4) {
            return 0;
        }

        int[] smallest = { int.MaxValue, int.MaxValue, int.MaxValue, int.MaxValue };
        int[] largest = { int.MinValue, int.MinValue, int.MinValue, int.MinValue };

        foreach (int num in nums) {
            if (num < smallest[3]) {
                smallest[3] = num;
                int j = 3;
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    (smallest[j], smallest[j - 1]) = (smallest[j - 1], smallest[j]);
                    j--;
                }
            }

            if (num > largest[0]) {
                largest[0] = num;
                int j = 0;
                while (j < 3 && largest[j] > largest[j + 1]) {
                    (largest[j], largest[j + 1]) = (largest[j + 1], largest[j]);
                    j++;
                }
            }
        }

        int res = int.MaxValue;
        for (int i = 0; i < 4; i++) {
            res = Math.Min(res, largest[i] - smallest[i]);
        }
        return res;
    }
}
```

```go
func minDifference(nums []int) int {
    if len(nums) <= 4 {
        return 0
    }

    smallest := [4]int{math.MaxInt, math.MaxInt, math.MaxInt, math.MaxInt}
    largest := [4]int{math.MinInt, math.MinInt, math.MinInt, math.MinInt}

    for _, num := range nums {
        if num < smallest[3] {
            smallest[3] = num
            for j := 3; j > 0 && smallest[j] < smallest[j-1]; j-- {
                smallest[j], smallest[j-1] = smallest[j-1], smallest[j]
            }
        }

        if num > largest[0] {
            largest[0] = num
            for j := 0; j < 3 && largest[j] > largest[j+1]; j++ {
                largest[j], largest[j+1] = largest[j+1], largest[j]
            }
        }
    }

    res := math.MaxInt
    for i := 0; i < 4; i++ {
        if diff := largest[i] - smallest[i]; diff < res {
            res = diff
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun minDifference(nums: IntArray): Int {
        if (nums.size <= 4) {
            return 0
        }

        val smallest = IntArray(4) { Int.MAX_VALUE }
        val largest = IntArray(4) { Int.MIN_VALUE }

        for (num in nums) {
            if (num < smallest[3]) {
                smallest[3] = num
                var j = 3
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    val tmp = smallest[j]
                    smallest[j] = smallest[j - 1]
                    smallest[j - 1] = tmp
                    j--
                }
            }

            if (num > largest[0]) {
                largest[0] = num
                var j = 0
                while (j < 3 && largest[j] > largest[j + 1]) {
                    val tmp = largest[j]
                    largest[j] = largest[j + 1]
                    largest[j + 1] = tmp
                    j++
                }
            }
        }

        var res = Int.MAX_VALUE
        for (i in 0..3) {
            res = minOf(res, largest[i] - smallest[i])
        }
        return res
    }
}
```

```swift
class Solution {
    func minDifference(_ nums: [Int]) -> Int {
        if nums.count <= 4 {
            return 0
        }

        var smallest = [Int.max, Int.max, Int.max, Int.max]
        var largest = [Int.min, Int.min, Int.min, Int.min]

        for num in nums {
            if num < smallest[3] {
                smallest[3] = num
                var j = 3
                while j > 0 && smallest[j] < smallest[j - 1] {
                    smallest.swapAt(j, j - 1)
                    j -= 1
                }
            }

            if num > largest[0] {
                largest[0] = num
                var j = 0
                while j < 3 && largest[j] > largest[j + 1] {
                    largest.swapAt(j, j + 1)
                    j += 1
                }
            }
        }

        var res = Int.max
        for i in 0..<4 {
            res = min(res, largest[i] - smallest[i])
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_difference(nums: Vec<i32>) -> i32 {
        if nums.len() <= 4 {
            return 0;
        }

        let mut smallest = [i32::MAX; 4];
        let mut largest = [i32::MIN; 4];

        for num in nums {
            if num < smallest[3] {
                smallest[3] = num;
                let mut j = 3;
                while j > 0 && smallest[j] < smallest[j - 1] {
                    smallest.swap(j, j - 1);
                    j -= 1;
                }
            }

            if num > largest[0] {
                largest[0] = num;
                let mut j = 0;
                while j < 3 && largest[j] > largest[j + 1] {
                    largest.swap(j, j + 1);
                    j += 1;
                }
            }
        }

        let mut res = i32::MAX;
        for i in 0..4 {
            res = res.min(largest[i] - smallest[i]);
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
    minDifference(nums: number[]): number {
        if (nums.length <= 4) {
            return 0;
        }

        const smallest: number[] = [Infinity, Infinity, Infinity, Infinity];
        const largest: number[] = [-Infinity, -Infinity, -Infinity, -Infinity];

        for (const num of nums) {
            if (num < smallest[3]) {
                smallest[3] = num;
                let j = 3;
                while (j > 0 && smallest[j] < smallest[j - 1]) {
                    [smallest[j], smallest[j - 1]] = [
                        smallest[j - 1],
                        smallest[j],
                    ];
                    j--;
                }
            }

            if (num > largest[0]) {
                largest[0] = num;
                let j = 0;
                while (j < 3 && largest[j] > largest[j + 1]) {
                    [largest[j], largest[j + 1]] = [
                        largest[j + 1],
                        largest[j],
                    ];
                    j++;
                }
            }
        }

        let res = Infinity;
        for (let i = 0; i < 4; i++) {
            res = Math.min(res, largest[i] - smallest[i]);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the input array `nums`.

---

## Common Pitfalls

### Forgetting the Small-Array Base Case

When `nums.length <= 4`, indexing `nums[n - 4 + i]` for `i = 0..3` either accesses out-of-bounds indices or computes a negative difference when `n < 4`. Always return `0` immediately whenever `n <= 4`, since three moves suffice to make all remaining elements identical.

### Greedily Removing One Extreme at a Time

Choosing which end to remove one step at a time (for example, always dropping whichever endpoint creates the larger immediate gap) can miss the optimal combination of three moves. You must evaluate all $4$ possible splits between removing elements from the left and right ends.
