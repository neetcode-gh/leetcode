## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Frequency Counting** - Compressing an array with a small value range into a frequency table to avoid iterating over all index combinations
- **Combinatorics & Permutations** - Counting ordered index triples with distinct indices when values may repeat
- **Modular Arithmetic & Divisibility** - Checking divisibility conditions and iterating over multiples of a divisor

---

## 1. Frequency Counting (Ordered Value Triples)

### Intuition

The array `nums` can have up to $10^5$ elements, so iterating over all $O(n^3)$ index triples `(i, j, k)` will time out. However, every value satisfies $1 \le \text{nums}[i] \le 100$.

Instead of iterating over indices, we can count how many times each value appears in `nums`, then iterate over all ordered triples of values `(a, b, c)` in `[1, 100]`. If `s = a + b + c` is divisible by exactly one of `a`, `b`, or `c`, we compute how many ordered triples of distinct indices `(i, j, k)` map to `(a, b, c)`:

- Pick an index for `a` in `freq[a]` ways.
- Pick a different index for `b` in `freq[b] - (a == b)` ways.
- Pick a third distinct index for `c` in `freq[c] - (a == c) - (b == c)` ways.

### Algorithm

1. Build a frequency array `freq` of size `101` storing the count of each value in `nums`.
2. Initialize `res = 0` using a 64-bit integer.
3. For every `a` from `1` to `100` with `freq[a] > 0`:
    - For every `b` from `1` to `100` with `freq[b] > 0`:
        - For every `c` from `1` to `100` with `freq[c] > 0`:
            - Compute `s = a + b + c`.
            - Count how many of `a`, `b`, `c` divide `s`.
            - If the count equals `1`, add `freq[a] * (freq[b] - (a == b)) * (freq[c] - (a == c) - (b == c))` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def singleDivisorTriplet(self, nums: List[int]) -> int:
        freq = [0] * 101
        for x in nums:
            freq[x] += 1

        values = [x for x in range(1, 101) if freq[x] > 0]
        res = 0

        for a in values:
            for b in values:
                for c in values:
                    s = a + b + c
                    if (s % a == 0) + (s % b == 0) + (s % c == 0) == 1:
                        res += freq[a] * (freq[b] - (a == b)) * (freq[c] - (a == c) - (b == c))

        return res
```

```java
class Solution {
    public long singleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        for (int x : nums) {
            freq[x]++;
        }

        long res = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = 1; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = 1; c <= 100; c++) {
                    if (freq[c] == 0) continue;
                    int s = a + b + c;
                    int divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0);
                    if (divisors == 1) {
                        long fb = freq[b] - (a == b ? 1 : 0);
                        long fc = freq[c] - (a == c ? 1 : 0) - (b == c ? 1 : 0);
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long singleDivisorTriplet(vector<int>& nums) {
        long long freq[101] = {};
        for (int x : nums) {
            freq[x]++;
        }

        long long res = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = 1; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = 1; c <= 100; c++) {
                    if (freq[c] == 0) continue;
                    int s = a + b + c;
                    if ((s % a == 0) + (s % b == 0) + (s % c == 0) == 1) {
                        long long fb = freq[b] - (a == b);
                        long long fc = freq[c] - (a == c) - (b == c);
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums) {
        const freq = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        const values = [];
        for (let x = 1; x <= 100; x++) {
            if (freq[x] > 0) {
                values.push(x);
            }
        }

        let res = 0;
        for (const a of values) {
            for (const b of values) {
                for (const c of values) {
                    const s = a + b + c;
                    const divisors =
                        (s % a === 0 ? 1 : 0) +
                        (s % b === 0 ? 1 : 0) +
                        (s % c === 0 ? 1 : 0);
                    if (divisors === 1) {
                        const fb = freq[b] - (a === b ? 1 : 0);
                        const fc =
                            freq[c] - (a === c ? 1 : 0) - (b === c ? 1 : 0);
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long SingleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        foreach (int x in nums) {
            freq[x]++;
        }

        long res = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = 1; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = 1; c <= 100; c++) {
                    if (freq[c] == 0) continue;
                    int s = a + b + c;
                    int divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0);
                    if (divisors == 1) {
                        long fb = freq[b] - (a == b ? 1 : 0);
                        long fc = freq[c] - (a == c ? 1 : 0) - (b == c ? 1 : 0);
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func singleDivisorTriplet(nums []int) int64 {
    var freq [101]int64
    for _, x := range nums {
        freq[x]++
    }

    var res int64
    for a := 1; a <= 100; a++ {
        if freq[a] == 0 {
            continue
        }
        for b := 1; b <= 100; b++ {
            if freq[b] == 0 {
                continue
            }
            for c := 1; c <= 100; c++ {
                if freq[c] == 0 {
                    continue
                }
                s := a + b + c
                divisors := 0
                if s%a == 0 {
                    divisors++
                }
                if s%b == 0 {
                    divisors++
                }
                if s%c == 0 {
                    divisors++
                }
                if divisors == 1 {
                    fb, fc := freq[b], freq[c]
                    if a == b {
                        fb--
                    }
                    if a == c {
                        fc--
                    }
                    if b == c {
                        fc--
                    }
                    res += freq[a] * fb * fc
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun singleDivisorTriplet(nums: IntArray): Long {
        val freq = LongArray(101)
        for (x in nums) {
            freq[x]++
        }

        val values = (1..100).filter { freq[it] > 0 }
        var res = 0L

        for (a in values) {
            for (b in values) {
                for (c in values) {
                    val s = a + b + c
                    val divisors = (if (s % a == 0) 1 else 0) +
                        (if (s % b == 0) 1 else 0) +
                        (if (s % c == 0) 1 else 0)
                    if (divisors == 1) {
                        val fb = freq[b] - if (a == b) 1 else 0
                        val fc = freq[c] - (if (a == c) 1 else 0) - (if (b == c) 1 else 0)
                        res += freq[a] * fb * fc
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func singleDivisorTriplet(_ nums: [Int]) -> Int {
        var freq = Array(repeating: 0, count: 101)
        for x in nums {
            freq[x] += 1
        }

        let values = (1...100).filter { freq[$0] > 0 }
        var res = 0

        for a in values {
            for b in values {
                for c in values {
                    let s = a + b + c
                    let divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0)
                    if divisors == 1 {
                        let fb = freq[b] - (a == b ? 1 : 0)
                        let fc = freq[c] - (a == c ? 1 : 0) - (b == c ? 1 : 0)
                        res += freq[a] * fb * fc
                    }
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn single_divisor_triplet(nums: Vec<i32>) -> i64 {
        let mut freq = [0i64; 101];
        for x in nums {
            freq[x as usize] += 1;
        }

        let mut res = 0i64;
        for a in 1..=100 {
            if freq[a] == 0 {
                continue;
            }
            for b in 1..=100 {
                if freq[b] == 0 {
                    continue;
                }
                for c in 1..=100 {
                    if freq[c] == 0 {
                        continue;
                    }
                    let s = a + b + c;
                    let divisors = (s % a == 0) as i32
                        + (s % b == 0) as i32
                        + (s % c == 0) as i32;
                    if divisors == 1 {
                        let fb = freq[b] - (a == b) as i64;
                        let fc = freq[c] - (a == c) as i64 - (b == c) as i64;
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums: number[]): number {
        const freq: number[] = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        const values: number[] = [];
        for (let x = 1; x <= 100; x++) {
            if (freq[x] > 0) {
                values.push(x);
            }
        }

        let res = 0;
        for (const a of values) {
            for (const b of values) {
                for (const c of values) {
                    const s = a + b + c;
                    const divisors =
                        (s % a === 0 ? 1 : 0) +
                        (s % b === 0 ? 1 : 0) +
                        (s % c === 0 ? 1 : 0);
                    if (divisors === 1) {
                        const fb = freq[b] - (a === b ? 1 : 0);
                        const fc =
                            freq[c] - (a === c ? 1 : 0) - (b === c ? 1 : 0);
                        res += freq[a] * fb * fc;
                    }
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M^3)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M = 100$ is the maximum possible value in `nums`.

---

## 2. Frequency Counting with Combinatorics (Unordered Value Triples)

### Intuition

Checking every permutation of `(a, b, c)` repeats the exact same sum and divisibility check up to $6$ times. Since any valid unordered set of three distinct indices `{i, j, k}` can be arranged into $3! = 6$ ordered triples, we only need to iterate over non-decreasing value triples $a \le b \le c$.

Moreover, if $a = b = c$, the sum is $3a$, which is divisible by all three entries and can never qualify. So every valid triple falls into one of three disjoint cases:
- $a < b < c$: `freq[a] * freq[b] * freq[c]` unordered index sets.
- $a = b < c$: `freq[a] * (freq[a] - 1) / 2 * freq[c]` unordered index sets.
- $a < b = c$: `freq[a] * freq[b] * (freq[b] - 1) / 2` unordered index sets.

Summing these counts and multiplying by `6` cuts the number of loop iterations by nearly a factor of $6$.

### Algorithm

1. Build a frequency array `freq` of size `101`.
2. Initialize `unordered = 0` (64-bit integer).
3. Iterate `a` from `1` to `100` (`freq[a] > 0`), `b` from `a` to `100` (`freq[b] > 0`), and `c` from `b` to `100` (`freq[c] > 0`):
    - Skip if `a == c` (since `a == b == c` always has 3 divisors).
    - Compute `s = a + b + c` and verify that exactly one of `a`, `b`, `c` divides `s`.
    - Add the corresponding unordered combination count to `unordered`.
4. Return `unordered * 6`.

::tabs-start

```python
class Solution:
    def singleDivisorTriplet(self, nums: List[int]) -> int:
        freq = [0] * 101
        for x in nums:
            freq[x] += 1

        unordered = 0
        for a in range(1, 101):
            if freq[a] == 0:
                continue
            for b in range(a, 101):
                if freq[b] == 0:
                    continue
                for c in range(b, 101):
                    if freq[c] == 0 or a == c:
                        continue
                    s = a + b + c
                    if (s % a == 0) + (s % b == 0) + (s % c == 0) == 1:
                        if a == b:
                            unordered += freq[a] * (freq[a] - 1) // 2 * freq[c]
                        elif b == c:
                            unordered += freq[a] * freq[b] * (freq[b] - 1) // 2
                        else:
                            unordered += freq[a] * freq[b] * freq[c]

        return unordered * 6
```

```java
class Solution {
    public long singleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        for (int x : nums) {
            freq[x]++;
        }

        long unordered = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = a; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = b; c <= 100; c++) {
                    if (freq[c] == 0 || a == c) continue;
                    int s = a + b + c;
                    int divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0);
                    if (divisors == 1) {
                        if (a == b) {
                            unordered += freq[a] * (freq[a] - 1) / 2 * freq[c];
                        } else if (b == c) {
                            unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        return unordered * 6;
    }
}
```

```cpp
class Solution {
public:
    long long singleDivisorTriplet(vector<int>& nums) {
        long long freq[101] = {};
        for (int x : nums) {
            freq[x]++;
        }

        long long unordered = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = a; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = b; c <= 100; c++) {
                    if (freq[c] == 0 || a == c) continue;
                    int s = a + b + c;
                    if ((s % a == 0) + (s % b == 0) + (s % c == 0) == 1) {
                        if (a == b) {
                            unordered += freq[a] * (freq[a] - 1) / 2 * freq[c];
                        } else if (b == c) {
                            unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        return unordered * 6;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums) {
        const freq = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        let unordered = 0;
        for (let a = 1; a <= 100; a++) {
            if (freq[a] === 0) continue;
            for (let b = a; b <= 100; b++) {
                if (freq[b] === 0) continue;
                for (let c = b; c <= 100; c++) {
                    if (freq[c] === 0 || a === c) continue;
                    const s = a + b + c;
                    const divisors =
                        (s % a === 0 ? 1 : 0) +
                        (s % b === 0 ? 1 : 0) +
                        (s % c === 0 ? 1 : 0);
                    if (divisors === 1) {
                        if (a === b) {
                            unordered += ((freq[a] * (freq[a] - 1)) / 2) * freq[c];
                        } else if (b === c) {
                            unordered += freq[a] * ((freq[b] * (freq[b] - 1)) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        return unordered * 6;
    }
}
```

```csharp
public class Solution {
    public long SingleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        foreach (int x in nums) {
            freq[x]++;
        }

        long unordered = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int b = a; b <= 100; b++) {
                if (freq[b] == 0) continue;
                for (int c = b; c <= 100; c++) {
                    if (freq[c] == 0 || a == c) continue;
                    int s = a + b + c;
                    int divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0);
                    if (divisors == 1) {
                        if (a == b) {
                            unordered += freq[a] * (freq[a] - 1) / 2 * freq[c];
                        } else if (b == c) {
                            unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        return unordered * 6;
    }
}
```

```go
func singleDivisorTriplet(nums []int) int64 {
    var freq [101]int64
    for _, x := range nums {
        freq[x]++
    }

    var unordered int64
    for a := 1; a <= 100; a++ {
        if freq[a] == 0 {
            continue
        }
        for b := a; b <= 100; b++ {
            if freq[b] == 0 {
                continue
            }
            for c := b; c <= 100; c++ {
                if freq[c] == 0 || a == c {
                    continue
                }
                s := a + b + c
                divisors := 0
                if s%a == 0 {
                    divisors++
                }
                if s%b == 0 {
                    divisors++
                }
                if s%c == 0 {
                    divisors++
                }
                if divisors == 1 {
                    if a == b {
                        unordered += freq[a] * (freq[a] - 1) / 2 * freq[c]
                    } else if b == c {
                        unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2)
                    } else {
                        unordered += freq[a] * freq[b] * freq[c]
                    }
                }
            }
        }
    }
    return unordered * 6
}
```

```kotlin
class Solution {
    fun singleDivisorTriplet(nums: IntArray): Long {
        val freq = LongArray(101)
        for (x in nums) {
            freq[x]++
        }

        var unordered = 0L
        for (a in 1..100) {
            if (freq[a] == 0L) continue
            for (b in a..100) {
                if (freq[b] == 0L) continue
                for (c in b..100) {
                    if (freq[c] == 0L || a == c) continue
                    val s = a + b + c
                    val divisors = (if (s % a == 0) 1 else 0) +
                        (if (s % b == 0) 1 else 0) +
                        (if (s % c == 0) 1 else 0)
                    if (divisors == 1) {
                        unordered += when {
                            a == b -> freq[a] * (freq[a] - 1) / 2 * freq[c]
                            b == c -> freq[a] * (freq[b] * (freq[b] - 1) / 2)
                            else -> freq[a] * freq[b] * freq[c]
                        }
                    }
                }
            }
        }
        return unordered * 6
    }
}
```

```swift
class Solution {
    func singleDivisorTriplet(_ nums: [Int]) -> Int {
        var freq = Array(repeating: 0, count: 101)
        for x in nums {
            freq[x] += 1
        }

        var unordered = 0
        for a in 1...100 {
            if freq[a] == 0 { continue }
            for b in a...100 {
                if freq[b] == 0 { continue }
                for c in b...100 {
                    if freq[c] == 0 || a == c { continue }
                    let s = a + b + c
                    let divisors = (s % a == 0 ? 1 : 0)
                        + (s % b == 0 ? 1 : 0)
                        + (s % c == 0 ? 1 : 0)
                    if divisors == 1 {
                        if a == b {
                            unordered += freq[a] * (freq[a] - 1) / 2 * freq[c]
                        } else if b == c {
                            unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2)
                        } else {
                            unordered += freq[a] * freq[b] * freq[c]
                        }
                    }
                }
            }
        }
        return unordered * 6
    }
}
```

```rust
impl Solution {
    pub fn single_divisor_triplet(nums: Vec<i32>) -> i64 {
        let mut freq = [0i64; 101];
        for x in nums {
            freq[x as usize] += 1;
        }

        let mut unordered = 0i64;
        for a in 1..=100 {
            if freq[a] == 0 {
                continue;
            }
            for b in a..=100 {
                if freq[b] == 0 {
                    continue;
                }
                for c in b..=100 {
                    if freq[c] == 0 || a == c {
                        continue;
                    }
                    let s = a + b + c;
                    let divisors = (s % a == 0) as i32
                        + (s % b == 0) as i32
                        + (s % c == 0) as i32;
                    if divisors == 1 {
                        if a == b {
                            unordered += freq[a] * (freq[a] - 1) / 2 * freq[c];
                        } else if b == c {
                            unordered += freq[a] * (freq[b] * (freq[b] - 1) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        unordered * 6
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums: number[]): number {
        const freq: number[] = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        let unordered = 0;
        for (let a = 1; a <= 100; a++) {
            if (freq[a] === 0) continue;
            for (let b = a; b <= 100; b++) {
                if (freq[b] === 0) continue;
                for (let c = b; c <= 100; c++) {
                    if (freq[c] === 0 || a === c) continue;
                    const s = a + b + c;
                    const divisors =
                        (s % a === 0 ? 1 : 0) +
                        (s % b === 0 ? 1 : 0) +
                        (s % c === 0 ? 1 : 0);
                    if (divisors === 1) {
                        if (a === b) {
                            unordered += ((freq[a] * (freq[a] - 1)) / 2) * freq[c];
                        } else if (b === c) {
                            unordered += freq[a] * ((freq[b] * (freq[b] - 1)) / 2);
                        } else {
                            unordered += freq[a] * freq[b] * freq[c];
                        }
                    }
                }
            }
        }
        return unordered * 6;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M^3)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M = 100$ is the maximum possible value in `nums`. Iterating over unordered triples reduces the inner loop iterations by roughly a factor of $6$.

---

## 3. Enumerate Divisor and Multiple Sums

### Intuition

Every qualifying ordered triple `(i, j, k)` has a unique position whose value divides the total sum `s`. By symmetry across the three positions, we can count only the ordered triples where the first entry `a = nums[i]` divides `s` while `b = nums[j]` and `c = nums[k]` do not, then multiply the total by `3`.

Once `a` is fixed, `s` must be a multiple of `a` in the range `[2a, a + 200]`. By the harmonic series, the total number of `(a, s)` pairs across all $a \in [1, M]$ is only $O(M \log M)$. For each `(a, s)`, fixing `b` uniquely determines `c = s - a - b`, and because `a` divides `s` while neither `b` nor `c` does, `a` is automatically distinct from both `b` and `c`.

### Algorithm

1. Build a frequency array `freq` of size `101`.
2. Initialize `ways = 0` (64-bit integer).
3. For each `a` from `1` to `100` with `freq[a] > 0`:
    - Iterate `s` over multiples of `a` starting at `2 * a` up to `a + 200`:
        - Let `rem = s - a`.
        - Iterate `b` from `max(1, rem - 100)` to `min(100, rem - 1)`:
            - Set `c = rem - b`.
            - If `freq[b] == 0` or `freq[c] == 0` or `s % b == 0` or `s % c == 0`, continue.
            - Add `freq[a] * freq[b] * (freq[c] - (b == c))` to `ways`.
4. Return `ways * 3`.

::tabs-start

```python
class Solution:
    def singleDivisorTriplet(self, nums: List[int]) -> int:
        freq = [0] * 101
        for x in nums:
            freq[x] += 1

        ways = 0
        for a in range(1, 101):
            if freq[a] == 0:
                continue
            for s in range(2 * a, a + 201, a):
                rem = s - a
                low = max(1, rem - 100)
                high = min(100, rem - 1)
                for b in range(low, high + 1):
                    c = rem - b
                    if freq[b] == 0 or freq[c] == 0 or s % b == 0 or s % c == 0:
                        continue
                    ways += freq[a] * freq[b] * (freq[c] - (b == c))

        return ways * 3
```

```java
class Solution {
    public long singleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        for (int x : nums) {
            freq[x]++;
        }

        long ways = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int s = 2 * a; s <= a + 200; s += a) {
                int rem = s - a;
                int low = Math.max(1, rem - 100);
                int high = Math.min(100, rem - 1);
                for (int b = low; b <= high; b++) {
                    int c = rem - b;
                    if (freq[b] == 0 || freq[c] == 0 || s % b == 0 || s % c == 0) {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b == c ? 1 : 0));
                }
            }
        }
        return ways * 3;
    }
}
```

```cpp
class Solution {
public:
    long long singleDivisorTriplet(vector<int>& nums) {
        long long freq[101] = {};
        for (int x : nums) {
            freq[x]++;
        }

        long long ways = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int s = 2 * a; s <= a + 200; s += a) {
                int rem = s - a;
                int low = max(1, rem - 100);
                int high = min(100, rem - 1);
                for (int b = low; b <= high; b++) {
                    int c = rem - b;
                    if (freq[b] == 0 || freq[c] == 0 || s % b == 0 || s % c == 0) {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b == c));
                }
            }
        }
        return ways * 3;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums) {
        const freq = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        let ways = 0;
        for (let a = 1; a <= 100; a++) {
            if (freq[a] === 0) continue;
            for (let s = 2 * a; s <= a + 200; s += a) {
                const rem = s - a;
                const low = Math.max(1, rem - 100);
                const high = Math.min(100, rem - 1);
                for (let b = low; b <= high; b++) {
                    const c = rem - b;
                    if (
                        freq[b] === 0 ||
                        freq[c] === 0 ||
                        s % b === 0 ||
                        s % c === 0
                    ) {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b === c ? 1 : 0));
                }
            }
        }
        return ways * 3;
    }
}
```

```csharp
public class Solution {
    public long SingleDivisorTriplet(int[] nums) {
        long[] freq = new long[101];
        foreach (int x in nums) {
            freq[x]++;
        }

        long ways = 0;
        for (int a = 1; a <= 100; a++) {
            if (freq[a] == 0) continue;
            for (int s = 2 * a; s <= a + 200; s += a) {
                int rem = s - a;
                int low = Math.Max(1, rem - 100);
                int high = Math.Min(100, rem - 1);
                for (int b = low; b <= high; b++) {
                    int c = rem - b;
                    if (freq[b] == 0 || freq[c] == 0 || s % b == 0 || s % c == 0) {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b == c ? 1 : 0));
                }
            }
        }
        return ways * 3;
    }
}
```

```go
func singleDivisorTriplet(nums []int) int64 {
    var freq [101]int64
    for _, x := range nums {
        freq[x]++
    }

    var ways int64
    for a := 1; a <= 100; a++ {
        if freq[a] == 0 {
            continue
        }
        for s := 2 * a; s <= a+200; s += a {
            rem := s - a
            low := 1
            if rem-100 > low {
                low = rem - 100
            }
            high := 100
            if rem-1 < high {
                high = rem - 1
            }
            for b := low; b <= high; b++ {
                c := rem - b
                if freq[b] == 0 || freq[c] == 0 || s%b == 0 || s%c == 0 {
                    continue
                }
                fc := freq[c]
                if b == c {
                    fc--
                }
                ways += freq[a] * freq[b] * fc
            }
        }
    }
    return ways * 3
}
```

```kotlin
class Solution {
    fun singleDivisorTriplet(nums: IntArray): Long {
        val freq = LongArray(101)
        for (x in nums) {
            freq[x]++
        }

        var ways = 0L
        for (a in 1..100) {
            if (freq[a] == 0L) continue
            var s = 2 * a
            while (s <= a + 200) {
                val rem = s - a
                val low = maxOf(1, rem - 100)
                val high = minOf(100, rem - 1)
                for (b in low..high) {
                    val c = rem - b
                    if (freq[b] == 0L || freq[c] == 0L || s % b == 0 || s % c == 0) {
                        continue
                    }
                    ways += freq[a] * freq[b] * (freq[c] - if (b == c) 1 else 0)
                }
                s += a
            }
        }
        return ways * 3
    }
}
```

```swift
class Solution {
    func singleDivisorTriplet(_ nums: [Int]) -> Int {
        var freq = Array(repeating: 0, count: 101)
        for x in nums {
            freq[x] += 1
        }

        var ways = 0
        for a in 1...100 {
            if freq[a] == 0 { continue }
            var s = 2 * a
            while s <= a + 200 {
                let rem = s - a
                let low = max(1, rem - 100)
                let high = min(100, rem - 1)
                if low <= high {
                    for b in low...high {
                        let c = rem - b
                        if freq[b] == 0 || freq[c] == 0 || s % b == 0 || s % c == 0 {
                            continue
                        }
                        ways += freq[a] * freq[b] * (freq[c] - (b == c ? 1 : 0))
                    }
                }
                s += a
            }
        }
        return ways * 3
    }
}
```

```rust
impl Solution {
    pub fn single_divisor_triplet(nums: Vec<i32>) -> i64 {
        let mut freq = [0i64; 101];
        for x in nums {
            freq[x as usize] += 1;
        }

        let mut ways = 0i64;
        for a in 1..=100 {
            if freq[a] == 0 {
                continue;
            }
            let mut s = 2 * a;
            while s <= a + 200 {
                let rem = s - a;
                let low = 1.max(rem.saturating_sub(100));
                let high = 100.min(rem - 1);
                for b in low..=high {
                    let c = rem - b;
                    if freq[b] == 0 || freq[c] == 0 || s % b == 0 || s % c == 0 {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b == c) as i64);
                }
                s += a;
            }
        }
        ways * 3
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    singleDivisorTriplet(nums: number[]): number {
        const freq: number[] = new Array(101).fill(0);
        for (const x of nums) {
            freq[x]++;
        }

        let ways = 0;
        for (let a = 1; a <= 100; a++) {
            if (freq[a] === 0) continue;
            for (let s = 2 * a; s <= a + 200; s += a) {
                const rem = s - a;
                const low = Math.max(1, rem - 100);
                const high = Math.min(100, rem - 1);
                for (let b = low; b <= high; b++) {
                    const c = rem - b;
                    if (
                        freq[b] === 0 ||
                        freq[c] === 0 ||
                        s % b === 0 ||
                        s % c === 0
                    ) {
                        continue;
                    }
                    ways += freq[a] * freq[b] * (freq[c] - (b === c ? 1 : 0));
                }
            }
        }
        return ways * 3;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M^2 \log M)$
- Space complexity: $O(M)$

> Where $n$ is the length of `nums` and $M = 100$ is the maximum possible value in `nums`. For each divisor `a`, there are at most $2M / a$ candidate sums `s`, and summing $2M / a$ over $a \in [1, M]$ yields $O(M \log M)$ pairs, each taking $O(M)$ work to scan `b`.

---

## Common Pitfalls

### 32-Bit Integer Overflow When Multiplying Frequencies

When `nums.length` reaches $10^5$, the product `freq[a] * freq[b] * freq[c]` can reach roughly $3.7 \times 10^{13}$, and multiplying by `6` reaches over $2.2 \times 10^{14}$. Storing frequencies as 32-bit `int` values and multiplying them before casting to `long`/`int64` will overflow in Java, C++, C#, Go, Kotlin, and Rust. Always store the frequency table itself as 64-bit integers.

### Testing Divisibility Only on Distinct Values Instead of Each Entry

If two selected elements have the same value (such as `[1, 2, 2]` with sum `5` or `[2, 2, 4]` with sum `8`), each occurrence must be tested separately. For `[2, 2, 4]`, the sum `8` is divisible by the first `2`, the second `2`, and `4` (three divisors, not two), whereas for `[2, 2, 1]` the sum `5` is divisible only by `1`. Deduplicating `(a, b, c)` before counting divisors causes repeated values to be under-counted.

### Forgetting That Indices Must Be Distinct

When two positions share the same value (such as `b == c`), picking the same index twice is invalid. You must subtract `1` from the available frequency (`freq[b] * (freq[b] - 1)`) rather than using `freq[b] * freq[b]`.
