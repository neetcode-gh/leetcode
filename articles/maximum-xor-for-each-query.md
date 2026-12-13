## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bitwise XOR Properties** - Understanding self-cancellation ($a \oplus a = 0$), identity ($a \oplus 0 = a$), and reversibility ($a \oplus b = c \iff b = a \oplus c$)
- **Bitmasks** - Constructing a mask of all 1-bits of a given width using `(1 << maximumBit) - 1`
- **Prefix Computations** - Accumulating running values over an array to answer subarray queries in $O(1)$ time

---

## 1. Prefix XOR Array

### Intuition

Every element in `nums` is strictly less than $2^{\text{maximumBit}}$, which means its binary representation only uses the lowest `maximumBit` bits. The XOR of any subset of these elements also fits within those same `maximumBit` bits.

To maximize `currentXor ^ k` with $0 \le k < 2^{\text{maximumBit}}$, the largest possible XOR value we can ever achieve has all `maximumBit` bits set to `1`, which is `mask = (1 << maximumBit) - 1`. Because XOR is its own inverse, setting `k = currentXor ^ mask` always yields `currentXor ^ k = mask`, and `k` is guaranteed to lie in $[0, 2^{\text{maximumBit}} - 1]$.

Notice also that the non-decreasing order of `nums` does not affect XOR at all. Precomputing a prefix XOR array gives us the XOR of `nums[0..n - 1 - i]` for each query `i` in $O(1)$ time.

### Algorithm

1. Compute `mask = (1 << maximumBit) - 1`.
2. Build an array `prefix` of length `n`, where `prefix[i]` stores the XOR of `nums[0..i]`.
3. Create the result array `res` of length `n`.
4. For each query `i` from `0` to `n - 1`:
   - The remaining array is `nums[0..n - 1 - i]`, whose XOR is `prefix[n - 1 - i]`.
   - Set `res[i] = prefix[n - 1 - i] ^ mask`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def getMaximumXor(self, nums: List[int], maximumBit: int) -> List[int]:
        n = len(nums)
        mask = (1 << maximumBit) - 1
        prefix = [0] * n
        prefix[0] = nums[0]
        for i in range(1, n):
            prefix[i] = prefix[i - 1] ^ nums[i]

        res = [0] * n
        for i in range(n):
            res[i] = prefix[n - 1 - i] ^ mask
        return res
```

```java
public class Solution {
    public int[] getMaximumXor(int[] nums, int maximumBit) {
        int n = nums.length;
        int mask = (1 << maximumBit) - 1;
        int[] prefix = new int[n];
        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> getMaximumXor(vector<int>& nums, int maximumBit) {
        int n = nums.size();
        int mask = (1 << maximumBit) - 1;
        vector<int> prefix(n);
        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums, maximumBit) {
        const n = nums.length;
        const mask = (1 << maximumBit) - 1;
        const prefix = new Array(n);
        prefix[0] = nums[0];
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        const res = new Array(n);
        for (let i = 0; i < n; i++) {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] GetMaximumXor(int[] nums, int maximumBit) {
        int n = nums.Length;
        int mask = (1 << maximumBit) - 1;
        int[] prefix = new int[n];
        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        return res;
    }
}
```

```go
func getMaximumXor(nums []int, maximumBit int) []int {
    n := len(nums)
    mask := (1 << maximumBit) - 1
    prefix := make([]int, n)
    prefix[0] = nums[0]
    for i := 1; i < n; i++ {
        prefix[i] = prefix[i-1] ^ nums[i]
    }

    res := make([]int, n)
    for i := 0; i < n; i++ {
        res[i] = prefix[n-1-i] ^ mask
    }
    return res
}
```

```kotlin
class Solution {
    fun getMaximumXor(nums: IntArray, maximumBit: Int): IntArray {
        val n = nums.size
        val mask = (1 shl maximumBit) - 1
        val prefix = IntArray(n)
        prefix[0] = nums[0]
        for (i in 1 until n) {
            prefix[i] = prefix[i - 1] xor nums[i]
        }

        val res = IntArray(n)
        for (i in 0 until n) {
            res[i] = prefix[n - 1 - i] xor mask
        }
        return res
    }
}
```

```swift
class Solution {
    func getMaximumXor(_ nums: [Int], _ maximumBit: Int) -> [Int] {
        let n = nums.count
        let mask = (1 << maximumBit) - 1
        var prefix = [Int](repeating: 0, count: n)
        prefix[0] = nums[0]
        for i in 1..<n {
            prefix[i] = prefix[i - 1] ^ nums[i]
        }

        var res = [Int](repeating: 0, count: n)
        for i in 0..<n {
            res[i] = prefix[n - 1 - i] ^ mask
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn get_maximum_xor(nums: Vec<i32>, maximumBit: i32) -> Vec<i32> {
        let n = nums.len();
        let mask = (1 << maximumBit) - 1;
        let mut prefix = vec![0; n];
        prefix[0] = nums[0];
        for i in 1..n {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        let mut res = vec![0; n];
        for i in 0..n {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums: number[], maximumBit: number): number[] {
        const n = nums.length;
        const mask = (1 << maximumBit) - 1;
        const prefix: number[] = new Array(n);
        prefix[0] = nums[0];
        for (let i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] ^ nums[i];
        }

        const res: number[] = new Array(n);
        for (let i = 0; i < n; i++) {
            res[i] = prefix[n - 1 - i] ^ mask;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ extra space for the prefix XOR array (plus $O(n)$ for the output array).

> Where $n$ is the length of `nums`.

---

## 2. Total XOR with Backward Removal

### Intuition

We do not need to store every prefix XOR in an auxiliary array. Because XOR cancels itself out ($x \oplus x = 0$), removing the last element `nums[n - 1 - i]` from the running XOR is as simple as XORing it again.

If we first compute the XOR of the entire array, we can answer each query in order by recording `xorSum ^ mask` and then updating `xorSum ^= nums[n - 1 - i]`. This removes the extra `prefix` array and achieves $O(1)$ auxiliary space.

### Algorithm

1. Compute `xorSum` as the XOR of all elements in `nums`.
2. Compute `mask = (1 << maximumBit) - 1`.
3. Create the result array `res` of length `n`.
4. For `i` from `0` to `n - 1`:
   - Set `res[i] = xorSum ^ mask`.
   - Remove the last remaining element with `xorSum ^= nums[n - 1 - i]`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def getMaximumXor(self, nums: List[int], maximumBit: int) -> List[int]:
        xor_sum = 0
        for num in nums:
            xor_sum ^= num

        mask = (1 << maximumBit) - 1
        n = len(nums)
        res = [0] * n
        for i in range(n):
            res[i] = xor_sum ^ mask
            xor_sum ^= nums[n - 1 - i]
        return res
```

```java
public class Solution {
    public int[] getMaximumXor(int[] nums, int maximumBit) {
        int xorSum = 0;
        for (int num : nums) {
            xorSum ^= num;
        }

        int mask = (1 << maximumBit) - 1;
        int n = nums.length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = xorSum ^ mask;
            xorSum ^= nums[n - 1 - i];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> getMaximumXor(vector<int>& nums, int maximumBit) {
        int xorSum = 0;
        for (int num : nums) {
            xorSum ^= num;
        }

        int mask = (1 << maximumBit) - 1;
        int n = nums.size();
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = xorSum ^ mask;
            xorSum ^= nums[n - 1 - i];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums, maximumBit) {
        let xorSum = 0;
        for (const num of nums) {
            xorSum ^= num;
        }

        const mask = (1 << maximumBit) - 1;
        const n = nums.length;
        const res = new Array(n);
        for (let i = 0; i < n; i++) {
            res[i] = xorSum ^ mask;
            xorSum ^= nums[n - 1 - i];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] GetMaximumXor(int[] nums, int maximumBit) {
        int xorSum = 0;
        foreach (int num in nums) {
            xorSum ^= num;
        }

        int mask = (1 << maximumBit) - 1;
        int n = nums.Length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = xorSum ^ mask;
            xorSum ^= nums[n - 1 - i];
        }
        return res;
    }
}
```

```go
func getMaximumXor(nums []int, maximumBit int) []int {
    xorSum := 0
    for _, num := range nums {
        xorSum ^= num
    }

    mask := (1 << maximumBit) - 1
    n := len(nums)
    res := make([]int, n)
    for i := 0; i < n; i++ {
        res[i] = xorSum ^ mask
        xorSum ^= nums[n-1-i]
    }
    return res
}
```

```kotlin
class Solution {
    fun getMaximumXor(nums: IntArray, maximumBit: Int): IntArray {
        var xorSum = 0
        for (num in nums) {
            xorSum = xorSum xor num
        }

        val mask = (1 shl maximumBit) - 1
        val n = nums.size
        val res = IntArray(n)
        for (i in 0 until n) {
            res[i] = xorSum xor mask
            xorSum = xorSum xor nums[n - 1 - i]
        }
        return res
    }
}
```

```swift
class Solution {
    func getMaximumXor(_ nums: [Int], _ maximumBit: Int) -> [Int] {
        var xorSum = 0
        for num in nums {
            xorSum ^= num
        }

        let mask = (1 << maximumBit) - 1
        let n = nums.count
        var res = [Int](repeating: 0, count: n)
        for i in 0..<n {
            res[i] = xorSum ^ mask
            xorSum ^= nums[n - 1 - i]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn get_maximum_xor(nums: Vec<i32>, maximumBit: i32) -> Vec<i32> {
        let mut xor_sum = 0;
        for &num in &nums {
            xor_sum ^= num;
        }

        let mask = (1 << maximumBit) - 1;
        let n = nums.len();
        let mut res = vec![0; n];
        for i in 0..n {
            res[i] = xor_sum ^ mask;
            xor_sum ^= nums[n - 1 - i];
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums: number[], maximumBit: number): number[] {
        let xorSum = 0;
        for (const num of nums) {
            xorSum ^= num;
        }

        const mask = (1 << maximumBit) - 1;
        const n = nums.length;
        const res: number[] = new Array(n);
        for (let i = 0; i < n; i++) {
            res[i] = xorSum ^ mask;
            xorSum ^= nums[n - 1 - i];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space (excluding the output array of size $n$).

> Where $n$ is the length of `nums`.

---

## 3. Single-Pass Reverse Fill

### Intuition

We can combine both passes into a single forward loop. As we walk from `i = 0` to `n - 1`, our running `xorSum` represents the XOR of the prefix `nums[0..i]`.

That prefix `nums[0..i]` is precisely the subarray remaining during query `n - 1 - i` (when the last `n - 1 - i` elements have been removed). Writing `xorSum ^ mask` directly into `res[n - 1 - i]` produces the final answer in one pass with $O(1)$ extra space.

### Algorithm

1. Compute `mask = (1 << maximumBit) - 1`, initialize `xorSum = 0`, and allocate `res` of length `n`.
2. For `i` from `0` to `n - 1`:
   - Update `xorSum ^= nums[i]`.
   - Set `res[n - 1 - i] = xorSum ^ mask`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def getMaximumXor(self, nums: List[int], maximumBit: int) -> List[int]:
        mask = (1 << maximumBit) - 1
        n = len(nums)
        res = [0] * n
        xor_sum = 0
        for i in range(n):
            xor_sum ^= nums[i]
            res[n - 1 - i] = xor_sum ^ mask
        return res
```

```java
public class Solution {
    public int[] getMaximumXor(int[] nums, int maximumBit) {
        int mask = (1 << maximumBit) - 1;
        int n = nums.length;
        int[] res = new int[n];
        int xorSum = 0;
        for (int i = 0; i < n; i++) {
            xorSum ^= nums[i];
            res[n - 1 - i] = xorSum ^ mask;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> getMaximumXor(vector<int>& nums, int maximumBit) {
        int mask = (1 << maximumBit) - 1;
        int n = nums.size();
        vector<int> res(n);
        int xorSum = 0;
        for (int i = 0; i < n; i++) {
            xorSum ^= nums[i];
            res[n - 1 - i] = xorSum ^ mask;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums, maximumBit) {
        const mask = (1 << maximumBit) - 1;
        const n = nums.length;
        const res = new Array(n);
        let xorSum = 0;
        for (let i = 0; i < n; i++) {
            xorSum ^= nums[i];
            res[n - 1 - i] = xorSum ^ mask;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] GetMaximumXor(int[] nums, int maximumBit) {
        int mask = (1 << maximumBit) - 1;
        int n = nums.Length;
        int[] res = new int[n];
        int xorSum = 0;
        for (int i = 0; i < n; i++) {
            xorSum ^= nums[i];
            res[n - 1 - i] = xorSum ^ mask;
        }
        return res;
    }
}
```

```go
func getMaximumXor(nums []int, maximumBit int) []int {
    mask := (1 << maximumBit) - 1
    n := len(nums)
    res := make([]int, n)
    xorSum := 0
    for i, num := range nums {
        xorSum ^= num
        res[n-1-i] = xorSum ^ mask
    }
    return res
}
```

```kotlin
class Solution {
    fun getMaximumXor(nums: IntArray, maximumBit: Int): IntArray {
        val mask = (1 shl maximumBit) - 1
        val n = nums.size
        val res = IntArray(n)
        var xorSum = 0
        for (i in 0 until n) {
            xorSum = xorSum xor nums[i]
            res[n - 1 - i] = xorSum xor mask
        }
        return res
    }
}
```

```swift
class Solution {
    func getMaximumXor(_ nums: [Int], _ maximumBit: Int) -> [Int] {
        let mask = (1 << maximumBit) - 1
        let n = nums.count
        var res = [Int](repeating: 0, count: n)
        var xorSum = 0
        for i in 0..<n {
            xorSum ^= nums[i]
            res[n - 1 - i] = xorSum ^ mask
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn get_maximum_xor(nums: Vec<i32>, maximumBit: i32) -> Vec<i32> {
        let mask = (1 << maximumBit) - 1;
        let n = nums.len();
        let mut res = vec![0; n];
        let mut xor_sum = 0;
        for (i, &num) in nums.iter().enumerate() {
            xor_sum ^= num;
            res[n - 1 - i] = xor_sum ^ mask;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} maximumBit
     * @return {number[]}
     */
    getMaximumXor(nums: number[], maximumBit: number): number[] {
        const mask = (1 << maximumBit) - 1;
        const n = nums.length;
        const res: number[] = new Array(n);
        let xorSum = 0;
        for (let i = 0; i < n; i++) {
            xorSum ^= nums[i];
            res[n - 1 - i] = xorSum ^ mask;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$ extra space (excluding the output array of size $n$).

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Using Bitwise NOT Instead of Masking

Applying bitwise NOT (`~xorSum`) flips all 32 (or 64) bits, including sign and higher-order bits beyond `maximumBit`, which produces a negative number or a value larger than $2^{\text{maximumBit}} - 1$. Always XOR with `mask = (1 << maximumBit) - 1` (or mask with `~xorSum & mask`) to restrict the flip to the lowest `maximumBit` bits.

### Recording Answers in the Wrong Order

The first query uses the entire array `nums[0..n - 1]`, and the last query uses only `nums[0]`. When computing prefix XORs from left to right, forgetting to place the `i`-th prefix result at `res[n - 1 - i]` (or reverse the list at the end) returns the query answers backwards.

### Missing Operator Precedence Around Bit Shifts

In languages like C++, Java, JavaScript, and Go, subtraction `-` has higher precedence than the left-shift operator `<<`. Writing `1 << maximumBit - 1` evaluates as `1 << (maximumBit - 1)` instead of `(1 << maximumBit) - 1`, giving the wrong mask. Always parenthesize `(1 << maximumBit) - 1`.
