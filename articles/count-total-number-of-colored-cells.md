## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Arithmetic Series** - Summing consecutive integers using the closed-form formula $\sum_{i=1}^{k} i = \frac{k(k + 1)}{2}$
- **Pattern Recognition** - Identifying how geometric growth changes from one step to the next
- **64-Bit Integer Arithmetic** - Preventing 32-bit signed integer overflow when intermediate products exceed $2^{31} - 1$

---

## 1. Iterative Addition

### Intuition

At minute $1$, we color $1$ central cell. At each following minute, coloring every uncolored edge-neighbor expands the region outward by one diamond ring (all cells at the next Manhattan distance from the center).

Counting the newly added cells per minute reveals a simple arithmetic progression:
- Minute $1$: $1$ cell (total $1$)
- Minute $2$: adds $4$ cells (total $5$)
- Minute $3$: adds $8$ cells (total $13$)
- Minute $4$: adds $12$ cells (total $25$)

In general, transitioning into minute $i + 1$ adds $4i$ new cells along the outer boundary. Starting from $1$ and adding $4i$ for $i = 1, 2, \dots, n - 1$ computes the exact total in $O(n)$ time without ever simulating the 2D grid.

### Algorithm

1. Initialize a 64-bit integer `res = 1` for minute $1$.
2. For `i` from `1` to `n - 1`:
    - Add `4 * i` (computed in 64-bit arithmetic) to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def coloredCells(self, n: int) -> int:
        res = 1
        for i in range(1, n):
            res += 4 * i
        return res
```

```java
public class Solution {
    public long coloredCells(int n) {
        long res = 1;
        for (int i = 1; i < n; i++) {
            res += 4L * i;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long coloredCells(int n) {
        long long res = 1;
        for (int i = 1; i < n; i++) {
            res += 4LL * i;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    coloredCells(n) {
        let res = 1;
        for (let i = 1; i < n; i++) {
            res += 4 * i;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long ColoredCells(int n) {
        long res = 1;
        for (int i = 1; i < n; i++) {
            res += 4L * i;
        }
        return res;
    }
}
```

```go
func coloredCells(n int) int64 {
    var res int64 = 1
    for i := 1; i < n; i++ {
        res += 4 * int64(i)
    }
    return res
}
```

```kotlin
class Solution {
    fun coloredCells(n: Int): Long {
        var res = 1L
        for (i in 1 until n) {
            res += 4L * i
        }
        return res
    }
}
```

```swift
class Solution {
    func coloredCells(_ n: Int) -> Int {
        var res = 1
        for i in 1..<n {
            res += 4 * i
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn colored_cells(n: i32) -> i64 {
        let mut res: i64 = 1;
        for i in 1..n {
            res += 4 * (i as i64);
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    coloredCells(n: number): number {
        let res = 1;
        for (let i = 1; i < n; i++) {
            res += 4 * i;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the given number of minutes.

---

## 2. Math Formula

### Intuition

Instead of looping $n - 1$ times to sum the outer layers, we can evaluate the arithmetic series in closed form:

$1 + \sum_{i=1}^{n - 1} 4i = 1 + 4 \cdot \frac{(n - 1)n}{2} = 1 + 2n(n - 1)$

Notice that $1 + 2n(n - 1)$ also equals $n^2 + (n - 1)^2$, which matches the geometry of the rotated diamond: it consists of an $n \times n$ diagonal grid of cells interleaved with an $(n - 1) \times (n - 1)$ diagonal grid. Using 64-bit arithmetic, this gives the exact answer in $O(1)$ time.

### Algorithm

1. Convert $n$ to a 64-bit integer type to avoid 32-bit overflow.
2. Compute and return `1 + 2 * n * (n - 1)`.

::tabs-start

```python
class Solution:
    def coloredCells(self, n: int) -> int:
        return 1 + 2 * n * (n - 1)
```

```java
public class Solution {
    public long coloredCells(int n) {
        return 1 + 2L * n * (n - 1);
    }
}
```

```cpp
class Solution {
public:
    long long coloredCells(int n) {
        return 1 + 2LL * n * (n - 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    coloredCells(n) {
        return 1 + 2 * n * (n - 1);
    }
}
```

```csharp
public class Solution {
    public long ColoredCells(int n) {
        return 1 + 2L * n * (n - 1);
    }
}
```

```go
func coloredCells(n int) int64 {
    return 1 + 2*int64(n)*int64(n-1)
}
```

```kotlin
class Solution {
    fun coloredCells(n: Int): Long {
        return 1 + 2L * n * (n - 1)
    }
}
```

```swift
class Solution {
    func coloredCells(_ n: Int) -> Int {
        return 1 + 2 * n * (n - 1)
    }
}
```

```rust
impl Solution {
    pub fn colored_cells(n: i32) -> i64 {
        1 + 2 * (n as i64) * ((n - 1) as i64)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    coloredCells(n: number): number {
        return 1 + 2 * n * (n - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### 32-Bit Signed Integer Overflow

For $n = 100{,}000$, the answer is $19{,}999{,}800{,}001$, which far exceeds the 32-bit signed integer limit ($2^{31} - 1 \approx 2.15 \times 10^9$). In Java, C++, C#, Kotlin, Go, and Rust, writing `1 + 2 * n * (n - 1)` performs the multiplication in 32-bit integers before converting to 64-bit and overflows silently. Always promote the calculation to a 64-bit type first (such as `2L * n * (n - 1)` or casting `n` to `int64` / `i64`).

### Simulating the Grid with BFS

Attempting to track every colored cell on a 2D grid or in a hash set takes $O(n^2)$ time and memory. When $n = 100{,}000$, the final shape contains nearly $2 \times 10^{10}$ cells, so any explicit grid simulation immediately times out and runs out of memory.

### Off-by-One in the Number of Rings

Minute $1$ starts with the single center cell and adds $0$ outer rings, so minute $n$ adds $n - 1$ rings of sizes $4, 8, \dots, 4(n - 1)$. Summing up to $i = n$ instead of $i = n - 1$ computes the result for minute $n + 1$.
