## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Building the answer for `n` columns from answers for fewer columns
- **Modular Arithmetic** - Keeping sums below $10^9 + 7$ so they fit in the integer type
- **State Definition** - Tracking a "partially filled" frontier in addition to a fully filled board

---

## 1. Dynamic Programming (Full and Partial States)

### Intuition

Fill the board from left to right. After placing some tiles, the filled region is either a clean prefix of whole columns, or a prefix of whole columns plus one extra cell sticking out into the next column (because a tile hangs over). That suggests two states:

- `full[i]` - the number of ways to tile the first `i` columns exactly.
- `part[i]` - the number of ways to tile the first `i` columns plus the **top** cell of column `i + 1`. By symmetry, the bottom cell gives the same count.

Now look at how the last tiles can end:

- For `full[i]`, the last column is covered by a vertical domino (`full[i - 1]`), by two horizontal dominoes stacked over columns `i - 1` and `i` (`full[i - 2]`), or by a tromino that fills column `i` and one cell of column `i - 1`. The missing cell in column `i - 1` can be the top or the bottom, so that case contributes `2 * part[i - 2]`.
- For `part[i]`, the extra top cell in column `i + 1` is covered either by a horizontal domino reaching left (which leaves the bottom cell of column `i` still to be filled, giving `part[i - 1]`), or by a tromino that also takes both cells of column `i` (giving `full[i - 1]`).

The answer is `full[n]`.

### Algorithm

1. Let `MOD = 10^9 + 7`. Create arrays `full` and `part` of size `n + 2`.
2. Set `full[0] = 1`, `full[1] = 1`, `part[0] = 0` and `part[1] = 1`.
3. For each `i` from `2` to `n`:
    - `full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD`
    - `part[i] = (part[i - 1] + full[i - 1]) % MOD`
4. Return `full[n]`.

::tabs-start

```python
class Solution:
    def numTilings(self, n: int) -> int:
        MOD = 10**9 + 7
        full = [0] * (n + 2)
        part = [0] * (n + 2)
        full[0] = full[1] = 1
        part[1] = 1

        for i in range(2, n + 1):
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD
            part[i] = (part[i - 1] + full[i - 1]) % MOD

        return full[n]
```

```java
public class Solution {
    public int numTilings(int n) {
        final int MOD = 1_000_000_007;
        long[] full = new long[n + 2];
        long[] part = new long[n + 2];
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for (int i = 2; i <= n; i++) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        return (int) full[n];
    }
}
```

```cpp
class Solution {
public:
    int numTilings(int n) {
        const int MOD = 1'000'000'007;
        vector<long long> full(n + 2, 0), part(n + 2, 0);
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for (int i = 2; i <= n; i++) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        return (int)full[n];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    numTilings(n) {
        const MOD = 1000000007;
        const full = new Array(n + 2).fill(0);
        const part = new Array(n + 2).fill(0);
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for (let i = 2; i <= n; i++) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        return full[n];
    }
}
```

```csharp
public class Solution {
    public int NumTilings(int n) {
        const int MOD = 1_000_000_007;
        long[] full = new long[n + 2];
        long[] part = new long[n + 2];
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for (int i = 2; i <= n; i++) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        return (int)full[n];
    }
}
```

```go
func numTilings(n int) int {
    const MOD = 1_000_000_007
    full := make([]int, n+2)
    part := make([]int, n+2)
    full[0], full[1] = 1, 1
    part[1] = 1

    for i := 2; i <= n; i++ {
        full[i] = (full[i-1] + full[i-2] + 2*part[i-2]) % MOD
        part[i] = (part[i-1] + full[i-1]) % MOD
    }

    return full[n]
}
```

```kotlin
class Solution {
    fun numTilings(n: Int): Int {
        val MOD = 1_000_000_007L
        val full = LongArray(n + 2)
        val part = LongArray(n + 2)
        full[0] = 1
        full[1] = 1
        part[1] = 1

        for (i in 2..n) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD
            part[i] = (part[i - 1] + full[i - 1]) % MOD
        }

        return full[n].toInt()
    }
}
```

```swift
class Solution {
    func numTilings(_ n: Int) -> Int {
        let MOD = 1_000_000_007
        var full = [Int](repeating: 0, count: n + 2)
        var part = [Int](repeating: 0, count: n + 2)
        full[0] = 1
        full[1] = 1
        part[1] = 1

        if n >= 2 {
            for i in 2...n {
                full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD
                part[i] = (part[i - 1] + full[i - 1]) % MOD
            }
        }

        return full[n]
    }
}
```

```rust
impl Solution {
    pub fn num_tilings(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = n as usize;
        let mut full = vec![0i64; n + 2];
        let mut part = vec![0i64; n + 2];
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for i in 2..=n {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        full[n] as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    numTilings(n: number): number {
        const MOD = 1000000007;
        const full: number[] = new Array(n + 2).fill(0);
        const part: number[] = new Array(n + 2).fill(0);
        full[0] = 1;
        full[1] = 1;
        part[1] = 1;

        for (let i = 2; i <= n; i++) {
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
            part[i] = (part[i - 1] + full[i - 1]) % MOD;
        }

        return full[n];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of columns of the `2 x n` board.

---

## 2. Dynamic Programming (Single Recurrence, Space Optimized)

### Intuition

Eliminating `part` from the first approach leaves one recurrence on `full` alone. Writing `f(i)` for `full[i]`:

`f(i) = 2 * f(i - 1) + f(i - 3)`

To derive it, solve the `full` recurrence for the partial count: `part[i - 2] = (full[i] - full[i - 1] - full[i - 2]) / 2`. The `part` recurrence says `part[k] - part[k - 1] = full[k - 1]`. Substituting the first formula into the second (with `k = i - 2`) cancels the `part` terms and leaves the recurrence above.

A quick check with the base values `f(0) = 1`, `f(1) = 1`, `f(2) = 2`:

- `f(3) = 2 * 2 + 1 = 5`, which matches Example 1.
- `f(4) = 2 * 5 + 1 = 11`.

Since each value depends only on the previous three, three variables are enough.

### Algorithm

1. If `n <= 2`, return `n`.
2. Set `a = 1` (this is `f(0)`), `b = 1` (`f(1)`) and `c = 2` (`f(2)`).
3. For each `i` from `3` to `n`:
    - Compute `next = (2 * c + a) % MOD`.
    - Shift the window: `a = b`, `b = c`, `c = next`.
4. Return `c`.

::tabs-start

```python
class Solution:
    def numTilings(self, n: int) -> int:
        MOD = 10**9 + 7
        if n <= 2:
            return n

        a, b, c = 1, 1, 2
        for _ in range(3, n + 1):
            a, b, c = b, c, (2 * c + a) % MOD

        return c
```

```java
public class Solution {
    public int numTilings(int n) {
        final int MOD = 1_000_000_007;
        if (n <= 2) {
            return n;
        }

        long a = 1, b = 1, c = 2;
        for (int i = 3; i <= n; i++) {
            long next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        return (int) c;
    }
}
```

```cpp
class Solution {
public:
    int numTilings(int n) {
        const int MOD = 1'000'000'007;
        if (n <= 2) {
            return n;
        }

        long long a = 1, b = 1, c = 2;
        for (int i = 3; i <= n; i++) {
            long long next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        return (int)c;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    numTilings(n) {
        const MOD = 1000000007;
        if (n <= 2) {
            return n;
        }

        let a = 1, b = 1, c = 2;
        for (let i = 3; i <= n; i++) {
            const next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        return c;
    }
}
```

```csharp
public class Solution {
    public int NumTilings(int n) {
        const int MOD = 1_000_000_007;
        if (n <= 2) {
            return n;
        }

        long a = 1, b = 1, c = 2;
        for (int i = 3; i <= n; i++) {
            long next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        return (int)c;
    }
}
```

```go
func numTilings(n int) int {
    const MOD = 1_000_000_007
    if n <= 2 {
        return n
    }

    a, b, c := 1, 1, 2
    for i := 3; i <= n; i++ {
        a, b, c = b, c, (2*c+a)%MOD
    }

    return c
}
```

```kotlin
class Solution {
    fun numTilings(n: Int): Int {
        val MOD = 1_000_000_007L
        if (n <= 2) {
            return n
        }

        var a = 1L
        var b = 1L
        var c = 2L
        for (i in 3..n) {
            val next = (2 * c + a) % MOD
            a = b
            b = c
            c = next
        }

        return c.toInt()
    }
}
```

```swift
class Solution {
    func numTilings(_ n: Int) -> Int {
        let MOD = 1_000_000_007
        if n <= 2 {
            return n
        }

        var a = 1, b = 1, c = 2
        for _ in 3...n {
            let next = (2 * c + a) % MOD
            a = b
            b = c
            c = next
        }

        return c
    }
}
```

```rust
impl Solution {
    pub fn num_tilings(n: i32) -> i32 {
        const MOD: i64 = 1_000_000_007;
        if n <= 2 {
            return n;
        }

        let (mut a, mut b, mut c) = (1i64, 1i64, 2i64);
        for _ in 3..=n {
            let next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        c as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    numTilings(n: number): number {
        const MOD = 1000000007;
        if (n <= 2) {
            return n;
        }

        let a = 1, b = 1, c = 2;
        for (let i = 3; i <= n; i++) {
            const next = (2 * c + a) % MOD;
            a = b;
            b = c;
            c = next;
        }

        return c;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of columns of the `2 x n` board.

---

## Common Pitfalls

### Forgetting the Modulo (or Applying It Too Late)

The counts grow exponentially, so they overflow a 32-bit integer long before `n = 1000`. Take the remainder at every step and do the arithmetic in a 64-bit type, since `2 * part[i - 2]` added to two other values can exceed the 32-bit range even after the previous values were reduced.

### Missing the Tromino's Two Orientations

A tromino that closes a tiling can leave the top or the bottom cell of the earlier column empty, and those are different tilings. Counting only one orientation (the missing `2 *` factor) gives `4` instead of `5` for `n = 3`.

### Wrong Base Cases

`full[0] = 1` (the empty board has exactly one tiling) is what makes `full[2] = 2` come out right. Setting it to `0`, or starting the recurrence at the wrong index, shifts every later value.
