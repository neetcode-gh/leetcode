## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Positional Number Systems (Base Conversion)** - Converting integers between base 10 and other bases using repeated division and remainder
- **Integer Overflow Handling** - Recognizing when intermediate multipliers exceed 32-bit signed integer limits
- **Recursion** - Expressing digit extraction from most significant to least significant via recursive calls

---

## 1. Base-9 Conversion (String)

### Intuition

Removing every decimal number that contains the digit `9` leaves only numbers formed from the nine digits `0, 1, 2, 3, 4, 5, 6, 7, 8`. In increasing order, these are the exact counting numbers of base 9:

- `1..8` map to `1..8`
- `9` (which is `10` in base 9) maps to `10`
- `10` (which is `11` in base 9) maps to `11`
- `81` (which is `100` in base 9) maps to `100`

Therefore, the `n`-th remaining number is simply `n` written in base 9 and then interpreted as a base-10 integer. We can extract the base-9 digits from least significant to most significant with repeated `% 9` and `/ 9`, reverse them into a string, and parse that string as a decimal integer.

### Algorithm

1. Create a buffer or string builder to collect the base-9 digits.
2. While `n > 0`:
   - Append the digit `n % 9`.
   - Update `n = n / 9` (integer division).
3. Reverse the collected digits so the most significant digit comes first.
4. Parse the resulting string as a base-10 integer and return it.

::tabs-start

```python
class Solution:
    def newInteger(self, n: int) -> int:
        digits = []
        while n > 0:
            digits.append(str(n % 9))
            n //= 9
        return int("".join(reversed(digits)))
```

```java
public class Solution {
    public int newInteger(int n) {
        StringBuilder sb = new StringBuilder();
        while (n > 0) {
            sb.append(n % 9);
            n /= 9;
        }
        return Integer.parseInt(sb.reverse().toString());
    }
}
```

```cpp
class Solution {
public:
    int newInteger(int n) {
        string digits;
        while (n > 0) {
            digits.push_back('0' + (n % 9));
            n /= 9;
        }
        reverse(digits.begin(), digits.end());
        return stoi(digits);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n) {
        const digits = [];
        while (n > 0) {
            digits.push(n % 9);
            n = Math.floor(n / 9);
        }
        return parseInt(digits.reverse().join(''), 10);
    }
}
```

```csharp
public class Solution {
    public int NewInteger(int n) {
        StringBuilder sb = new StringBuilder();
        while (n > 0) {
            sb.Append(n % 9);
            n /= 9;
        }
        char[] chars = sb.ToString().ToCharArray();
        Array.Reverse(chars);
        return int.Parse(new string(chars));
    }
}
```

```go
func newInteger(n int) int {
    var digits []byte
    for n > 0 {
        digits = append(digits, byte('0'+n%9))
        n /= 9
    }
    for l, r := 0, len(digits)-1; l < r; l, r = l+1, r-1 {
        digits[l], digits[r] = digits[r], digits[l]
    }
    res, _ := strconv.Atoi(string(digits))
    return res
}
```

```kotlin
class Solution {
    fun newInteger(n: Int): Int {
        val sb = StringBuilder()
        var x = n
        while (x > 0) {
            sb.append(x % 9)
            x /= 9
        }
        return sb.reverse().toString().toInt()
    }
}
```

```swift
class Solution {
    func newInteger(_ n: Int) -> Int {
        var digits = [Character]()
        var x = n
        while x > 0 {
            digits.append(Character(String(x % 9)))
            x /= 9
        }
        return Int(String(digits.reversed()))!
    }
}
```

```rust
impl Solution {
    pub fn new_integer(mut n: i32) -> i32 {
        let mut bytes = Vec::new();
        while n > 0 {
            bytes.push(b'0' + (n % 9) as u8);
            n /= 9;
        }
        bytes.reverse();
        String::from_utf8(bytes).unwrap().parse::<i32>().unwrap()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n: number): number {
        const digits: number[] = [];
        while (n > 0) {
            digits.push(n % 9);
            n = Math.floor(n / 9);
        }
        return parseInt(digits.reverse().join(''), 10);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_9 n)$
- Space complexity: $O(\log_9 n)$

> Where $n$ is the given positive integer. Since $n \le 8 \times 10^8$, at most $10$ base-9 digits are generated.

---

## 2. Base-9 Conversion (Recursion)

### Intuition

Instead of storing digits in a string and reversing them, we can use recursion to build the answer from the most significant digit down to the least significant digit. The higher-order digits of `n` in base 9 come from converting `n / 9`, which we shift left by one decimal place (`* 10`) before adding the last base-9 digit (`n % 9`). Because the final result for $n \le 8 \times 10^8$ is at most `2052305618`, every intermediate calculation fits safely inside a signed 32-bit integer.

### Algorithm

1. Base case: if `n < 9`, return `n` directly.
2. Recursively compute `newInteger(n / 9)` to get the decimal representation of the higher base-9 digits.
3. Return `newInteger(n / 9) * 10 + (n % 9)`.

::tabs-start

```python
class Solution:
    def newInteger(self, n: int) -> int:
        if n < 9:
            return n
        return self.newInteger(n // 9) * 10 + (n % 9)
```

```java
public class Solution {
    public int newInteger(int n) {
        if (n < 9) {
            return n;
        }
        return newInteger(n / 9) * 10 + (n % 9);
    }
}
```

```cpp
class Solution {
public:
    int newInteger(int n) {
        if (n < 9) {
            return n;
        }
        return newInteger(n / 9) * 10 + (n % 9);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n) {
        if (n < 9) {
            return n;
        }
        return this.newInteger(Math.floor(n / 9)) * 10 + (n % 9);
    }
}
```

```csharp
public class Solution {
    public int NewInteger(int n) {
        if (n < 9) {
            return n;
        }
        return NewInteger(n / 9) * 10 + (n % 9);
    }
}
```

```go
func newInteger(n int) int {
    if n < 9 {
        return n
    }
    return newInteger(n/9)*10 + n%9
}
```

```kotlin
class Solution {
    fun newInteger(n: Int): Int {
        if (n < 9) {
            return n
        }
        return newInteger(n / 9) * 10 + (n % 9)
    }
}
```

```swift
class Solution {
    func newInteger(_ n: Int) -> Int {
        if n < 9 {
            return n
        }
        return newInteger(n / 9) * 10 + (n % 9)
    }
}
```

```rust
impl Solution {
    pub fn new_integer(n: i32) -> i32 {
        if n < 9 {
            return n;
        }
        Self::new_integer(n / 9) * 10 + (n % 9)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n: number): number {
        if (n < 9) {
            return n;
        }
        return this.newInteger(Math.floor(n / 9)) * 10 + (n % 9);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_9 n)$
- Space complexity: $O(\log_9 n)$

> Where $n$ is the given positive integer; the space is used by the recursion call stack.

---

## 3. Base-9 Conversion (Iterative Math)

### Intuition

We can eliminate both the string buffer and the recursion stack by placing each extracted base-9 digit directly into its decimal position using a running power of 10 (`place`). On each step, we add `(n % 9) * place` to the result, divide `n` by 9, and multiply `place` by 10. Using a 64-bit integer for `res` and `place` in fixed-width languages prevents `place *= 10` from overflowing a 32-bit signed integer on the final iteration when `place` grows from $10^9$ to $10^{10}$.

### Algorithm

1. Initialize `res = 0` and `place = 1` using 64-bit integers where applicable.
2. While `n > 0`:
   - Add `(n % 9) * place` to `res`.
   - Divide `n` by `9` (integer division).
   - Multiply `place` by `10`.
3. Cast `res` back to a 32-bit integer if needed and return it.

::tabs-start

```python
class Solution:
    def newInteger(self, n: int) -> int:
        res = 0
        place = 1
        while n > 0:
            res += (n % 9) * place
            n //= 9
            place *= 10
        return res
```

```java
public class Solution {
    public int newInteger(int n) {
        long res = 0;
        long place = 1;
        while (n > 0) {
            res += (n % 9) * place;
            n /= 9;
            place *= 10;
        }
        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int newInteger(int n) {
        long long res = 0;
        long long place = 1;
        while (n > 0) {
            res += (n % 9) * place;
            n /= 9;
            place *= 10;
        }
        return static_cast<int>(res);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n) {
        let res = 0;
        let place = 1;
        while (n > 0) {
            res += (n % 9) * place;
            n = Math.floor(n / 9);
            place *= 10;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int NewInteger(int n) {
        long res = 0;
        long place = 1;
        while (n > 0) {
            res += (n % 9) * place;
            n /= 9;
            place *= 10;
        }
        return (int)res;
    }
}
```

```go
func newInteger(n int) int {
    res, place := int64(0), int64(1)
    for n > 0 {
        res += int64(n%9) * place
        n /= 9
        place *= 10
    }
    return int(res)
}
```

```kotlin
class Solution {
    fun newInteger(n: Int): Int {
        var x = n
        var res = 0L
        var place = 1L
        while (x > 0) {
            res += (x % 9) * place
            x /= 9
            place *= 10
        }
        return res.toInt()
    }
}
```

```swift
class Solution {
    func newInteger(_ n: Int) -> Int {
        var x = n
        var res = 0
        var place = 1
        while x > 0 {
            res += (x % 9) * place
            x /= 9
            place *= 10
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn new_integer(mut n: i32) -> i32 {
        let mut res: i64 = 0;
        let mut place: i64 = 1;
        while n > 0 {
            res += (n % 9) as i64 * place;
            n /= 9;
            place *= 10;
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number}
     */
    newInteger(n: number): number {
        let res = 0;
        let place = 1;
        while (n > 0) {
            res += (n % 9) * place;
            n = Math.floor(n / 9);
            place *= 10;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\log_9 n)$
- Space complexity: $O(1)$

> Where $n$ is the given positive integer.

---

## Common Pitfalls

### 32-Bit Integer Overflow on the Multiplier

Although the final answer for $n = 8 \times 10^8$ (`2052305618`) fits in a signed 32-bit integer, the iterative multiplier `place *= 10` reaches $10^{10}$ on the final loop iteration. In C++, Java, C#, Kotlin, and Rust, declaring `place` as a 32-bit `int` causes signed overflow or a runtime panic. Use a 64-bit integer (`long` / `long long` / `i64`) for `place` and `res`.

### Simulating Numbers One by One

Iterating from `1` upward and skipping numbers that contain the digit `9` takes $O(n \log n)$ time. Because `n` can be as large as `800,000,000`, linear simulation exceeds the time limit by orders of magnitude; recognizing the direct bijection with base 9 reduces the work to at most 10 iterations.
