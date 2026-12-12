## 1. Simulation - I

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
