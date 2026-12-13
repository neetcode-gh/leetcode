## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting frequencies of computed values in constant average time
- **Combinatorics** - Counting pairs of pairs using combinations and permutations of ordered tuples
- **Sorting** - Grouping equal values into contiguous runs to count frequencies without a hash map

---

## 1. Sorting

### Intuition

We need to count ordered tuples $(a, b, c, d)$ of four distinct elements from `nums` such that $a \cdot b = c \cdot d$. Since every element in `nums` is distinct and positive, two different unordered pairs $\{a, b\}$ and $\{c, d\}$ with the same product can never share an element (if $a \cdot b = a \cdot c$, then $b = c$, which is impossible).

Therefore, any two distinct unordered pairs sharing the same product automatically give four distinct values. From two such pairs $\{a, b\}$ and $\{c, d\}$, we can form $2 \times 2 \times 2 = 8$ ordered tuples by choosing the order inside $(a, b)$, the order inside $(c, d)$, and which pair comes first.

If we generate the product of every unordered pair $(i, j)$ with $i < j$ and sort all products, equal products become adjacent. For a run of length $c$, there are $\frac{c(c - 1)}{2}$ ways to pick two pairs, contributing $8 \cdot \frac{c(c - 1)}{2} = 4c(c - 1)$ tuples.

### Algorithm

1. Collect `nums[i] * nums[j]` for all $0 \le i < j < n$ into an array `products`.
2. Sort `products` in ascending order.
3. Scan `products` in contiguous runs of identical values:
    - Let `count` be the length of the current run.
    - Add `4 * count * (count - 1)` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def tupleSameProduct(self, nums: List[int]) -> int:
        n = len(nums)
        products = []
        for i in range(n):
            for j in range(i + 1, n):
                products.append(nums[i] * nums[j])

        products.sort()
        res = 0
        i = 0
        m = len(products)
        while i < m:
            j = i
            while j < m and products[j] == products[i]:
                j += 1
            count = j - i
            res += 4 * count * (count - 1)
            i = j

        return res
```

```java
public class Solution {
    public int tupleSameProduct(int[] nums) {
        int n = nums.length;
        int m = n * (n - 1) / 2;
        int[] products = new int[m];
        int idx = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                products[idx++] = nums[i] * nums[j];
            }
        }

        Arrays.sort(products);
        int res = 0;
        int i = 0;
        while (i < m) {
            int j = i;
            while (j < m && products[j] == products[i]) {
                j++;
            }
            int count = j - i;
            res += 4 * count * (count - 1);
            i = j;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int tupleSameProduct(vector<int>& nums) {
        int n = nums.size();
        vector<int> products;
        products.reserve(n * (n - 1) / 2);
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                products.push_back(nums[i] * nums[j]);
            }
        }

        sort(products.begin(), products.end());
        int res = 0;
        int m = products.size();
        int i = 0;
        while (i < m) {
            int j = i;
            while (j < m && products[j] == products[i]) {
                j++;
            }
            int count = j - i;
            res += 4 * count * (count - 1);
            i = j;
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
    tupleSameProduct(nums) {
        const n = nums.length;
        const products = [];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                products.push(nums[i] * nums[j]);
            }
        }

        products.sort((a, b) => a - b);
        let res = 0;
        let i = 0;
        const m = products.length;
        while (i < m) {
            let j = i;
            while (j < m && products[j] === products[i]) {
                j++;
            }
            const count = j - i;
            res += 4 * count * (count - 1);
            i = j;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int TupleSameProduct(int[] nums) {
        int n = nums.Length;
        int m = n * (n - 1) / 2;
        int[] products = new int[m];
        int idx = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                products[idx++] = nums[i] * nums[j];
            }
        }

        Array.Sort(products);
        int res = 0;
        int left = 0;
        while (left < m) {
            int right = left;
            while (right < m && products[right] == products[left]) {
                right++;
            }
            int count = right - left;
            res += 4 * count * (count - 1);
            left = right;
        }

        return res;
    }
}
```

```go
func tupleSameProduct(nums []int) int {
    n := len(nums)
    products := make([]int, 0, n*(n-1)/2)
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            products = append(products, nums[i]*nums[j])
        }
    }

    sort.Ints(products)
    res := 0
    m := len(products)
    for i := 0; i < m; {
        j := i
        for j < m && products[j] == products[i] {
            j++
        }
        count := j - i
        res += 4 * count * (count - 1)
        i = j
    }

    return res
}
```

```kotlin
class Solution {
    fun tupleSameProduct(nums: IntArray): Int {
        val n = nums.size
        val m = n * (n - 1) / 2
        val products = IntArray(m)
        var idx = 0
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                products[idx++] = nums[i] * nums[j]
            }
        }

        products.sort()
        var res = 0
        var i = 0
        while (i < m) {
            var j = i
            while (j < m && products[j] == products[i]) {
                j++
            }
            val count = j - i
            res += 4 * count * (count - 1)
            i = j
        }

        return res
    }
}
```

```swift
class Solution {
    func tupleSameProduct(_ nums: [Int]) -> Int {
        let n = nums.count
        var products = [Int]()
        products.reserveCapacity(n * (n - 1) / 2)
        for i in 0..<n {
            for j in (i + 1)..<n {
                products.append(nums[i] * nums[j])
            }
        }

        products.sort()
        var res = 0
        let m = products.count
        var i = 0
        while i < m {
            var j = i
            while j < m && products[j] == products[i] {
                j += 1
            }
            let count = j - i
            res += 4 * count * (count - 1)
            i = j
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn tuple_same_product(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut products = Vec::with_capacity(n * (n - 1) / 2);
        for i in 0..n {
            for j in (i + 1)..n {
                products.push(nums[i] * nums[j]);
            }
        }

        products.sort_unstable();
        let mut res = 0;
        let m = products.len();
        let mut i = 0;
        while i < m {
            let mut j = i;
            while j < m && products[j] == products[i] {
                j += 1;
            }
            let count = (j - i) as i32;
            res += 4 * count * (count - 1);
            i = j;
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
    tupleSameProduct(nums: number[]): number {
        const n = nums.length;
        const products: number[] = [];
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                products.push(nums[i] * nums[j]);
            }
        }

        products.sort((a, b) => a - b);
        let res = 0;
        let i = 0;
        const m = products.length;
        while (i < m) {
            let j = i;
            while (j < m && products[j] === products[i]) {
                j++;
            }
            const count = j - i;
            res += 4 * count * (count - 1);
            i = j;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2 \log n)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of the array `nums`. There are $\frac{n(n - 1)}{2} = O(n^2)$ pair products, and sorting them takes $O(n^2 \log(n^2)) = O(n^2 \log n)$ time.

---

## 2. Hash Map (Two-Pass)

### Intuition

Instead of storing every pair product in an array and sorting it, we can count how many unordered pairs produce each product directly in a hash map. Once all $\frac{n(n - 1)}{2}$ unordered pairs have been counted, any product with frequency $c$ forms $\frac{c(c - 1)}{2}$ distinct pair combinations, each yielding $8$ valid tuples for a total contribution of $4c(c - 1)$.

### Algorithm

1. Initialize an empty hash map `productCount` mapping each product to the number of unordered pairs that produce it.
2. For every $0 \le i < j < n$:
    - Increment `productCount[nums[i] * nums[j]]` by `1`.
3. Initialize `res = 0`.
4. For each `count` in the values of `productCount`:
    - Add `4 * count * (count - 1)` to `res`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def tupleSameProduct(self, nums: List[int]) -> int:
        product_count = defaultdict(int)
        n = len(nums)
        for i in range(n):
            for j in range(i + 1, n):
                product_count[nums[i] * nums[j]] += 1

        res = 0
        for count in product_count.values():
            res += 4 * count * (count - 1)

        return res
```

```java
public class Solution {
    public int tupleSameProduct(int[] nums) {
        Map<Integer, Integer> productCount = new HashMap<>();
        int n = nums.length;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int product = nums[i] * nums[j];
                productCount.put(product, productCount.getOrDefault(product, 0) + 1);
            }
        }

        int res = 0;
        for (int count : productCount.values()) {
            res += 4 * count * (count - 1);
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int tupleSameProduct(vector<int>& nums) {
        unordered_map<int, int> productCount;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                productCount[nums[i] * nums[j]]++;
            }
        }

        int res = 0;
        for (const auto& [product, count] : productCount) {
            res += 4 * count * (count - 1);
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
    tupleSameProduct(nums) {
        const productCount = new Map();
        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const product = nums[i] * nums[j];
                productCount.set(product, (productCount.get(product) || 0) + 1);
            }
        }

        let res = 0;
        for (const count of productCount.values()) {
            res += 4 * count * (count - 1);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int TupleSameProduct(int[] nums) {
        var productCount = new Dictionary<int, int>();
        int n = nums.Length;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int product = nums[i] * nums[j];
                productCount.TryGetValue(product, out int count);
                productCount[product] = count + 1;
            }
        }

        int res = 0;
        foreach (int count in productCount.Values) {
            res += 4 * count * (count - 1);
        }

        return res;
    }
}
```

```go
func tupleSameProduct(nums []int) int {
    productCount := make(map[int]int)
    n := len(nums)
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            productCount[nums[i]*nums[j]]++
        }
    }

    res := 0
    for _, count := range productCount {
        res += 4 * count * (count - 1)
    }

    return res
}
```

```kotlin
class Solution {
    fun tupleSameProduct(nums: IntArray): Int {
        val productCount = HashMap<Int, Int>()
        val n = nums.size
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val product = nums[i] * nums[j]
                productCount[product] = (productCount[product] ?: 0) + 1
            }
        }

        var res = 0
        for (count in productCount.values) {
            res += 4 * count * (count - 1)
        }

        return res
    }
}
```

```swift
class Solution {
    func tupleSameProduct(_ nums: [Int]) -> Int {
        var productCount = [Int: Int]()
        let n = nums.count
        for i in 0..<n {
            for j in (i + 1)..<n {
                productCount[nums[i] * nums[j], default: 0] += 1
            }
        }

        var res = 0
        for count in productCount.values {
            res += 4 * count * (count - 1)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn tuple_same_product(nums: Vec<i32>) -> i32 {
        let mut product_count = std::collections::HashMap::new();
        let n = nums.len();
        for i in 0..n {
            for j in (i + 1)..n {
                *product_count.entry(nums[i] * nums[j]).or_insert(0) += 1;
            }
        }

        let mut res = 0;
        for &count in product_count.values() {
            res += 4 * count * (count - 1);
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
    tupleSameProduct(nums: number[]): number {
        const productCount = new Map<number, number>();
        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const product = nums[i] * nums[j];
                productCount.set(product, (productCount.get(product) || 0) + 1);
            }
        }

        let res = 0;
        for (const count of productCount.values()) {
            res += 4 * count * (count - 1);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of the array `nums`.

---

## 3. Hash Map (One-Pass)

### Intuition

We can accumulate the answer on the fly without a second pass over the hash map. When we encounter a new pair with product $p$, if $p$ has already been seen `count` times from previous pairs, this new pair can be paired with each of those `count` earlier pairs. Each match produces $8$ ordered tuples, so we immediately add `8 * count` to our total and then increment the frequency of $p$.

### Algorithm

1. Initialize an empty hash map `productCount` and `res = 0`.
2. For every $0 \le i < j < n$:
    - Compute `product = nums[i] * nums[j]`.
    - Let `count` be the current frequency of `product` in `productCount` (default `0`).
    - Add `8 * count` to `res`.
    - Update `productCount[product] = count + 1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def tupleSameProduct(self, nums: List[int]) -> int:
        product_count = defaultdict(int)
        res = 0
        n = len(nums)
        for i in range(n):
            for j in range(i + 1, n):
                product = nums[i] * nums[j]
                res += 8 * product_count[product]
                product_count[product] += 1
        return res
```

```java
public class Solution {
    public int tupleSameProduct(int[] nums) {
        Map<Integer, Integer> productCount = new HashMap<>();
        int res = 0;
        int n = nums.length;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int product = nums[i] * nums[j];
                int count = productCount.getOrDefault(product, 0);
                res += 8 * count;
                productCount.put(product, count + 1);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int tupleSameProduct(vector<int>& nums) {
        unordered_map<int, int> productCount;
        int res = 0;
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int product = nums[i] * nums[j];
                res += 8 * productCount[product];
                productCount[product]++;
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
    tupleSameProduct(nums) {
        const productCount = new Map();
        let res = 0;
        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const product = nums[i] * nums[j];
                const count = productCount.get(product) || 0;
                res += 8 * count;
                productCount.set(product, count + 1);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int TupleSameProduct(int[] nums) {
        var productCount = new Dictionary<int, int>();
        int res = 0;
        int n = nums.Length;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int product = nums[i] * nums[j];
                productCount.TryGetValue(product, out int count);
                res += 8 * count;
                productCount[product] = count + 1;
            }
        }
        return res;
    }
}
```

```go
func tupleSameProduct(nums []int) int {
    productCount := make(map[int]int)
    res := 0
    n := len(nums)
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            product := nums[i] * nums[j]
            res += 8 * productCount[product]
            productCount[product]++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun tupleSameProduct(nums: IntArray): Int {
        val productCount = HashMap<Int, Int>()
        var res = 0
        val n = nums.size
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                val product = nums[i] * nums[j]
                val count = productCount[product] ?: 0
                res += 8 * count
                productCount[product] = count + 1
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func tupleSameProduct(_ nums: [Int]) -> Int {
        var productCount = [Int: Int]()
        var res = 0
        let n = nums.count
        for i in 0..<n {
            for j in (i + 1)..<n {
                let product = nums[i] * nums[j]
                let count = productCount[product, default: 0]
                res += 8 * count
                productCount[product] = count + 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn tuple_same_product(nums: Vec<i32>) -> i32 {
        let mut product_count = std::collections::HashMap::new();
        let mut res = 0;
        let n = nums.len();
        for i in 0..n {
            for j in (i + 1)..n {
                let count = product_count.entry(nums[i] * nums[j]).or_insert(0);
                res += 8 * (*count);
                *count += 1;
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
    tupleSameProduct(nums: number[]): number {
        const productCount = new Map<number, number>();
        let res = 0;
        const n = nums.length;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                const product = nums[i] * nums[j];
                const count = productCount.get(product) || 0;
                res += 8 * count;
                productCount.set(product, count + 1);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n^2)$

> Where $n$ is the length of the array `nums`.

---

## Common Pitfalls

### Missing Permutations of Each Matched Pair

Two distinct unordered pairs $\{a, b\}$ and $\{c, d\}$ with equal products generate $8$ ordered tuples, not $1$, $2$, or $4$. You have $2$ choices for ordering $(a, b)$, $2$ choices for ordering $(c, d)$, and $2$ choices for which pair comes first, so every pair combination must be multiplied by $8$.

### Double-Counting Unordered Pairs

Iterating both `i` and `j` from `0` to `n - 1` (with `i != j`) counts both `(nums[i], nums[j])` and `(nums[j], nums[i])` as distinct pairs, which inflates every product frequency by a factor of $2$. Always restrict the inner loop to `j = i + 1` through `n - 1` so each unordered pair is counted once.

### Using $O(n^3)$ or $O(n^4)$ Brute Force

Checking every triple or quadruple directly will time out when $n = 1000$. Grouping by unordered pair products reduces the search space to $\frac{n(n - 1)}{2}$ products and runs cleanly in $O(n^2)$ time.
