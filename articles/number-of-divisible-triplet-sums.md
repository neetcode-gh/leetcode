## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - Using the identity $(a + b + c) \bmod d = ((a \bmod d) + (b \bmod d) + (c \bmod d)) \bmod d$ to find complementary remainders.
- **Hash Maps / Frequency Counting** - Recording counts of previously seen remainders for $O(1)$ lookups.
- **Reducing Nested Loops by Fixing an Index** - Eliminating one loop by iterating over pairs `(j, k)` while querying elements at earlier indices `i < j`.
- **Integer Overflow Handling** - Using 64-bit integer types when summing large array values up to $10^9$.

---

## 1. Brute Force

### Intuition

The most direct approach is to check every strictly increasing index triple $(i, j, k)$ with $0 \le i < j < k < n$ and count how many have a sum divisible by `d`. Since each element can be up to $10^9$, the sum of three elements can reach $3 \times 10^9$, so languages with 32-bit signed `int` cast to a 64-bit integer before computing the remainder modulo `d`.

### Algorithm

1. Initialize `n = len(nums)` and `res = 0`.
2. Use three nested loops over `i` in `[0, n - 1]`, `j` in `[i + 1, n - 1]`, and `k` in `[j + 1, n - 1]`.
3. If `(nums[i] + nums[j] + nums[k]) % d == 0` (using 64-bit addition where necessary), increment `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def divisibleTripletCount(self, nums: List[int], d: int) -> int:
        n = len(nums)
        res = 0
        for i in range(n):
            for j in range(i + 1, n):
                for k in range(j + 1, n):
                    if (nums[i] + nums[j] + nums[k]) % d == 0:
                        res += 1
        return res
```

```java
public class Solution {
    public int divisibleTripletCount(int[] nums, int d) {
        int n = nums.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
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
    int divisibleTripletCount(vector<int>& nums, int d) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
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
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums, d) {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    if ((nums[i] + nums[j] + nums[k]) % d === 0) {
                        res++;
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
    public int DivisibleTripletCount(int[] nums, int d) {
        int n = nums.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func divisibleTripletCount(nums []int, d int) int {
    n := len(nums)
    res := 0
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            for k := j + 1; k < n; k++ {
                if (nums[i]+nums[j]+nums[k])%d == 0 {
                    res++
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun divisibleTripletCount(nums: IntArray, d: Int): Int {
        val n = nums.size
        var res = 0
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                for (k in j + 1 until n) {
                    if ((nums[i].toLong() + nums[j] + nums[k]) % d == 0L) {
                        res++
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
    func divisibleTripletCount(_ nums: [Int], _ d: Int) -> Int {
        let n = nums.count
        var res = 0
        for i in 0..<n {
            for j in (i + 1)..<n {
                for k in (j + 1)..<n {
                    if (nums[i] + nums[j] + nums[k]) % d == 0 {
                        res += 1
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
    pub fn divisible_triplet_count(nums: Vec<i32>, d: i32) -> i32 {
        let n = nums.len();
        let d = d as i64;
        let mut res = 0;
        for i in 0..n {
            for j in i + 1..n {
                for k in j + 1..n {
                    if (nums[i] as i64 + nums[j] as i64 + nums[k] as i64) % d == 0 {
                        res += 1;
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
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums: number[], d: number): number {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    if ((nums[i] + nums[j] + nums[k]) % d === 0) {
                        res++;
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

- Time complexity: $O(n ^ 3)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $nums$.

---

## 2. Hash Map

### Intuition

A triplet sum `nums[i] + nums[j] + nums[k]` is divisible by `d` if and only if `nums[i] % d == (-(nums[j] + nums[k])) % d` (normalized into `[0, d - 1]`). By iterating `j` from left to right and maintaining a hash map `count` of remainders `nums[i] % d` for all earlier indices `i < j`, we can look up the number of matching `i` values for each pair `(j, k)` with `k > j` in $O(1)$ time, cutting the runtime from $O(n^3)$ down to $O(n^2)$.

### Algorithm

1. Initialize an empty hash map `count` to store frequencies of `nums[i] % d` for indices `i < j`, and set `res = 0`.
2. Iterate `j` from `0` to `n - 1`:
    - For each `k` from `j + 1` to `n - 1`, compute the required remainder `need` in `[0, d - 1]` (such as `-(nums[j] + nums[k]) % d` in Python or `(2 * d - nums[j] % d - nums[k] % d) % d` in languages with signed modulo) and add `count.get(need, 0)` to `res`.
    - After finishing the inner loop over `k`, increment `count[nums[j] % d]` so index `j` becomes available as an `i` for subsequent iterations.
3. Return `res`.

::tabs-start

```python
class Solution:
    def divisibleTripletCount(self, nums: List[int], d: int) -> int:
        n = len(nums)
        count = {}
        res = 0
        for j in range(n):
            for k in range(j + 1, n):
                need = -(nums[j] + nums[k]) % d
                res += count.get(need, 0)
            rem = nums[j] % d
            count[rem] = count.get(rem, 0) + 1
        return res
```

```java
public class Solution {
    public int divisibleTripletCount(int[] nums, int d) {
        int n = nums.length;
        Map<Integer, Integer> count = new HashMap<>();
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2L * d - nums[j] % d - nums[k] % d) % d);
                res += count.getOrDefault(need, 0);
            }
            count.merge(nums[j] % d, 1, Integer::sum);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int divisibleTripletCount(vector<int>& nums, int d) {
        int n = nums.size();
        unordered_map<int, int> count;
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2LL * d - nums[j] % d - nums[k] % d) % d);
                auto it = count.find(need);
                if (it != count.end()) {
                    res += it->second;
                }
            }
            count[nums[j] % d]++;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums, d) {
        const n = nums.length;
        const count = new Map();
        let res = 0;
        for (let j = 0; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const need = (2 * d - (nums[j] % d) - (nums[k] % d)) % d;
                res += count.get(need) || 0;
            }
            const rem = nums[j] % d;
            count.set(rem, (count.get(rem) || 0) + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int DivisibleTripletCount(int[] nums, int d) {
        int n = nums.Length;
        Dictionary<int, int> count = new Dictionary<int, int>();
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2L * d - nums[j] % d - nums[k] % d) % d);
                if (count.TryGetValue(need, out int c)) {
                    res += c;
                }
            }
            int rem = nums[j] % d;
            count[rem] = count.GetValueOrDefault(rem, 0) + 1;
        }
        return res;
    }
}
```

```go
func divisibleTripletCount(nums []int, d int) int {
    n := len(nums)
    count := map[int]int{}
    res := 0
    for j := 0; j < n; j++ {
        for k := j + 1; k < n; k++ {
            need := (2*d - nums[j]%d - nums[k]%d) % d
            res += count[need]
        }
        count[nums[j]%d]++
    }
    return res
}
```

```kotlin
class Solution {
    fun divisibleTripletCount(nums: IntArray, d: Int): Int {
        val n = nums.size
        val count = HashMap<Int, Int>()
        var res = 0
        for (j in 0 until n) {
            for (k in j + 1 until n) {
                val need = ((2L * d - nums[j] % d - nums[k] % d) % d).toInt()
                res += count.getOrDefault(need, 0)
            }
            val rem = nums[j] % d
            count[rem] = count.getOrDefault(rem, 0) + 1
        }
        return res
    }
}
```

```swift
class Solution {
    func divisibleTripletCount(_ nums: [Int], _ d: Int) -> Int {
        let n = nums.count
        var count = [Int: Int]()
        var res = 0
        for j in 0..<n {
            for k in (j + 1)..<n {
                let need = (2 * d - nums[j] % d - nums[k] % d) % d
                res += count[need, default: 0]
            }
            count[nums[j] % d, default: 0] += 1
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn divisible_triplet_count(nums: Vec<i32>, d: i32) -> i32 {
        let n = nums.len();
        let d = d as i64;
        let mut count: HashMap<i64, i32> = HashMap::new();
        let mut res = 0;
        for j in 0..n {
            for k in j + 1..n {
                let need = (2 * d - nums[j] as i64 % d - nums[k] as i64 % d) % d;
                res += count.get(&need).copied().unwrap_or(0);
            }
            *count.entry(nums[j] as i64 % d).or_insert(0) += 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums: number[], d: number): number {
        const n = nums.length;
        const count = new Map<number, number>();
        let res = 0;
        for (let j = 0; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const need = (2 * d - (nums[j] % d) - (nums[k] % d)) % d;
                res += count.get(need) || 0;
            }
            const rem = nums[j] % d;
            count.set(rem, (count.get(rem) || 0) + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $nums$.

---

## Common Pitfalls

### 32-Bit Signed Integer Overflow

Because `nums[i]` and `d` can each be up to $10^9$, summing three elements `nums[i] + nums[j] + nums[k]` can reach $3 \times 10^9$, overflowing a 32-bit signed integer (max $2{,}147{,}483{,}647$) in Java, C++, C#, Kotlin, and Rust. Cast to a 64-bit integer type (`long`, `long long`, `i64`) before adding elements or combining `2 * d` with remainders.

### Negative Remainders When Computing `need`

In languages like Java, C++, JavaScript, C#, Go, Kotlin, Swift, and Rust, taking `% d` of a negative value yields a negative remainder rather than a value in `[0, d - 1]`, causing lookups against positive `nums[i] % d` keys in `count` to fail. Compute `(2L * d - nums[j] % d - nums[k] % d) % d` so `need` is always non-negative in `[0, d - 1]`.

### Inserting `nums[j] % d` Into `count` Too Early

Adding `nums[j] % d` to `count` before iterating over `k > j` allows index `j` to match with itself as `i == j`, violating the strict constraint $i < j < k$. Always update `count[nums[j] % d]` only after the inner `k` loop finishes.
