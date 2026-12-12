## 1. Bit Manipulation - I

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
