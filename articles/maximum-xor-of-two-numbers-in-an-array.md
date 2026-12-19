## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR** - Knowing that `a XOR b` has a `1` exactly in the positions where `a` and `b` differ
- **Bit Manipulation** - Reading and setting individual bits and masking off the high bits of a number
- **Tries** - Storing numbers bit by bit in a binary tree so a path from the root spells out a number
- **Hash Sets** - Checking in constant time whether a value has been seen

---

## 1. Brute Force

### Intuition

The most direct idea is to compute the XOR of every pair and keep the largest. The problem allows `i == j`, which gives `0`, so starting the answer at `0` already covers a single-element array.

This is simple and correct, but with up to $2 \cdot 10^5$ numbers there are about $2 \cdot 10^{10}$ pairs, which is far too slow for large inputs.

### Algorithm

1. Set `res = 0`.
2. For every index `i` and every index `j > i`:
    - Compute `nums[i] XOR nums[j]` and update `res` if it is larger.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findMaximumXOR(self, nums: List[int]) -> int:
        res = 0
        for i in range(len(nums)):
            for j in range(i + 1, len(nums)):
                res = max(res, nums[i] ^ nums[j])
        return res
```

```java
public class Solution {
    public int findMaximumXOR(int[] nums) {
        int res = 0;
        for (int i = 0; i < nums.length; i++) {
            for (int j = i + 1; j < nums.length; j++) {
                res = Math.max(res, nums[i] ^ nums[j]);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findMaximumXOR(vector<int>& nums) {
        int res = 0;
        for (int i = 0; i < nums.size(); i++) {
            for (int j = i + 1; j < nums.size(); j++) {
                res = max(res, nums[i] ^ nums[j]);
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
    findMaximumXOR(nums) {
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            for (let j = i + 1; j < nums.length; j++) {
                res = Math.max(res, nums[i] ^ nums[j]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindMaximumXOR(int[] nums) {
        int res = 0;
        for (int i = 0; i < nums.Length; i++) {
            for (int j = i + 1; j < nums.Length; j++) {
                res = Math.Max(res, nums[i] ^ nums[j]);
            }
        }
        return res;
    }
}
```

```go
func findMaximumXOR(nums []int) int {
    res := 0
    for i := 0; i < len(nums); i++ {
        for j := i + 1; j < len(nums); j++ {
            if x := nums[i] ^ nums[j]; x > res {
                res = x
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findMaximumXOR(nums: IntArray): Int {
        var res = 0
        for (i in nums.indices) {
            for (j in i + 1 until nums.size) {
                res = maxOf(res, nums[i] xor nums[j])
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findMaximumXOR(_ nums: [Int]) -> Int {
        var res = 0
        for i in 0..<nums.count {
            for j in (i + 1)..<nums.count {
                res = max(res, nums[i] ^ nums[j])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_maximum_xor(nums: Vec<i32>) -> i32 {
        let mut res = 0;
        for i in 0..nums.len() {
            for j in (i + 1)..nums.len() {
                res = res.max(nums[i] ^ nums[j]);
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
    findMaximumXOR(nums: number[]): number {
        let res = 0;
        for (let i = 0; i < nums.length; i++) {
            for (let j = i + 1; j < nums.length; j++) {
                res = Math.max(res, nums[i] ^ nums[j]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `nums`.

---

## 2. Binary Trie

### Intuition

To make `a XOR b` large, the highest bits matter most: a `1` in the top bit beats anything the lower bits can give. So for a fixed number `a`, the best partner `b` is found greedily from the top bit down: at each bit, prefer a `b` whose bit is the opposite of `a`'s bit, because that makes the XOR bit `1`.

A binary trie supports exactly this greedy walk. Insert every number as a path of 31 bits from the most significant bit to the least, where each node has a child for bit `0` and a child for bit `1`. To query a number `a`, walk down the trie and at each bit step to the child with the opposite bit if it exists (and add that bit to the result), otherwise to the same-bit child. After all numbers are inserted, take the best result over all `a`.

### Algorithm

1. Build a trie by inserting every number, from bit `30` down to bit `0`.
2. Set `res = 0`.
3. For each number `a`:
    - Start at the root with `cur = 0`.
    - For each bit from `30` down to `0`, let `b` be that bit of `a`.
        - If the child `1 - b` exists, move to it and set that bit in `cur`.
        - Otherwise move to the child `b`.
    - Update `res = max(res, cur)`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def findMaximumXOR(self, nums: List[int]) -> int:
        zero = [0]
        one = [0]

        for num in nums:
            node = 0
            for bit in range(30, -1, -1):
                children = one if (num >> bit) & 1 else zero
                if children[node] == 0:
                    zero.append(0)
                    one.append(0)
                    children[node] = len(zero) - 1
                node = children[node]

        res = 0
        for num in nums:
            node = 0
            cur = 0
            for bit in range(30, -1, -1):
                b = (num >> bit) & 1
                opposite = zero if b else one
                same = one if b else zero
                if opposite[node] != 0:
                    cur |= 1 << bit
                    node = opposite[node]
                else:
                    node = same[node]
            res = max(res, cur)

        return res
```

```java
public class Solution {
    public int findMaximumXOR(int[] nums) {
        int size = nums.length * 31 + 1;
        int[][] child = new int[2][size];
        int count = 1;

        for (int num : nums) {
            int node = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[b][node] == 0) {
                    child[b][node] = count++;
                }
                node = child[b][node];
            }
        }

        int res = 0;
        for (int num : nums) {
            int node = 0;
            int cur = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[1 - b][node] != 0) {
                    cur |= 1 << bit;
                    node = child[1 - b][node];
                } else {
                    node = child[b][node];
                }
            }
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int findMaximumXOR(vector<int>& nums) {
        vector<array<int, 2>> child(1, {0, 0});

        for (int num : nums) {
            int node = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[node][b] == 0) {
                    child.push_back({0, 0});
                    child[node][b] = child.size() - 1;
                }
                node = child[node][b];
            }
        }

        int res = 0;
        for (int num : nums) {
            int node = 0;
            int cur = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[node][1 - b] != 0) {
                    cur |= 1 << bit;
                    node = child[node][1 - b];
                } else {
                    node = child[node][b];
                }
            }
            res = max(res, cur);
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
    findMaximumXOR(nums) {
        const size = nums.length * 31 + 1;
        const child = [new Int32Array(size), new Int32Array(size)];
        let count = 1;

        for (const num of nums) {
            let node = 0;
            for (let bit = 30; bit >= 0; bit--) {
                const b = (num >> bit) & 1;
                if (child[b][node] === 0) {
                    child[b][node] = count++;
                }
                node = child[b][node];
            }
        }

        let res = 0;
        for (const num of nums) {
            let node = 0;
            let cur = 0;
            for (let bit = 30; bit >= 0; bit--) {
                const b = (num >> bit) & 1;
                if (child[1 - b][node] !== 0) {
                    cur |= 1 << bit;
                    node = child[1 - b][node];
                } else {
                    node = child[b][node];
                }
            }
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int FindMaximumXOR(int[] nums) {
        int size = nums.Length * 31 + 1;
        int[][] child = { new int[size], new int[size] };
        int count = 1;

        foreach (int num in nums) {
            int node = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[b][node] == 0) {
                    child[b][node] = count++;
                }
                node = child[b][node];
            }
        }

        int res = 0;
        foreach (int num in nums) {
            int node = 0;
            int cur = 0;
            for (int bit = 30; bit >= 0; bit--) {
                int b = (num >> bit) & 1;
                if (child[1 - b][node] != 0) {
                    cur |= 1 << bit;
                    node = child[1 - b][node];
                } else {
                    node = child[b][node];
                }
            }
            res = Math.Max(res, cur);
        }

        return res;
    }
}
```

```go
func findMaximumXOR(nums []int) int {
    child := [][2]int{{0, 0}}

    for _, num := range nums {
        node := 0
        for bit := 30; bit >= 0; bit-- {
            b := (num >> bit) & 1
            if child[node][b] == 0 {
                child = append(child, [2]int{0, 0})
                child[node][b] = len(child) - 1
            }
            node = child[node][b]
        }
    }

    res := 0
    for _, num := range nums {
        node := 0
        cur := 0
        for bit := 30; bit >= 0; bit-- {
            b := (num >> bit) & 1
            if child[node][1-b] != 0 {
                cur |= 1 << bit
                node = child[node][1-b]
            } else {
                node = child[node][b]
            }
        }
        if cur > res {
            res = cur
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findMaximumXOR(nums: IntArray): Int {
        val size = nums.size * 31 + 1
        val child = arrayOf(IntArray(size), IntArray(size))
        var count = 1

        for (num in nums) {
            var node = 0
            for (bit in 30 downTo 0) {
                val b = (num shr bit) and 1
                if (child[b][node] == 0) {
                    child[b][node] = count++
                }
                node = child[b][node]
            }
        }

        var res = 0
        for (num in nums) {
            var node = 0
            var cur = 0
            for (bit in 30 downTo 0) {
                val b = (num shr bit) and 1
                if (child[1 - b][node] != 0) {
                    cur = cur or (1 shl bit)
                    node = child[1 - b][node]
                } else {
                    node = child[b][node]
                }
            }
            res = maxOf(res, cur)
        }

        return res
    }
}
```

```swift
class Solution {
    func findMaximumXOR(_ nums: [Int]) -> Int {
        var child: [[Int32]] = [[0], [0]]

        for num in nums {
            var node = 0
            for bit in stride(from: 30, through: 0, by: -1) {
                let b = (num >> bit) & 1
                if child[b][node] == 0 {
                    child[0].append(0)
                    child[1].append(0)
                    child[b][node] = Int32(child[0].count - 1)
                }
                node = Int(child[b][node])
            }
        }

        var res = 0
        for num in nums {
            var node = 0
            var cur = 0
            for bit in stride(from: 30, through: 0, by: -1) {
                let b = (num >> bit) & 1
                if child[1 - b][node] != 0 {
                    cur |= 1 << bit
                    node = Int(child[1 - b][node])
                } else {
                    node = Int(child[b][node])
                }
            }
            res = max(res, cur)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_maximum_xor(nums: Vec<i32>) -> i32 {
        let mut child: Vec<[usize; 2]> = vec![[0, 0]];

        for &num in &nums {
            let mut node = 0;
            for bit in (0..=30).rev() {
                let b = ((num >> bit) & 1) as usize;
                if child[node][b] == 0 {
                    child.push([0, 0]);
                    let id = child.len() - 1;
                    child[node][b] = id;
                }
                node = child[node][b];
            }
        }

        let mut res = 0;
        for &num in &nums {
            let mut node = 0;
            let mut cur = 0;
            for bit in (0..=30).rev() {
                let b = ((num >> bit) & 1) as usize;
                if child[node][1 - b] != 0 {
                    cur |= 1 << bit;
                    node = child[node][1 - b];
                } else {
                    node = child[node][b];
                }
            }
            res = res.max(cur);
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
    findMaximumXOR(nums: number[]): number {
        const size = nums.length * 31 + 1;
        const child = [new Int32Array(size), new Int32Array(size)];
        let count = 1;

        for (const num of nums) {
            let node = 0;
            for (let bit = 30; bit >= 0; bit--) {
                const b = (num >> bit) & 1;
                if (child[b][node] === 0) {
                    child[b][node] = count++;
                }
                node = child[b][node];
            }
        }

        let res = 0;
        for (const num of nums) {
            let node = 0;
            let cur = 0;
            for (let bit = 30; bit >= 0; bit--) {
                const b = (num >> bit) & 1;
                if (child[1 - b][node] !== 0) {
                    cur |= 1 << bit;
                    node = child[1 - b][node];
                } else {
                    node = child[b][node];
                }
            }
            res = Math.max(res, cur);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot b)$
- Space complexity: $O(n \cdot b)$

> Where $n$ is the length of the array `nums` and $b$ is the number of bits per number (here $b = 31$).

---

## 3. Prefix Hash Set

### Intuition

Build the answer one bit at a time from the top. Suppose we already know the best achievable XOR restricted to the bits above the current one, call it `res`. Can we also get a `1` in the current bit? That means we want the candidate `res | (1 << bit)`.

Keep only the prefixes of each number: the bits from the top down to the current bit (`num & mask`, where `mask` has the top bits set). A pair of numbers can reach the `candidate` on those bits exactly when two prefixes `p` and `q` satisfy `p XOR q = candidate`, which is the same as `candidate XOR p = q`. So we put all prefixes in a set and, for each prefix `p`, check whether `candidate XOR p` is also in the set. If some prefix matches, the candidate is achievable, so we keep it as the new `res`. Otherwise the bit stays `0`.

### Algorithm

1. Set `res = 0` and `mask = 0`.
2. For each bit from `30` down to `0`:
    - Add the bit to the mask: `mask |= 1 << bit`.
    - Build a set of `num & mask` for every number.
    - Let `candidate = res | (1 << bit)`.
    - If some prefix `p` in the set has `candidate XOR p` also in the set, set `res = candidate`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findMaximumXOR(self, nums: List[int]) -> int:
        res = mask = 0
        for bit in range(30, -1, -1):
            mask |= 1 << bit
            prefixes = {num & mask for num in nums}
            candidate = res | (1 << bit)
            if any((candidate ^ prefix) in prefixes for prefix in prefixes):
                res = candidate
        return res
```

```java
public class Solution {
    public int findMaximumXOR(int[] nums) {
        int res = 0;
        int mask = 0;

        for (int bit = 30; bit >= 0; bit--) {
            mask |= 1 << bit;
            Set<Integer> prefixes = new HashSet<>();
            for (int num : nums) {
                prefixes.add(num & mask);
            }

            int candidate = res | (1 << bit);
            for (int prefix : prefixes) {
                if (prefixes.contains(candidate ^ prefix)) {
                    res = candidate;
                    break;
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
    int findMaximumXOR(vector<int>& nums) {
        int res = 0;
        int mask = 0;

        for (int bit = 30; bit >= 0; bit--) {
            mask |= 1 << bit;
            unordered_set<int> prefixes;
            for (int num : nums) {
                prefixes.insert(num & mask);
            }

            int candidate = res | (1 << bit);
            for (int prefix : prefixes) {
                if (prefixes.count(candidate ^ prefix)) {
                    res = candidate;
                    break;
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
    findMaximumXOR(nums) {
        let res = 0;
        let mask = 0;

        for (let bit = 30; bit >= 0; bit--) {
            mask |= 1 << bit;
            const prefixes = new Set();
            for (const num of nums) {
                prefixes.add(num & mask);
            }

            const candidate = res | (1 << bit);
            for (const prefix of prefixes) {
                if (prefixes.has(candidate ^ prefix)) {
                    res = candidate;
                    break;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int FindMaximumXOR(int[] nums) {
        int res = 0;
        int mask = 0;

        for (int bit = 30; bit >= 0; bit--) {
            mask |= 1 << bit;
            var prefixes = new HashSet<int>();
            foreach (int num in nums) {
                prefixes.Add(num & mask);
            }

            int candidate = res | (1 << bit);
            foreach (int prefix in prefixes) {
                if (prefixes.Contains(candidate ^ prefix)) {
                    res = candidate;
                    break;
                }
            }
        }

        return res;
    }
}
```

```go
func findMaximumXOR(nums []int) int {
    res, mask := 0, 0

    for bit := 30; bit >= 0; bit-- {
        mask |= 1 << bit
        prefixes := make(map[int]bool)
        for _, num := range nums {
            prefixes[num&mask] = true
        }

        candidate := res | (1 << bit)
        for prefix := range prefixes {
            if prefixes[candidate^prefix] {
                res = candidate
                break
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findMaximumXOR(nums: IntArray): Int {
        var res = 0
        var mask = 0

        for (bit in 30 downTo 0) {
            mask = mask or (1 shl bit)
            val prefixes = HashSet<Int>()
            for (num in nums) {
                prefixes.add(num and mask)
            }

            val candidate = res or (1 shl bit)
            for (prefix in prefixes) {
                if (prefixes.contains(candidate xor prefix)) {
                    res = candidate
                    break
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findMaximumXOR(_ nums: [Int]) -> Int {
        var res = 0
        var mask = 0

        for bit in stride(from: 30, through: 0, by: -1) {
            mask |= 1 << bit
            var prefixes = Set<Int>()
            for num in nums {
                prefixes.insert(num & mask)
            }

            let candidate = res | (1 << bit)
            for prefix in prefixes {
                if prefixes.contains(candidate ^ prefix) {
                    res = candidate
                    break
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_maximum_xor(nums: Vec<i32>) -> i32 {
        let mut res = 0;
        let mut mask = 0;

        for bit in (0..=30).rev() {
            mask |= 1 << bit;
            let prefixes: HashSet<i32> = nums.iter().map(|&num| num & mask).collect();

            let candidate = res | (1 << bit);
            if prefixes.iter().any(|&prefix| prefixes.contains(&(candidate ^ prefix))) {
                res = candidate;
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
    findMaximumXOR(nums: number[]): number {
        let res = 0;
        let mask = 0;

        for (let bit = 30; bit >= 0; bit--) {
            mask |= 1 << bit;
            const prefixes = new Set<number>();
            for (const num of nums) {
                prefixes.add(num & mask);
            }

            const candidate = res | (1 << bit);
            for (const prefix of prefixes) {
                if (prefixes.has(candidate ^ prefix)) {
                    res = candidate;
                    break;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot b)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `nums` and $b$ is the number of bits per number (here $b = 31$).

---

## Common Pitfalls

### Forgetting That `i == j` Is Allowed

The problem allows choosing the same index twice, which gives `0`. With a single element like `[8]` there is no pair of distinct indices, so the answer must still be `0`. Starting `res` at `0` handles this; starting it at a negative sentinel or returning early on `n == 1` with the wrong value does not.

### Using Too Few Bits

Values go up to $2^{31} - 1$, so bit `30` can be set. Iterating from bit `29` or `15` silently ignores the high bits and returns a smaller answer. Always start at bit `30`, and be careful not to use bit `31`, which is the sign bit in a 32-bit signed integer.

### Taking the Same Bit Instead of the Opposite Bit in the Trie

The greedy step wants a partner whose bit differs from the current number's bit, because that produces a `1` in the XOR. Walking to the same-bit child produces `0` there and loses the high bit advantage. Only fall back to the same-bit child when the opposite child does not exist.

### Keeping Prefixes From Previous Bits

The prefix set must be rebuilt for every bit with the updated `mask`. Reusing the set from an earlier iteration compares prefixes of different lengths, so `candidate ^ prefix` no longer describes a real pair at the current bit.
