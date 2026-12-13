## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Sums** - Expressing any subarray sum as the difference between two prefix sums
- **Hash Maps** - Storing the earliest index where each prefix difference occurs for $O(1)$ lookups
- **Array Offset Indexing** - Mapping bounded negative and positive integers into non-negative array indices

---

## 1. Brute Force

### Intuition

The condition $\sum_{k=i}^{j} \text{nums1}[k] = \sum_{k=i}^{j} \text{nums2}[k]$ is equivalent to $\sum_{k=i}^{j} (\text{nums1}[k] - \text{nums2}[k]) = 0$. We can try every starting index `i` and sweep the ending index `j` rightward while maintaining this running difference `diff`. Whenever `diff` equals `0`, the interval `[i..j]` has equal sums in both arrays, so we update the maximum length.

### Algorithm

1. Initialize `res = 0`.
2. For each starting index `i` from `0` to `n - 1`:
    - Initialize `diff = 0`.
    - For each ending index `j` from `i` to `n - 1`:
        - Update `diff += nums1[j] - nums2[j]`.
        - If `diff == 0`, update `res = max(res, j - i + 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        n = len(nums1)
        res = 0
        for i in range(n):
            diff = 0
            for j in range(i, n):
                diff += nums1[j] - nums2[j]
                if diff == 0:
                    res = max(res, j - i + 1)
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = max(res, j - i + 1);
                }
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
    widestPairOfIndices(nums1, nums2) {
        const n = nums1.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let diff = 0;
            for (let j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff === 0) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            int diff = 0;
            for (int j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff == 0) {
                    res = Math.Max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    n := len(nums1)
    res := 0
    for i := 0; i < n; i++ {
        diff := 0
        for j := i; j < n; j++ {
            diff += nums1[j] - nums2[j]
            if diff == 0 && j-i+1 > res {
                res = j - i + 1
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        var res = 0
        for (i in 0 until n) {
            var diff = 0
            for (j in i until n) {
                diff += nums1[j] - nums2[j]
                if (diff == 0) {
                    res = maxOf(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var res = 0
        for i in 0..<n {
            var diff = 0
            for j in i..<n {
                diff += nums1[j] - nums2[j]
                if diff == 0 {
                    res = max(res, j - i + 1)
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len();
        let mut res = 0;
        for i in 0..n {
            let mut diff = 0;
            for j in i..n {
                diff += nums1[j] - nums2[j];
                if diff == 0 {
                    res = res.max(j - i + 1);
                }
            }
        }
        res as i32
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
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let diff = 0;
            for (let j = i; j < n; j++) {
                diff += nums1[j] - nums2[j];
                if (diff === 0) {
                    res = Math.max(res, j - i + 1);
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Prefix Sum + Hash Map

### Intuition

Let `diff[k]` be the running prefix sum of `nums1[m] - nums2[m]` through index `k`. A subarray `(j, i]` has zero total difference if and only if `diff[i] == diff[j]`. To maximize the length `i - j`, we only need to remember the earliest index `j` where each prefix difference appeared, seeding the hash map with `{0: -1}` so valid subarrays starting at index `0` are handled naturally.

### Algorithm

1. Initialize a hash map `first` with `{0: -1}`, a running prefix difference `diff = 0`, and `res = 0`.
2. Iterate `i` from `0` to `n - 1`:
    - Add `nums1[i] - nums2[i]` to `diff`.
    - If `diff` is already in `first`, update `res = max(res, i - first[diff])`.
    - Otherwise, record `first[diff] = i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        first = {0: -1}
        diff = 0
        res = 0
        for i in range(len(nums1)):
            diff += nums1[i] - nums2[i]
            if diff in first:
                res = max(res, i - first[diff])
            else:
                first[diff] = i
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        Map<Integer, Integer> first = new HashMap<>();
        first.put(0, -1);
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.containsKey(diff)) {
                res = Math.max(res, i - first.get(diff));
            } else {
                first.put(diff, i);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        unordered_map<int, int> first;
        first[0] = -1;
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.size(); i++) {
            diff += nums1[i] - nums2[i];
            if (first.count(diff)) {
                res = max(res, i - first[diff]);
            } else {
                first[diff] = i;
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
    widestPairOfIndices(nums1, nums2) {
        const first = new Map([[0, -1]]);
        let diff = 0;
        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.has(diff)) {
                res = Math.max(res, i - first.get(diff));
            } else {
                first.set(diff, i);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        var first = new Dictionary<int, int>();
        first[0] = -1;
        int diff = 0;
        int res = 0;
        for (int i = 0; i < nums1.Length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.ContainsKey(diff)) {
                res = Math.Max(res, i - first[diff]);
            } else {
                first[diff] = i;
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    first := map[int]int{0: -1}
    diff := 0
    res := 0
    for i := 0; i < len(nums1); i++ {
        diff += nums1[i] - nums2[i]
        if j, ok := first[diff]; ok {
            if i-j > res {
                res = i - j
            }
        } else {
            first[diff] = i
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val first = HashMap<Int, Int>()
        first[0] = -1
        var diff = 0
        var res = 0
        for (i in nums1.indices) {
            diff += nums1[i] - nums2[i]
            val j = first[diff]
            if (j != null) {
                res = maxOf(res, i - j)
            } else {
                first[diff] = i
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        var first: [Int: Int] = [0: -1]
        var diff = 0
        var res = 0
        for i in 0..<nums1.count {
            diff += nums1[i] - nums2[i]
            if let j = first[diff] {
                res = max(res, i - j)
            } else {
                first[diff] = i
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let mut first: HashMap<i32, i32> = HashMap::new();
        first.insert(0, -1);
        let mut diff = 0;
        let mut res = 0;
        for i in 0..nums1.len() {
            diff += nums1[i] - nums2[i];
            if let Some(&j) = first.get(&diff) {
                res = res.max(i as i32 - j);
            } else {
                first.insert(diff, i as i32);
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
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const first = new Map<number, number>([[0, -1]]);
        let diff = 0;
        let res = 0;
        for (let i = 0; i < nums1.length; i++) {
            diff += nums1[i] - nums2[i];
            if (first.has(diff)) {
                res = Math.max(res, i - (first.get(diff) as number));
            } else {
                first.set(diff, i);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 3. Prefix Sum + Array

### Intuition

Because both arrays contain only `0` and `1`, every term `nums1[i] - nums2[i]` lies in $\{-1, 0, 1\}$, bounding the running prefix difference tightly to $[-n, n]$. Shifting `diff` by $+n$ maps all reachable values into $[0, 2n]$, letting us replace the hash map with a flat array `first` of size `2 * n + 1` for faster, cache-friendly lookups. Storing $1$-based prefix positions (`0` for the empty prefix, `i + 1` after index `i`) lets `-1` unambiguously mark unseen differences.

### Algorithm

1. Allocate an array `first` of size `2 * n + 1` initialized to `-1`.
2. Set the offset running difference `diff = n`, record `first[diff] = 0` (representing the empty prefix), and initialize `res = 0`.
3. Iterate `i` from `0` to `n - 1`:
    - Update `diff += nums1[i] - nums2[i]`.
    - If `first[diff] != -1`, update `res = max(res, i + 1 - first[diff])`.
    - Otherwise, store `first[diff] = i + 1`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def widestPairOfIndices(self, nums1: List[int], nums2: List[int]) -> int:
        n = len(nums1)
        first = [-1] * (2 * n + 1)
        diff = n
        first[diff] = 0
        res = 0
        for i in range(n):
            diff += nums1[i] - nums2[i]
            if first[diff] != -1:
                res = max(res, i + 1 - first[diff])
            else:
                first[diff] = i + 1
        return res
```

```java
public class Solution {
    public int widestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.length;
        int[] first = new int[2 * n + 1];
        Arrays.fill(first, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int widestPairOfIndices(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        vector<int> first(2 * n + 1, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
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
    widestPairOfIndices(nums1, nums2) {
        const n = nums1.length;
        const first = new Array(2 * n + 1).fill(-1);
        let diff = n;
        first[diff] = 0;
        let res = 0;
        for (let i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] !== -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int WidestPairOfIndices(int[] nums1, int[] nums2) {
        int n = nums1.Length;
        int[] first = new int[2 * n + 1];
        Array.Fill(first, -1);
        int diff = n;
        first[diff] = 0;
        int res = 0;
        for (int i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] != -1) {
                res = Math.Max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

```go
func widestPairOfIndices(nums1 []int, nums2 []int) int {
    n := len(nums1)
    first := make([]int, 2*n+1)
    for i := range first {
        first[i] = -1
    }
    diff := n
    first[diff] = 0
    res := 0
    for i := 0; i < n; i++ {
        diff += nums1[i] - nums2[i]
        if first[diff] != -1 {
            if i+1-first[diff] > res {
                res = i + 1 - first[diff]
            }
        } else {
            first[diff] = i + 1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun widestPairOfIndices(nums1: IntArray, nums2: IntArray): Int {
        val n = nums1.size
        val first = IntArray(2 * n + 1) { -1 }
        var diff = n
        first[diff] = 0
        var res = 0
        for (i in 0 until n) {
            diff += nums1[i] - nums2[i]
            if (first[diff] != -1) {
                res = maxOf(res, i + 1 - first[diff])
            } else {
                first[diff] = i + 1
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func widestPairOfIndices(_ nums1: [Int], _ nums2: [Int]) -> Int {
        let n = nums1.count
        var first = [Int](repeating: -1, count: 2 * n + 1)
        var diff = n
        first[diff] = 0
        var res = 0
        for i in 0..<n {
            diff += nums1[i] - nums2[i]
            if first[diff] != -1 {
                res = max(res, i + 1 - first[diff])
            } else {
                first[diff] = i + 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn widest_pair_of_indices(nums1: Vec<i32>, nums2: Vec<i32>) -> i32 {
        let n = nums1.len();
        let mut first = vec![-1i32; 2 * n + 1];
        let mut diff = n as i32;
        first[diff as usize] = 0;
        let mut res = 0;
        for i in 0..n {
            diff += nums1[i] - nums2[i];
            let d = diff as usize;
            if first[d] != -1 {
                res = res.max(i as i32 + 1 - first[d]);
            } else {
                first[d] = i as i32 + 1;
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
    widestPairOfIndices(nums1: number[], nums2: number[]): number {
        const n = nums1.length;
        const first: number[] = new Array(2 * n + 1).fill(-1);
        let diff = n;
        first[diff] = 0;
        let res = 0;
        for (let i = 0; i < n; i++) {
            diff += nums1[i] - nums2[i];
            if (first[diff] !== -1) {
                res = Math.max(res, i + 1 - first[diff]);
            } else {
                first[diff] = i + 1;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## Common Pitfalls

### Forgetting to Seed the Zero Prefix Difference

Without initializing `first[0] = -1` (or `first[n] = 0` in the array approach), any valid interval starting at index `0` whose prefix difference returns to `0` is missed on its first occurrence.

### Overwriting the Earliest Seen Index

Updating `first[diff] = i` on every occurrence instead of only when `diff` is unseen shortens future intervals. Always keep the earliest index so `i - first[diff]` produces the widest possible pair.

### Colliding the `-1` Sentinel With Index `-1` in the Array Approach

In the hash map approach, `-1` represents the empty prefix before index `0`. When using `-1` as the "unseen" sentinel in a flat array, shift stored positions by `+1` (`0` for the empty prefix and `i + 1` at step `i`), or an unseen entry will be indistinguishable from the empty prefix.
