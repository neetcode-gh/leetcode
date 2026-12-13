## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Binary Representation** - Understanding how non-negative integers are represented as bits, including implicit leading zeros.
- **Bitwise Operators (`&`, `^`, `>>`)** - Isolating individual bits with AND, marking differing bit positions with XOR, and advancing through bits with right shifts.
- **Counting Set Bits (Brian Kernighan's Algorithm)** - Clearing the lowest set bit via `x & (x - 1)` to count `1` bits in $O(k)$ time.

---

## 1. Bit Manipulation - I

### Intuition

To convert `start` into `goal`, we must flip every bit position where their binary representations differ and leave matching positions untouched. We can inspect both numbers one bit at a time from least significant to most significant by masking the lowest bit with `& 1` and right-shifting both numbers until neither has any `1` bits left.

### Algorithm

1. Initialize `res = 0` to count differing bit positions.
2. While `start > 0` or `goal > 0`:
    - Compare the least significant bits `(start & 1)` and `(goal & 1)`. If they differ, increment `res`.
    - Right-shift both `start` and `goal` by `1` to move to the next bit position.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minBitFlips(self, start: int, goal: int) -> int:
        res = 0
        while start > 0 or goal > 0:
            if (start & 1) != (goal & 1):
                res += 1
            start >>= 1
            goal >>= 1
        return res
```

```java
public class Solution {
    public int minBitFlips(int start, int goal) {
        int res = 0;
        while (start > 0 || goal > 0) {
            if ((start & 1) != (goal & 1)) {
                res++;
            }
            start >>= 1;
            goal >>= 1;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minBitFlips(int start, int goal) {
        int res = 0;
        while (start > 0 || goal > 0) {
            if ((start & 1) != (goal & 1)) {
                res++;
            }
            start >>= 1;
            goal >>= 1;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start, goal) {
        let res = 0;
        while (start > 0 || goal > 0) {
            if ((start & 1) !== (goal & 1)) {
                res++;
            }
            start >>= 1;
            goal >>= 1;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinBitFlips(int start, int goal) {
        int res = 0;
        while (start > 0 || goal > 0) {
            if ((start & 1) != (goal & 1)) {
                res++;
            }
            start >>= 1;
            goal >>= 1;
        }
        return res;
    }
}
```

```go
func minBitFlips(start int, goal int) int {
    res := 0
    for start > 0 || goal > 0 {
        if start&1 != goal&1 {
            res++
        }
        start >>= 1
        goal >>= 1
    }
    return res
}
```

```kotlin
class Solution {
    fun minBitFlips(start: Int, goal: Int): Int {
        var a = start
        var b = goal
        var res = 0
        while (a > 0 || b > 0) {
            if ((a and 1) != (b and 1)) {
                res++
            }
            a = a shr 1
            b = b shr 1
        }
        return res
    }
}
```

```swift
class Solution {
    func minBitFlips(_ start: Int, _ goal: Int) -> Int {
        var a = start, b = goal
        var res = 0
        while a > 0 || b > 0 {
            if (a & 1) != (b & 1) {
                res += 1
            }
            a >>= 1
            b >>= 1
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_bit_flips(start: i32, goal: i32) -> i32 {
        let (mut a, mut b) = (start, goal);
        let mut res = 0;
        while a > 0 || b > 0 {
            if (a & 1) != (b & 1) {
                res += 1;
            }
            a >>= 1;
            b >>= 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start: number, goal: number): number {
        let res = 0;
        while (start > 0 || goal > 0) {
            if ((start & 1) !== (goal & 1)) {
                res++;
            }
            start >>= 1;
            goal >>= 1;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log n)$
- Space complexity: $O(1)$

> Where $n$ is the maximum of $start$ and $goal$.

---

## 2. Bit Manipulation - II

### Intuition

Taking the bitwise XOR `x = start ^ goal` produces a number whose `1` bits mark the exact positions where `start` and `goal` differ, reducing the problem to counting set bits in `x`. Using Brian Kernighan's algorithm, `x &= x - 1` clears the lowest set bit of `x` on each iteration, so the loop runs only once per differing bit rather than once per bit position.

### Algorithm

1. Compute `x = start ^ goal` and initialize `res = 0`.
2. While `x != 0`:
    - Clear the rightmost set bit using `x &= x - 1`.
    - Increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def minBitFlips(self, start: int, goal: int) -> int:
        x = start ^ goal
        res = 0
        while x:
            x &= x - 1
            res += 1
        return res
```

```java
public class Solution {
    public int minBitFlips(int start, int goal) {
        int x = start ^ goal;
        int res = 0;
        while (x != 0) {
            x &= x - 1;
            res++;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int minBitFlips(int start, int goal) {
        int x = start ^ goal;
        int res = 0;
        while (x != 0) {
            x &= x - 1;
            res++;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start, goal) {
        let x = start ^ goal;
        let res = 0;
        while (x !== 0) {
            x &= x - 1;
            res++;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int MinBitFlips(int start, int goal) {
        int x = start ^ goal;
        int res = 0;
        while (x != 0) {
            x &= x - 1;
            res++;
        }
        return res;
    }
}
```

```go
func minBitFlips(start int, goal int) int {
    x := start ^ goal
    res := 0
    for x != 0 {
        x &= x - 1
        res++
    }
    return res
}
```

```kotlin
class Solution {
    fun minBitFlips(start: Int, goal: Int): Int {
        var x = start xor goal
        var res = 0
        while (x != 0) {
            x = x and (x - 1)
            res++
        }
        return res
    }
}
```

```swift
class Solution {
    func minBitFlips(_ start: Int, _ goal: Int) -> Int {
        var x = start ^ goal
        var res = 0
        while x != 0 {
            x &= x - 1
            res += 1
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn min_bit_flips(start: i32, goal: i32) -> i32 {
        let mut x = start ^ goal;
        let mut res = 0;
        while x != 0 {
            x &= x - 1;
            res += 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start: number, goal: number): number {
        let x = start ^ goal;
        let res = 0;
        while (x !== 0) {
            x &= x - 1;
            res++;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(k)$
- Space complexity: $O(1)$

> Where $k$ is the number of bits that differ between $start$ and $goal$.

---

## 3. Built-In Function

### Intuition

As in the previous approach, `start ^ goal` has a `1` bit at every position where `start` and `goal` differ. Most standard libraries provide a built-in popcount function (or binary string conversion) to count the set bits directly, often compiling down to a single hardware instruction.

### Algorithm

1. Compute the bitwise XOR `start ^ goal` to isolate all differing bit positions as `1` bits.
2. Count and return the number of `1` bits in the XOR result using the language's built-in popcount or binary representation helper.

::tabs-start

```python
class Solution:
    def minBitFlips(self, start: int, goal: int) -> int:
        return bin(start ^ goal).count('1')
```

```java
public class Solution {
    public int minBitFlips(int start, int goal) {
        return Integer.bitCount(start ^ goal);
    }
}
```

```cpp
class Solution {
public:
    int minBitFlips(int start, int goal) {
        return __builtin_popcount(start ^ goal);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start, goal) {
        return (start ^ goal).toString(2).split('0').join('').length;
    }
}
```

```csharp
public class Solution {
    public int MinBitFlips(int start, int goal) {
        return System.Numerics.BitOperations.PopCount((uint)(start ^ goal));
    }
}
```

```go
func minBitFlips(start int, goal int) int {
    return bits.OnesCount(uint(start ^ goal))
}
```

```kotlin
class Solution {
    fun minBitFlips(start: Int, goal: Int): Int {
        return (start xor goal).countOneBits()
    }
}
```

```swift
class Solution {
    func minBitFlips(_ start: Int, _ goal: Int) -> Int {
        return (start ^ goal).nonzeroBitCount
    }
}
```

```rust
impl Solution {
    pub fn min_bit_flips(start: i32, goal: i32) -> i32 {
        (start ^ goal).count_ones() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} start
     * @param {number} goal
     * @return {number}
     */
    minBitFlips(start: number, goal: number): number {
        return (start ^ goal).toString(2).split('0').join('').length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Using Logical AND Instead of OR in the Shifting Loop

In the bit-by-bit loop, stopping when `start > 0 && goal > 0` misses the remaining higher-order `1` bits of the larger number whenever `start` and `goal` have different bit lengths (for example, `start = 0` and `goal = 15`). Keep looping while `start > 0 || goal > 0` so implicit leading zeros of the smaller number are still compared.

### Missing Parentheses Around Bitwise AND

In languages such as C++, Java, JavaScript, and Python, `!=` has higher precedence than `&`. Writing `start & 1 != goal & 1` evaluates `1 != goal` first instead of comparing the extracted bits, so always parenthesize `(start & 1) != (goal & 1)`.

### Overcounting When `start == goal`

Using a `do-while` loop or assuming at least one flip is needed fails when `start` already equals `goal` (including `start = 0, goal = 0`). Checking the loop condition before incrementing ensures `0` is returned immediately when no bits differ.
