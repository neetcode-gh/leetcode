## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Prefix Maximums** - Maintaining the best value seen in the prefix of an array as you scan left to right
- **Algebraic Reformulation** - Grouping terms by index to decouple pairs $(i, j)$ into independent parts
- **Dynamic Programming (Space Optimization)** - Reducing a 1D prefix table to a single running variable

---

## 1. Dynamic Programming (Prefix Maximum Array)

### Intuition

The score of a pair $(i, j)$ with $i < j$ is `values[i] + values[j] - (j - i)`. By regrouping the terms that depend on `i` and the terms that depend on `j`, we can rewrite this as:

`(values[i] + i) + (values[j] - j)`

For any fixed right endpoint `j`, the term `values[j] - j` is fixed, so maximizing the pair score means choosing the earlier index `i < j` that maximizes `values[i] + i`. Storing the prefix maximum `maxLeft[k] = max(values[0] + 0, ..., values[k] + k)` lets us look up the optimal left partner for every `j` in $O(1)$ time.

### Algorithm

1. Create an array `maxLeft` of size `n`, and set `maxLeft[0] = values[0]`.
2. Initialize `res = 0`.
3. For each index `j` from `1` to `n - 1`:
    - Update `res = max(res, maxLeft[j - 1] + values[j] - j)`.
    - Update `maxLeft[j] = max(maxLeft[j - 1], values[j] + j)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def maxScoreSightseeingPair(self, values: List[int]) -> int:
        n = len(values)
        max_left = [0] * n
        max_left[0] = values[0]
        res = 0

        for j in range(1, n):
            res = max(res, max_left[j - 1] + values[j] - j)
            max_left[j] = max(max_left[j - 1], values[j] + j)

        return res
```

```java
public class Solution {
    public int maxScoreSightseeingPair(int[] values) {
        int n = values.length;
        int[] maxLeft = new int[n];
        maxLeft[0] = values[0];
        int res = 0;

        for (int j = 1; j < n; j++) {
            res = Math.max(res, maxLeft[j - 1] + values[j] - j);
            maxLeft[j] = Math.max(maxLeft[j - 1], values[j] + j);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& values) {
        int n = values.size();
        vector<int> maxLeft(n);
        maxLeft[0] = values[0];
        int res = 0;

        for (int j = 1; j < n; j++) {
            res = max(res, maxLeft[j - 1] + values[j] - j);
            maxLeft[j] = max(maxLeft[j - 1], values[j] + j);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} values
     * @return {number}
     */
    maxScoreSightseeingPair(values) {
        const n = values.length;
        const maxLeft = new Array(n).fill(0);
        maxLeft[0] = values[0];
        let res = 0;

        for (let j = 1; j < n; j++) {
            res = Math.max(res, maxLeft[j - 1] + values[j] - j);
            maxLeft[j] = Math.max(maxLeft[j - 1], values[j] + j);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxScoreSightseeingPair(int[] values) {
        int n = values.Length;
        int[] maxLeft = new int[n];
        maxLeft[0] = values[0];
        int res = 0;

        for (int j = 1; j < n; j++) {
            res = Math.Max(res, maxLeft[j - 1] + values[j] - j);
            maxLeft[j] = Math.Max(maxLeft[j - 1], values[j] + j);
        }

        return res;
    }
}
```

```go
func maxScoreSightseeingPair(values []int) int {
    n := len(values)
    maxLeft := make([]int, n)
    maxLeft[0] = values[0]
    res := 0

    for j := 1; j < n; j++ {
        score := maxLeft[j-1] + values[j] - j
        if score > res {
            res = score
        }
        curLeft := values[j] + j
        if maxLeft[j-1] > curLeft {
            maxLeft[j] = maxLeft[j-1]
        } else {
            maxLeft[j] = curLeft
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxScoreSightseeingPair(values: IntArray): Int {
        val n = values.size
        val maxLeft = IntArray(n)
        maxLeft[0] = values[0]
        var res = 0

        for (j in 1 until n) {
            res = maxOf(res, maxLeft[j - 1] + values[j] - j)
            maxLeft[j] = maxOf(maxLeft[j - 1], values[j] + j)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxScoreSightseeingPair(_ values: [Int]) -> Int {
        let n = values.count
        var maxLeft = Array(repeating: 0, count: n)
        maxLeft[0] = values[0]
        var res = 0

        for j in 1..<n {
            res = max(res, maxLeft[j - 1] + values[j] - j)
            maxLeft[j] = max(maxLeft[j - 1], values[j] + j)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_score_sightseeing_pair(values: Vec<i32>) -> i32 {
        let n = values.len();
        let mut max_left = vec![0; n];
        max_left[0] = values[0];
        let mut res = 0;

        for j in 1..n {
            res = res.max(max_left[j - 1] + values[j] - j as i32);
            max_left[j] = max_left[j - 1].max(values[j] + j as i32);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} values
     * @return {number}
     */
    maxScoreSightseeingPair(values: number[]): number {
        const n = values.length;
        const maxLeft: number[] = new Array(n).fill(0);
        maxLeft[0] = values[0];
        let res = 0;

        for (let j = 1; j < n; j++) {
            res = Math.max(res, maxLeft[j - 1] + values[j] - j);
            maxLeft[j] = Math.max(maxLeft[j - 1], values[j] + j);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `values`.

---

## 2. Greedy (Space-Optimized One Pass)

### Intuition

In the prefix maximum approach, computing the score at index `j` only ever reads `maxLeft[j - 1]`. Because we never revisit earlier entries, we can replace the entire `maxLeft` array with a single variable `bestLeft` that holds the largest `values[i] + i` seen strictly before `j`. Updating `res` before updating `bestLeft` guarantees that `i < j` is always enforced.

### Algorithm

1. Initialize `bestLeft = values[0]` and `res = 0`.
2. For each index `j` from `1` to `n - 1`:
    - Update `res = max(res, bestLeft + values[j] - j)`.
    - Update `bestLeft = max(bestLeft, values[j] + j)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maxScoreSightseeingPair(self, values: List[int]) -> int:
        best_left = values[0]
        res = 0

        for j in range(1, len(values)):
            res = max(res, best_left + values[j] - j)
            best_left = max(best_left, values[j] + j)

        return res
```

```java
public class Solution {
    public int maxScoreSightseeingPair(int[] values) {
        int bestLeft = values[0];
        int res = 0;

        for (int j = 1; j < values.length; j++) {
            res = Math.max(res, bestLeft + values[j] - j);
            bestLeft = Math.max(bestLeft, values[j] + j);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int maxScoreSightseeingPair(vector<int>& values) {
        int bestLeft = values[0];
        int res = 0;

        for (int j = 1; j < (int)values.size(); j++) {
            res = max(res, bestLeft + values[j] - j);
            bestLeft = max(bestLeft, values[j] + j);
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} values
     * @return {number}
     */
    maxScoreSightseeingPair(values) {
        let bestLeft = values[0];
        let res = 0;

        for (let j = 1; j < values.length; j++) {
            res = Math.max(res, bestLeft + values[j] - j);
            bestLeft = Math.max(bestLeft, values[j] + j);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int MaxScoreSightseeingPair(int[] values) {
        int bestLeft = values[0];
        int res = 0;

        for (int j = 1; j < values.Length; j++) {
            res = Math.Max(res, bestLeft + values[j] - j);
            bestLeft = Math.Max(bestLeft, values[j] + j);
        }

        return res;
    }
}
```

```go
func maxScoreSightseeingPair(values []int) int {
    bestLeft := values[0]
    res := 0

    for j := 1; j < len(values); j++ {
        score := bestLeft + values[j] - j
        if score > res {
            res = score
        }
        curLeft := values[j] + j
        if curLeft > bestLeft {
            bestLeft = curLeft
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun maxScoreSightseeingPair(values: IntArray): Int {
        var bestLeft = values[0]
        var res = 0

        for (j in 1 until values.size) {
            res = maxOf(res, bestLeft + values[j] - j)
            bestLeft = maxOf(bestLeft, values[j] + j)
        }

        return res
    }
}
```

```swift
class Solution {
    func maxScoreSightseeingPair(_ values: [Int]) -> Int {
        var bestLeft = values[0]
        var res = 0

        for j in 1..<values.count {
            res = max(res, bestLeft + values[j] - j)
            bestLeft = max(bestLeft, values[j] + j)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn max_score_sightseeing_pair(values: Vec<i32>) -> i32 {
        let mut best_left = values[0];
        let mut res = 0;

        for j in 1..values.len() {
            res = res.max(best_left + values[j] - j as i32);
            best_left = best_left.max(values[j] + j as i32);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} values
     * @return {number}
     */
    maxScoreSightseeingPair(values: number[]): number {
        let bestLeft = values[0];
        let res = 0;

        for (let j = 1; j < values.length; j++) {
            res = Math.max(res, bestLeft + values[j] - j);
            bestLeft = Math.max(bestLeft, values[j] + j);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `values`.

---

## Common Pitfalls

### Updating `bestLeft` Before Evaluating the Pair Score

If you update `bestLeft` with `values[j] + j` before computing `bestLeft + values[j] - j`, index `j` can pair with itself (`i == j`), violating the requirement that `i < j`. Always compute the candidate score using the previous `bestLeft` first, and update `bestLeft` afterward.

### Splitting the Distance Sign Incorrectly

The problem defines the score as `values[i] + values[j] + i - j`, not `values[i] + values[j] - i + j`. Because `i < j`, subtracting `j - i` adds `i` and subtracts `j`, so the left contribution is `values[i] + i` and the right contribution is `values[j] - j`.
