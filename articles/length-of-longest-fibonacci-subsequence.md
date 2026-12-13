## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Sets and Hash Maps** - Performing $O(1)$ average-time lookups for values and their indices
- **2D Dynamic Programming** - Tracking states defined by pairs of indices `(i, j)`
- **Two Pointers** - Finding pairs with a target sum in a sorted array in linear time

---

## 1. Hash Set (Brute Force)

### Intuition

Any Fibonacci-like subsequence is uniquely determined by its first two elements. Once we pick two starting values `arr[i]` and `arr[j]`, the next required value must be `arr[i] + arr[j]`, followed by `arr[j] + (arr[i] + arr[j])`, and so on.

Because `arr` is strictly increasing and positive, values grow exponentially like the Fibonacci sequence, so any valid chain has at most $O(\log M)$ elements where $M = \max(\text{arr})$. Storing all elements in a hash set lets us simulate each chain in $O(1)$ per step and record the longest length of at least `3`.

### Algorithm

1. Insert all elements of `arr` into a hash set `numSet`.
2. Initialize `res = 0` to track the longest valid subsequence length.
3. Iterate through every pair of starting indices `(i, j)` with `0 <= i < j < n`:
   - Set `a = arr[i]`, `b = arr[j]`, and `length = 2`.
   - While `a + b` exists in `numSet`, advance `a, b = b, a + b` and increment `length`.
   - If `length >= 3`, update `res = max(res, length)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def lenLongestFibSubseq(self, arr: List[int]) -> int:
        numSet = set(arr)
        n = len(arr)
        res = 0

        for i in range(n):
            for j in range(i + 1, n):
                a, b = arr[i], arr[j]
                length = 2
                while a + b in numSet:
                    a, b = b, a + b
                    length += 1
                if length >= 3:
                    res = max(res, length)

        return res
```

```java
public class Solution {
    public int lenLongestFibSubseq(int[] arr) {
        Set<Integer> numSet = new HashSet<>();
        for (int num : arr) {
            numSet.add(num);
        }

        int n = arr.length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int a = arr[i], b = arr[j];
                int length = 2;
                while (numSet.contains(a + b)) {
                    int nxt = a + b;
                    a = b;
                    b = nxt;
                    length++;
                }
                if (length >= 3) {
                    res = Math.max(res, length);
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
    int lenLongestFibSubseq(vector<int>& arr) {
        unordered_set<int> numSet(arr.begin(), arr.end());
        int n = arr.size();
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int a = arr[i], b = arr[j];
                int length = 2;
                while (numSet.count(a + b)) {
                    int nxt = a + b;
                    a = b;
                    b = nxt;
                    length++;
                }
                if (length >= 3) {
                    res = max(res, length);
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr) {
        const numSet = new Set(arr);
        const n = arr.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                let a = arr[i];
                let b = arr[j];
                let length = 2;
                while (numSet.has(a + b)) {
                    const nxt = a + b;
                    a = b;
                    b = nxt;
                    length++;
                }
                if (length >= 3) {
                    res = Math.max(res, length);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LenLongestFibSubseq(int[] arr) {
        HashSet<int> numSet = new HashSet<int>(arr);
        int n = arr.Length;
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int a = arr[i], b = arr[j];
                int length = 2;
                while (numSet.Contains(a + b)) {
                    int nxt = a + b;
                    a = b;
                    b = nxt;
                    length++;
                }
                if (length >= 3) {
                    res = Math.Max(res, length);
                }
            }
        }

        return res;
    }
}
```

```go
func lenLongestFibSubseq(arr []int) int {
    numSet := make(map[int]bool, len(arr))
    for _, num := range arr {
        numSet[num] = true
    }

    n := len(arr)
    res := 0

    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            a, b := arr[i], arr[j]
            length := 2
            for numSet[a+b] {
                a, b = b, a+b
                length++
            }
            if length >= 3 && length > res {
                res = length
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun lenLongestFibSubseq(arr: IntArray): Int {
        val numSet = HashSet<Int>(arr.size)
        for (num in arr) {
            numSet.add(num)
        }

        val n = arr.size
        var res = 0

        for (i in 0 until n) {
            for (j in i + 1 until n) {
                var a = arr[i]
                var b = arr[j]
                var length = 2
                while (numSet.contains(a + b)) {
                    val nxt = a + b
                    a = b
                    b = nxt
                    length++
                }
                if (length >= 3) {
                    res = maxOf(res, length)
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func lenLongestFibSubseq(_ arr: [Int]) -> Int {
        let numSet = Set(arr)
        let n = arr.count
        var res = 0

        for i in 0..<n {
            for j in (i + 1)..<n {
                var a = arr[i]
                var b = arr[j]
                var length = 2
                while numSet.contains(a + b) {
                    let nxt = a + b
                    a = b
                    b = nxt
                    length += 1
                }
                if length >= 3 {
                    res = max(res, length)
                }
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashSet;

impl Solution {
    pub fn len_longest_fib_subseq(arr: Vec<i32>) -> i32 {
        let num_set: HashSet<i32> = arr.iter().copied().collect();
        let n = arr.len();
        let mut res = 0;

        for i in 0..n {
            for j in (i + 1)..n {
                let (mut a, mut b) = (arr[i], arr[j]);
                let mut length = 2;
                while num_set.contains(&(a + b)) {
                    let nxt = a + b;
                    a = b;
                    b = nxt;
                    length += 1;
                }
                if length >= 3 {
                    res = res.max(length);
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr: number[]): number {
        const numSet = new Set<number>(arr);
        const n = arr.length;
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                let a = arr[i];
                let b = arr[j];
                let length = 2;
                while (numSet.has(a + b)) {
                    const nxt = a + b;
                    a = b;
                    b = nxt;
                    length++;
                }
                if (length >= 3) {
                    res = Math.max(res, length);
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log M)$
- Space complexity: $O(n)$

> Where $n$ is the length of `arr` and $M$ is the maximum value in `arr`.

---

## 2. Dynamic Programming (Hash Map)

### Intuition

The brute-force approach re-traces overlapping suffixes of the same Fibonacci-like subsequence multiple times. Instead, we can define `dp[j][k]` as the length of the longest Fibonacci-like subsequence whose last two elements are `arr[j]` and `arr[k]` (with `j < k`).

For a given pair `(j, k)`, the element immediately before `arr[j]` must be `prev = arr[k] - arr[j]`. Because `arr` is strictly increasing, we need `prev < arr[j]` so that its index `i` satisfies `i < j`. Using a hash map from value to index, we can look up `i` in $O(1)$ time and transition with `dp[j][k] = dp[i][j] + 1`.

### Algorithm

1. Build a hash map `valToIdx` mapping each `arr[i]` to its index `i`.
2. Create an `n x n` table `dp` initialized to `2` (any two elements form a base sequence of length `2`), and set `res = 0`.
3. Iterate `j` from `1` to `n - 1` and `k` from `j + 1` to `n - 1`:
   - Compute `prev = arr[k] - arr[j]`.
   - If `prev < arr[j]` and `prev` exists in `valToIdx` at index `i`:
     - Set `dp[j][k] = dp[i][j] + 1`.
     - Update `res = max(res, dp[j][k])`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def lenLongestFibSubseq(self, arr: List[int]) -> int:
        n = len(arr)
        valToIdx = {num: i for i, num in enumerate(arr)}
        dp = [[2] * n for _ in range(n)]
        res = 0

        for j in range(1, n):
            for k in range(j + 1, n):
                prev = arr[k] - arr[j]
                if prev < arr[j] and prev in valToIdx:
                    i = valToIdx[prev]
                    dp[j][k] = dp[i][j] + 1
                    res = max(res, dp[j][k])

        return res
```

```java
public class Solution {
    public int lenLongestFibSubseq(int[] arr) {
        int n = arr.length;
        Map<Integer, Integer> valToIdx = new HashMap<>();
        for (int i = 0; i < n; i++) {
            valToIdx.put(arr[i], i);
        }

        int[][] dp = new int[n][n];
        for (int[] row : dp) {
            Arrays.fill(row, 2);
        }

        int res = 0;
        for (int j = 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int prev = arr[k] - arr[j];
                if (prev < arr[j] && valToIdx.containsKey(prev)) {
                    int i = valToIdx.get(prev);
                    dp[j][k] = dp[i][j] + 1;
                    res = Math.max(res, dp[j][k]);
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
    int lenLongestFibSubseq(vector<int>& arr) {
        int n = arr.size();
        unordered_map<int, int> valToIdx;
        for (int i = 0; i < n; i++) {
            valToIdx[arr[i]] = i;
        }

        vector<vector<int>> dp(n, vector<int>(n, 2));
        int res = 0;

        for (int j = 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int prev = arr[k] - arr[j];
                if (prev < arr[j] && valToIdx.count(prev)) {
                    int i = valToIdx[prev];
                    dp[j][k] = dp[i][j] + 1;
                    res = max(res, dp[j][k]);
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr) {
        const n = arr.length;
        const valToIdx = new Map();
        for (let i = 0; i < n; i++) {
            valToIdx.set(arr[i], i);
        }

        const dp = Array.from({ length: n }, () => Array(n).fill(2));
        let res = 0;

        for (let j = 1; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const prev = arr[k] - arr[j];
                if (prev < arr[j] && valToIdx.has(prev)) {
                    const i = valToIdx.get(prev);
                    dp[j][k] = dp[i][j] + 1;
                    res = Math.max(res, dp[j][k]);
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LenLongestFibSubseq(int[] arr) {
        int n = arr.Length;
        Dictionary<int, int> valToIdx = new Dictionary<int, int>();
        for (int i = 0; i < n; i++) {
            valToIdx[arr[i]] = i;
        }

        int[,] dp = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dp[i, j] = 2;
            }
        }

        int res = 0;
        for (int j = 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int prev = arr[k] - arr[j];
                if (prev < arr[j] && valToIdx.TryGetValue(prev, out int i)) {
                    dp[j, k] = dp[i, j] + 1;
                    res = Math.Max(res, dp[j, k]);
                }
            }
        }

        return res;
    }
}
```

```go
func lenLongestFibSubseq(arr []int) int {
    n := len(arr)
    valToIdx := make(map[int]int, n)
    for i, num := range arr {
        valToIdx[num] = i
    }

    dp := make([][]int, n)
    for i := range dp {
        dp[i] = make([]int, n)
        for j := range dp[i] {
            dp[i][j] = 2
        }
    }

    res := 0
    for j := 1; j < n; j++ {
        for k := j + 1; k < n; k++ {
            prev := arr[k] - arr[j]
            if prev < arr[j] {
                if i, ok := valToIdx[prev]; ok {
                    dp[j][k] = dp[i][j] + 1
                    if dp[j][k] > res {
                        res = dp[j][k]
                    }
                }
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun lenLongestFibSubseq(arr: IntArray): Int {
        val n = arr.size
        val valToIdx = HashMap<Int, Int>(n)
        for (i in 0 until n) {
            valToIdx[arr[i]] = i
        }

        val dp = Array(n) { IntArray(n) { 2 } }
        var res = 0

        for (j in 1 until n) {
            for (k in j + 1 until n) {
                val prev = arr[k] - arr[j]
                if (prev < arr[j]) {
                    val i = valToIdx[prev]
                    if (i != null) {
                        dp[j][k] = dp[i][j] + 1
                        res = maxOf(res, dp[j][k])
                    }
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func lenLongestFibSubseq(_ arr: [Int]) -> Int {
        let n = arr.count
        var valToIdx = [Int: Int](minimumCapacity: n)
        for i in 0..<n {
            valToIdx[arr[i]] = i
        }

        var dp = Array(repeating: Array(repeating: 2, count: n), count: n)
        var res = 0

        for j in 1..<n {
            for k in (j + 1)..<n {
                let prev = arr[k] - arr[j]
                if prev < arr[j], let i = valToIdx[prev] {
                    dp[j][k] = dp[i][j] + 1
                    res = max(res, dp[j][k])
                }
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn len_longest_fib_subseq(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut val_to_idx = HashMap::with_capacity(n);
        for (i, &num) in arr.iter().enumerate() {
            val_to_idx.insert(num, i);
        }

        let mut dp = vec![vec![2; n]; n];
        let mut res = 0;

        for j in 1..n {
            for k in (j + 1)..n {
                let prev = arr[k] - arr[j];
                if prev < arr[j] {
                    if let Some(&i) = val_to_idx.get(&prev) {
                        dp[j][k] = dp[i][j] + 1;
                        res = res.max(dp[j][k]);
                    }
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr: number[]): number {
        const n = arr.length;
        const valToIdx = new Map<number, number>();
        for (let i = 0; i < n; i++) {
            valToIdx.set(arr[i], i);
        }

        const dp: number[][] = Array.from({ length: n }, () => Array(n).fill(2));
        let res = 0;

        for (let j = 1; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const prev = arr[k] - arr[j];
                if (prev < arr[j] && valToIdx.has(prev)) {
                    const i = valToIdx.get(prev)!;
                    dp[j][k] = dp[i][j] + 1;
                    res = Math.max(res, dp[j][k]);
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
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`.

---

## 3. Dynamic Programming (Two Pointers)

### Intuition

Because `arr` is strictly increasing, we can eliminate the hash map entirely. For each potential ending element `arr[k]`, finding all earlier pairs `(left, right)` with `arr[left] + arr[right] == arr[k]` is the classic Two Sum on a sorted subarray `arr[0..k-1]`.

Using two pointers `left = 0` and `right = k - 1`, we scan inward in linear time. Every time `arr[left] + arr[right] == arr[k]`, we extend the Fibonacci-like subsequence ending at `(left, right)` to `(right, k)` via `dp[right][k] = dp[left][right] + 1`. Because we process `k` in increasing order, `dp[left][right]` is always computed before it is needed.

### Algorithm

1. Initialize an `n x n` table `dp` filled with `2` and set `res = 0`.
2. Iterate `k` from `2` to `n - 1`:
   - Set `left = 0` and `right = k - 1`.
   - While `left < right`:
     - Compute `total = arr[left] + arr[right]`.
     - If `total < arr[k]`, increment `left`.
     - Else if `total > arr[k]`, decrement `right`.
     - Else (`total == arr[k]`):
       - Set `dp[right][k] = dp[left][right] + 1`.
       - Update `res = max(res, dp[right][k])`.
       - Increment `left` and decrement `right`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def lenLongestFibSubseq(self, arr: List[int]) -> int:
        n = len(arr)
        dp = [[2] * n for _ in range(n)]
        res = 0

        for k in range(2, n):
            left, right = 0, k - 1
            while left < right:
                total = arr[left] + arr[right]
                if total < arr[k]:
                    left += 1
                elif total > arr[k]:
                    right -= 1
                else:
                    dp[right][k] = dp[left][right] + 1
                    res = max(res, dp[right][k])
                    left += 1
                    right -= 1

        return res
```

```java
public class Solution {
    public int lenLongestFibSubseq(int[] arr) {
        int n = arr.length;
        int[][] dp = new int[n][n];
        for (int[] row : dp) {
            Arrays.fill(row, 2);
        }

        int res = 0;
        for (int k = 2; k < n; k++) {
            int left = 0, right = k - 1;
            while (left < right) {
                int total = arr[left] + arr[right];
                if (total < arr[k]) {
                    left++;
                } else if (total > arr[k]) {
                    right--;
                } else {
                    dp[right][k] = dp[left][right] + 1;
                    res = Math.max(res, dp[right][k]);
                    left++;
                    right--;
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
    int lenLongestFibSubseq(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n, 2));
        int res = 0;

        for (int k = 2; k < n; k++) {
            int left = 0, right = k - 1;
            while (left < right) {
                int total = arr[left] + arr[right];
                if (total < arr[k]) {
                    left++;
                } else if (total > arr[k]) {
                    right--;
                } else {
                    dp[right][k] = dp[left][right] + 1;
                    res = max(res, dp[right][k]);
                    left++;
                    right--;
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr) {
        const n = arr.length;
        const dp = Array.from({ length: n }, () => Array(n).fill(2));
        let res = 0;

        for (let k = 2; k < n; k++) {
            let left = 0;
            let right = k - 1;
            while (left < right) {
                const total = arr[left] + arr[right];
                if (total < arr[k]) {
                    left++;
                } else if (total > arr[k]) {
                    right--;
                } else {
                    dp[right][k] = dp[left][right] + 1;
                    res = Math.max(res, dp[right][k]);
                    left++;
                    right--;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int LenLongestFibSubseq(int[] arr) {
        int n = arr.Length;
        int[,] dp = new int[n, n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                dp[i, j] = 2;
            }
        }

        int res = 0;
        for (int k = 2; k < n; k++) {
            int left = 0, right = k - 1;
            while (left < right) {
                int total = arr[left] + arr[right];
                if (total < arr[k]) {
                    left++;
                } else if (total > arr[k]) {
                    right--;
                } else {
                    dp[right, k] = dp[left, right] + 1;
                    res = Math.Max(res, dp[right, k]);
                    left++;
                    right--;
                }
            }
        }

        return res;
    }
}
```

```go
func lenLongestFibSubseq(arr []int) int {
    n := len(arr)
    dp := make([][]int, n)
    for i := range dp {
        dp[i] = make([]int, n)
        for j := range dp[i] {
            dp[i][j] = 2
        }
    }

    res := 0
    for k := 2; k < n; k++ {
        left, right := 0, k-1
        for left < right {
            total := arr[left] + arr[right]
            if total < arr[k] {
                left++
            } else if total > arr[k] {
                right--
            } else {
                dp[right][k] = dp[left][right] + 1
                if dp[right][k] > res {
                    res = dp[right][k]
                }
                left++
                right--
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun lenLongestFibSubseq(arr: IntArray): Int {
        val n = arr.size
        val dp = Array(n) { IntArray(n) { 2 } }
        var res = 0

        for (k in 2 until n) {
            var left = 0
            var right = k - 1
            while (left < right) {
                val total = arr[left] + arr[right]
                if (total < arr[k]) {
                    left++
                } else if (total > arr[k]) {
                    right--
                } else {
                    dp[right][k] = dp[left][right] + 1
                    res = maxOf(res, dp[right][k])
                    left++
                    right--
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func lenLongestFibSubseq(_ arr: [Int]) -> Int {
        let n = arr.count
        var dp = Array(repeating: Array(repeating: 2, count: n), count: n)
        var res = 0

        for k in 2..<n {
            var left = 0
            var right = k - 1
            while left < right {
                let total = arr[left] + arr[right]
                if total < arr[k] {
                    left += 1
                } else if total > arr[k] {
                    right -= 1
                } else {
                    dp[right][k] = dp[left][right] + 1
                    res = max(res, dp[right][k])
                    left += 1
                    right -= 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn len_longest_fib_subseq(arr: Vec<i32>) -> i32 {
        let n = arr.len();
        let mut dp = vec![vec![2; n]; n];
        let mut res = 0;

        for k in 2..n {
            let (mut left, mut right) = (0, k - 1);
            while left < right {
                let total = arr[left] + arr[right];
                if total < arr[k] {
                    left += 1;
                } else if total > arr[k] {
                    right -= 1;
                } else {
                    dp[right][k] = dp[left][right] + 1;
                    res = res.max(dp[right][k]);
                    left += 1;
                    right -= 1;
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
     * @param {number[]} arr
     * @return {number}
     */
    lenLongestFibSubseq(arr: number[]): number {
        const n = arr.length;
        const dp: number[][] = Array.from({ length: n }, () => Array(n).fill(2));
        let res = 0;

        for (let k = 2; k < n; k++) {
            let left = 0;
            let right = k - 1;
            while (left < right) {
                const total = arr[left] + arr[right];
                if (total < arr[k]) {
                    left++;
                } else if (total > arr[k]) {
                    right--;
                } else {
                    dp[right][k] = dp[left][right] + 1;
                    res = Math.max(res, dp[right][k]);
                    left++;
                    right--;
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
- Space complexity: $O(n^2)$

> Where $n$ is the length of `arr`.

---

## Common Pitfalls

### Returning `2` When No Valid Subsequence Exists

Initializing `dp` entries to `2` makes state transitions clean, because the first valid triple naturally produces `2 + 1 = 3`. However, if you return the maximum entry in `dp` directly instead of tracking `res` only when a valid triple is found, you will mistakenly return `2` instead of `0` when no Fibonacci-like subsequence of length at least `3` exists.

### Forgetting the Order Condition `prev < arr[j]`

In the hash map DP approach, checking only whether `arr[k] - arr[j]` exists in `arr` is not enough. If `arr[k] = 2 * arr[j]`, then `prev == arr[j]`, which reuses the same element twice (`i == j`), and if `prev > arr[j]`, the found index `i` comes after `j`. Always enforce `prev < arr[j]` so that `i < j < k`.
