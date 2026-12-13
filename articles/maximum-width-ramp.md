## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Monotonic Stacks** - Maintaining a strictly decreasing stack of candidate starting indices
- **Two Pointers & Prefix/Suffix Arrays** - Precomputing suffix maximums to eliminate redundant scans
- **Custom Sorting** - Sorting array indices by their values with deterministic tie-breaking

---

## 1. Sorting Indices

### Intuition

A pair `(i, j)` forms a valid ramp if `nums[i] <= nums[j]` and `i < j`. If we sort all indices `0, 1, ..., n - 1` by their corresponding values `nums[i]` in ascending order (breaking ties by smaller index first), then every index we have already visited has a value less than or equal to the current index's value. Therefore, for the current index `j`, the widest possible ramp ending at `j` starts at the smallest index `minIndex` seen so far.

### Algorithm

1. Create an array `indices` containing `0, 1, ..., n - 1`.
2. Sort `indices` by `nums[i]` ascending, breaking ties by `i` ascending.
3. Initialize `minIndex = n` and `res = 0`.
4. Iterate through each `idx` in `indices`:
   - If `idx > minIndex`, update `res = max(res, idx - minIndex)`.
   - Otherwise, update `minIndex = idx`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maxWidthRamp(self, nums: List[int]) -> int:
        n = len(nums)
        indices = sorted(range(n), key=lambda i: (nums[i], i))

        min_index = n
        res = 0
        for idx in indices:
            if idx > min_index:
                res = max(res, idx - min_index)
            else:
                min_index = idx

        return res
```

```java
public class Solution {
    public int maxWidthRamp(int[] nums) {
        int n = nums.length;
        Integer[] indices = new Integer[n];
        for (int i = 0; i < n; i++) {
            indices[i] = i;
        }
        Arrays.sort(indices, (a, b) -> nums[a] != nums[b]
            ? Integer.compare(nums[a], nums[b])
            : Integer.compare(a, b));

        int minIndex = n;
        int res = 0;
        for (int idx : indices) {
            if (idx > minIndex) {
                res = Math.max(res, idx - minIndex);
            } else {
                minIndex = idx;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxWidthRamp(vector<int>& nums) {
        int n = nums.size();
        vector<int> indices(n);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(), [&](int a, int b) {
            return nums[a] != nums[b] ? nums[a] < nums[b] : a < b;
        });

        int minIndex = n;
        int res = 0;
        for (int idx : indices) {
            if (idx > minIndex) {
                res = max(res, idx - minIndex);
            } else {
                minIndex = idx;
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
     * @return {number}
     */
    maxWidthRamp(nums) {
        const n = nums.length;
        const indices = Array.from({ length: n }, (_, i) => i);
        indices.sort((a, b) => (nums[a] !== nums[b] ? nums[a] - nums[b] : a - b));

        let minIndex = n;
        let res = 0;
        for (const idx of indices) {
            if (idx > minIndex) {
                res = Math.max(res, idx - minIndex);
            } else {
                minIndex = idx;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxWidthRamp(int[] nums) {
        int n = nums.Length;
        int[] indices = new int[n];
        for (int i = 0; i < n; i++) {
            indices[i] = i;
        }
        Array.Sort(indices, (a, b) => nums[a] != nums[b]
            ? nums[a].CompareTo(nums[b])
            : a.CompareTo(b));

        int minIndex = n;
        int res = 0;
        foreach (int idx in indices) {
            if (idx > minIndex) {
                res = Math.Max(res, idx - minIndex);
            } else {
                minIndex = idx;
            }
        }

        return res;
    }
}
```

```go
func maxWidthRamp(nums []int) int {
    n := len(nums)
    indices := make([]int, n)
    for i := range indices {
        indices[i] = i
    }
    sort.Slice(indices, func(a, b int) bool {
        ia, ib := indices[a], indices[b]
        if nums[ia] != nums[ib] {
            return nums[ia] < nums[ib]
        }
        return ia < ib
    })

    minIndex := n
    res := 0
    for _, idx := range indices {
        if idx > minIndex {
            if idx-minIndex > res {
                res = idx - minIndex
            }
        } else {
            minIndex = idx
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxWidthRamp(nums: IntArray): Int {
        val n = nums.size
        val indices = nums.indices.sortedWith(compareBy<Int> { nums[it] }.thenBy { it })

        var minIndex = n
        var res = 0
        for (idx in indices) {
            if (idx > minIndex) {
                res = maxOf(res, idx - minIndex)
            } else {
                minIndex = idx
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxWidthRamp(_ nums: [Int]) -> Int {
        let n = nums.count
        let indices = nums.indices.sorted {
            nums[$0] != nums[$1] ? nums[$0] < nums[$1] : $0 < $1
        }

        var minIndex = n
        var res = 0
        for idx in indices {
            if idx > minIndex {
                res = max(res, idx - minIndex)
            } else {
                minIndex = idx
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_width_ramp(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut indices: Vec<usize> = (0..n).collect();
        indices.sort_unstable_by(|&a, &b| nums[a].cmp(&nums[b]).then(a.cmp(&b)));

        let mut min_index = n;
        let mut res = 0;
        for idx in indices {
            if idx > min_index {
                res = res.max((idx - min_index) as i32);
            } else {
                min_index = idx;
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
     * @return {number}
     */
    maxWidthRamp(nums: number[]): number {
        const n = nums.length;
        const indices: number[] = Array.from({ length: n }, (_, i) => i);
        indices.sort((a, b) => (nums[a] !== nums[b] ? nums[a] - nums[b] : a - b));

        let minIndex = n;
        let res = 0;
        for (const idx of indices) {
            if (idx > minIndex) {
                res = Math.max(res, idx - minIndex);
            } else {
                minIndex = idx;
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

> Where $n$ is the length of `nums`.

---

## 2. Two Pointers with Suffix Maximum

### Intuition

To avoid sorting, we can ask: for a fixed left index `left`, can it still form a valid ramp with some index at or to the right of `right`? That is possible if and only if `nums[left] <= max(nums[right..n-1])`. By precomputing `rightMax[i]` (the maximum value from index `i` to the end), we can sweep `right` from left to right and advance `left` whenever `nums[left] > rightMax[right]`. Since `rightMax` is non-increasing, `left` only moves forward, giving a linear-time solution.

### Algorithm

1. Build an array `rightMax` of length `n` from right to left, where `rightMax[i] = max(nums[i], rightMax[i + 1])`.
2. Initialize `left = 0` and `res = 0`.
3. Iterate `right` from `0` to `n - 1`:
   - While `nums[left] > rightMax[right]`, increment `left`.
   - Update `res = max(res, right - left)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxWidthRamp(self, nums: List[int]) -> int:
        n = len(nums)
        right_max = [0] * n
        right_max[-1] = nums[-1]
        for i in range(n - 2, -1, -1):
            right_max[i] = max(nums[i], right_max[i + 1])

        left = 0
        res = 0
        for right in range(n):
            while nums[left] > right_max[right]:
                left += 1
            res = max(res, right - left)

        return res
```

```java
public class Solution {
    public int maxWidthRamp(int[] nums) {
        int n = nums.length;
        int[] rightMax = new int[n];
        rightMax[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            rightMax[i] = Math.max(nums[i], rightMax[i + 1]);
        }

        int left = 0;
        int res = 0;
        for (int right = 0; right < n; right++) {
            while (nums[left] > rightMax[right]) {
                left++;
            }
            res = Math.max(res, right - left);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxWidthRamp(vector<int>& nums) {
        int n = nums.size();
        vector<int> rightMax(n);
        rightMax[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            rightMax[i] = max(nums[i], rightMax[i + 1]);
        }

        int left = 0;
        int res = 0;
        for (int right = 0; right < n; right++) {
            while (nums[left] > rightMax[right]) {
                left++;
            }
            res = max(res, right - left);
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
    maxWidthRamp(nums) {
        const n = nums.length;
        const rightMax = new Array(n);
        rightMax[n - 1] = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            rightMax[i] = Math.max(nums[i], rightMax[i + 1]);
        }

        let left = 0;
        let res = 0;
        for (let right = 0; right < n; right++) {
            while (nums[left] > rightMax[right]) {
                left++;
            }
            res = Math.max(res, right - left);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxWidthRamp(int[] nums) {
        int n = nums.Length;
        int[] rightMax = new int[n];
        rightMax[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            rightMax[i] = Math.Max(nums[i], rightMax[i + 1]);
        }

        int left = 0;
        int res = 0;
        for (int right = 0; right < n; right++) {
            while (nums[left] > rightMax[right]) {
                left++;
            }
            res = Math.Max(res, right - left);
        }

        return res;
    }
}
```

```go
func maxWidthRamp(nums []int) int {
    n := len(nums)
    rightMax := make([]int, n)
    rightMax[n-1] = nums[n-1]
    for i := n - 2; i >= 0; i-- {
        if nums[i] > rightMax[i+1] {
            rightMax[i] = nums[i]
        } else {
            rightMax[i] = rightMax[i+1]
        }
    }

    left := 0
    res := 0
    for right := 0; right < n; right++ {
        for nums[left] > rightMax[right] {
            left++
        }
        if right-left > res {
            res = right - left
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxWidthRamp(nums: IntArray): Int {
        val n = nums.size
        val rightMax = IntArray(n)
        rightMax[n - 1] = nums[n - 1]
        for (i in n - 2 downTo 0) {
            rightMax[i] = maxOf(nums[i], rightMax[i + 1])
        }

        var left = 0
        var res = 0
        for (right in 0 until n) {
            while (nums[left] > rightMax[right]) {
                left++
            }
            res = maxOf(res, right - left)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxWidthRamp(_ nums: [Int]) -> Int {
        let n = nums.count
        var rightMax = [Int](repeating: 0, count: n)
        rightMax[n - 1] = nums[n - 1]
        for i in stride(from: n - 2, through: 0, by: -1) {
            rightMax[i] = max(nums[i], rightMax[i + 1])
        }

        var left = 0
        var res = 0
        for right in 0..<n {
            while nums[left] > rightMax[right] {
                left += 1
            }
            res = max(res, right - left)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_width_ramp(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut right_max = vec![0; n];
        right_max[n - 1] = nums[n - 1];
        for i in (0..n - 1).rev() {
            right_max[i] = nums[i].max(right_max[i + 1]);
        }

        let mut left = 0;
        let mut res = 0;
        for right in 0..n {
            while nums[left] > right_max[right] {
                left += 1;
            }
            res = res.max((right - left) as i32);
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
    maxWidthRamp(nums: number[]): number {
        const n = nums.length;
        const rightMax: number[] = new Array(n);
        rightMax[n - 1] = nums[n - 1];
        for (let i = n - 2; i >= 0; i--) {
            rightMax[i] = Math.max(nums[i], rightMax[i + 1]);
        }

        let left = 0;
        let res = 0;
        for (let right = 0; right < n; right++) {
            while (nums[left] > rightMax[right]) {
                left++;
            }
            res = Math.max(res, right - left);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 3. Monotonic Decreasing Stack

### Intuition

Notice that if `i1 < i2` and `nums[i1] <= nums[i2]`, then `i2` can never be the optimal start of a maximum-width ramp—any valid right endpoint `j` for `i2` also works for `i1` and yields a wider ramp `j - i1 > j - i2`. Thus, candidate starting indices form a strictly decreasing sequence of values from left to right.

Once we collect these candidate indices onto a stack, we iterate `j` from right to left. Whenever the top index `i` on the stack satisfies `nums[i] <= nums[j]`, we record `j - i` and pop `i`, because no smaller `j` to the left can ever produce a wider ramp starting at `i`. Each index is pushed and popped at most once.

### Algorithm

1. Initialize an empty stack.
2. Iterate `i` from `0` to `n - 1`:
   - If the stack is empty or `nums[i] < nums[stack.top]`, push `i` onto the stack.
3. Initialize `res = 0`.
4. Iterate `j` from `n - 1` down to `0`:
   - While the stack is non-empty and `nums[stack.top] <= nums[j]`:
     - Pop `i` from the stack and update `res = max(res, j - i)`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def maxWidthRamp(self, nums: List[int]) -> int:
        stack = []
        for i, num in enumerate(nums):
            if not stack or num < nums[stack[-1]]:
                stack.append(i)

        res = 0
        for j in range(len(nums) - 1, -1, -1):
            while stack and nums[stack[-1]] <= nums[j]:
                res = max(res, j - stack.pop())

        return res
```

```java
public class Solution {
    public int maxWidthRamp(int[] nums) {
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i < nums.length; i++) {
            if (stack.isEmpty() || nums[i] < nums[stack.peek()]) {
                stack.push(i);
            }
        }

        int res = 0;
        for (int j = nums.length - 1; j >= 0; j--) {
            while (!stack.isEmpty() && nums[stack.peek()] <= nums[j]) {
                res = Math.max(res, j - stack.pop());
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxWidthRamp(vector<int>& nums) {
        vector<int> stack;
        for (int i = 0; i < (int)nums.size(); i++) {
            if (stack.empty() || nums[i] < nums[stack.back()]) {
                stack.push_back(i);
            }
        }

        int res = 0;
        for (int j = (int)nums.size() - 1; j >= 0; j--) {
            while (!stack.empty() && nums[stack.back()] <= nums[j]) {
                res = max(res, j - stack.back());
                stack.pop_back();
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
     * @return {number}
     */
    maxWidthRamp(nums) {
        const stack = [];
        for (let i = 0; i < nums.length; i++) {
            if (stack.length === 0 || nums[i] < nums[stack[stack.length - 1]]) {
                stack.push(i);
            }
        }

        let res = 0;
        for (let j = nums.length - 1; j >= 0; j--) {
            while (stack.length > 0 && nums[stack[stack.length - 1]] <= nums[j]) {
                res = Math.max(res, j - stack.pop());
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxWidthRamp(int[] nums) {
        var stack = new Stack<int>();
        for (int i = 0; i < nums.Length; i++) {
            if (stack.Count == 0 || nums[i] < nums[stack.Peek()]) {
                stack.Push(i);
            }
        }

        int res = 0;
        for (int j = nums.Length - 1; j >= 0; j--) {
            while (stack.Count > 0 && nums[stack.Peek()] <= nums[j]) {
                res = Math.Max(res, j - stack.Pop());
            }
        }

        return res;
    }
}
```

```go
func maxWidthRamp(nums []int) int {
    stack := []int{}
    for i, num := range nums {
        if len(stack) == 0 || num < nums[stack[len(stack)-1]] {
            stack = append(stack, i)
        }
    }

    res := 0
    for j := len(nums) - 1; j >= 0; j-- {
        for len(stack) > 0 && nums[stack[len(stack)-1]] <= nums[j] {
            width := j - stack[len(stack)-1]
            if width > res {
                res = width
            }
            stack = stack[:len(stack)-1]
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxWidthRamp(nums: IntArray): Int {
        val stack = mutableListOf<Int>()
        for (i in nums.indices) {
            if (stack.isEmpty() || nums[i] < nums[stack.last()]) {
                stack.add(i)
            }
        }

        var res = 0
        for (j in nums.indices.reversed()) {
            while (stack.isNotEmpty() && nums[stack.last()] <= nums[j]) {
                val i = stack.removeAt(stack.lastIndex)
                res = maxOf(res, j - i)
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func maxWidthRamp(_ nums: [Int]) -> Int {
        var stack = [Int]()
        for i in nums.indices {
            if stack.isEmpty || nums[i] < nums[stack.last!] {
                stack.append(i)
            }
        }

        var res = 0
        for j in nums.indices.reversed() {
            while let i = stack.last, nums[i] <= nums[j] {
                res = max(res, j - i)
                stack.removeLast()
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_width_ramp(nums: Vec<i32>) -> i32 {
        let mut stack: Vec<usize> = Vec::new();
        for i in 0..nums.len() {
            if stack.last().map_or(true, |&top| nums[i] < nums[top]) {
                stack.push(i);
            }
        }

        let mut res = 0;
        for j in (0..nums.len()).rev() {
            while let Some(&i) = stack.last() {
                if nums[i] > nums[j] {
                    break;
                }
                res = res.max((j - i) as i32);
                stack.pop();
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
     * @return {number}
     */
    maxWidthRamp(nums: number[]): number {
        const stack: number[] = [];
        for (let i = 0; i < nums.length; i++) {
            if (stack.length === 0 || nums[i] < nums[stack[stack.length - 1]]) {
                stack.push(i);
            }
        }

        let res = 0;
        for (let j = nums.length - 1; j >= 0; j--) {
            while (stack.length > 0 && nums[stack[stack.length - 1]] <= nums[j]) {
                res = Math.max(res, j - stack.pop()!);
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

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Omitting Tie-Breaking When Sorting Indices

In the sorting approach, if two indices `a < b` have equal values `nums[a] == nums[b]` and an unstable sort places `b` before `a`, then `minIndex` becomes `b` and the valid ramp `(a, b)` is missed. Always break value ties by smaller index first.

### Using Strict Inequality Instead of `<=`

The problem defines a ramp as `nums[i] <= nums[j]`. Using `<` instead of `<=` fails on duplicate values such as `[2, 2]`, where the expected answer is `1` rather than `0`.

### Popping From the Monotonic Stack During the First Pass

Unlike standard "next greater element" problems, you should never pop from the stack while building the decreasing candidates in the first pass. You simply skip any index whose value is greater than or equal to the stack top, keeping only strictly smaller candidates.
