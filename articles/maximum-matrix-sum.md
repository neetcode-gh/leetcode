## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Matrix Traversal** - Iterating through every row and column of a square grid
- **Parity and Invariants** - Recognizing properties that remain unchanged under repeated operations
- **Greedy Algorithms** - Identifying globally optimal configurations without simulating individual moves
- **Dynamic Programming** - Tracking optimal values across parity states

---

## 1. Dynamic Programming (Flip Parity)

### Intuition

Each operation flips the signs of two adjacent cells, so the total number of sign flips applied across the matrix is always even. Because the matrix is connected, we can flip any pair of cells by applying operations along a path connecting them—every intermediate cell is flipped twice and keeps its original sign.

Therefore, we can choose any subset of cells to negate as long as the count of negated cells is even. Processing the matrix cell by cell, we only need to track two states: the maximum sum achievable with an even number of flips so far (`even`), and the maximum sum achievable with an odd number of flips so far (`odd`). Any `0` in the matrix naturally allows switching parity at zero cost because `+0` and `-0` contribute the same value.

### Algorithm

1. Initialize `even = 0` and `odd` to a sufficiently small negative sentinel value (e.g., `-10^15`) to avoid overflow.
2. Traverse every `val` in `matrix`:
    - Compute `nextEven = max(even + val, odd - val)` (keep `val`'s sign from an even state, or flip `val` from an odd state).
    - Compute `nextOdd = max(odd + val, even - val)` (keep `val`'s sign from an odd state, or flip `val` from an even state).
    - Update `even = nextEven` and `odd = nextOdd`.
3. Return `even`.

::tabs-start

```python
class Solution:
    def maxMatrixSum(self, matrix: List[List[int]]) -> int:
        even = 0
        odd = -10**15
        for row in matrix:
            for val in row:
                next_even = max(even + val, odd - val)
                next_odd = max(odd + val, even - val)
                even, odd = next_even, next_odd
        return even
```

```java
class Solution {
    public long maxMatrixSum(int[][] matrix) {
        long even = 0;
        long odd = -1_000_000_000_000_000L;
        for (int[] row : matrix) {
            for (int val : row) {
                long nextEven = Math.max(even + val, odd - val);
                long nextOdd = Math.max(odd + val, even - val);
                even = nextEven;
                odd = nextOdd;
            }
        }
        return even;
    }
}
```

```cpp
class Solution {
public:
    long long maxMatrixSum(vector<vector<int>>& matrix) {
        long long even = 0;
        long long odd = -1000000000000000LL;
        for (const auto& row : matrix) {
            for (int val : row) {
                long long nextEven = max(even + val, odd - val);
                long long nextOdd = max(odd + val, even - val);
                even = nextEven;
                odd = nextOdd;
            }
        }
        return even;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxMatrixSum(matrix) {
        let even = 0;
        let odd = -1e15;
        for (const row of matrix) {
            for (const val of row) {
                const nextEven = Math.max(even + val, odd - val);
                const nextOdd = Math.max(odd + val, even - val);
                even = nextEven;
                odd = nextOdd;
            }
        }
        return even;
    }
}
```

```csharp
public class Solution {
    public long MaxMatrixSum(int[][] matrix) {
        long even = 0;
        long odd = -1_000_000_000_000_000L;
        foreach (int[] row in matrix) {
            foreach (int val in row) {
                long nextEven = Math.Max(even + val, odd - val);
                long nextOdd = Math.Max(odd + val, even - val);
                even = nextEven;
                odd = nextOdd;
            }
        }
        return even;
    }
}
```

```go
func maxMatrixSum(matrix [][]int) int64 {
    var even int64 = 0
    var odd int64 = -1000000000000000
    for _, row := range matrix {
        for _, val := range row {
            v := int64(val)
            nextEven := even + v
            if odd-v > nextEven {
                nextEven = odd - v
            }
            nextOdd := odd + v
            if even-v > nextOdd {
                nextOdd = even - v
            }
            even = nextEven
            odd = nextOdd
        }
    }
    return even
}
```

```kotlin
class Solution {
    fun maxMatrixSum(matrix: Array<IntArray>): Long {
        var even = 0L
        var odd = -1_000_000_000_000_000L
        for (row in matrix) {
            for (valItem in row) {
                val nextEven = maxOf(even + valItem, odd - valItem)
                val nextOdd = maxOf(odd + valItem, even - valItem)
                even = nextEven
                odd = nextOdd
            }
        }
        return even
    }
}
```

```swift
class Solution {
    func maxMatrixSum(_ matrix: [[Int]]) -> Int {
        var even = 0
        var odd = -1_000_000_000_000_000
        for row in matrix {
            for val in row {
                let nextEven = max(even + val, odd - val)
                let nextOdd = max(odd + val, even - val)
                even = nextEven
                odd = nextOdd
            }
        }
        return even
    }
}
```

```rust
impl Solution {
    pub fn max_matrix_sum(matrix: Vec<Vec<i32>>) -> i64 {
        let mut even: i64 = 0;
        let mut odd: i64 = -1_000_000_000_000_000;
        for row in matrix {
            for val in row {
                let v = val as i64;
                let next_even = (even + v).max(odd - v);
                let next_odd = (odd + v).max(even - v);
                even = next_even;
                odd = next_odd;
            }
        }
        even
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxMatrixSum(matrix: number[][]): number {
        let even = 0;
        let odd = -1e15;
        for (const row of matrix) {
            for (const val of row) {
                const nextEven = Math.max(even + val, odd - val);
                const nextOdd = Math.max(odd + val, even - val);
                even = nextEven;
                odd = nextOdd;
            }
        }
        return even;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the side length of the square matrix.

---

## 2. Greedy

### Intuition

Since any two cells in the matrix can have their signs flipped together via a path of adjacent operations, we can cancel out negative signs in pairs. If the number of negative entries is even, we can make every single entry non-negative, achieving the sum of all absolute values.

If the number of negative entries is odd, one negative sign must remain in the matrix. To minimize the loss, we move that single negative sign onto the cell with the smallest absolute value `minAbs` (which is `0` if any zero exists in the matrix). Since `minAbs` was added once in the sum of absolute values instead of subtracted, we subtract `2 * minAbs` from the total.

### Algorithm

1. Initialize `totalSum = 0`, `minAbs = 100001` (larger than the maximum possible absolute value), and `negCount = 0`.
2. Iterate through every `val` in `matrix`:
    - Add `|val|` to `totalSum`.
    - Update `minAbs = min(minAbs, |val|)`.
    - If `val < 0`, increment `negCount`.
3. If `negCount` is odd, return `totalSum - 2 * minAbs`; otherwise, return `totalSum`.

::tabs-start

```python
class Solution:
    def maxMatrixSum(self, matrix: List[List[int]]) -> int:
        total_sum = 0
        min_abs = 100001
        neg_count = 0

        for row in matrix:
            for val in row:
                abs_val = abs(val)
                total_sum += abs_val
                min_abs = min(min_abs, abs_val)
                if val < 0:
                    neg_count += 1

        if neg_count % 2 == 1:
            return total_sum - 2 * min_abs
        return total_sum
```

```java
class Solution {
    public long maxMatrixSum(int[][] matrix) {
        long totalSum = 0;
        int minAbs = Integer.MAX_VALUE;
        int negCount = 0;

        for (int[] row : matrix) {
            for (int val : row) {
                int absVal = Math.abs(val);
                totalSum += absVal;
                minAbs = Math.min(minAbs, absVal);
                if (val < 0) {
                    negCount++;
                }
            }
        }

        if (negCount % 2 == 1) {
            return totalSum - 2L * minAbs;
        }
        return totalSum;
    }
}
```

```cpp
class Solution {
public:
    long long maxMatrixSum(vector<vector<int>>& matrix) {
        long long totalSum = 0;
        int minAbs = INT_MAX;
        int negCount = 0;

        for (const auto& row : matrix) {
            for (int val : row) {
                int absVal = abs(val);
                totalSum += absVal;
                minAbs = min(minAbs, absVal);
                if (val < 0) {
                    negCount++;
                }
            }
        }

        if (negCount % 2 == 1) {
            return totalSum - 2LL * minAbs;
        }
        return totalSum;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxMatrixSum(matrix) {
        let totalSum = 0;
        let minAbs = Infinity;
        let negCount = 0;

        for (const row of matrix) {
            for (const val of row) {
                const absVal = Math.abs(val);
                totalSum += absVal;
                minAbs = Math.min(minAbs, absVal);
                if (val < 0) {
                    negCount++;
                }
            }
        }

        if (negCount % 2 === 1) {
            return totalSum - 2 * minAbs;
        }
        return totalSum;
    }
}
```

```csharp
public class Solution {
    public long MaxMatrixSum(int[][] matrix) {
        long totalSum = 0;
        int minAbs = int.MaxValue;
        int negCount = 0;

        foreach (int[] row in matrix) {
            foreach (int val in row) {
                int absVal = Math.Abs(val);
                totalSum += absVal;
                minAbs = Math.Min(minAbs, absVal);
                if (val < 0) {
                    negCount++;
                }
            }
        }

        if (negCount % 2 == 1) {
            return totalSum - 2L * minAbs;
        }
        return totalSum;
    }
}
```

```go
func maxMatrixSum(matrix [][]int) int64 {
    var totalSum int64 = 0
    minAbs := 100001
    negCount := 0

    for _, row := range matrix {
        for _, val := range row {
            absVal := val
            if val < 0 {
                negCount++
                absVal = -val
            }
            totalSum += int64(absVal)
            if absVal < minAbs {
                minAbs = absVal
            }
        }
    }

    if negCount%2 == 1 {
        return totalSum - 2*int64(minAbs)
    }
    return totalSum
}
```

```kotlin
class Solution {
    fun maxMatrixSum(matrix: Array<IntArray>): Long {
        var totalSum = 0L
        var minAbs = Int.MAX_VALUE
        var negCount = 0

        for (row in matrix) {
            for (valItem in row) {
                val absVal = if (valItem < 0) -valItem else valItem
                totalSum += absVal
                minAbs = minOf(minAbs, absVal)
                if (valItem < 0) {
                    negCount++
                }
            }
        }

        return if (negCount % 2 == 1) totalSum - 2L * minAbs else totalSum
    }
}
```

```swift
class Solution {
    func maxMatrixSum(_ matrix: [[Int]]) -> Int {
        var totalSum = 0
        var minAbs = Int.max
        var negCount = 0

        for row in matrix {
            for val in row {
                let absVal = abs(val)
                totalSum += absVal
                minAbs = min(minAbs, absVal)
                if val < 0 {
                    negCount += 1
                }
            }
        }

        if negCount % 2 == 1 {
            return totalSum - 2 * minAbs
        }
        return totalSum
    }
}
```

```rust
impl Solution {
    pub fn max_matrix_sum(matrix: Vec<Vec<i32>>) -> i64 {
        let mut total_sum: i64 = 0;
        let mut min_abs: i32 = i32::MAX;
        let mut neg_count: i32 = 0;

        for row in matrix {
            for val in row {
                let abs_val = val.abs();
                total_sum += abs_val as i64;
                min_abs = min_abs.min(abs_val);
                if val < 0 {
                    neg_count += 1;
                }
            }
        }

        if neg_count % 2 == 1 {
            total_sum - 2 * min_abs as i64
        } else {
            total_sum
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} matrix
     * @return {number}
     */
    maxMatrixSum(matrix: number[][]): number {
        let totalSum = 0;
        let minAbs = Infinity;
        let negCount = 0;

        for (const row of matrix) {
            for (const val of row) {
                const absVal = Math.abs(val);
                totalSum += absVal;
                minAbs = Math.min(minAbs, absVal);
                if (val < 0) {
                    negCount++;
                }
            }
        }

        if (negCount % 2 === 1) {
            return totalSum - 2 * minAbs;
        }
        return totalSum;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the side length of the square matrix.

---

## Common Pitfalls

### Subtracting `minAbs` Once Instead of Twice

Because `totalSum` already includes `+minAbs`, turning that entry negative changes its contribution from `+minAbs` to `-minAbs`, a net difference of `2 * minAbs`. Subtracting only `minAbs` effectively treats the entry as `0` instead of `-minAbs` and overestimates the answer.

### Using 32-Bit Integers for the Running Sum

With up to $250 \times 250 = 62{,}500$ entries each up to $10^5$, the total sum can reach $6.25 \times 10^9$, which overflows a signed 32-bit integer ($2.14 \times 10^9$). Always use a 64-bit integer type (`long`, `long long`, `int64`, `i64`) for the accumulated sum and for `2 * minAbs`.

### Only Tracking the Minimum Among Negative Numbers

When the number of negative entries is odd, the single leftover negative sign can be moved onto *any* cell in the matrix—including an originally positive cell or a `0`. Track the minimum absolute value across all cells, not just the originally negative ones.
