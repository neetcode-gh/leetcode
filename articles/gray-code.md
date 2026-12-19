## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation** - Shifting, OR-ing and XOR-ing bits to build and compare binary numbers
- **Binary Representation** - Understanding how an integer maps to a string of bits so "differs in exactly one bit" makes sense
- **Iteration and Arrays** - Building a list step by step, including reading it in reverse order

---

## 1. Reflect and Prefix

### Intuition

Start with the 0-bit Gray code, which is just `[0]`. Suppose we already have a valid sequence for `k` bits. To get `k + 1` bits, write the old sequence again in reverse order and set the new top bit (`1 << k`) on every number of the reversed copy.

Why does this work? Inside the first half, adjacent numbers are unchanged, so they still differ in one bit. Inside the second half they also differ in one bit, because the same top bit was added to both. At the seam, the last number of the first half and the first number of the second half have the same lower bits (the reversed copy starts with the old last number), so they differ only in the new top bit. Finally, the last number of the whole sequence is the old `0` with the top bit set, which differs from the first number `0` in exactly one bit, so the wrap-around holds too.

### Algorithm

1. Initialize `res = [0]`.
2. For each bit `i` from `0` to `n - 1`:
    - Walk `j` from the last index of `res` down to `0`.
    - Append `res[j] | (1 << i)` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def grayCode(self, n: int) -> List[int]:
        res = [0]

        for i in range(n):
            for j in range(len(res) - 1, -1, -1):
                res.append(res[j] | (1 << i))

        return res
```

```java
public class Solution {
    public List<Integer> grayCode(int n) {
        List<Integer> res = new ArrayList<>();
        res.add(0);

        for (int i = 0; i < n; i++) {
            for (int j = res.size() - 1; j >= 0; j--) {
                res.add(res.get(j) | (1 << i));
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> res = {0};

        for (int i = 0; i < n; i++) {
            for (int j = (int)res.size() - 1; j >= 0; j--) {
                res.push_back(res[j] | (1 << i));
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    grayCode(n) {
        const res = [0];

        for (let i = 0; i < n; i++) {
            for (let j = res.length - 1; j >= 0; j--) {
                res.push(res[j] | (1 << i));
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> GrayCode(int n) {
        List<int> res = new List<int> { 0 };

        for (int i = 0; i < n; i++) {
            for (int j = res.Count - 1; j >= 0; j--) {
                res.Add(res[j] | (1 << i));
            }
        }

        return res;
    }
}
```

```go
func grayCode(n int) []int {
    res := []int{0}

    for i := 0; i < n; i++ {
        for j := len(res) - 1; j >= 0; j-- {
            res = append(res, res[j]|(1<<i))
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun grayCode(n: Int): List<Int> {
        val res = mutableListOf(0)

        for (i in 0 until n) {
            for (j in res.size - 1 downTo 0) {
                res.add(res[j] or (1 shl i))
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func grayCode(_ n: Int) -> [Int] {
        var res = [0]

        for i in 0..<n {
            for j in stride(from: res.count - 1, through: 0, by: -1) {
                res.append(res[j] | (1 << i))
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn gray_code(n: i32) -> Vec<i32> {
        let mut res = vec![0];

        for i in 0..n {
            for j in (0..res.len()).rev() {
                res.push(res[j] | (1 << i));
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    grayCode(n: number): number[] {
        const res: number[] = [0];

        for (let i = 0; i < n; i++) {
            for (let j = res.length - 1; j >= 0; j--) {
                res.push(res[j] | (1 << i));
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(2^n)$ for the output list.

> Where $n$ is the number of bits.

---

## 2. Binary to Gray Formula

### Intuition

Instead of building the sequence from smaller ones, we can compute the `i`-th element directly. The standard conversion from a binary counter to Gray code is `i ^ (i >> 1)`: each output bit is the XOR of the matching bit of `i` and the bit just above it.

Counting from `i` to `i + 1` changes a run of trailing ones to zeros and flips the next zero to one. After XOR-ing with the shifted copy, only the bit at the position of that flipped zero ends up different, so consecutive values differ in exactly one bit. The sequence starts at `0 ^ 0 = 0`, and the last value, `(2^n - 1) ^ (2^(n-1) - 1) = 2^(n-1)`, has a single set bit, so it differs from `0` in one bit as well. Applying this to every `i` from `0` to `2^n - 1` gives a valid answer.

### Algorithm

1. Create a list `res` of size `2^n`.
2. For each `i` from `0` to `2^n - 1`:
    - Set `res[i] = i ^ (i >> 1)`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def grayCode(self, n: int) -> List[int]:
        return [i ^ (i >> 1) for i in range(1 << n)]
```

```java
public class Solution {
    public List<Integer> grayCode(int n) {
        List<Integer> res = new ArrayList<>();

        for (int i = 0; i < (1 << n); i++) {
            res.add(i ^ (i >> 1));
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> grayCode(int n) {
        vector<int> res;

        for (int i = 0; i < (1 << n); i++) {
            res.push_back(i ^ (i >> 1));
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    grayCode(n) {
        const res = [];

        for (let i = 0; i < (1 << n); i++) {
            res.push(i ^ (i >> 1));
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> GrayCode(int n) {
        List<int> res = new List<int>();

        for (int i = 0; i < (1 << n); i++) {
            res.Add(i ^ (i >> 1));
        }

        return res;
    }
}
```

```go
func grayCode(n int) []int {
    res := make([]int, 0, 1<<n)

    for i := 0; i < (1 << n); i++ {
        res = append(res, i^(i>>1))
    }

    return res
}
```

```kotlin
class Solution {
    fun grayCode(n: Int): List<Int> {
        val res = mutableListOf<Int>()

        for (i in 0 until (1 shl n)) {
            res.add(i xor (i shr 1))
        }

        return res
    }
}
```

```swift
class Solution {
    func grayCode(_ n: Int) -> [Int] {
        var res = [Int]()

        for i in 0..<(1 << n) {
            res.append(i ^ (i >> 1))
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn gray_code(n: i32) -> Vec<i32> {
        let mut res = Vec::with_capacity(1 << n);

        for i in 0..(1 << n) {
            res.push(i ^ (i >> 1));
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    grayCode(n: number): number[] {
        const res: number[] = [];

        for (let i = 0; i < (1 << n); i++) {
            res.push(i ^ (i >> 1));
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(2^n)$ for the output list.

> Where $n$ is the number of bits.

---

## Common Pitfalls

### Forgetting to Reverse the Copy

Appending the old sequence in the same order with the new bit set breaks the seam: the last old number and the first new number would differ in the new bit and in every bit that distinguishes the old first and last numbers. The copy must be walked backward so the seam differs only in the new top bit.

### Iterating Over a List While It Grows

In the reflect approach, `res` grows during the inner loop. Starting `j` at the current last index and walking down is safe, but looping `while j < res.size()` or re-reading the size each step can include newly added elements and produce duplicates. Fix the starting index before the loop begins.

### Ignoring the Wrap-Around Requirement

Adjacent numbers differing in one bit is not enough: the last number must also differ from `0` in exactly one bit. Sequences built by listing neighbors greedily can get stuck or end far from `0`. Both approaches here satisfy the wrap-around by construction, since the last number is always a single set bit `1 << (n - 1)`.
