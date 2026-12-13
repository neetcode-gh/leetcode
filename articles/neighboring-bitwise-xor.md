## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR Properties** - Self-cancellation ($a \oplus a = 0$), commutativity, associativity, and inversion ($a \oplus b = c \iff b = a \oplus c$)
- **Circular Array Indexing** - Handling wrap-around relationships between the last and first elements of an array
- **Parity** - Recognizing that XOR over binary values `{0, 1}` is equivalent to addition modulo 2

---

## 1. Simulation

### Intuition

From the definition `derived[i] = original[i] ^ original[(i + 1) % n]`, we can isolate the next element as `original[i + 1] = original[i] ^ derived[i]`. This means that once we pick `original[0]` (either `0` or `1`), every remaining element in `original` is completely forced.

Even better, flipping `original[0]` flips every element in `original`, which leaves every adjacent XOR unchanged because $(a \oplus 1) \oplus (b \oplus 1) = a \oplus b$. Therefore, a valid `original` exists if and only if choosing `original[0] = 0` produces an array that satisfies the final wrap-around equation `original[n - 1] ^ original[0] == derived[n - 1]`.

### Algorithm

1. Allocate an array `original` of length `n` and set `original[0] = 0`.
2. For `i` from `0` to `n - 2`:
   - Set `original[i + 1] = original[i] ^ derived[i]`.
3. Return whether `original[n - 1] ^ original[0] == derived[n - 1]`.

::tabs-start

```python
class Solution:
    def doesValidArrayExist(self, derived: List[int]) -> bool:
        n = len(derived)
        original = [0] * n
        for i in range(n - 1):
            original[i + 1] = original[i] ^ derived[i]
        return (original[n - 1] ^ original[0]) == derived[n - 1]
```

```java
public class Solution {
    public boolean doesValidArrayExist(int[] derived) {
        int n = derived.length;
        int[] original = new int[n];
        for (int i = 0; i < n - 1; i++) {
            original[i + 1] = original[i] ^ derived[i];
        }
        return (original[n - 1] ^ original[0]) == derived[n - 1];
    }
}
```

```cpp
class Solution {
public:
    bool doesValidArrayExist(vector<int>& derived) {
        int n = derived.size();
        vector<int> original(n, 0);
        for (int i = 0; i < n - 1; i++) {
            original[i + 1] = original[i] ^ derived[i];
        }
        return (original[n - 1] ^ original[0]) == derived[n - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived) {
        const n = derived.length;
        const original = new Array(n).fill(0);
        for (let i = 0; i < n - 1; i++) {
            original[i + 1] = original[i] ^ derived[i];
        }
        return (original[n - 1] ^ original[0]) === derived[n - 1];
    }
}
```

```csharp
public class Solution {
    public bool DoesValidArrayExist(int[] derived) {
        int n = derived.Length;
        int[] original = new int[n];
        for (int i = 0; i < n - 1; i++) {
            original[i + 1] = original[i] ^ derived[i];
        }
        return (original[n - 1] ^ original[0]) == derived[n - 1];
    }
}
```

```go
func doesValidArrayExist(derived []int) bool {
    n := len(derived)
    original := make([]int, n)
    for i := 0; i < n-1; i++ {
        original[i+1] = original[i] ^ derived[i]
    }
    return (original[n-1] ^ original[0]) == derived[n-1]
}
```

```kotlin
class Solution {
    fun doesValidArrayExist(derived: IntArray): Boolean {
        val n = derived.size
        val original = IntArray(n)
        for (i in 0 until n - 1) {
            original[i + 1] = original[i] xor derived[i]
        }
        return (original[n - 1] xor original[0]) == derived[n - 1]
    }
}
```

```swift
class Solution {
    func doesValidArrayExist(_ derived: [Int]) -> Bool {
        let n = derived.count
        var original = [Int](repeating: 0, count: n)
        for i in 0..<(n - 1) {
            original[i + 1] = original[i] ^ derived[i]
        }
        return (original[n - 1] ^ original[0]) == derived[n - 1]
    }
}
```

```rust
impl Solution {
    pub fn does_valid_array_exist(derived: Vec<i32>) -> bool {
        let n = derived.len();
        let mut original = vec![0; n];
        for i in 0..(n - 1) {
            original[i + 1] = original[i] ^ derived[i];
        }
        (original[n - 1] ^ original[0]) == derived[n - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived: number[]): boolean {
        const n = derived.length;
        const original: number[] = new Array(n).fill(0);
        for (let i = 0; i < n - 1; i++) {
            original[i + 1] = original[i] ^ derived[i];
        }
        return (original[n - 1] ^ original[0]) === derived[n - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `derived`.

---

## 2. Cumulative XOR

### Intuition

Consider XORing every element of `derived` together:

`derived[0] ^ derived[1] ^ ... ^ derived[n - 1]`
$= (\text{original}[0] \oplus \text{original}[1]) \oplus (\text{original}[1] \oplus \text{original}[2]) \oplus \dots \oplus (\text{original}[n - 1] \oplus \text{original}[0])$.

Every element of `original` appears exactly twice in this expression. Since XOR is commutative, associative, and self-canceling ($x \oplus x = 0$), the entire product must simplify to `0`.

Conversely, whenever the XOR of all elements in `derived` is `0`, starting with `original[0] = 0` yields `original[n - 1] = derived[0] ^ ... ^ derived[n - 2] = derived[n - 1]`, guaranteeing that `original[n - 1] ^ original[0] == derived[n - 1]`. Thus, we only need to check whether the cumulative XOR of `derived` equals `0`.

### Algorithm

1. Initialize `xorSum = 0`.
2. Iterate through each element `num` in `derived` and update `xorSum ^= num`.
3. Return `xorSum == 0`.

::tabs-start

```python
class Solution:
    def doesValidArrayExist(self, derived: List[int]) -> bool:
        xor_sum = 0
        for num in derived:
            xor_sum ^= num
        return xor_sum == 0
```

```java
public class Solution {
    public boolean doesValidArrayExist(int[] derived) {
        int xorSum = 0;
        for (int num : derived) {
            xorSum ^= num;
        }
        return xorSum == 0;
    }
}
```

```cpp
class Solution {
public:
    bool doesValidArrayExist(vector<int>& derived) {
        int xorSum = 0;
        for (int num : derived) {
            xorSum ^= num;
        }
        return xorSum == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived) {
        let xorSum = 0;
        for (const num of derived) {
            xorSum ^= num;
        }
        return xorSum === 0;
    }
}
```

```csharp
public class Solution {
    public bool DoesValidArrayExist(int[] derived) {
        int xorSum = 0;
        foreach (int num in derived) {
            xorSum ^= num;
        }
        return xorSum == 0;
    }
}
```

```go
func doesValidArrayExist(derived []int) bool {
    xorSum := 0
    for _, num := range derived {
        xorSum ^= num
    }
    return xorSum == 0
}
```

```kotlin
class Solution {
    fun doesValidArrayExist(derived: IntArray): Boolean {
        var xorSum = 0
        for (num in derived) {
            xorSum = xorSum xor num
        }
        return xorSum == 0
    }
}
```

```swift
class Solution {
    func doesValidArrayExist(_ derived: [Int]) -> Bool {
        var xorSum = 0
        for num in derived {
            xorSum ^= num
        }
        return xorSum == 0
    }
}
```

```rust
impl Solution {
    pub fn does_valid_array_exist(derived: Vec<i32>) -> bool {
        let mut xor_sum = 0;
        for &num in &derived {
            xor_sum ^= num;
        }
        xor_sum == 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived: number[]): boolean {
        let xorSum = 0;
        for (const num of derived) {
            xorSum ^= num;
        }
        return xorSum === 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `derived`.

---

## 3. Sum Parity

### Intuition

Each `1` in `derived` means that `original[i]` and `original[(i + 1) % n]` are different (a bit flip), while each `0` means they are equal. Walking around the circular array from `original[0]` and returning to `original[0]` must perform an even number of flips in total.

Since every element of `derived` is either `0` or `1`, the number of flips is simply the sum of all elements in `derived`. Therefore, a valid `original` array exists if and only if the total sum of `derived` is even.

### Algorithm

1. Compute `total` as the sum of all elements in `derived`.
2. Return whether `total % 2 == 0`.

::tabs-start

```python
class Solution:
    def doesValidArrayExist(self, derived: List[int]) -> bool:
        return sum(derived) % 2 == 0
```

```java
public class Solution {
    public boolean doesValidArrayExist(int[] derived) {
        int total = 0;
        for (int num : derived) {
            total += num;
        }
        return total % 2 == 0;
    }
}
```

```cpp
class Solution {
public:
    bool doesValidArrayExist(vector<int>& derived) {
        int total = 0;
        for (int num : derived) {
            total += num;
        }
        return total % 2 == 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived) {
        let total = 0;
        for (const num of derived) {
            total += num;
        }
        return total % 2 === 0;
    }
}
```

```csharp
public class Solution {
    public bool DoesValidArrayExist(int[] derived) {
        int total = 0;
        foreach (int num in derived) {
            total += num;
        }
        return total % 2 == 0;
    }
}
```

```go
func doesValidArrayExist(derived []int) bool {
    total := 0
    for _, num := range derived {
        total += num
    }
    return total%2 == 0
}
```

```kotlin
class Solution {
    fun doesValidArrayExist(derived: IntArray): Boolean {
        var total = 0
        for (num in derived) {
            total += num
        }
        return total % 2 == 0
    }
}
```

```swift
class Solution {
    func doesValidArrayExist(_ derived: [Int]) -> Bool {
        var total = 0
        for num in derived {
            total += num
        }
        return total % 2 == 0
    }
}
```

```rust
impl Solution {
    pub fn does_valid_array_exist(derived: Vec<i32>) -> bool {
        let total: i32 = derived.iter().sum();
        total % 2 == 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} derived
     * @return {boolean}
     */
    doesValidArrayExist(derived: number[]): boolean {
        let total = 0;
        for (const num of derived) {
            total += num;
        }
        return total % 2 === 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `derived`.

---

## Common Pitfalls

### Forgetting the Wrap-Around Condition

When reconstructing `original` from `derived[0..n - 2]`, the first $n - 1$ equations can always be satisfied regardless of `derived`. The only constraint that can fail is the circular edge `original[n - 1] ^ original[0] == derived[n - 1]`. Skipping this check makes every input return `true`.

### Handling Single-Element Arrays Incorrectly

When `n == 1`, the wrap-around formula gives `derived[0] = original[0] ^ original[0] = 0`. A loop that assumes `n >= 2` or tries to access `original[1]` will crash or misreport `derived = [1]` as valid. Always verify that `derived = [0]` returns `true` and `derived = [1]` returns `false`.
