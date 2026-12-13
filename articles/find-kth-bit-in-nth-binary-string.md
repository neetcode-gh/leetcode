## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion and Divide and Conquer** - Reducing a problem on $S_n$ to a smaller subproblem on $S_{n - 1}$ using symmetry
- **Powers of Two and Bit Shifts** - Computing the length $2^n - 1$ and midpoint $2^{n - 1}$ with `1 << (n - 1)`
- **Bit Manipulation** - Isolating the lowest set bit with `k & -k` and checking bit parity

---

## 1. Recursion (Divide and Conquer)

### Intuition

The length of $S_n$ is $2^n - 1$, and its structure is $S_n = S_{n - 1} + \text{"1"} + \text{reverse}(\text{invert}(S_{n - 1}))$. Because the middle index is `mid = 1 << (n - 1)` (1-indexed), we never need to build the full string of length $2^n - 1$.

There are three possibilities for position `k` in $S_n$:
- If `k == mid`, the bit is the newly inserted middle `"1"`.
- If `k < mid`, the bit lies in the left half $S_{n - 1}$ at the exact same position `k`.
- If `k > mid`, the bit lies in the reversed and inverted right half. Mirroring `k` across `mid` maps it to position `2 * mid - k` in $S_{n - 1}$, and we flip the resulting bit (`"0"` becomes `"1"` and vice versa).

Each recursive call decreases `n` by `1`, reaching the base case $S_1 = \text{"0"}$ in at most $n$ steps.

### Algorithm

1. If `n == 1`, return `"0"`.
2. Compute `mid = 1 << (n - 1)`.
3. If `k == mid`, return `"1"`.
4. If `k < mid`, return `findKthBit(n - 1, k)`.
5. Otherwise (`k > mid`), recursively compute `bit = findKthBit(n - 1, 2 * mid - k)` and return `"1"` if `bit == "0"` else `"0"`.

::tabs-start

```python
class Solution:
    def findKthBit(self, n: int, k: int) -> str:
        if n == 1:
            return "0"

        mid = 1 << (n - 1)
        if k == mid:
            return "1"
        if k < mid:
            return self.findKthBit(n - 1, k)

        bit = self.findKthBit(n - 1, 2 * mid - k)
        return "1" if bit == "0" else "0"
```

```java
public class Solution {
    public String findKthBit(int n, int k) {
        if (n == 1) {
            return "0";
        }

        int mid = 1 << (n - 1);
        if (k == mid) {
            return "1";
        }
        if (k < mid) {
            return findKthBit(n - 1, k);
        }

        String bit = findKthBit(n - 1, 2 * mid - k);
        return bit.equals("0") ? "1" : "0";
    }
}
```

```cpp
class Solution {
public:
    string findKthBit(int n, int k) {
        if (n == 1) {
            return "0";
        }

        int mid = 1 << (n - 1);
        if (k == mid) {
            return "1";
        }
        if (k < mid) {
            return findKthBit(n - 1, k);
        }

        string bit = findKthBit(n - 1, 2 * mid - k);
        return bit == "0" ? "1" : "0";
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n, k) {
        if (n === 1) {
            return '0';
        }

        const mid = 1 << (n - 1);
        if (k === mid) {
            return '1';
        }
        if (k < mid) {
            return this.findKthBit(n - 1, k);
        }

        const bit = this.findKthBit(n - 1, 2 * mid - k);
        return bit === '0' ? '1' : '0';
    }
}
```

```csharp
public class Solution {
    public string FindKthBit(int n, int k) {
        if (n == 1) {
            return "0";
        }

        int mid = 1 << (n - 1);
        if (k == mid) {
            return "1";
        }
        if (k < mid) {
            return FindKthBit(n - 1, k);
        }

        string bit = FindKthBit(n - 1, 2 * mid - k);
        return bit == "0" ? "1" : "0";
    }
}
```

```go
func findKthBit(n int, k int) string {
    if n == 1 {
        return "0"
    }

    mid := 1 << (n - 1)
    if k == mid {
        return "1"
    }
    if k < mid {
        return findKthBit(n-1, k)
    }

    if findKthBit(n-1, 2*mid-k) == "0" {
        return "1"
    }
    return "0"
}
```

```kotlin
class Solution {
    fun findKthBit(n: Int, k: Int): String {
        if (n == 1) {
            return "0"
        }

        val mid = 1 shl (n - 1)
        if (k == mid) {
            return "1"
        }
        if (k < mid) {
            return findKthBit(n - 1, k)
        }

        val bit = findKthBit(n - 1, 2 * mid - k)
        return if (bit == "0") "1" else "0"
    }
}
```

```swift
class Solution {
    func findKthBit(_ n: Int, _ k: Int) -> String {
        if n == 1 {
            return "0"
        }

        let mid = 1 << (n - 1)
        if k == mid {
            return "1"
        }
        if k < mid {
            return findKthBit(n - 1, k)
        }

        let bit = findKthBit(n - 1, 2 * mid - k)
        return bit == "0" ? "1" : "0"
    }
}
```

```rust
impl Solution {
    pub fn find_kth_bit(n: i32, k: i32) -> String {
        if n == 1 {
            return "0".to_string();
        }

        let mid = 1 << (n - 1);
        if k == mid {
            return "1".to_string();
        }
        if k < mid {
            return Solution::find_kth_bit(n - 1, k);
        }

        let bit = Solution::find_kth_bit(n - 1, 2 * mid - k);
        if bit == "0" {
            "1".to_string()
        } else {
            "0".to_string()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n: number, k: number): string {
        if (n === 1) {
            return '0';
        }

        const mid = 1 << (n - 1);
        if (k === mid) {
            return '1';
        }
        if (k < mid) {
            return this.findKthBit(n - 1, k);
        }

        const bit = this.findKthBit(n - 1, 2 * mid - k);
        return bit === '0' ? '1' : '0';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ due to the recursion call stack.

---

## 2. Iterative Divide and Conquer

### Intuition

Notice that the recursive solution makes only a single recursive call at each level, with at most a bit inversion on the way back up. Instead of using the call stack, we can track the parity of inversions in a boolean flag `invert` (or integer `0`/`1`).

In a loop while `n > 1`, we compare `k` against `mid = 1 << (n - 1)`. If `k == mid`, the uninverted answer is `"1"`, so we immediately return `"0"` if `invert` is true and `"1"` otherwise. If `k > mid`, we reflect `k = 2 * mid - k` and toggle `invert`. Once `n` reaches `1`, the uninverted base bit is `"0"`, so we return `"1"` if `invert` is true and `"0"` otherwise.

### Algorithm

1. Initialize `invert = false`.
2. While `n > 1`:
   - Compute `mid = 1 << (n - 1)`.
   - If `k == mid`, return `"0"` if `invert` is true, else `"1"`.
   - If `k > mid`, update `k = 2 * mid - k` and flip `invert`.
   - Decrement `n`.
3. Return `"1"` if `invert` is true, else `"0"`.

::tabs-start

```python
class Solution:
    def findKthBit(self, n: int, k: int) -> str:
        invert = False
        while n > 1:
            mid = 1 << (n - 1)
            if k == mid:
                return "0" if invert else "1"
            if k > mid:
                k = 2 * mid - k
                invert = not invert
            n -= 1
        return "1" if invert else "0"
```

```java
public class Solution {
    public String findKthBit(int n, int k) {
        boolean invert = false;
        while (n > 1) {
            int mid = 1 << (n - 1);
            if (k == mid) {
                return invert ? "0" : "1";
            }
            if (k > mid) {
                k = 2 * mid - k;
                invert = !invert;
            }
            n--;
        }
        return invert ? "1" : "0";
    }
}
```

```cpp
class Solution {
public:
    string findKthBit(int n, int k) {
        bool invert = false;
        while (n > 1) {
            int mid = 1 << (n - 1);
            if (k == mid) {
                return invert ? "0" : "1";
            }
            if (k > mid) {
                k = 2 * mid - k;
                invert = !invert;
            }
            n--;
        }
        return invert ? "1" : "0";
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n, k) {
        let invert = false;
        while (n > 1) {
            const mid = 1 << (n - 1);
            if (k === mid) {
                return invert ? '0' : '1';
            }
            if (k > mid) {
                k = 2 * mid - k;
                invert = !invert;
            }
            n--;
        }
        return invert ? '1' : '0';
    }
}
```

```csharp
public class Solution {
    public string FindKthBit(int n, int k) {
        bool invert = false;
        while (n > 1) {
            int mid = 1 << (n - 1);
            if (k == mid) {
                return invert ? "0" : "1";
            }
            if (k > mid) {
                k = 2 * mid - k;
                invert = !invert;
            }
            n--;
        }
        return invert ? "1" : "0";
    }
}
```

```go
func findKthBit(n int, k int) string {
    invert := false
    for n > 1 {
        mid := 1 << (n - 1)
        if k == mid {
            if invert {
                return "0"
            }
            return "1"
        }
        if k > mid {
            k = 2*mid - k
            invert = !invert
        }
        n--
    }
    if invert {
        return "1"
    }
    return "0"
}
```

```kotlin
class Solution {
    fun findKthBit(n: Int, k: Int): String {
        var curN = n
        var curK = k
        var invert = false
        while (curN > 1) {
            val mid = 1 shl (curN - 1)
            if (curK == mid) {
                return if (invert) "0" else "1"
            }
            if (curK > mid) {
                curK = 2 * mid - curK
                invert = !invert
            }
            curN--
        }
        return if (invert) "1" else "0"
    }
}
```

```swift
class Solution {
    func findKthBit(_ n: Int, _ k: Int) -> String {
        var curN = n
        var curK = k
        var invert = false
        while curN > 1 {
            let mid = 1 << (curN - 1)
            if curK == mid {
                return invert ? "0" : "1"
            }
            if curK > mid {
                curK = 2 * mid - curK
                invert = !invert
            }
            curN -= 1
        }
        return invert ? "1" : "0"
    }
}
```

```rust
impl Solution {
    pub fn find_kth_bit(n: i32, k: i32) -> String {
        let (mut n, mut k) = (n, k);
        let mut invert = false;
        while n > 1 {
            let mid = 1 << (n - 1);
            if k == mid {
                return if invert { "0" } else { "1" }.to_string();
            }
            if k > mid {
                k = 2 * mid - k;
                invert = !invert;
            }
            n -= 1;
        }
        if invert { "1" } else { "0" }.to_string()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n: number, k: number): string {
        let invert = false;
        while (n > 1) {
            const mid = 1 << (n - 1);
            if (k === mid) {
                return invert ? '0' : '1';
            }
            if (k > mid) {
                k = 2 * mid - k;
                invert = !invert;
            }
            n--;
        }
        return invert ? '1' : '0';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

---

## 3. Bit Manipulation

### Intuition

Write $k = 2^a (2b + 1)$, where $2^a = k \mathbin{\&} (-k)$ is the lowest set bit of $k$ and $2b + 1 = k / (k \mathbin{\&} (-k))$ is the remaining odd factor. Notice two invariants of the iterative reflection step $k \mapsto 2^m - k$ (which only runs when $k > 2^a$, so $m - a \ge 2$):

1. **The lowest set bit $2^a$ never changes**, because $2^m - 2^a(2b + 1) = 2^a(2^{m - a} - 2b - 1)$ has the exact same power of two factor. Therefore, the algorithm always terminates at $k = 2^a$: if $a > 0$ ($k$ is even), it stops at a middle bit whose uninverted value is `1`; if $a = 0$ ($k$ is odd), it stops at $S_1 = \text{"0"}$ whose uninverted value is `0`. Thus `originalBit = 1 - (k & 1)`.
2. **Each reflection flips the parity of $b$**, because $2^{m - a} - (2b + 1) = 2((2^{m - a - 1} - 1) - b) + 1$ and $2^{m - a - 1} - 1$ is always odd. Since termination occurs when $b = 0$ (even), the total number of reflections has the same parity as the initial $b$, which is the bit immediately above the lowest set bit: `isInverted = ((k / (k & -k)) >> 1) & 1`.

Combining both gives the answer `originalBit ^ isInverted` in $O(1)$ time without even depending on `n`.

### Algorithm

1. Isolate the lowest set bit `lowbit = k & -k`.
2. Compute `isInverted = ((k // lowbit) >> 1) & 1` (the parity of the bit just above `lowbit`).
3. Compute `originalBit = 1 - (k & 1)` (`1` if `k` is even, `0` if `k` is odd).
4. Return `"1"` if `(originalBit ^ isInverted) == 1`, else `"0"`.

::tabs-start

```python
class Solution:
    def findKthBit(self, n: int, k: int) -> str:
        lowbit = k & -k
        is_inverted = ((k // lowbit) >> 1) & 1
        original_bit = 1 - (k & 1)
        return "1" if (original_bit ^ is_inverted) else "0"
```

```java
public class Solution {
    public String findKthBit(int n, int k) {
        int lowbit = k & -k;
        int isInverted = ((k / lowbit) >> 1) & 1;
        int originalBit = 1 - (k & 1);
        return (originalBit ^ isInverted) == 1 ? "1" : "0";
    }
}
```

```cpp
class Solution {
public:
    string findKthBit(int n, int k) {
        int lowbit = k & -k;
        int isInverted = ((k / lowbit) >> 1) & 1;
        int originalBit = 1 - (k & 1);
        return (originalBit ^ isInverted) ? "1" : "0";
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n, k) {
        const lowbit = k & -k;
        const isInverted = ((k / lowbit) >> 1) & 1;
        const originalBit = 1 - (k & 1);
        return (originalBit ^ isInverted) === 1 ? '1' : '0';
    }
}
```

```csharp
public class Solution {
    public string FindKthBit(int n, int k) {
        int lowbit = k & -k;
        int isInverted = ((k / lowbit) >> 1) & 1;
        int originalBit = 1 - (k & 1);
        return (originalBit ^ isInverted) == 1 ? "1" : "0";
    }
}
```

```go
func findKthBit(n int, k int) string {
    lowbit := k & -k
    isInverted := ((k / lowbit) >> 1) & 1
    originalBit := 1 - (k & 1)
    if (originalBit ^ isInverted) == 1 {
        return "1"
    }
    return "0"
}
```

```kotlin
class Solution {
    fun findKthBit(n: Int, k: Int): String {
        val lowbit = k and -k
        val isInverted = ((k / lowbit) shr 1) and 1
        val originalBit = 1 - (k and 1)
        return if ((originalBit xor isInverted) == 1) "1" else "0"
    }
}
```

```swift
class Solution {
    func findKthBit(_ n: Int, _ k: Int) -> String {
        let lowbit = k & -k
        let isInverted = ((k / lowbit) >> 1) & 1
        let originalBit = 1 - (k & 1)
        return (originalBit ^ isInverted) == 1 ? "1" : "0"
    }
}
```

```rust
impl Solution {
    pub fn find_kth_bit(n: i32, k: i32) -> String {
        let _ = n;
        let lowbit = k & -k;
        let is_inverted = ((k / lowbit) >> 1) & 1;
        let original_bit = 1 - (k & 1);
        if (original_bit ^ is_inverted) == 1 {
            "1".to_string()
        } else {
            "0".to_string()
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @param {number} k
     * @return {string}
     */
    findKthBit(n: number, k: number): string {
        const lowbit = k & -k;
        const isInverted = ((k / lowbit) >> 1) & 1;
        const originalBit = 1 - (k & 1);
        return (originalBit ^ isInverted) === 1 ? '1' : '0';
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Off-by-One Errors When Mirroring `k`

Because positions are 1-indexed, the length of $S_n$ is `2^n - 1` and the midpoint is `mid = 2^(n - 1)`. Mirroring `k > mid` across `mid` maps `k` to `2 * mid - k` (equivalently `(1 << n) - k`), NOT `2 * mid - 1 - k` or `k - mid`. For example, in $S_2 = \text{"011"}$ (`mid = 2`), `k = 3` mirrors to `2 * 2 - 3 = 1` (the first bit of $S_1$), which is then inverted from `"0"` to `"1"`.

### Building the Entire String $S_n$

Simulating the string construction directly generates a string of length $2^n - 1$. At $n = 20$, $S_{20}$ has over one million characters, so repeated string concatenation and reversal can cause memory overhead or time limit issues across multiple test cases when divide-and-conquer solves each query in at most 20 steps.

### Returning a Character Instead of a String

This problem expects a one-character string (`"0"` or `"1"`) in every language rather than a `char`. Returning `'0'` instead of `"0"` in strongly typed languages like Java, C++, C#, Go, Kotlin, Swift, or Rust will cause a compilation error.
