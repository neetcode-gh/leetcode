## 1. Brute Force

::tabs-start

```python
class Solution:
    def subarraysWithMoreOnesThanZeroes(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        res = 0
        for i in range(n):
            balance = 0
            for j in range(i, n):
                balance += 1 if nums[j] == 1 else -1
                if balance > 0:
                    res += 1
        return res % MOD
```

```java
public class Solution {
    public int subarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.length;
        long res = 0;
        for (int i = 0; i < n; i++) {
            int balance = 0;
            for (int j = i; j < n; j++) {
                balance += nums[j] == 1 ? 1 : -1;
                if (balance > 0) {
                    res++;
                }
            }
        }
        return (int) (res % MOD);
    }
}
```

```cpp
class Solution {
public:
    int subarraysWithMoreOnesThanZeroes(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        long long res = 0;
        for (int i = 0; i < n; i++) {
            int balance = 0;
            for (int j = i; j < n; j++) {
                balance += nums[j] == 1 ? 1 : -1;
                if (balance > 0) {
                    res++;
                }
            }
        }
        return res % MOD;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums) {
        const MOD = 1e9 + 7;
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let balance = 0;
            for (let j = i; j < n; j++) {
                balance += nums[j] === 1 ? 1 : -1;
                if (balance > 0) {
                    res++;
                }
            }
        }
        return res % MOD;
    }
}
```

```csharp
public class Solution {
    public int SubarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.Length;
        long res = 0;
        for (int i = 0; i < n; i++) {
            int balance = 0;
            for (int j = i; j < n; j++) {
                balance += nums[j] == 1 ? 1 : -1;
                if (balance > 0) {
                    res++;
                }
            }
        }
        return (int) (res % MOD);
    }
}
```

```go
func subarraysWithMoreOnesThanZeroes(nums []int) int {
    const MOD = 1_000_000_007
    n := len(nums)
    res := 0
    for i := 0; i < n; i++ {
        balance := 0
        for j := i; j < n; j++ {
            if nums[j] == 1 {
                balance++
            } else {
                balance--
            }
            if balance > 0 {
                res++
            }
        }
    }
    return res % MOD
}
```

```kotlin
class Solution {
    fun subarraysWithMoreOnesThanZeroes(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        val n = nums.size
        var res = 0L
        for (i in 0 until n) {
            var balance = 0
            for (j in i until n) {
                balance += if (nums[j] == 1) 1 else -1
                if (balance > 0) {
                    res++
                }
            }
        }
        return (res % MOD).toInt()
    }
}
```

```swift
class Solution {
    func subarraysWithMoreOnesThanZeroes(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        let n = nums.count
        var res = 0
        for i in 0..<n {
            var balance = 0
            for j in i..<n {
                balance += nums[j] == 1 ? 1 : -1
                if balance > 0 {
                    res += 1
                }
            }
        }
        return res % MOD
    }
}
```

```rust
impl Solution {
    pub fn subarrays_with_more_ones_than_zeroes(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut res: i64 = 0;
        for i in 0..n {
            let mut balance = 0;
            for j in i..n {
                balance += if nums[j] == 1 { 1 } else { -1 };
                if balance > 0 {
                    res += 1;
                }
            }
        }
        (res % MOD) as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums: number[]): number {
        const MOD = 1e9 + 7;
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            let balance = 0;
            for (let j = i; j < n; j++) {
                balance += nums[j] === 1 ? 1 : -1;
                if (balance > 0) {
                    res++;
                }
            }
        }
        return res % MOD;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(1)$

---

## 2. Binary Indexed Tree (Fenwick Tree)

::tabs-start

```python
class BIT:
    def __init__(self, size):
        self.n = size + 2
        self.tree = [0] * self.n

    def update(self, index, delta):
        index += 1
        while index < self.n:
            self.tree[index] += delta
            index += index & -index

    def prefix_sum(self, index):
        index += 1
        total = 0
        while index > 0:
            total += self.tree[index]
            index -= index & -index
        return total


class Solution:
    def subarraysWithMoreOnesThanZeroes(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        bit = BIT(2 * n + 2)
        prefix = n + 1
        bit.update(prefix, 1)
        res = 0
        for num in nums:
            prefix += 1 if num == 1 else -1
            res = (res + bit.prefix_sum(prefix - 1)) % MOD
            bit.update(prefix, 1)
        return res
```

```java
class BIT {
    int[] tree;
    int n;

    public BIT(int size) {
        n = size + 2;
        tree = new int[n];
    }

    public void update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    public int prefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }
}

public class Solution {
    public int subarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.length;
        BIT bit = new BIT(2 * n + 2);
        int prefix = n + 1;
        bit.update(prefix, 1);
        long res = 0;
        for (int num : nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + bit.prefixSum(prefix - 1)) % MOD;
            bit.update(prefix, 1);
        }
        return (int) res;
    }
}
```

```cpp
class BIT {
    vector<int> tree;
    int n;
public:
    BIT(int size) {
        n = size + 2;
        tree.assign(n, 0);
    }

    void update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    int prefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }
};

class Solution {
public:
    int subarraysWithMoreOnesThanZeroes(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        BIT bit(2 * n + 2);
        int prefix = n + 1;
        bit.update(prefix, 1);
        long long res = 0;
        for (int num : nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + bit.prefixSum(prefix - 1)) % MOD;
            bit.update(prefix, 1);
        }
        return res;
    }
};
```

```javascript
class BIT {
    /**
     * @constructor
     * @param {number} size
     */
    constructor(size) {
        this.n = size + 2;
        this.tree = new Array(this.n).fill(0);
    }

    /**
     * @param {number} index
     * @param {number} delta
     * @return {void}
     */
    update(index, delta) {
        index++;
        while (index < this.n) {
            this.tree[index] += delta;
            index += index & -index;
        }
    }

    /**
     * @param {number} index
     * @return {number}
     */
    prefixSum(index) {
        index++;
        let sum = 0;
        while (index > 0) {
            sum += this.tree[index];
            index -= index & -index;
        }
        return sum;
    }
}

class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums) {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const bit = new BIT(2 * n + 2);
        let prefix = n + 1;
        bit.update(prefix, 1);
        let res = 0;
        for (const num of nums) {
            prefix += num === 1 ? 1 : -1;
            res = (res + bit.prefixSum(prefix - 1)) % MOD;
            bit.update(prefix, 1);
        }
        return res;
    }
}
```

```csharp
public class BIT {
    private int[] tree;
    private int n;

    public BIT(int size) {
        n = size + 2;
        tree = new int[n];
    }

    public void Update(int index, int delta) {
        index++;
        while (index < n) {
            tree[index] += delta;
            index += index & -index;
        }
    }

    public int PrefixSum(int index) {
        index++;
        int sum = 0;
        while (index > 0) {
            sum += tree[index];
            index -= index & -index;
        }
        return sum;
    }
}

public class Solution {
    public int SubarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.Length;
        BIT bit = new BIT(2 * n + 2);
        int prefix = n + 1;
        bit.Update(prefix, 1);
        long res = 0;
        foreach (int num in nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + bit.PrefixSum(prefix - 1)) % MOD;
            bit.Update(prefix, 1);
        }
        return (int) res;
    }
}
```

```go
type BIT struct {
    tree []int
    n    int
}

func NewBIT(size int) *BIT {
    n := size + 2
    return &BIT{
        tree: make([]int, n),
        n:    n,
    }
}

func (b *BIT) Update(index, delta int) {
    index++
    for index < b.n {
        b.tree[index] += delta
        index += index & -index
    }
}

func (b *BIT) PrefixSum(index int) int {
    index++
    sum := 0
    for index > 0 {
        sum += b.tree[index]
        index -= index & -index
    }
    return sum
}

func subarraysWithMoreOnesThanZeroes(nums []int) int {
    const MOD = 1_000_000_007
    n := len(nums)
    bit := NewBIT(2*n + 2)
    prefix := n + 1
    bit.Update(prefix, 1)
    res := 0
    for _, num := range nums {
        if num == 1 {
            prefix++
        } else {
            prefix--
        }
        res = (res + bit.PrefixSum(prefix-1)) % MOD
        bit.Update(prefix, 1)
    }
    return res
}
```

```kotlin
class BIT(size: Int) {
    private val n = size + 2
    private val tree = IntArray(n)

    fun update(index: Int, delta: Int) {
        var i = index + 1
        while (i < n) {
            tree[i] += delta
            i += i and -i
        }
    }

    fun prefixSum(index: Int): Int {
        var i = index + 1
        var sum = 0
        while (i > 0) {
            sum += tree[i]
            i -= i and -i
        }
        return sum
    }
}

class Solution {
    fun subarraysWithMoreOnesThanZeroes(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        val n = nums.size
        val bit = BIT(2 * n + 2)
        var prefix = n + 1
        bit.update(prefix, 1)
        var res = 0L
        for (num in nums) {
            prefix += if (num == 1) 1 else -1
            res = (res + bit.prefixSum(prefix - 1)) % MOD
            bit.update(prefix, 1)
        }
        return res.toInt()
    }
}
```

```swift
class BIT {
    private var tree: [Int]
    private var n: Int

    init(_ size: Int) {
        n = size + 2
        tree = [Int](repeating: 0, count: n)
    }

    func update(_ index: Int, _ delta: Int) {
        var i = index + 1
        while i < n {
            tree[i] += delta
            i += i & -i
        }
    }

    func prefixSum(_ index: Int) -> Int {
        var i = index + 1
        var sum = 0
        while i > 0 {
            sum += tree[i]
            i -= i & -i
        }
        return sum
    }
}

class Solution {
    func subarraysWithMoreOnesThanZeroes(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        let n = nums.count
        let bit = BIT(2 * n + 2)
        var prefix = n + 1
        bit.update(prefix, 1)
        var res = 0
        for num in nums {
            prefix += num == 1 ? 1 : -1
            res = (res + bit.prefixSum(prefix - 1)) % MOD
            bit.update(prefix, 1)
        }
        return res
    }
}
```

```rust
struct BIT {
    tree: Vec<i32>,
    n: usize,
}

impl BIT {
    fn new(size: usize) -> Self {
        let n = size + 2;
        BIT { tree: vec![0; n], n }
    }

    fn update(&mut self, index: usize, delta: i32) {
        let mut i = index + 1;
        while i < self.n {
            self.tree[i] += delta;
            i += i & i.wrapping_neg();
        }
    }

    fn prefix_sum(&self, index: usize) -> i32 {
        let mut i = index + 1;
        let mut sum = 0;
        while i > 0 {
            sum += self.tree[i];
            i -= i & i.wrapping_neg();
        }
        sum
    }
}

impl Solution {
    pub fn subarrays_with_more_ones_than_zeroes(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut bit = BIT::new(2 * n + 2);
        let mut prefix = n + 1;
        bit.update(prefix, 1);
        let mut res: i64 = 0;
        for &num in &nums {
            if num == 1 {
                prefix += 1;
            } else {
                prefix -= 1;
            }
            res = (res + bit.prefix_sum(prefix - 1) as i64) % MOD;
            bit.update(prefix, 1);
        }
        res as i32
    }
}
```

```typescript
class BIT {
    private n: number;
    private tree: number[];

    /**
     * @param {number} size
     */
    constructor(size: number) {
        this.n = size + 2;
        this.tree = new Array(this.n).fill(0);
    }

    /**
     * @param {number} index
     * @param {number} delta
     * @return {void}
     */
    update(index: number, delta: number): void {
        index++;
        while (index < this.n) {
            this.tree[index] += delta;
            index += index & -index;
        }
    }

    /**
     * @param {number} index
     * @return {number}
     */
    prefixSum(index: number): number {
        index++;
        let sum = 0;
        while (index > 0) {
            sum += this.tree[index];
            index -= index & -index;
        }
        return sum;
    }
}

class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums: number[]): number {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const bit = new BIT(2 * n + 2);
        let prefix = n + 1;
        bit.update(prefix, 1);
        let res = 0;
        for (const num of nums) {
            prefix += num === 1 ? 1 : -1;
            res = (res + bit.prefixSum(prefix - 1)) % MOD;
            bit.update(prefix, 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 3. Segment Tree

::tabs-start

```python
class SegmentTree:
    def __init__(self, N):
        self.n = N
        while (self.n & (self.n - 1)) != 0:
            self.n += 1
        self.tree = [0] * (2 * self.n)

    def update(self, i, val):
        self.tree[self.n + i] += val
        j = (self.n + i) >> 1
        while j >= 1:
            self.tree[j] = self.tree[j << 1] + self.tree[j << 1 | 1]
            j >>= 1

    def query(self, l, r):
        if l > r:
            return 0
        res = 0
        l += self.n
        r += self.n + 1
        while l < r:
            if l & 1:
                res += self.tree[l]
                l += 1
            if r & 1:
                r -= 1
                res += self.tree[r]
            l >>= 1
            r >>= 1
        return res


class Solution:
    def subarraysWithMoreOnesThanZeroes(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        segTree = SegmentTree(2 * n + 2)
        prefix = n + 1
        segTree.update(prefix, 1)
        res = 0
        for num in nums:
            prefix += 1 if num == 1 else -1
            res = (res + segTree.query(0, prefix - 1)) % MOD
            segTree.update(prefix, 1)
        return res
```

```java
class SegmentTree {
    int n;
    int[] tree;

    public SegmentTree(int N) {
        n = N;
        while ((n & (n - 1)) != 0) {
            n++;
        }
        tree = new int[2 * n];
    }

    void update(int i, int val) {
        tree[n + i] += val;
        int j = (n + i) >> 1;
        while (j >= 1) {
            tree[j] = tree[j << 1] + tree[j << 1 | 1];
            j >>= 1;
        }
    }

    int query(int l, int r) {
        if (l > r) {
            return 0;
        }
        int res = 0;
        l += n;
        r += n + 1;
        while (l < r) {
            if ((l & 1) != 0) {
                res += tree[l];
                l++;
            }
            if ((r & 1) != 0) {
                r--;
                res += tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
}

public class Solution {
    public int subarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.length;
        SegmentTree segTree = new SegmentTree(2 * n + 2);
        int prefix = n + 1;
        segTree.update(prefix, 1);
        long res = 0;
        for (int num : nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + segTree.query(0, prefix - 1)) % MOD;
            segTree.update(prefix, 1);
        }
        return (int) res;
    }
}
```

```cpp
class SegmentTree {
public:
    int n;
    vector<int> tree;

    SegmentTree(int N) {
        n = N;
        while (n & (n - 1)) {
            n++;
        }
        tree.resize(2 * n);
    }

    void update(int i, int val) {
        tree[n + i] += val;
        int j = (n + i) >> 1;
        while (j >= 1) {
            tree[j] = tree[j << 1] + tree[j << 1 | 1];
            j >>= 1;
        }
    }

    int query(int l, int r) {
        if (l > r) {
            return 0;
        }
        int res = 0;
        l += n;
        r += n + 1;
        while (l < r) {
            if (l & 1) {
                res += tree[l];
                l++;
            }
            if (r & 1) {
                r--;
                res += tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

class Solution {
public:
    int subarraysWithMoreOnesThanZeroes(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        SegmentTree segTree(2 * n + 2);
        int prefix = n + 1;
        segTree.update(prefix, 1);
        long long res = 0;
        for (int num : nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + segTree.query(0, prefix - 1)) % MOD;
            segTree.update(prefix, 1);
        }
        return res;
    }
};
```

```javascript
class SegmentTree {
    /**
     * @constructor
     * @param {number} N
     */
    constructor(N) {
        this.n = N;
        while ((this.n & (this.n - 1)) !== 0) {
            this.n++;
        }
        this.tree = new Array(2 * this.n).fill(0);
    }

    /**
     * @param {number} i
     * @param {number} val
     */
    update(i, val) {
        this.tree[this.n + i] += val;
        let j = (this.n + i) >> 1;
        while (j >= 1) {
            this.tree[j] = this.tree[j << 1] + this.tree[(j << 1) | 1];
            j >>= 1;
        }
    }

    /**
     * @param {number} l
     * @param {number} r
     * @return {number}
     */
    query(l, r) {
        if (l > r) {
            return 0;
        }
        let res = 0;
        l += this.n;
        r += this.n + 1;
        while (l < r) {
            if (l & 1) {
                res += this.tree[l];
                l++;
            }
            if (r & 1) {
                r--;
                res += this.tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
}

class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums) {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const segTree = new SegmentTree(2 * n + 2);
        let prefix = n + 1;
        segTree.update(prefix, 1);
        let res = 0;
        for (const num of nums) {
            prefix += num === 1 ? 1 : -1;
            res = (res + segTree.query(0, prefix - 1)) % MOD;
            segTree.update(prefix, 1);
        }
        return res;
    }
}
```

```csharp
public class SegmentTree {
    private int n;
    private int[] tree;

    public SegmentTree(int N) {
        n = N;
        while ((n & (n - 1)) != 0) {
            n++;
        }
        tree = new int[2 * n];
    }

    public void Update(int i, int val) {
        tree[n + i] += val;
        int j = (n + i) >> 1;
        while (j >= 1) {
            tree[j] = tree[2 * j] + tree[2 * j + 1];
            j >>= 1;
        }
    }

    public int Query(int l, int r) {
        if (l > r) {
            return 0;
        }
        int res = 0;
        l += n;
        r += n + 1;
        while (l < r) {
            if ((l & 1) == 1) {
                res += tree[l];
                l++;
            }
            if ((r & 1) == 1) {
                r--;
                res += tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
}

public class Solution {
    public int SubarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.Length;
        SegmentTree segTree = new SegmentTree(2 * n + 2);
        int prefix = n + 1;
        segTree.Update(prefix, 1);
        long res = 0;
        foreach (int num in nums) {
            prefix += num == 1 ? 1 : -1;
            res = (res + segTree.Query(0, prefix - 1)) % MOD;
            segTree.Update(prefix, 1);
        }
        return (int) res;
    }
}
```

```go
type SegmentTree struct {
    n    int
    tree []int
}

func NewSegmentTree(N int) *SegmentTree {
    n := N
    for (n & (n - 1)) != 0 {
        n++
    }
    tree := make([]int, 2*n)
    return &SegmentTree{n: n, tree: tree}
}

func (seg *SegmentTree) Update(i, val int) {
    seg.tree[seg.n+i] += val
    j := (seg.n + i) >> 1
    for j >= 1 {
        seg.tree[j] = seg.tree[j<<1] + seg.tree[j<<1|1]
        j >>= 1
    }
}

func (seg *SegmentTree) Query(l, r int) int {
    if l > r {
        return 0
    }
    res := 0
    l += seg.n
    r += seg.n + 1
    for l < r {
        if l&1 != 0 {
            res += seg.tree[l]
            l++
        }
        if r&1 != 0 {
            r--
            res += seg.tree[r]
        }
        l >>= 1
        r >>= 1
    }
    return res
}

func subarraysWithMoreOnesThanZeroes(nums []int) int {
    const MOD = 1_000_000_007
    n := len(nums)
    segTree := NewSegmentTree(2*n + 2)
    prefix := n + 1
    segTree.Update(prefix, 1)
    res := 0
    for _, num := range nums {
        if num == 1 {
            prefix++
        } else {
            prefix--
        }
        res = (res + segTree.Query(0, prefix-1)) % MOD
        segTree.Update(prefix, 1)
    }
    return res
}
```

```kotlin
class SegmentTree(N: Int) {
    var n: Int = N
    var tree: IntArray

    init {
        while ((n and (n - 1)) != 0) {
            n++
        }
        tree = IntArray(2 * n)
    }

    fun update(i: Int, value: Int) {
        tree[n + i] += value
        var j = (n + i) / 2
        while (j >= 1) {
            tree[j] = tree[j * 2] + tree[j * 2 + 1]
            j /= 2
        }
    }

    fun query(l: Int, r: Int): Int {
        if (l > r) return 0
        var res = 0
        var left = l + n
        var right = r + n + 1
        while (left < right) {
            if (left and 1 != 0) {
                res += tree[left]
                left++
            }
            if (right and 1 != 0) {
                right--
                res += tree[right]
            }
            left /= 2
            right /= 2
        }
        return res
    }
}

class Solution {
    fun subarraysWithMoreOnesThanZeroes(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        val n = nums.size
        val segTree = SegmentTree(2 * n + 2)
        var prefix = n + 1
        segTree.update(prefix, 1)
        var res = 0L
        for (num in nums) {
            prefix += if (num == 1) 1 else -1
            res = (res + segTree.query(0, prefix - 1)) % MOD
            segTree.update(prefix, 1)
        }
        return res.toInt()
    }
}
```

```swift
class SegmentTree {
    private var n: Int
    private var tree: [Int]

    init(_ N: Int) {
        self.n = N
        while (self.n & (self.n - 1)) != 0 {
            self.n += 1
        }
        self.tree = Array(repeating: 0, count: 2 * self.n)
    }

    func update(_ i: Int, _ val: Int) {
        tree[n + i] += val
        var j = (n + i) >> 1
        while j >= 1 {
            tree[j] = tree[j << 1] + tree[j << 1 | 1]
            j >>= 1
        }
    }

    func query(_ l: Int, _ r: Int) -> Int {
        if l > r {
            return 0
        }
        var res = 0
        var l = l + n
        var r = r + n + 1
        while l < r {
            if l & 1 == 1 {
                res += tree[l]
                l += 1
            }
            if r & 1 == 1 {
                r -= 1
                res += tree[r]
            }
            l >>= 1
            r >>= 1
        }
        return res
    }
}

class Solution {
    func subarraysWithMoreOnesThanZeroes(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        let n = nums.count
        let segTree = SegmentTree(2 * n + 2)
        var prefix = n + 1
        segTree.update(prefix, 1)
        var res = 0
        for num in nums {
            prefix += num == 1 ? 1 : -1
            res = (res + segTree.query(0, prefix - 1)) % MOD
            segTree.update(prefix, 1)
        }
        return res
    }
}
```

```rust
struct SegmentTree {
    n: usize,
    tree: Vec<i32>,
}

impl SegmentTree {
    fn new(mut n: usize) -> Self {
        while n & (n - 1) != 0 {
            n += 1;
        }
        Self { n, tree: vec![0; 2 * n] }
    }

    fn update(&mut self, i: usize, val: i32) {
        self.tree[self.n + i] += val;
        let mut j = (self.n + i) >> 1;
        while j >= 1 {
            self.tree[j] = self.tree[j << 1] + self.tree[j << 1 | 1];
            j >>= 1;
        }
    }

    fn query(&self, l: usize, r: usize) -> i32 {
        if l > r {
            return 0;
        }
        let (mut l, mut r) = (l + self.n, r + self.n + 1);
        let mut res = 0;
        while l < r {
            if l & 1 == 1 {
                res += self.tree[l];
                l += 1;
            }
            if r & 1 == 1 {
                r -= 1;
                res += self.tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        res
    }
}

impl Solution {
    pub fn subarrays_with_more_ones_than_zeroes(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut seg_tree = SegmentTree::new(2 * n + 2);
        let mut prefix = n + 1;
        seg_tree.update(prefix, 1);
        let mut res: i64 = 0;
        for &num in &nums {
            if num == 1 {
                prefix += 1;
            } else {
                prefix -= 1;
            }
            res = (res + seg_tree.query(0, prefix - 1) as i64) % MOD;
            seg_tree.update(prefix, 1);
        }
        res as i32
    }
}
```

```typescript
class SegmentTree {
    private n: number;
    private tree: number[];

    /**
     * @param {number} N
     */
    constructor(N: number) {
        this.n = N;
        while ((this.n & (this.n - 1)) !== 0) {
            this.n++;
        }
        this.tree = new Array(2 * this.n).fill(0);
    }

    /**
     * @param {number} i
     * @param {number} val
     * @return {void}
     */
    update(i: number, val: number): void {
        this.tree[this.n + i] += val;
        let j = (this.n + i) >> 1;
        while (j >= 1) {
            this.tree[j] = this.tree[j << 1] + this.tree[(j << 1) | 1];
            j >>= 1;
        }
    }

    /**
     * @param {number} l
     * @param {number} r
     * @return {number}
     */
    query(l: number, r: number): number {
        if (l > r) {
            return 0;
        }
        let res = 0;
        l += this.n;
        r += this.n + 1;
        while (l < r) {
            if (l & 1) {
                res += this.tree[l];
                l++;
            }
            if (r & 1) {
                r--;
                res += this.tree[r];
            }
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
}

class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums: number[]): number {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const segTree = new SegmentTree(2 * n + 2);
        let prefix = n + 1;
        segTree.update(prefix, 1);
        let res = 0;
        for (const num of nums) {
            prefix += num === 1 ? 1 : -1;
            res = (res + segTree.query(0, prefix - 1)) % MOD;
            segTree.update(prefix, 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

---

## 4. Dynamic Programming

::tabs-start

```python
class Solution:
    def subarraysWithMoreOnesThanZeroes(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        count = [0] * (2 * n + 1)
        prefix = n
        count[prefix] = 1
        less = 0
        res = 0
        for num in nums:
            if num == 1:
                less += count[prefix]
                prefix += 1
            else:
                prefix -= 1
                less -= count[prefix]
            res = (res + less) % MOD
            count[prefix] += 1
        return res
```

```java
public class Solution {
    public int subarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.length;
        int[] count = new int[2 * n + 1];
        int prefix = n;
        count[prefix] = 1;
        int less = 0;
        long res = 0;
        for (int num : nums) {
            if (num == 1) {
                less += count[prefix];
                prefix++;
            } else {
                prefix--;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix]++;
        }
        return (int) res;
    }
}
```

```cpp
class Solution {
public:
    int subarraysWithMoreOnesThanZeroes(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        vector<int> count(2 * n + 1, 0);
        int prefix = n;
        count[prefix] = 1;
        int less = 0;
        long long res = 0;
        for (int num : nums) {
            if (num == 1) {
                less += count[prefix];
                prefix++;
            } else {
                prefix--;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix]++;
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
    subarraysWithMoreOnesThanZeroes(nums) {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const count = new Array(2 * n + 1).fill(0);
        let prefix = n;
        count[prefix] = 1;
        let less = 0;
        let res = 0;
        for (const num of nums) {
            if (num === 1) {
                less += count[prefix];
                prefix++;
            } else {
                prefix--;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix]++;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int SubarraysWithMoreOnesThanZeroes(int[] nums) {
        int MOD = 1_000_000_007;
        int n = nums.Length;
        int[] count = new int[2 * n + 1];
        int prefix = n;
        count[prefix] = 1;
        int less = 0;
        long res = 0;
        foreach (int num in nums) {
            if (num == 1) {
                less += count[prefix];
                prefix++;
            } else {
                prefix--;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix]++;
        }
        return (int) res;
    }
}
```

```go
func subarraysWithMoreOnesThanZeroes(nums []int) int {
    const MOD = 1_000_000_007
    n := len(nums)
    count := make([]int, 2*n+1)
    prefix := n
    count[prefix] = 1
    less := 0
    res := 0
    for _, num := range nums {
        if num == 1 {
            less += count[prefix]
            prefix++
        } else {
            prefix--
            less -= count[prefix]
        }
        res = (res + less) % MOD
        count[prefix]++
    }
    return res
}
```

```kotlin
class Solution {
    fun subarraysWithMoreOnesThanZeroes(nums: IntArray): Int {
        val MOD = 1_000_000_007L
        val n = nums.size
        val count = IntArray(2 * n + 1)
        var prefix = n
        count[prefix] = 1
        var less = 0
        var res = 0L
        for (num in nums) {
            if (num == 1) {
                less += count[prefix]
                prefix++
            } else {
                prefix--
                less -= count[prefix]
            }
            res = (res + less) % MOD
            count[prefix]++
        }
        return res.toInt()
    }
}
```

```swift
class Solution {
    func subarraysWithMoreOnesThanZeroes(_ nums: [Int]) -> Int {
        let MOD = 1_000_000_007
        let n = nums.count
        var count = [Int](repeating: 0, count: 2 * n + 1)
        var prefix = n
        count[prefix] = 1
        var less = 0
        var res = 0
        for num in nums {
            if num == 1 {
                less += count[prefix]
                prefix += 1
            } else {
                prefix -= 1
                less -= count[prefix]
            }
            res = (res + less) % MOD
            count[prefix] += 1
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn subarrays_with_more_ones_than_zeroes(nums: Vec<i32>) -> i32 {
        const MOD: i64 = 1_000_000_007;
        let n = nums.len();
        let mut count = vec![0i64; 2 * n + 1];
        let mut prefix = n;
        count[prefix] = 1;
        let mut less: i64 = 0;
        let mut res: i64 = 0;
        for &num in &nums {
            if num == 1 {
                less += count[prefix];
                prefix += 1;
            } else {
                prefix -= 1;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix] += 1;
        }
        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    subarraysWithMoreOnesThanZeroes(nums: number[]): number {
        const MOD = 1e9 + 7;
        const n = nums.length;
        const count: number[] = new Array(2 * n + 1).fill(0);
        let prefix = n;
        count[prefix] = 1;
        let less = 0;
        let res = 0;
        for (const num of nums) {
            if (num === 1) {
                less += count[prefix];
                prefix++;
            } else {
                prefix--;
                less -= count[prefix];
            }
            res = (res + less) % MOD;
            count[prefix]++;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$
