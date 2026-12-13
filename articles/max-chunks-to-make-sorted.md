## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix and Suffix Arrays** - Precomputing running maximums from the left and running minimums from the right
- **Monotonic Stack** - Maintaining a stack of increasing values to merge overlapping intervals or chunks
- **Greedy Algorithms** - Recognizing local partition boundaries that produce a globally valid sort

---

## 1. Prefix Max and Suffix Min

### Intuition

We can place a chunk boundary between index `i` and index `i + 1` if and only if every element on the left (`arr[0..i]`) belongs before every element on the right (`arr[i+1..n-1]`). Equivalently, the largest element in the prefix `arr[0..i]` must be smaller than the smallest element in the suffix `arr[i+1..n-1]`.

If we precompute `prefixMax[i]` (the maximum value in `arr[0..i]`) and `suffixMin[i]` (the minimum value in `arr[i..n-1]`), we can test every possible split point in $O(1)$ time. Each valid split increases the total number of chunks by `1`, starting from `1` chunk for the whole array.

### Algorithm

1. Let `n = arr.length`. Build `prefixMax` from left to right where `prefixMax[i] = max(prefixMax[i - 1], arr[i])`.
2. Build `suffixMin` from right to left where `suffixMin[i] = min(suffixMin[i + 1], arr[i])`.
3. Initialize `chunks = 1`.
4. For each index `i` from `0` to `n - 2`:
    - If `prefixMax[i] < suffixMin[i + 1]`, increment `chunks`.
5. Return `chunks`.

::tabs-start

```python
class Solution:
    def maxChunksToSorted(self, arr: List[int]) -> int:
        n = len(arr)
        prefix_max = arr[:]
        suffix_min = arr[:]

        for i in range(1, n):
            prefix_max[i] = max(prefix_max[i - 1], prefix_max[i])
        for i in range(n - 2, -1, -1):
            suffix_min[i] = min(suffix_min[i + 1], suffix_min[i])

        chunks = 1
        for i in range(n - 1):
            if prefix_max[i] < suffix_min[i + 1]:
                chunks += 1
        return chunks
```

```java
class Solution {
    public int maxChunksToSorted(int[] arr) {
        int n = arr.length;
        int[] prefixMax = new int[n];
        int[] suffixMin = new int[n];

        prefixMax[0] = arr[0];
        for (int i = 1; i < n; i++) {
            prefixMax[i] = Math.max(prefixMax[i - 1], arr[i]);
        }

        suffixMin[n - 1] = arr[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], arr[i]);
        }

        int chunks = 1;
        for (int i = 0; i < n - 1; i++) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```cpp
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        int n = arr.size();
        vector<int> prefixMax(arr.begin(), arr.end());
        vector<int> suffixMin(arr.begin(), arr.end());

        for (int i = 1; i < n; i++) {
            prefixMax[i] = max(prefixMax[i - 1], prefixMax[i]);
        }
        for (int i = n - 2; i >= 0; i--) {
            suffixMin[i] = min(suffixMin[i + 1], suffixMin[i]);
        }

        int chunks = 1;
        for (int i = 0; i < n - 1; i++) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++;
            }
        }
        return chunks;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr) {
        const n = arr.length;
        const prefixMax = [...arr];
        const suffixMin = [...arr];

        for (let i = 1; i < n; i++) {
            prefixMax[i] = Math.max(prefixMax[i - 1], prefixMax[i]);
        }
        for (let i = n - 2; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], suffixMin[i]);
        }

        let chunks = 1;
        for (let i = 0; i < n - 1; i++) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```csharp
public class Solution {
    public int MaxChunksToSorted(int[] arr) {
        int n = arr.Length;
        int[] prefixMax = new int[n];
        int[] suffixMin = new int[n];

        prefixMax[0] = arr[0];
        for (int i = 1; i < n; i++) {
            prefixMax[i] = Math.Max(prefixMax[i - 1], arr[i]);
        }

        suffixMin[n - 1] = arr[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            suffixMin[i] = Math.Min(suffixMin[i + 1], arr[i]);
        }

        int chunks = 1;
        for (int i = 0; i < n - 1; i++) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```go
func maxChunksToSorted(arr []int) int {
    n := len(arr)
    prefixMax := make([]int, n)
    suffixMin := make([]int, n)

    prefixMax[0] = arr[0]
    for i := 1; i < n; i++ {
        if prefixMax[i-1] > arr[i] {
            prefixMax[i] = prefixMax[i-1]
        } else {
            prefixMax[i] = arr[i]
        }
    }

    suffixMin[n-1] = arr[n-1]
    for i := n - 2; i >= 0; i-- {
        if suffixMin[i+1] < arr[i] {
            suffixMin[i] = suffixMin[i+1]
        } else {
            suffixMin[i] = arr[i]
        }
    }

    chunks := 1
    for i := 0; i < n-1; i++ {
        if prefixMax[i] < suffixMin[i+1] {
            chunks++
        }
    }
    return chunks
}
```

```kotlin
class Solution {
    fun maxChunksToSorted(arr: IntArray): Int {
        val n = arr.size
        val prefixMax = arr.copyOf()
        val suffixMin = arr.copyOf()

        for (i in 1 until n) {
            prefixMax[i] = maxOf(prefixMax[i - 1], prefixMax[i])
        }
        for (i in n - 2 downTo 0) {
            suffixMin[i] = minOf(suffixMin[i + 1], suffixMin[i])
        }

        var chunks = 1
        for (i in 0 until n - 1) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++
            }
        }
        return chunks
    }
}
```

```swift
class Solution {
    func maxChunksToSorted(_ arr: [Int]) -> Int {
        let n = arr.count
        var prefixMax = arr
        var suffixMin = arr

        for i in 1..<n {
            prefixMax[i] = max(prefixMax[i - 1], prefixMax[i])
        }
        for i in stride(from: n - 2, through: 0, by: -1) {
            suffixMin[i] = min(suffixMin[i + 1], suffixMin[i])
        }

        var chunks = 1
        for i in 0..<(n - 1) {
            if prefixMax[i] < suffixMin[i + 1] {
                chunks += 1
            }
        }
        return chunks
    }
}
```

```rust
impl Solution {
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut prefix_max = arr.clone();
        let mut suffix_min = arr;

        for i in 1..n {
            prefix_max[i] = prefix_max[i - 1].max(prefix_max[i]);
        }
        for i in (0..n - 1).rev() {
            suffix_min[i] = suffix_min[i + 1].min(suffix_min[i]);
        }

        let mut chunks = 1;
        for i in 0..n - 1 {
            if prefix_max[i] < suffix_min[i + 1] {
                chunks += 1;
            }
        }
        chunks
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr: number[]): number {
        const n = arr.length;
        const prefixMax = [...arr];
        const suffixMin = [...arr];

        for (let i = 1; i < n; i++) {
            prefixMax[i] = Math.max(prefixMax[i - 1], prefixMax[i]);
        }
        for (let i = n - 2; i >= 0; i--) {
            suffixMin[i] = Math.min(suffixMin[i + 1], suffixMin[i]);
        }

        let chunks = 1;
        for (let i = 0; i < n - 1; i++) {
            if (prefixMax[i] < suffixMin[i + 1]) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr`.

---

## 2. Monotonic Stack

### Intuition

Each chunk can be summarized by a single number: its maximum value. As we scan `arr` from left to right, we maintain a monotonically increasing stack of chunk maximums.

When a new element `x` is greater than the top of the stack, it can start its own new chunk, so we push `x`. When `x` is smaller than the top of the stack, `x` must move left past every preceding chunk whose maximum exceeds `x`. Those chunks must all merge into one chunk whose maximum is the current stack top, so we pop all chunk maximums greater than `x` and push the saved maximum back.

### Algorithm

1. Initialize an empty `stack` to store the maximum value of each chunk.
2. For each `x` in `arr`:
    - If `stack` is empty or `x > stack.top()`, push `x` onto `stack`.
    - Otherwise, record `curMax = stack.top()`, pop elements from `stack` while `stack` is not empty and `stack.top() > x`, and push `curMax` back onto `stack`.
3. Return the size of `stack`.

::tabs-start

```python
class Solution:
    def maxChunksToSorted(self, arr: List[int]) -> int:
        stack = []
        for x in arr:
            if not stack or x > stack[-1]:
                stack.append(x)
            else:
                cur_max = stack[-1]
                while stack and stack[-1] > x:
                    stack.pop()
                stack.append(cur_max)
        return len(stack)
```

```java
class Solution {
    public int maxChunksToSorted(int[] arr) {
        Deque<Integer> stack = new ArrayDeque<>();
        for (int x : arr) {
            if (stack.isEmpty() || x > stack.peek()) {
                stack.push(x);
            } else {
                int curMax = stack.peek();
                while (!stack.isEmpty() && stack.peek() > x) {
                    stack.pop();
                }
                stack.push(curMax);
            }
        }
        return stack.size();
    }
}
```

```cpp
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        vector<int> st;
        for (int x : arr) {
            if (st.empty() || x > st.back()) {
                st.push_back(x);
            } else {
                int curMax = st.back();
                while (!st.empty() && st.back() > x) {
                    st.pop_back();
                }
                st.push_back(curMax);
            }
        }
        return st.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr) {
        const stack = [];
        for (const x of arr) {
            if (stack.length === 0 || x > stack[stack.length - 1]) {
                stack.push(x);
            } else {
                const curMax = stack[stack.length - 1];
                while (stack.length > 0 && stack[stack.length - 1] > x) {
                    stack.pop();
                }
                stack.push(curMax);
            }
        }
        return stack.length;
    }
}
```

```csharp
public class Solution {
    public int MaxChunksToSorted(int[] arr) {
        Stack<int> stack = new Stack<int>();
        foreach (int x in arr) {
            if (stack.Count == 0 || x > stack.Peek()) {
                stack.Push(x);
            } else {
                int curMax = stack.Peek();
                while (stack.Count > 0 && stack.Peek() > x) {
                    stack.Pop();
                }
                stack.Push(curMax);
            }
        }
        return stack.Count;
    }
}
```

```go
func maxChunksToSorted(arr []int) int {
    stack := []int{}
    for _, x := range arr {
        if len(stack) == 0 || x > stack[len(stack)-1] {
            stack = append(stack, x)
        } else {
            curMax := stack[len(stack)-1]
            for len(stack) > 0 && stack[len(stack)-1] > x {
                stack = stack[:len(stack)-1]
            }
            stack = append(stack, curMax)
        }
    }
    return len(stack)
}
```

```kotlin
class Solution {
    fun maxChunksToSorted(arr: IntArray): Int {
        val stack = mutableListOf<Int>()
        for (x in arr) {
            if (stack.isEmpty() || x > stack.last()) {
                stack.add(x)
            } else {
                val curMax = stack.last()
                while (stack.isNotEmpty() && stack.last() > x) {
                    stack.removeAt(stack.lastIndex)
                }
                stack.add(curMax)
            }
        }
        return stack.size
    }
}
```

```swift
class Solution {
    func maxChunksToSorted(_ arr: [Int]) -> Int {
        var stack = [Int]()
        for x in arr {
            if let top = stack.last, x <= top {
                let curMax = top
                while let last = stack.last, last > x {
                    stack.removeLast()
                }
                stack.append(curMax)
            } else {
                stack.append(x)
            }
        }
        return stack.count
    }
}
```

```rust
impl Solution {
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let mut stack: Vec<i32> = Vec::new();
        for x in arr {
            if stack.last().map_or(true, |&top| x > top) {
                stack.push(x);
            } else {
                let cur_max = *stack.last().unwrap();
                while stack.last().map_or(false, |&top| top > x) {
                    stack.pop();
                }
                stack.push(cur_max);
            }
        }
        stack.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr: number[]): number {
        const stack: number[] = [];
        for (const x of arr) {
            if (stack.length === 0 || x > stack[stack.length - 1]) {
                stack.push(x);
            } else {
                const curMax = stack[stack.length - 1];
                while (stack.length > 0 && stack[stack.length - 1] > x) {
                    stack.pop();
                }
                stack.push(curMax);
            }
        }
        return stack.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr`. Each element is pushed onto and popped from the stack at most once.

---

## 3. Greedy (Running Maximum)

### Intuition

Because `arr` is guaranteed to be a permutation of `0, 1, ..., n - 1`, its sorted version has `arr[i] == i` at every index `i`. A prefix `arr[0..i]` can be sorted independently from the rest of the array if and only if it contains the exact set of values `{0, 1, ..., i}`.

Since all `i + 1` elements in `arr[0..i]` are distinct non-negative integers, they equal `{0, 1, ..., i}` if and only if their maximum value is `i`. Therefore, we only need to track the running maximum as we scan left to right and increment our chunk count every time `curMax == i`.

### Algorithm

1. Initialize `curMax = -1` and `chunks = 0`.
2. Iterate over each index `i` from `0` to `n - 1`:
    - Update `curMax = max(curMax, arr[i])`.
    - If `curMax == i`, increment `chunks`.
3. Return `chunks`.

::tabs-start

```python
class Solution:
    def maxChunksToSorted(self, arr: List[int]) -> int:
        cur_max = -1
        chunks = 0
        for i, x in enumerate(arr):
            cur_max = max(cur_max, x)
            if cur_max == i:
                chunks += 1
        return chunks
```

```java
class Solution {
    public int maxChunksToSorted(int[] arr) {
        int curMax = -1;
        int chunks = 0;
        for (int i = 0; i < arr.length; i++) {
            curMax = Math.max(curMax, arr[i]);
            if (curMax == i) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```cpp
class Solution {
public:
    int maxChunksToSorted(vector<int>& arr) {
        int curMax = -1;
        int chunks = 0;
        for (int i = 0; i < arr.size(); i++) {
            curMax = max(curMax, arr[i]);
            if (curMax == i) {
                chunks++;
            }
        }
        return chunks;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr) {
        let curMax = -1;
        let chunks = 0;
        for (let i = 0; i < arr.length; i++) {
            curMax = Math.max(curMax, arr[i]);
            if (curMax === i) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```csharp
public class Solution {
    public int MaxChunksToSorted(int[] arr) {
        int curMax = -1;
        int chunks = 0;
        for (int i = 0; i < arr.Length; i++) {
            curMax = Math.Max(curMax, arr[i]);
            if (curMax == i) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

```go
func maxChunksToSorted(arr []int) int {
    curMax, chunks := -1, 0
    for i, x := range arr {
        if x > curMax {
            curMax = x
        }
        if curMax == i {
            chunks++
        }
    }
    return chunks
}
```

```kotlin
class Solution {
    fun maxChunksToSorted(arr: IntArray): Int {
        var curMax = -1
        var chunks = 0
        for (i in arr.indices) {
            curMax = maxOf(curMax, arr[i])
            if (curMax == i) {
                chunks++
            }
        }
        return chunks
    }
}
```

```swift
class Solution {
    func maxChunksToSorted(_ arr: [Int]) -> Int {
        var curMax = -1
        var chunks = 0
        for (i, x) in arr.enumerated() {
            curMax = max(curMax, x)
            if curMax == i {
                chunks += 1
            }
        }
        return chunks
    }
}
```

```rust
impl Solution {
    pub fn max_chunks_to_sorted(arr: Vec<i32>) -> i32 {
        let mut cur_max = -1;
        let mut chunks = 0;
        for (i, &x) in arr.iter().enumerate() {
            cur_max = cur_max.max(x);
            if cur_max == i as i32 {
                chunks += 1;
            }
        }
        chunks
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} arr
     * @return {number}
     */
    maxChunksToSorted(arr: number[]): number {
        let curMax = -1;
        let chunks = 0;
        for (let i = 0; i < arr.length; i++) {
            curMax = Math.max(curMax, arr[i]);
            if (curMax === i) {
                chunks++;
            }
        }
        return chunks;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `arr`.

---

## Common Pitfalls

### Splitting Whenever `arr[i] == i`

Checking `arr[i] == i` instead of `curMax == i` breaks when a larger value appeared earlier and still needs to move past index `i`. For example, in `[2, 1, 0]`, `arr[1] == 1`, yet `2` at index `0` must cross index `1` to reach index `2`, so no chunk can end at index `1`.

### Forgetting to Re-Push the Chunk Maximum in the Monotonic Stack

When merging chunks because a smaller value `x` arrives, popping all stack elements greater than `x` and pushing `x` instead of the previous stack top loses track of the merged chunk's true maximum. Always save `curMax = stack.top()` before popping and push `curMax` back afterward.
