## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Algebraic Rearrangement** - Grouping terms by index to reduce a two-array inequality into a single-array sum condition
- **Sorting & Binary Search** - Sorting an array to locate the first valid partner in logarithmic time
- **Two Pointers** - Counting all valid pairs in a sorted array in a single linear pass

---

## 1. Sorting + Binary Search

### Intuition

Rearranging the inequality `nums1[i] + nums1[j] > nums2[i] + nums2[j]` by grouping terms that share the same index gives:

`(nums1[i] - nums2[i]) + (nums1[j] - nums2[j]) > 0`

If we define `diff[k] = nums1[k] - nums2[k]`, the problem asks us to count index pairs `(i, j)` with `i < j` and `diff[i] + diff[j] > 0`. Because addition is symmetric, any unordered pair of distinct indices `{i, j}` corresponds to exactly one ordered pair with `i < j`, so sorting `diff` does not change the answer.

Once `diff` is sorted, for each index `i`, all valid indices `j > i` satisfying `diff[i] + diff[j] > 0` form a contiguous suffix `[l, n - 1]`. We can locate the leftmost valid index `l` with binary search and add `n - l` to the count.

### Algorithm

1. Build an array `diff` of length `n` where `diff[i] = nums1[i] - nums2[i]`.
2. Sort `diff` in non-decreasing order and initialize a 64-bit integer `res = 0`.
3. For each `i` from `0` to `n - 1`:
   - Binary search in `[i + 1, n)` for the smallest index `l` such that `diff[i] + diff[l] > 0`.
   - Add `n - l` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countPairs(self, nums1: List[int], nums2: List[int]) -> int:
        n = len(nums1)
        diff = [nums1[i] - nums2[i] for i in range(n)]
        diff.sort()

        res = 0
        for i in range(n):
            l, r = i + 1, n
            while l < r:
                mid = l + (r - l) // 2
                if diff[i] + diff[mid] > 0:
                    r = mid
                else:
                    l = mid + 1
            res += n - l

        return res
```

```java
public class Solution {
    public long countPairs(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int[] diff = new int[n];
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        Arrays.sort(diff);

        long res = 0;
        for (int i = 0; i < n; i++) {
            int l = i + 1, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (diff[i] + diff[mid] > 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += n - l;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countPairs(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> diff(n);
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        sort(diff.begin(), diff.end());

        long long res = 0;
        for (int i = 0; i < n; i++) {
            int l = i + 1, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (diff[i] + diff[mid] > 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += n - l;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    countPairs(nums1, nums2) {
        const n = nums1.length;
        const diff = new Array(n);
        for (let i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        diff.sort((a, b) => a - b);

        let res = 0;
        for (let i = 0; i < n; i++) {
            let l = i + 1;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (diff[i] + diff[mid] > 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += n - l;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountPairs(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int[] diff = new int[n];
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        Array.Sort(diff);

        long res = 0;
        for (int i = 0; i < n; i++) {
            int l = i + 1, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (diff[i] + diff[mid] > 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += n - l;
        }

        return res;
    }
}
```

```go
func countPairs(nums1 []int, nums2 []int) int64 {
    n := len(nums1)
    diff := make([]int, n)
    for i := 0; i < n; i++ {
        diff[i] = nums1[i] - nums2[i]
    }
    sort.Ints(diff)

    var res int64
    for i := 0; i < n; i++ {
        l, r := i+1, n
        for l < r {
            mid := l + (r-l)/2
            if diff[i]+diff[mid] > 0 {
                r = mid
            } else {
                l = mid + 1
            }
        }
        res += int64(n - l)
    }

    return res
}
```

```kotlin
class Solution {
    fun countPairs(nums1: IntArray, nums2: IntArray): Long {
        val n = nums1.size
        val diff = IntArray(n) { nums1[it] - nums2[it] }
        diff.sort()

        var res = 0L
        for (i in 0 until n) {
            var l = i + 1
            var r = n
            while (l < r) {
                val mid = l + (r - l) / 2
                if (diff[i] + diff[mid] > 0) {
                    r = mid
                } else {
                    l = mid + 1
                }
            }
            res += (n - l).toLong()
        }

        return res
    }
}
```

```swift
class Solution {
    func countPairs(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var diff = [Int](repeating: 0, count: n)
        for i in 0..<n {
            diff[i] = nums1[i] - nums2[i]
        }
        diff.sort()

        var res = 0
        for i in 0..<n {
            var l = i + 1
            var r = n
            while l < r {
                let mid = l + (r - l) / 2
                if diff[i] + diff[mid] > 0 {
                    r = mid
                } else {
                    l = mid + 1
                }
            }
            res += n - l
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_pairs(nums1: Vec<i32>, nums2: Vec<i32>) -> i64 {
        let n = nums1.len();
        let mut diff: Vec<i32> = nums1.iter().zip(nums2.iter()).map(|(a, b)| a - b).collect();
        diff.sort_unstable();

        let mut res: i64 = 0;
        for i in 0..n {
            let (mut l, mut r) = (i + 1, n);
            while l < r {
                let mid = l + (r - l) / 2;
                if diff[i] + diff[mid] > 0 {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += (n - l) as i64;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    countPairs(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const diff: number[] = new Array(n);
        for (let i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        diff.sort((a, b) => a - b);

        let res = 0;
        for (let i = 0; i < n; i++) {
            let l = i + 1;
            let r = n;
            while (l < r) {
                const mid = l + Math.floor((r - l) / 2);
                if (diff[i] + diff[mid] > 0) {
                    r = mid;
                } else {
                    l = mid + 1;
                }
            }
            res += n - l;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the arrays `nums1` and `nums2`.

---

## 2. Sorting + Two Pointers

### Intuition

After sorting `diff`, we can replace the repeated binary searches with a single linear two-pointer sweep from both ends (`left = 0` and `right = n - 1`).

If `diff[left] + diff[right] > 0`, then every index `k` in `[left, right - 1]` also satisfies `diff[k] + diff[right] > 0` because `diff` is sorted in non-decreasing order. That counts all `right - left` valid pairs ending at `right` in one step, after which we decrement `right`. Otherwise, `diff[left]` is too small to form a valid pair even with the largest remaining element `diff[right]`, so we increment `left`.

### Algorithm

1. Build `diff` where `diff[i] = nums1[i] - nums2[i]` and sort it in non-decreasing order.
2. Initialize `left = 0`, `right = n - 1`, and a 64-bit integer `res = 0`.
3. While `left < right`:
   - If `diff[left] + diff[right] > 0`:
     - Add `right - left` to `res`.
     - Decrement `right`.
   - Else:
     - Increment `left`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def countPairs(self, nums1: List[int], nums2: List[int]) -> int:
        diff = [a - b for a, b in zip(nums1, nums2)]
        diff.sort()

        left, right = 0, len(diff) - 1
        res = 0
        while left < right:
            if diff[left] + diff[right] > 0:
                res += right - left
                right -= 1
            else:
                left += 1

        return res
```

```java
public class Solution {
    public long countPairs(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int[] diff = new int[n];
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        Arrays.sort(diff);

        int left = 0, right = n - 1;
        long res = 0;
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += right - left;
                right--;
            } else {
                left++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    long long countPairs(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> diff(n);
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        sort(diff.begin(), diff.end());

        int left = 0, right = n - 1;
        long long res = 0;
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += right - left;
                right--;
            } else {
                left++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    countPairs(nums1, nums2) {
        const n = nums1.length;
        const diff = new Array(n);
        for (let i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        diff.sort((a, b) => a - b);

        let left = 0;
        let right = n - 1;
        let res = 0;
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += right - left;
                right--;
            } else {
                left++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long CountPairs(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int[] diff = new int[n];
        for (int i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        Array.Sort(diff);

        int left = 0, right = n - 1;
        long res = 0;
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += right - left;
                right--;
            } else {
                left++;
            }
        }

        return res;
    }
}
```

```go
func countPairs(nums1 []int, nums2 []int) int64 {
    n := len(nums1)
    diff := make([]int, n)
    for i := 0; i < n; i++ {
        diff[i] = nums1[i] - nums2[i]
    }
    sort.Ints(diff)

    left, right := 0, n-1
    var res int64
    for left < right {
        if diff[left]+diff[right] > 0 {
            res += int64(right - left)
            right--
        } else {
            left++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun countPairs(nums1: IntArray, nums2: IntArray): Long {
        val n = nums1.size
        val diff = IntArray(n) { nums1[it] - nums2[it] }
        diff.sort()

        var left = 0
        var right = n - 1
        var res = 0L
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += (right - left).toLong()
                right--
            } else {
                left++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func countPairs(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var diff = [Int](repeating: 0, count: n)
        for i in 0..<n {
            diff[i] = nums1[i] - nums2[i]
        }
        diff.sort()

        var left = 0
        var right = n - 1
        var res = 0
        while left < right {
            if diff[left] + diff[right] > 0 {
                res += right - left
                right -= 1
            } else {
                left += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn count_pairs(nums1: Vec<i32>, nums2: Vec<i32>) -> i64 {
        let n = nums1.len();
        if n < 2 {
            return 0;
        }
        let mut diff: Vec<i32> = nums1.iter().zip(nums2.iter()).map(|(a, b)| a - b).collect();
        diff.sort_unstable();

        let (mut left, mut right) = (0, n - 1);
        let mut res: i64 = 0;
        while left < right {
            if diff[left] + diff[right] > 0 {
                res += (right - left) as i64;
                right -= 1;
            } else {
                left += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums1
     * @param {number[]} nums2
     * @return {number}
     */
    countPairs(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const diff: number[] = new Array(n);
        for (let i = 0; i < n; i++) {
            diff[i] = nums1[i] - nums2[i];
        }
        diff.sort((a, b) => a - b);

        let left = 0;
        let right = n - 1;
        let res = 0;
        while (left < right) {
            if (diff[left] + diff[right] > 0) {
                res += right - left;
                right--;
            } else {
                left++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the arrays `nums1` and `nums2`.

---

## Common Pitfalls

### Overflowing 32-Bit Integers for the Pair Count

With up to $10^5$ elements, the number of qualifying pairs can reach $\frac{n(n - 1)}{2} \approx 5 \times 10^9$, which exceeds the 32-bit signed integer limit ($2^{31} - 1$). Always accumulate the result in a 64-bit integer type (`long`, `long long`, `int64`, `Long`, or `i64`).

### Using `>= 0` Instead of Strict `> 0`

The problem requires `nums1[i] + nums1[j] > nums2[i] + nums2[j]`, meaning equal sums do not qualify. Checking `diff[left] + diff[right] >= 0` incorrectly counts pairs where both arrays produce the same pair sum.

### Worrying About Preserving Original Index Order `i < j`

It is easy to assume sorting `diff` breaks the `i < j` requirement. Because `diff[i] + diff[j] > 0` is symmetric in `i` and `j`, every valid pair of distinct elements maps to a unique original pair `(min(orig_i, orig_j), max(orig_i, orig_j))`, so sorting preserves the exact count.
