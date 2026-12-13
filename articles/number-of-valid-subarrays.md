## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Monotonic Stack** - Maintaining elements in sorted order to find the next smaller element in $O(n)$ time
- **Contiguous Subarrays** - Counting subarrays by fixing either their starting index or their ending index
- **Amortized Analysis** - Understanding why nested `while` loops that skip or pop each element at most once run in linear time

---

## 1. Dynamic Programming (Jump Pointers)

### Intuition

A subarray starting at index `i` remains valid as long as we do not include any element strictly smaller than `nums[i]`. Let `nextSmaller[i]` be the first index `j > i` such that `nums[j] < nums[i]` (or `n` if no such element exists). Then the valid subarrays starting at `i` end at `i, i + 1, ..., nextSmaller[i] - 1`, giving exactly `nextSmaller[i] - i` valid subarrays.

We can compute `nextSmaller` from right to left without an explicit stack. Starting at `j = i + 1`, whenever `nums[j] >= nums[i]`, every element between `j` and `nextSmaller[j] - 1` is at least `nums[j] >= nums[i]`, so we can jump straight to `j = nextSmaller[j]`. Because each index is skipped over at most once across the entire scan, the total work is linear.

### Algorithm

1. Allocate an array `nextSmaller` of length `n` and initialize `res = 0`.
2. Iterate `i` from `n - 1` down to `0`:
   - Set `j = i + 1`.
   - While `j < n` and `nums[j] >= nums[i]`, jump to `j = nextSmaller[j]`.
   - Record `nextSmaller[i] = j` and add `j - i` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def validSubarrays(self, nums: List[int]) -> int:
        n = len(nums)
        next_smaller = [n] * n
        res = 0

        for i in range(n - 1, -1, -1):
            j = i + 1
            while j < n and nums[j] >= nums[i]:
                j = next_smaller[j]
            next_smaller[i] = j
            res += j - i

        return res
```

```java
public class Solution {
    public int validSubarrays(int[] nums) {
        int n = nums.length;
        int[] nextSmaller = new int[n];
        int res = 0;

        for (int i = n - 1; i >= 0; i--) {
            int j = i + 1;
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j];
            }
            nextSmaller[i] = j;
            res += j - i;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int validSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> nextSmaller(n, n);
        int res = 0;

        for (int i = n - 1; i >= 0; i--) {
            int j = i + 1;
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j];
            }
            nextSmaller[i] = j;
            res += j - i;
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
    validSubarrays(nums) {
        const n = nums.length;
        const nextSmaller = new Array(n).fill(n);
        let res = 0;

        for (let i = n - 1; i >= 0; i--) {
            let j = i + 1;
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j];
            }
            nextSmaller[i] = j;
            res += j - i;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ValidSubarrays(int[] nums) {
        int n = nums.Length;
        int[] nextSmaller = new int[n];
        int res = 0;

        for (int i = n - 1; i >= 0; i--) {
            int j = i + 1;
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j];
            }
            nextSmaller[i] = j;
            res += j - i;
        }

        return res;
    }
}
```

```go
func validSubarrays(nums []int) int {
    n := len(nums)
    nextSmaller := make([]int, n)
    res := 0

    for i := n - 1; i >= 0; i-- {
        j := i + 1
        for j < n && nums[j] >= nums[i] {
            j = nextSmaller[j]
        }
        nextSmaller[i] = j
        res += j - i
    }

    return res
}
```

```kotlin
class Solution {
    fun validSubarrays(nums: IntArray): Int {
        val n = nums.size
        val nextSmaller = IntArray(n)
        var res = 0

        for (i in n - 1 downTo 0) {
            var j = i + 1
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j]
            }
            nextSmaller[i] = j
            res += j - i
        }

        return res
    }
}
```

```swift
class Solution {
    func validSubarrays(_ nums: [Int]) -> Int {
        let n = nums.count
        var nextSmaller = Array(repeating: n, count: n)
        var res = 0

        for i in stride(from: n - 1, through: 0, by: -1) {
            var j = i + 1
            while j < n && nums[j] >= nums[i] {
                j = nextSmaller[j]
            }
            nextSmaller[i] = j
            res += j - i
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn valid_subarrays(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut next_smaller = vec![n; n];
        let mut res = 0i32;

        for i in (0..n).rev() {
            let mut j = i + 1;
            while j < n && nums[j] >= nums[i] {
                j = next_smaller[j];
            }
            next_smaller[i] = j;
            res += (j - i) as i32;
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
    validSubarrays(nums: number[]): number {
        const n = nums.length;
        const nextSmaller: number[] = new Array(n).fill(n);
        let res = 0;

        for (let i = n - 1; i >= 0; i--) {
            let j = i + 1;
            while (j < n && nums[j] >= nums[i]) {
                j = nextSmaller[j];
            }
            nextSmaller[i] = j;
            res += j - i;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each index is jumped past at most once during the right-to-left traversal.

---

## 2. Monotonic Stack (Indices)

### Intuition

We can find each element's next strictly smaller element in a single left-to-right pass using a monotonic non-decreasing stack of indices. Whenever `nums[i]` is strictly smaller than `nums[stack.top()]`, index `i` is the exact right boundary where all subarrays starting at `idx = stack.pop()` become invalid, so `idx` contributes `i - idx` valid subarrays.

After finishing the array, any indices still sitting in the stack never encountered a smaller element to their right, so each remaining `idx` extends all the way to `n` and contributes `n - idx` valid subarrays.

### Algorithm

1. Initialize an empty stack of indices and `res = 0`.
2. For each index `i` from `0` to `n - 1`:
   - While the stack is not empty and `nums[stack.top()] > nums[i]`:
     - Pop `idx` from the stack and add `i - idx` to `res`.
   - Push `i` onto the stack.
3. For each remaining index `idx` in the stack, add `n - idx` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def validSubarrays(self, nums: List[int]) -> int:
        n = len(nums)
        stack = []
        res = 0

        for i, num in enumerate(nums):
            while stack and nums[stack[-1]] > num:
                res += i - stack.pop()
            stack.append(i)

        while stack:
            res += n - stack.pop()

        return res
```

```java
public class Solution {
    public int validSubarrays(int[] nums) {
        int n = nums.length;
        Deque<Integer> stack = new ArrayDeque<>();
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (!stack.isEmpty() && nums[stack.peek()] > nums[i]) {
                res += i - stack.pop();
            }
            stack.push(i);
        }

        while (!stack.isEmpty()) {
            res += n - stack.pop();
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int validSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> stack;
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (!stack.empty() && nums[stack.back()] > nums[i]) {
                res += i - stack.back();
                stack.pop_back();
            }
            stack.push_back(i);
        }

        while (!stack.empty()) {
            res += n - stack.back();
            stack.pop_back();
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
    validSubarrays(nums) {
        const n = nums.length;
        const stack = [];
        let res = 0;

        for (let i = 0; i < n; i++) {
            while (stack.length > 0 && nums[stack[stack.length - 1]] > nums[i]) {
                res += i - stack.pop();
            }
            stack.push(i);
        }

        while (stack.length > 0) {
            res += n - stack.pop();
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ValidSubarrays(int[] nums) {
        int n = nums.Length;
        var stack = new Stack<int>();
        int res = 0;

        for (int i = 0; i < n; i++) {
            while (stack.Count > 0 && nums[stack.Peek()] > nums[i]) {
                res += i - stack.Pop();
            }
            stack.Push(i);
        }

        while (stack.Count > 0) {
            res += n - stack.Pop();
        }

        return res;
    }
}
```

```go
func validSubarrays(nums []int) int {
    n := len(nums)
    stack := make([]int, 0, n)
    res := 0

    for i, num := range nums {
        for len(stack) > 0 && nums[stack[len(stack)-1]] > num {
            idx := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            res += i - idx
        }
        stack = append(stack, i)
    }

    for _, idx := range stack {
        res += n - idx
    }

    return res
}
```

```kotlin
class Solution {
    fun validSubarrays(nums: IntArray): Int {
        val n = nums.size
        val stack = IntArray(n)
        var top = 0
        var res = 0

        for (i in 0 until n) {
            while (top > 0 && nums[stack[top - 1]] > nums[i]) {
                res += i - stack[--top]
            }
            stack[top++] = i
        }

        while (top > 0) {
            res += n - stack[--top]
        }

        return res
    }
}
```

```swift
class Solution {
    func validSubarrays(_ nums: [Int]) -> Int {
        let n = nums.count
        var stack = [Int]()
        var res = 0

        for i in 0..<n {
            while let top = stack.last, nums[top] > nums[i] {
                res += i - stack.removeLast()
            }
            stack.append(i)
        }

        for idx in stack {
            res += n - idx
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn valid_subarrays(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut stack: Vec<usize> = Vec::new();
        let mut res = 0i32;

        for (i, &num) in nums.iter().enumerate() {
            while let Some(&top) = stack.last() {
                if nums[top] > num {
                    stack.pop();
                    res += (i - top) as i32;
                } else {
                    break;
                }
            }
            stack.push(i);
        }

        for idx in stack {
            res += (n - idx) as i32;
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
    validSubarrays(nums: number[]): number {
        const n = nums.length;
        const stack: number[] = [];
        let res = 0;

        for (let i = 0; i < n; i++) {
            while (stack.length > 0 && nums[stack[stack.length - 1]] > nums[i]) {
                res += i - stack.pop()!;
            }
            stack.push(i);
        }

        while (stack.length > 0) {
            res += n - stack.pop()!;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each index is pushed onto and popped from the stack at most once.

---

## 3. Monotonic Stack (Values — Counting by End)

### Intuition

Instead of counting valid subarrays by their starting index (which requires storing indices and draining the stack at the end), we can count valid subarrays **ending** at the current position `i`.

Maintain a monotonic non-decreasing stack of active starting values. When we process `num = nums[i]`, any earlier starting value strictly greater than `num` can no longer form a valid subarray reaching index `i` or beyond, so we pop it. After pushing `num`, every single value currently in the stack is less than or equal to every element between its position and `i`, so the number of valid subarrays ending at `i` is simply the current size of the stack!

### Algorithm

1. Initialize an empty stack of values and `res = 0`.
2. For each `num` in `nums`:
   - Pop from the stack while it is not empty and `stack.top() > num`.
   - Push `num` onto the stack.
   - Add `stack.size()` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def validSubarrays(self, nums: List[int]) -> int:
        stack = []
        res = 0

        for num in nums:
            while stack and stack[-1] > num:
                stack.pop()
            stack.append(num)
            res += len(stack)

        return res
```

```java
public class Solution {
    public int validSubarrays(int[] nums) {
        int[] stack = new int[nums.length];
        int size = 0;
        int res = 0;

        for (int num : nums) {
            while (size > 0 && stack[size - 1] > num) {
                size--;
            }
            stack[size++] = num;
            res += size;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int validSubarrays(vector<int>& nums) {
        vector<int> stack;
        int res = 0;

        for (int num : nums) {
            while (!stack.empty() && stack.back() > num) {
                stack.pop_back();
            }
            stack.push_back(num);
            res += stack.size();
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
    validSubarrays(nums) {
        const stack = [];
        let res = 0;

        for (const num of nums) {
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                stack.pop();
            }
            stack.push(num);
            res += stack.length;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int ValidSubarrays(int[] nums) {
        int[] stack = new int[nums.Length];
        int size = 0;
        int res = 0;

        foreach (int num in nums) {
            while (size > 0 && stack[size - 1] > num) {
                size--;
            }
            stack[size++] = num;
            res += size;
        }

        return res;
    }
}
```

```go
func validSubarrays(nums []int) int {
    stack := make([]int, 0, len(nums))
    res := 0

    for _, num := range nums {
        for len(stack) > 0 && stack[len(stack)-1] > num {
            stack = stack[:len(stack)-1]
        }
        stack = append(stack, num)
        res += len(stack)
    }

    return res
}
```

```kotlin
class Solution {
    fun validSubarrays(nums: IntArray): Int {
        val stack = IntArray(nums.size)
        var size = 0
        var res = 0

        for (num in nums) {
            while (size > 0 && stack[size - 1] > num) {
                size--
            }
            stack[size++] = num
            res += size
        }

        return res
    }
}
```

```swift
class Solution {
    func validSubarrays(_ nums: [Int]) -> Int {
        var stack = [Int]()
        var res = 0

        for num in nums {
            while let top = stack.last, top > num {
                stack.removeLast()
            }
            stack.append(num)
            res += stack.count
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn valid_subarrays(nums: Vec<i32>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        let mut res = 0i32;

        for num in nums {
            while let Some(&top) = stack.last() {
                if top > num {
                    stack.pop();
                } else {
                    break;
                }
            }
            stack.push(num);
            res += stack.len() as i32;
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
    validSubarrays(nums: number[]): number {
        const stack: number[] = [];
        let res = 0;

        for (const num of nums) {
            while (stack.length > 0 && stack[stack.length - 1] > num) {
                stack.pop();
            }
            stack.push(num);
            res += stack.length;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`. Each element is pushed onto and popped from the stack at most once.

---

## Common Pitfalls

### Using `>=` Instead of `>` When Popping the Monotonic Stack

A valid subarray only requires its first element to be **less than or equal to** all other elements in the subarray, so equal values are allowed (e.g., `[2, 2, 2]` has `6` valid subarrays). Popping when `stack.top() >= num` instead of `stack.top() > num` prematurely discards equal starting elements and undercounts the result.

### Forgetting Remaining Elements on the Index Stack

When counting valid subarrays by start index (Approach 2), elements that have no strictly smaller element to their right stay on the stack after the main loop finishes. Forgetting to drain the stack and add `n - idx` for each remaining index drops every subarray that extends to the end of `nums`.

### Using $O(n^2)$ Nested Loops

Scanning forward from every starting index until finding a smaller element takes $O(n^2)$ time on non-decreasing inputs such as an array of `50,000` identical values, which exceeds the time limit. Always use a monotonic stack or jump-pointer DP to achieve $O(n)$ worst-case time.
