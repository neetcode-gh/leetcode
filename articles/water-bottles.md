## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Simulation & Loops** - Modeling step-by-step state transitions while a loop condition holds
- **Integer Division & Modulo** - Computing how many full bottles can be exchanged at once and how many empty bottles remain
- **Basic Algebra** - Deriving a closed-form formula from the net bottle cost of each exchange

---

## 1. Simulation - I

### Intuition

We start by drinking all `numBottles` initial bottles, which leaves `numBottles` empty bottles. As long as we have at least `numExchange` empty bottles, we can trade `numExchange` empties for $1$ full bottle, drink it immediately, and receive $1$ empty bottle back. Repeating this one exchange at a time directly simulates the process until fewer than `numExchange` empties remain.

### Algorithm

1. Initialize `res = numBottles` and `empty = numBottles` to represent drinking all initial bottles.
2. While `empty >= numExchange`:
    - Subtract `numExchange` from `empty` to exchange for one full bottle.
    - Increment `res` by `1` for drinking it and increment `empty` by `1` for the resulting empty bottle.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numWaterBottles(self, numBottles: int, numExchange: int) -> int:
        res = numBottles
        empty = numBottles
        while empty >= numExchange:
            empty -= numExchange
            res += 1
            empty += 1
        return res
```

```java
public class Solution {
    public int numWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            empty -= numExchange;
            res++;
            empty++;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int numWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            empty -= numExchange;
            res++;
            empty++;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles, numExchange) {
        let res = numBottles;
        let empty = numBottles;
        while (empty >= numExchange) {
            empty -= numExchange;
            res++;
            empty++;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int NumWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            empty -= numExchange;
            res++;
            empty++;
        }
        return res;
    }
}
```

```go
func numWaterBottles(numBottles int, numExchange int) int {
    res := numBottles
    empty := numBottles
    for empty >= numExchange {
        empty -= numExchange
        res++
        empty++
    }
    return res
}
```

```kotlin
class Solution {
    fun numWaterBottles(numBottles: Int, numExchange: Int): Int {
        var res = numBottles
        var empty = numBottles
        while (empty >= numExchange) {
            empty -= numExchange
            res++
            empty++
        }
        return res
    }
}
```

```swift
class Solution {
    func numWaterBottles(_ numBottles: Int, _ numExchange: Int) -> Int {
        var res = numBottles
        var empty = numBottles
        while empty >= numExchange {
            empty -= numExchange
            res += 1
            empty += 1
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn num_water_bottles(num_bottles: i32, num_exchange: i32) -> i32 {
        let mut res = num_bottles;
        let mut empty = num_bottles;
        while empty >= num_exchange {
            empty -= num_exchange;
            res += 1;
            empty += 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles: number, numExchange: number): number {
        let res = numBottles;
        let empty = numBottles;
        while (empty >= numExchange) {
            empty -= numExchange;
            res++;
            empty++;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\frac{n}{m})$
- Space complexity: $O(1)$

> Where $n$ is the number of full bottles $numBottles$ and $m$ is $numExchange$.

---

## 2. Simulation - II

### Intuition

Instead of exchanging one bottle per iteration, we can trade all available groups of `numExchange` empty bottles at once in a single round. Exchanging `empty` bottles produces `empty // numExchange` full bottles with `empty % numExchange` leftover empties; drinking those new bottles adds them back to the empty pool for the next round. Because `empty` shrinks by roughly a factor of `numExchange` each iteration, this finishes in logarithmic steps.

### Algorithm

1. Initialize `res = numBottles` and `empty = numBottles`.
2. While `empty >= numExchange`:
    - Compute `full = empty // numExchange`, the number of new full bottles obtained this round.
    - Add `full` to `res`.
    - Update `empty = empty % numExchange + full` (leftover empties plus the newly emptied bottles).
3. Return `res`.

::tabs-start

```python
class Solution:
    def numWaterBottles(self, numBottles: int, numExchange: int) -> int:
        res = numBottles
        empty = numBottles
        while empty >= numExchange:
            full = empty // numExchange
            res += full
            empty = empty % numExchange + full
        return res
```

```java
public class Solution {
    public int numWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            int full = empty / numExchange;
            res += full;
            empty = empty % numExchange + full;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int numWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            int full = empty / numExchange;
            res += full;
            empty = empty % numExchange + full;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles, numExchange) {
        let res = numBottles;
        let empty = numBottles;
        while (empty >= numExchange) {
            const full = Math.floor(empty / numExchange);
            res += full;
            empty = (empty % numExchange) + full;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int NumWaterBottles(int numBottles, int numExchange) {
        int res = numBottles;
        int empty = numBottles;
        while (empty >= numExchange) {
            int full = empty / numExchange;
            res += full;
            empty = empty % numExchange + full;
        }
        return res;
    }
}
```

```go
func numWaterBottles(numBottles int, numExchange int) int {
    res := numBottles
    empty := numBottles
    for empty >= numExchange {
        full := empty / numExchange
        res += full
        empty = empty%numExchange + full
    }
    return res
}
```

```kotlin
class Solution {
    fun numWaterBottles(numBottles: Int, numExchange: Int): Int {
        var res = numBottles
        var empty = numBottles
        while (empty >= numExchange) {
            val full = empty / numExchange
            res += full
            empty = empty % numExchange + full
        }
        return res
    }
}
```

```swift
class Solution {
    func numWaterBottles(_ numBottles: Int, _ numExchange: Int) -> Int {
        var res = numBottles
        var empty = numBottles
        while empty >= numExchange {
            let full = empty / numExchange
            res += full
            empty = empty % numExchange + full
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn num_water_bottles(num_bottles: i32, num_exchange: i32) -> i32 {
        let mut res = num_bottles;
        let mut empty = num_bottles;
        while empty >= num_exchange {
            let full = empty / num_exchange;
            res += full;
            empty = empty % num_exchange + full;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles: number, numExchange: number): number {
        let res = numBottles;
        let empty = numBottles;
        while (empty >= numExchange) {
            const full = Math.floor(empty / numExchange);
            res += full;
            empty = (empty % numExchange) + full;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_m n)$
- Space complexity: $O(1)$

> Where $n$ is the number of full bottles $numBottles$ and $m$ is $numExchange$.

---

## 3. Math

### Intuition

Each exchange spends `numExchange` empty bottles and returns $1$ empty bottle after drinking, so every extra bottle has a net cost of `numExchange - 1` empty bottles. However, after the final exchange and drink, at least $1$ empty bottle must still remain (we cannot end with $0$ empties). That leaves `numBottles - 1` empty bottles available to pay the net cost of `numExchange - 1` per exchange, yielding $\lfloor (\text{numBottles} - 1) / (\text{numExchange} - 1) \rfloor$ extra bottles.

### Algorithm

1. Compute the number of extra bottles obtained through exchanges as `(numBottles - 1) // (numExchange - 1)`.
2. Add this count to the initial `numBottles` and return the sum.

::tabs-start

```python
class Solution:
    def numWaterBottles(self, numBottles: int, numExchange: int) -> int:
        return numBottles + (numBottles - 1) // (numExchange - 1)
```

```java
public class Solution {
    public int numWaterBottles(int numBottles, int numExchange) {
        return numBottles + (numBottles - 1) / (numExchange - 1);
    }
}
```

```cpp
class Solution {
public:
    int numWaterBottles(int numBottles, int numExchange) {
        return numBottles + (numBottles - 1) / (numExchange - 1);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles, numExchange) {
        return numBottles + Math.floor((numBottles - 1) / (numExchange - 1));
    }
}
```

```csharp
public class Solution {
    public int NumWaterBottles(int numBottles, int numExchange) {
        return numBottles + (numBottles - 1) / (numExchange - 1);
    }
}
```

```go
func numWaterBottles(numBottles int, numExchange int) int {
    return numBottles + (numBottles-1)/(numExchange-1)
}
```

```kotlin
class Solution {
    fun numWaterBottles(numBottles: Int, numExchange: Int): Int {
        return numBottles + (numBottles - 1) / (numExchange - 1)
    }
}
```

```swift
class Solution {
    func numWaterBottles(_ numBottles: Int, _ numExchange: Int) -> Int {
        return numBottles + (numBottles - 1) / (numExchange - 1)
    }
}
```

```rust
impl Solution {
    pub fn num_water_bottles(num_bottles: i32, num_exchange: i32) -> i32 {
        num_bottles + (num_bottles - 1) / (num_exchange - 1)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} numBottles
     * @param {number} numExchange
     * @return {number}
     */
    numWaterBottles(numBottles: number, numExchange: number): number {
        return numBottles + Math.floor((numBottles - 1) / (numExchange - 1));
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$
- Space complexity: $O(1)$

---

## Common Pitfalls

### Dropping Leftover Empty Bottles Between Rounds

In batch simulation, setting `empty = empty // numExchange` discards the `empty % numExchange` bottles that could not be traded in the current round. Those leftovers must be carried over because they can combine with newly emptied bottles in subsequent rounds.

### Omitting the `- 1` in the Math Formula

Using `numBottles // (numExchange - 1)` overcounts by $1$ whenever `numBottles` is a multiple of `numExchange - 1` (for example, `numBottles = 2, numExchange = 3` yields `2 + 2 // 2 = 3` instead of `2`). Always subtract `1` from `numBottles` because you can never finish with zero empty bottles.

### Using Floating-Point Division Instead of Integer Division

In languages like JavaScript or TypeScript, `/` performs floating-point division rather than integer division. Forgetting `Math.floor()` produces fractional bottle counts and incorrect loop termination or formula results.
