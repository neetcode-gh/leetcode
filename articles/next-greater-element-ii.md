## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Monotonic Stack** - Keeping a stack ordered so each element is resolved the moment a greater one appears
- **Circular Arrays** - Using the modulo operator to wrap an index back to the start
- **Array Traversal** - Scanning an array forward or backward

---

## 1. Brute Force

### Intuition

For each element, walk forward through the array and stop at the first value that is strictly greater. Because the array is circular, the walk continues past the last element and wraps to index `0`. We never need more than `n - 1` steps, since after that we are back at the element we started from, and a value equal to it is not greater.

If the walk finishes without finding a greater value, the answer is `-1`.

### Algorithm

1. Create `res` of length `n`, filled with `-1`.
2. For each index `i`:
    - For `j` from `1` to `n - 1`, look at `nums[(i + j) % n]`.
    - If it is greater than `nums[i]`, store it in `res[i]` and stop.
3. Return `res`.

::tabs-start

```python
class Solution:
    def nextGreaterElements(self, nums: List[int]) -> List[int]:
        n = len(nums)
        res = [-1] * n

        for i in range(n):
            for j in range(1, n):
                nxt = nums[(i + j) % n]
                if nxt > nums[i]:
                    res[i] = nxt
                    break

        return res
```

```java
public class Solution {
    public int[] nextGreaterElements(int[] nums) {
        int n = nums.length;
        int[] res = new int[n];
        Arrays.fill(res, -1);

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < n; j++) {
                int nxt = nums[(i + j) % n];
                if (nxt > nums[i]) {
                    res[i] = nxt;
                    break;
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
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1);

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < n; j++) {
                int nxt = nums[(i + j) % n];
                if (nxt > nums[i]) {
                    res[i] = nxt;
                    break;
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
     * @param {number[]} nums
     * @return {number[]}
     */
    nextGreaterElements(nums) {
        const n = nums.length;
        const res = new Array(n).fill(-1);

        for (let i = 0; i < n; i++) {
            for (let j = 1; j < n; j++) {
                const nxt = nums[(i + j) % n];
                if (nxt > nums[i]) {
                    res[i] = nxt;
                    break;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] NextGreaterElements(int[] nums) {
        int n = nums.Length;
        int[] res = new int[n];
        Array.Fill(res, -1);

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < n; j++) {
                int nxt = nums[(i + j) % n];
                if (nxt > nums[i]) {
                    res[i] = nxt;
                    break;
                }
            }
        }

        return res;
    }
}
```

```go
func nextGreaterElements(nums []int) []int {
    n := len(nums)
    res := make([]int, n)
    for i := range res {
        res[i] = -1
    }

    for i := 0; i < n; i++ {
        for j := 1; j < n; j++ {
            nxt := nums[(i+j)%n]
            if nxt > nums[i] {
                res[i] = nxt
                break
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun nextGreaterElements(nums: IntArray): IntArray {
        val n = nums.size
        val res = IntArray(n) { -1 }

        for (i in 0 until n) {
            for (j in 1 until n) {
                val nxt = nums[(i + j) % n]
                if (nxt > nums[i]) {
                    res[i] = nxt
                    break
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func nextGreaterElements(_ nums: [Int]) -> [Int] {
        let n = nums.count
        var res = Array(repeating: -1, count: n)

        for i in 0..<n {
            var j = 1
            while j < n {
                let nxt = nums[(i + j) % n]
                if nxt > nums[i] {
                    res[i] = nxt
                    break
                }
                j += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn next_greater_elements(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut res = vec![-1; n];

        for i in 0..n {
            for j in 1..n {
                let nxt = nums[(i + j) % n];
                if nxt > nums[i] {
                    res[i] = nxt;
                    break;
                }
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
     * @return {number[]}
     */
    nextGreaterElements(nums: number[]): number[] {
        const n = nums.length;
        const res: number[] = new Array(n).fill(-1);

        for (let i = 0; i < n; i++) {
            for (let j = 1; j < n; j++) {
                const nxt = nums[(i + j) % n];
                if (nxt > nums[i]) {
                    res[i] = nxt;
                    break;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$ extra space, excluding the output array.

> Where $n$ is the length of the array `nums`.

---

## 2. Monotonic Stack (Two Passes Forward)

### Intuition

Instead of searching for the answer of each element, let each new value settle the elements that are still waiting. We keep a stack of indices whose values are in non-increasing order from bottom to top. When a new value is larger than the value at the top index, that value is the next greater number for the top, so we pop and record it. We repeat until the top is no smaller than the new value.

To handle the circular wrap, we walk through indices `0` to `2n - 1` and read `nums[i % n]`. Only indices from the first lap are pushed. The second lap just lets the values at the front of the array resolve elements that had no greater value to their right. Anything still on the stack after both laps is a maximum, so its answer stays `-1`.

### Algorithm

1. Create `res` of length `n`, filled with `-1`, and an empty stack of indices.
2. For `i` from `0` to `2n - 1`, let `x = nums[i % n]`.
    - While the stack is not empty and `nums[stack.top] < x`, pop the top index and set `res[top] = x`.
    - If `i < n`, push `i`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def nextGreaterElements(self, nums: List[int]) -> List[int]:
        n = len(nums)
        res = [-1] * n
        stack = []

        for i in range(2 * n):
            x = nums[i % n]
            while stack and nums[stack[-1]] < x:
                res[stack.pop()] = x
            if i < n:
                stack.append(i)

        return res
```

```java
public class Solution {
    public int[] nextGreaterElements(int[] nums) {
        int n = nums.length;
        int[] res = new int[n];
        Arrays.fill(res, -1);
        Stack<Integer> stack = new Stack<>();

        for (int i = 0; i < 2 * n; i++) {
            int x = nums[i % n];
            while (!stack.isEmpty() && nums[stack.peek()] < x) {
                res[stack.pop()] = x;
            }
            if (i < n) {
                stack.push(i);
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1);
        stack<int> stk;

        for (int i = 0; i < 2 * n; i++) {
            int x = nums[i % n];
            while (!stk.empty() && nums[stk.top()] < x) {
                res[stk.top()] = x;
                stk.pop();
            }
            if (i < n) {
                stk.push(i);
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
     * @return {number[]}
     */
    nextGreaterElements(nums) {
        const n = nums.length;
        const res = new Array(n).fill(-1);
        const stack = [];

        for (let i = 0; i < 2 * n; i++) {
            const x = nums[i % n];
            while (stack.length && nums[stack[stack.length - 1]] < x) {
                res[stack.pop()] = x;
            }
            if (i < n) {
                stack.push(i);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] NextGreaterElements(int[] nums) {
        int n = nums.Length;
        int[] res = new int[n];
        Array.Fill(res, -1);
        Stack<int> stack = new Stack<int>();

        for (int i = 0; i < 2 * n; i++) {
            int x = nums[i % n];
            while (stack.Count > 0 && nums[stack.Peek()] < x) {
                res[stack.Pop()] = x;
            }
            if (i < n) {
                stack.Push(i);
            }
        }

        return res;
    }
}
```

```go
func nextGreaterElements(nums []int) []int {
    n := len(nums)
    res := make([]int, n)
    for i := range res {
        res[i] = -1
    }
    stack := []int{}

    for i := 0; i < 2*n; i++ {
        x := nums[i%n]
        for len(stack) > 0 && nums[stack[len(stack)-1]] < x {
            res[stack[len(stack)-1]] = x
            stack = stack[:len(stack)-1]
        }
        if i < n {
            stack = append(stack, i)
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun nextGreaterElements(nums: IntArray): IntArray {
        val n = nums.size
        val res = IntArray(n) { -1 }
        val stack = IntArray(n)
        var top = 0

        for (i in 0 until 2 * n) {
            val x = nums[i % n]
            while (top > 0 && nums[stack[top - 1]] < x) {
                top--
                res[stack[top]] = x
            }
            if (i < n) {
                stack[top++] = i
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func nextGreaterElements(_ nums: [Int]) -> [Int] {
        let n = nums.count
        var res = Array(repeating: -1, count: n)
        var stack = [Int]()

        for i in 0..<(2 * n) {
            let x = nums[i % n]
            while let top = stack.last, nums[top] < x {
                res[top] = x
                stack.removeLast()
            }
            if i < n {
                stack.append(i)
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn next_greater_elements(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut res = vec![-1; n];
        let mut stack: Vec<usize> = Vec::new();

        for i in 0..2 * n {
            let x = nums[i % n];
            while let Some(&top) = stack.last() {
                if nums[top] >= x {
                    break;
                }
                res[top] = x;
                stack.pop();
            }
            if i < n {
                stack.push(i);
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
     * @return {number[]}
     */
    nextGreaterElements(nums: number[]): number[] {
        const n = nums.length;
        const res: number[] = new Array(n).fill(-1);
        const stack: number[] = [];

        for (let i = 0; i < 2 * n; i++) {
            const x = nums[i % n];
            while (stack.length && nums[stack[stack.length - 1]] < x) {
                res[stack.pop()!] = x;
            }
            if (i < n) {
                stack.push(i);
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

> Where $n$ is the length of the array `nums`.

---

## 3. Monotonic Stack (Backward Pass)

### Intuition

We can also answer each element directly by scanning from the end. Walk the indices from `2n - 1` down to `0`, always keeping a stack of values that lie ahead of the current position. Before looking at the current value, pop every stack value that is less than or equal to it, because those can never be the answer for it or for anything further left that is blocked by it. After popping, the top of the stack, if there is one, is the closest value ahead that is strictly greater.

The first lap (indices `n` to `2n - 1`) only builds the stack. We record answers during the second lap (indices `0` to `n - 1`), where the stack already represents the circular order after each position.

### Algorithm

1. Create `res` of length `n` and an empty stack of values.
2. For `i` from `2n - 1` down to `0`, let `x = nums[i % n]`.
    - Pop while the stack is not empty and its top is at most `x`.
    - If `i < n`, set `res[i]` to the top, or `-1` if the stack is empty.
    - Push `x`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def nextGreaterElements(self, nums: List[int]) -> List[int]:
        n = len(nums)
        res = [-1] * n
        stack = []

        for i in range(2 * n - 1, -1, -1):
            x = nums[i % n]
            while stack and stack[-1] <= x:
                stack.pop()
            if i < n and stack:
                res[i] = stack[-1]
            stack.append(x)

        return res
```

```java
public class Solution {
    public int[] nextGreaterElements(int[] nums) {
        int n = nums.length;
        int[] res = new int[n];
        Arrays.fill(res, -1);
        Stack<Integer> stack = new Stack<>();

        for (int i = 2 * n - 1; i >= 0; i--) {
            int x = nums[i % n];
            while (!stack.isEmpty() && stack.peek() <= x) {
                stack.pop();
            }
            if (i < n && !stack.isEmpty()) {
                res[i] = stack.peek();
            }
            stack.push(x);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> nextGreaterElements(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(n, -1);
        stack<int> stk;

        for (int i = 2 * n - 1; i >= 0; i--) {
            int x = nums[i % n];
            while (!stk.empty() && stk.top() <= x) {
                stk.pop();
            }
            if (i < n && !stk.empty()) {
                res[i] = stk.top();
            }
            stk.push(x);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    nextGreaterElements(nums) {
        const n = nums.length;
        const res = new Array(n).fill(-1);
        const stack = [];

        for (let i = 2 * n - 1; i >= 0; i--) {
            const x = nums[i % n];
            while (stack.length && stack[stack.length - 1] <= x) {
                stack.pop();
            }
            if (i < n && stack.length) {
                res[i] = stack[stack.length - 1];
            }
            stack.push(x);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] NextGreaterElements(int[] nums) {
        int n = nums.Length;
        int[] res = new int[n];
        Array.Fill(res, -1);
        Stack<int> stack = new Stack<int>();

        for (int i = 2 * n - 1; i >= 0; i--) {
            int x = nums[i % n];
            while (stack.Count > 0 && stack.Peek() <= x) {
                stack.Pop();
            }
            if (i < n && stack.Count > 0) {
                res[i] = stack.Peek();
            }
            stack.Push(x);
        }

        return res;
    }
}
```

```go
func nextGreaterElements(nums []int) []int {
    n := len(nums)
    res := make([]int, n)
    for i := range res {
        res[i] = -1
    }
    stack := []int{}

    for i := 2*n - 1; i >= 0; i-- {
        x := nums[i%n]
        for len(stack) > 0 && stack[len(stack)-1] <= x {
            stack = stack[:len(stack)-1]
        }
        if i < n && len(stack) > 0 {
            res[i] = stack[len(stack)-1]
        }
        stack = append(stack, x)
    }

    return res
}
```

```kotlin
class Solution {
    fun nextGreaterElements(nums: IntArray): IntArray {
        val n = nums.size
        val res = IntArray(n) { -1 }
        val stack = IntArray(2 * n)
        var top = 0

        for (i in 2 * n - 1 downTo 0) {
            val x = nums[i % n]
            while (top > 0 && stack[top - 1] <= x) {
                top--
            }
            if (i < n && top > 0) {
                res[i] = stack[top - 1]
            }
            stack[top++] = x
        }

        return res
    }
}
```

```swift
class Solution {
    func nextGreaterElements(_ nums: [Int]) -> [Int] {
        let n = nums.count
        var res = Array(repeating: -1, count: n)
        var stack = [Int]()

        for i in stride(from: 2 * n - 1, through: 0, by: -1) {
            let x = nums[i % n]
            while let top = stack.last, top <= x {
                stack.removeLast()
            }
            if i < n, let top = stack.last {
                res[i] = top
            }
            stack.append(x)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn next_greater_elements(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut res = vec![-1; n];
        let mut stack: Vec<i32> = Vec::new();

        for i in (0..2 * n).rev() {
            let x = nums[i % n];
            while let Some(&top) = stack.last() {
                if top > x {
                    break;
                }
                stack.pop();
            }
            if i < n {
                if let Some(&top) = stack.last() {
                    res[i] = top;
                }
            }
            stack.push(x);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number[]}
     */
    nextGreaterElements(nums: number[]): number[] {
        const n = nums.length;
        const res: number[] = new Array(n).fill(-1);
        const stack: number[] = [];

        for (let i = 2 * n - 1; i >= 0; i--) {
            const x = nums[i % n];
            while (stack.length && stack[stack.length - 1] <= x) {
                stack.pop();
            }
            if (i < n && stack.length) {
                res[i] = stack[stack.length - 1];
            }
            stack.push(x);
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

### Forgetting the Wrap-Around

A single left-to-right pass leaves every element that has no greater value to its right unresolved, even though a greater value may exist at the front of the array. In `[-4,7,-2,0]`, the `0` only finds its answer `7` after wrapping. Scan `2n` positions, or walk `n - 1` steps past each element.

### Treating Equal Values as Greater

The next greater number must be strictly greater. In `[3,3,1]`, neither `3` has an answer. Using `<=` when popping in the forward pass, or `<` in the backward pass, lets equal values resolve each other and produces wrong results.

### Pushing Indices During the Second Lap

If you push indices on both laps, the same element can sit on the stack twice and be resolved by a different value later, overwriting a correct answer. Push only during the first `n` positions, and let the second lap only resolve what is already waiting.
