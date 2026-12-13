## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Storing non-zero index-value mappings for constant-time lookups
- **Two Pointers** - Scanning two sorted lists of index-value pairs simultaneously
- **Binary Search** - Searching for matching indices in a sorted list in logarithmic time

---

## 1. Hash Map

### Intuition

Because a sparse vector contains mostly zeros and any product involving zero contributes `0` to the dot product, we only need to store non-zero elements. A hash map mapping each non-zero index to its value compresses the vector to only its non-zero entries. To compute the dot product, we iterate over the smaller hash map and check whether each index also exists in the other vector's map.

### Algorithm

1. In the constructor, initialize a hash map `nonZero` and store `(i -> nums[i])` for every index `i` where `nums[i] != 0`.
2. In `dotProduct(vec)`:
   - Compare the sizes of `self.nonZero` and `vec.nonZero` so we always iterate over the smaller map.
   - Initialize `res = 0`.
   - For each `(idx, val)` in the smaller map:
     - If `idx` exists in the larger map, add `val * otherVal` to `res`.
3. Return `res`.

::tabs-start

```python
class SparseVector:

    def __init__(self, nums: List[int]):
        self.nonZero = {}
        for i, num in enumerate(nums):
            if num != 0:
                self.nonZero[i] = num

    def dotProduct(self, vec: 'SparseVector') -> int:
        a, b = self.nonZero, vec.nonZero
        if len(a) > len(b):
            a, b = b, a

        res = 0
        for idx, val in a.items():
            if idx in b:
                res += val * b[idx]
        return res
```

```java
public class SparseVector {
    private Map<Integer, Integer> nonZero;

    public SparseVector(int[] nums) {
        nonZero = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            if (nums[i] != 0) {
                nonZero.put(i, nums[i]);
            }
        }
    }

    public int dotProduct(SparseVector vec) {
        Map<Integer, Integer> a = this.nonZero;
        Map<Integer, Integer> b = vec.nonZero;
        if (a.size() > b.size()) {
            Map<Integer, Integer> temp = a;
            a = b;
            b = temp;
        }

        int res = 0;
        for (Map.Entry<Integer, Integer> entry : a.entrySet()) {
            int idx = entry.getKey();
            if (b.containsKey(idx)) {
                res += entry.getValue() * b.get(idx);
            }
        }
        return res;
    }
}
```

```cpp
class SparseVector {
private:
    unordered_map<int, int> nonZero;

public:
    SparseVector(vector<int>& nums) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] != 0) {
                nonZero[i] = nums[i];
            }
        }
    }

    int dotProduct(SparseVector& vec) {
        const unordered_map<int, int>* a = &nonZero;
        const unordered_map<int, int>* b = &vec.nonZero;
        if (a->size() > b->size()) {
            swap(a, b);
        }

        int res = 0;
        for (const auto& [idx, val] : *a) {
            auto it = b->find(idx);
            if (it != b->end()) {
                res += val * it->second;
            }
        }
        return res;
    }
};
```

```javascript
class SparseVector {
    /**
     * @param {number[]} nums
     */
    constructor(nums) {
        this.nonZero = new Map();
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.nonZero.set(i, nums[i]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec) {
        let a = this.nonZero;
        let b = vec.nonZero;
        if (a.size > b.size) {
            [a, b] = [b, a];
        }

        let res = 0;
        for (const [idx, val] of a) {
            if (b.has(idx)) {
                res += val * b.get(idx);
            }
        }
        return res;
    }
}
```

```csharp
public class SparseVector {
    private Dictionary<int, int> nonZero;

    public SparseVector(int[] nums) {
        nonZero = new Dictionary<int, int>();
        for (int i = 0; i < nums.Length; i++) {
            if (nums[i] != 0) {
                nonZero[i] = nums[i];
            }
        }
    }

    public int DotProduct(SparseVector vec) {
        Dictionary<int, int> a = this.nonZero;
        Dictionary<int, int> b = vec.nonZero;
        if (a.Count > b.Count) {
            Dictionary<int, int> temp = a;
            a = b;
            b = temp;
        }

        int res = 0;
        foreach (var pair in a) {
            if (b.TryGetValue(pair.Key, out int otherVal)) {
                res += pair.Value * otherVal;
            }
        }
        return res;
    }
}
```

```go
type SparseVector struct {
    nonZero map[int]int
}

func Constructor(nums []int) SparseVector {
    nonZero := make(map[int]int)
    for i, num := range nums {
        if num != 0 {
            nonZero[i] = num
        }
    }
    return SparseVector{nonZero: nonZero}
}

func (this *SparseVector) DotProduct(vec SparseVector) int {
    a, b := this.nonZero, vec.nonZero
    if len(a) > len(b) {
        a, b = b, a
    }

    res := 0
    for idx, val := range a {
        if otherVal, ok := b[idx]; ok {
            res += val * otherVal
        }
    }
    return res
}
```

```kotlin
class SparseVector(nums: IntArray) {
    private val nonZero = mutableMapOf<Int, Int>()

    init {
        for (i in nums.indices) {
            if (nums[i] != 0) {
                nonZero[i] = nums[i]
            }
        }
    }

    fun dotProduct(vec: SparseVector): Int {
        var a = this.nonZero
        var b = vec.nonZero
        if (a.size > b.size) {
            val temp = a
            a = b
            b = temp
        }

        var res = 0
        for ((idx, val1) in a) {
            val val2 = b[idx]
            if (val2 != null) {
                res += val1 * val2
            }
        }
        return res
    }
}
```

```swift
class SparseVector {
    private var nonZero: [Int: Int]

    init(_ nums: [Int]) {
        self.nonZero = [:]
        for (i, num) in nums.enumerated() {
            if num != 0 {
                self.nonZero[i] = num
            }
        }
    }

    func dotProduct(_ vec: SparseVector) -> Int {
        var a = self.nonZero
        var b = vec.nonZero
        if a.count > b.count {
            swap(&a, &b)
        }

        var res = 0
        for (idx, val) in a {
            if let otherVal = b[idx] {
                res += val * otherVal
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

struct SparseVector {
    non_zero: HashMap<usize, i32>,
}

impl SparseVector {
    fn new(nums: Vec<i32>) -> Self {
        let mut non_zero = HashMap::new();
        for (i, num) in nums.into_iter().enumerate() {
            if num != 0 {
                non_zero.insert(i, num);
            }
        }
        SparseVector { non_zero }
    }

    fn dot_product(&self, vec: &SparseVector) -> i32 {
        let (a, b) = if self.non_zero.len() <= vec.non_zero.len() {
            (&self.non_zero, &vec.non_zero)
        } else {
            (&vec.non_zero, &self.non_zero)
        };

        let mut res = 0;
        for (&idx, &val) in a {
            if let Some(&other_val) = b.get(&idx) {
                res += val * other_val;
            }
        }
        res
    }
}
```

```typescript
class SparseVector {
    private nonZero: Map<number, number>;

    /**
     * @param {number[]} nums
     */
    constructor(nums: number[]) {
        this.nonZero = new Map();
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.nonZero.set(i, nums[i]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec: SparseVector): number {
        let a = this.nonZero;
        let b = vec.nonZero;
        if (a.size > b.size) {
            [a, b] = [b, a];
        }

        let res = 0;
        for (const [idx, val] of a) {
            if (b.has(idx)) {
                res += val * b.get(idx)!;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for creating the `SparseVector`.
  - $O(\min(L_1, L_2))$ on average for `dotProduct`.
- Space complexity: $O(L)$ to store the non-zero entries in the hash map.

> Where $n$ is the length of the input array, and $L, L_1, L_2$ are the numbers of non-zero elements in the vectors.

---

## 2. Index-Value Pairs (Two Pointers)

### Intuition

Hash maps incur hashing overhead and potential hash collisions on large vectors. Instead, we can store non-zero elements as a list of `(index, value)` pairs. Because we build this list by scanning `nums` from left to right, the pairs are naturally sorted by index. Computing the dot product then reduces to merging two sorted lists with two pointers: whenever both pointers land on the same index, we multiply their values and add to the result.

### Algorithm

1. In the constructor, scan `nums` and append `(i, nums[i])` to `pairs` whenever `nums[i] != 0`.
2. In `dotProduct(vec)`:
   - Initialize `res = 0`, `p = 0`, and `q = 0`.
   - While `p < len(self.pairs)` and `q < len(vec.pairs)`:
     - If `self.pairs[p][0] == vec.pairs[q][0]`, add `self.pairs[p][1] * vec.pairs[q][1]` to `res`, and increment both `p` and `q`.
     - Else if `self.pairs[p][0] < vec.pairs[q][0]`, increment `p`.
     - Else, increment `q`.
3. Return `res`.

::tabs-start

```python
class SparseVector:

    def __init__(self, nums: List[int]):
        self.pairs = []
        for i, num in enumerate(nums):
            if num != 0:
                self.pairs.append((i, num))

    def dotProduct(self, vec: 'SparseVector') -> int:
        res = 0
        p = q = 0
        while p < len(self.pairs) and q < len(vec.pairs):
            if self.pairs[p][0] == vec.pairs[q][0]:
                res += self.pairs[p][1] * vec.pairs[q][1]
                p += 1
                q += 1
            elif self.pairs[p][0] < vec.pairs[q][0]:
                p += 1
            else:
                q += 1
        return res
```

```java
public class SparseVector {
    private List<int[]> pairs;

    public SparseVector(int[] nums) {
        pairs = new ArrayList<>();
        for (int i = 0; i < nums.length; i++) {
            if (nums[i] != 0) {
                pairs.add(new int[]{i, nums[i]});
            }
        }
    }

    public int dotProduct(SparseVector vec) {
        int res = 0, p = 0, q = 0;
        while (p < pairs.size() && q < vec.pairs.size()) {
            if (pairs.get(p)[0] == vec.pairs.get(q)[0]) {
                res += pairs.get(p)[1] * vec.pairs.get(q)[1];
                p++;
                q++;
            } else if (pairs.get(p)[0] < vec.pairs.get(q)[0]) {
                p++;
            } else {
                q++;
            }
        }
        return res;
    }
}
```

```cpp
class SparseVector {
private:
    vector<pair<int, int>> pairs;

public:
    SparseVector(vector<int>& nums) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] != 0) {
                pairs.push_back({i, nums[i]});
            }
        }
    }

    int dotProduct(SparseVector& vec) {
        int res = 0, p = 0, q = 0;
        while (p < pairs.size() && q < vec.pairs.size()) {
            if (pairs[p].first == vec.pairs[q].first) {
                res += pairs[p].second * vec.pairs[q].second;
                p++;
                q++;
            } else if (pairs[p].first < vec.pairs[q].first) {
                p++;
            } else {
                q++;
            }
        }
        return res;
    }
};
```

```javascript
class SparseVector {
    /**
     * @param {number[]} nums
     */
    constructor(nums) {
        this.pairs = [];
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.pairs.push([i, nums[i]]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec) {
        let res = 0, p = 0, q = 0;
        while (p < this.pairs.length && q < vec.pairs.length) {
            if (this.pairs[p][0] === vec.pairs[q][0]) {
                res += this.pairs[p][1] * vec.pairs[q][1];
                p++;
                q++;
            } else if (this.pairs[p][0] < vec.pairs[q][0]) {
                p++;
            } else {
                q++;
            }
        }
        return res;
    }
}
```

```csharp
public class SparseVector {
    private List<int[]> pairs;

    public SparseVector(int[] nums) {
        pairs = new List<int[]>();
        for (int i = 0; i < nums.Length; i++) {
            if (nums[i] != 0) {
                pairs.Add(new int[] { i, nums[i] });
            }
        }
    }

    public int DotProduct(SparseVector vec) {
        int res = 0, p = 0, q = 0;
        while (p < pairs.Count && q < vec.pairs.Count) {
            if (pairs[p][0] == vec.pairs[q][0]) {
                res += pairs[p][1] * vec.pairs[q][1];
                p++;
                q++;
            } else if (pairs[p][0] < vec.pairs[q][0]) {
                p++;
            } else {
                q++;
            }
        }
        return res;
    }
}
```

```go
type SparseVector struct {
    pairs [][2]int
}

func Constructor(nums []int) SparseVector {
    pairs := make([][2]int, 0)
    for i, num := range nums {
        if num != 0 {
            pairs = append(pairs, [2]int{i, num})
        }
    }
    return SparseVector{pairs: pairs}
}

func (this *SparseVector) DotProduct(vec SparseVector) int {
    res := 0
    p, q := 0, 0
    for p < len(this.pairs) && q < len(vec.pairs) {
        if this.pairs[p][0] == vec.pairs[q][0] {
            res += this.pairs[p][1] * vec.pairs[q][1]
            p++
            q++
        } else if this.pairs[p][0] < vec.pairs[q][0] {
            p++
        } else {
            q++
        }
    }
    return res
}
```

```kotlin
class SparseVector(nums: IntArray) {
    private val pairs = mutableListOf<IntArray>()

    init {
        for (i in nums.indices) {
            if (nums[i] != 0) {
                pairs.add(intArrayOf(i, nums[i]))
            }
        }
    }

    fun dotProduct(vec: SparseVector): Int {
        var res = 0
        var p = 0
        var q = 0
        while (p < pairs.size && q < vec.pairs.size) {
            if (pairs[p][0] == vec.pairs[q][0]) {
                res += pairs[p][1] * vec.pairs[q][1]
                p++
                q++
            } else if (pairs[p][0] < vec.pairs[q][0]) {
                p++
            } else {
                q++
            }
        }
        return res
    }
}
```

```swift
class SparseVector {
    private var pairs: [(Int, Int)]

    init(_ nums: [Int]) {
        self.pairs = []
        for (i, num) in nums.enumerated() {
            if num != 0 {
                self.pairs.append((i, num))
            }
        }
    }

    func dotProduct(_ vec: SparseVector) -> Int {
        var res = 0
        var p = 0
        var q = 0
        while p < pairs.count && q < vec.pairs.count {
            if pairs[p].0 == vec.pairs[q].0 {
                res += pairs[p].1 * vec.pairs[q].1
                p += 1
                q += 1
            } else if pairs[p].0 < vec.pairs[q].0 {
                p += 1
            } else {
                q += 1
            }
        }
        return res
    }
}
```

```rust
struct SparseVector {
    pairs: Vec<(usize, i32)>,
}

impl SparseVector {
    fn new(nums: Vec<i32>) -> Self {
        let mut pairs = Vec::new();
        for (i, num) in nums.into_iter().enumerate() {
            if num != 0 {
                pairs.push((i, num));
            }
        }
        SparseVector { pairs }
    }

    fn dot_product(&self, vec: &SparseVector) -> i32 {
        let mut res = 0;
        let (mut p, mut q) = (0, 0);
        while p < self.pairs.len() && q < vec.pairs.len() {
            if self.pairs[p].0 == vec.pairs[q].0 {
                res += self.pairs[p].1 * vec.pairs[q].1;
                p += 1;
                q += 1;
            } else if self.pairs[p].0 < vec.pairs[q].0 {
                p += 1;
            } else {
                q += 1;
            }
        }
        res
    }
}
```

```typescript
class SparseVector {
    private pairs: [number, number][];

    /**
     * @param {number[]} nums
     */
    constructor(nums: number[]) {
        this.pairs = [];
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.pairs.push([i, nums[i]]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec: SparseVector): number {
        let res = 0, p = 0, q = 0;
        while (p < this.pairs.length && q < vec.pairs.length) {
            if (this.pairs[p][0] === vec.pairs[q][0]) {
                res += this.pairs[p][1] * vec.pairs[q][1];
                p++;
                q++;
            } else if (this.pairs[p][0] < vec.pairs[q][0]) {
                p++;
            } else {
                q++;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for creating the `SparseVector`.
  - $O(L_1 + L_2)$ for `dotProduct`.
- Space complexity: $O(L)$ to store the non-zero `(index, value)` pairs.

> Where $n$ is the length of the input array, and $L, L_1, L_2$ are the numbers of non-zero elements in the vectors.

---

## 3. Index-Value Pairs (Binary Search)

### Intuition

Consider the follow-up question: what if only one vector is sparse and the other is dense ($L_1 \ll L_2$)? A two-pointer scan visits every element of the dense vector in $O(L_1 + L_2)$ time. Instead, we can iterate over the shorter list of `(index, value)` pairs and binary search for each index in the longer sorted list, cutting the dot product time down to $O(\min(L_1, L_2) \log(\max(L_1, L_2)))$ while still avoiding hash table overhead.

### Algorithm

1. In the constructor, store all non-zero `(i, nums[i])` pairs in `pairs`.
2. In `dotProduct(vec)`:
   - Let `a` be the shorter `pairs` list and `b` be the longer `pairs` list.
   - Initialize `res = 0`.
   - For each `(idx, val)` in `a`:
     - Binary search `b` for the first position `l` with `b[l].index >= idx`.
     - If `l < len(b)` and `b[l].index == idx`, add `val * b[l].value` to `res`.
3. Return `res`.

::tabs-start

```python
class SparseVector:

    def __init__(self, nums: List[int]):
        self.pairs = []
        for i, num in enumerate(nums):
            if num != 0:
                self.pairs.append((i, num))

    def dotProduct(self, vec: 'SparseVector') -> int:
        a, b = self.pairs, vec.pairs
        if len(a) > len(b):
            a, b = b, a

        res = 0
        n = len(b)
        for idx, val in a:
            l, r = 0, n
            while l < r:
                mid = (l + r) // 2
                if b[mid][0] < idx:
                    l = mid + 1
                else:
                    r = mid
            if l < n and b[l][0] == idx:
                res += val * b[l][1]
        return res
```

```java
public class SparseVector {
    private List<int[]> pairs;

    public SparseVector(int[] nums) {
        pairs = new ArrayList<>();
        for (int i = 0; i < nums.length; i++) {
            if (nums[i] != 0) {
                pairs.add(new int[]{i, nums[i]});
            }
        }
    }

    public int dotProduct(SparseVector vec) {
        List<int[]> a = this.pairs;
        List<int[]> b = vec.pairs;
        if (a.size() > b.size()) {
            List<int[]> temp = a;
            a = b;
            b = temp;
        }

        int res = 0;
        int n = b.size();
        for (int[] pair : a) {
            int idx = pair[0], val = pair[1];
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (b.get(mid)[0] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n && b.get(l)[0] == idx) {
                res += val * b.get(l)[1];
            }
        }
        return res;
    }
}
```

```cpp
class SparseVector {
private:
    vector<pair<int, int>> pairs;

public:
    SparseVector(vector<int>& nums) {
        for (int i = 0; i < nums.size(); i++) {
            if (nums[i] != 0) {
                pairs.push_back({i, nums[i]});
            }
        }
    }

    int dotProduct(SparseVector& vec) {
        const vector<pair<int, int>>* a = &pairs;
        const vector<pair<int, int>>* b = &vec.pairs;
        if (a->size() > b->size()) {
            swap(a, b);
        }

        int res = 0;
        int n = b->size();
        for (const auto& [idx, val] : *a) {
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if ((*b)[mid].first < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n && (*b)[l].first == idx) {
                res += val * (*b)[l].second;
            }
        }
        return res;
    }
};
```

```javascript
class SparseVector {
    /**
     * @param {number[]} nums
     */
    constructor(nums) {
        this.pairs = [];
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.pairs.push([i, nums[i]]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec) {
        let a = this.pairs;
        let b = vec.pairs;
        if (a.length > b.length) {
            [a, b] = [b, a];
        }

        let res = 0;
        const n = b.length;
        for (const [idx, val] of a) {
            let l = 0, r = n;
            while (l < r) {
                const mid = (l + r) >> 1;
                if (b[mid][0] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n && b[l][0] === idx) {
                res += val * b[l][1];
            }
        }
        return res;
    }
}
```

```csharp
public class SparseVector {
    private List<int[]> pairs;

    public SparseVector(int[] nums) {
        pairs = new List<int[]>();
        for (int i = 0; i < nums.Length; i++) {
            if (nums[i] != 0) {
                pairs.Add(new int[] { i, nums[i] });
            }
        }
    }

    public int DotProduct(SparseVector vec) {
        List<int[]> a = this.pairs;
        List<int[]> b = vec.pairs;
        if (a.Count > b.Count) {
            List<int[]> temp = a;
            a = b;
            b = temp;
        }

        int res = 0;
        int n = b.Count;
        foreach (int[] pair in a) {
            int idx = pair[0], val = pair[1];
            int l = 0, r = n;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (b[mid][0] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n && b[l][0] == idx) {
                res += val * b[l][1];
            }
        }
        return res;
    }
}
```

```go
type SparseVector struct {
    pairs [][2]int
}

func Constructor(nums []int) SparseVector {
    pairs := make([][2]int, 0)
    for i, num := range nums {
        if num != 0 {
            pairs = append(pairs, [2]int{i, num})
        }
    }
    return SparseVector{pairs: pairs}
}

func (this *SparseVector) DotProduct(vec SparseVector) int {
    a, b := this.pairs, vec.pairs
    if len(a) > len(b) {
        a, b = b, a
    }

    res := 0
    n := len(b)
    for _, pair := range a {
        idx, val := pair[0], pair[1]
        l, r := 0, n
        for l < r {
            mid := l + (r-l)/2
            if b[mid][0] < idx {
                l = mid + 1
            } else {
                r = mid
            }
        }
        if l < n && b[l][0] == idx {
            res += val * b[l][1]
        }
    }
    return res
}
```

```kotlin
class SparseVector(nums: IntArray) {
    private val pairs = mutableListOf<IntArray>()

    init {
        for (i in nums.indices) {
            if (nums[i] != 0) {
                pairs.add(intArrayOf(i, nums[i]))
            }
        }
    }

    fun dotProduct(vec: SparseVector): Int {
        var a = this.pairs
        var b = vec.pairs
        if (a.size > b.size) {
            val temp = a
            a = b
            b = temp
        }

        var res = 0
        val n = b.size
        for (pair in a) {
            val idx = pair[0]
            val val1 = pair[1]
            var l = 0
            var r = n
            while (l < r) {
                val mid = l + (r - l) / 2
                if (b[mid][0] < idx) {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            if (l < n && b[l][0] == idx) {
                res += val1 * b[l][1]
            }
        }
        return res
    }
}
```

```swift
class SparseVector {
    private var pairs: [(Int, Int)]

    init(_ nums: [Int]) {
        self.pairs = []
        for (i, num) in nums.enumerated() {
            if num != 0 {
                self.pairs.append((i, num))
            }
        }
    }

    func dotProduct(_ vec: SparseVector) -> Int {
        var a = self.pairs
        var b = vec.pairs
        if a.count > b.count {
            swap(&a, &b)
        }

        var res = 0
        let n = b.count
        for (idx, val) in a {
            var l = 0
            var r = n
            while l < r {
                let mid = l + (r - l) / 2
                if b[mid].0 < idx {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            if l < n && b[l].0 == idx {
                res += val * b[l].1
            }
        }
        return res
    }
}
```

```rust
struct SparseVector {
    pairs: Vec<(usize, i32)>,
}

impl SparseVector {
    fn new(nums: Vec<i32>) -> Self {
        let mut pairs = Vec::new();
        for (i, num) in nums.into_iter().enumerate() {
            if num != 0 {
                pairs.push((i, num));
            }
        }
        SparseVector { pairs }
    }

    fn dot_product(&self, vec: &SparseVector) -> i32 {
        let (a, b) = if self.pairs.len() <= vec.pairs.len() {
            (&self.pairs, &vec.pairs)
        } else {
            (&vec.pairs, &self.pairs)
        };

        let mut res = 0;
        let n = b.len();
        for &(idx, val) in a {
            let (mut l, mut r) = (0, n);
            while l < r {
                let mid = l + (r - l) / 2;
                if b[mid].0 < idx {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if l < n && b[l].0 == idx {
                res += val * b[l].1;
            }
        }
        res
    }
}
```

```typescript
class SparseVector {
    private pairs: [number, number][];

    /**
     * @param {number[]} nums
     */
    constructor(nums: number[]) {
        this.pairs = [];
        for (let i = 0; i < nums.length; i++) {
            if (nums[i] !== 0) {
                this.pairs.push([i, nums[i]]);
            }
        }
    }

    /**
     * @param {SparseVector} vec
     * @return {number}
     */
    dotProduct(vec: SparseVector): number {
        let a = this.pairs;
        let b = vec.pairs;
        if (a.length > b.length) {
            [a, b] = [b, a];
        }

        let res = 0;
        const n = b.length;
        for (const [idx, val] of a) {
            let l = 0, r = n;
            while (l < r) {
                const mid = (l + r) >> 1;
                if (b[mid][0] < idx) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            if (l < n && b[l][0] === idx) {
                res += val * b[l][1];
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity:
  - $O(n)$ for creating the `SparseVector`.
  - $O(\min(L_1, L_2) \log(\max(L_1, L_2)))$ for `dotProduct`.
- Space complexity: $O(L)$ to store the non-zero `(index, value)` pairs.

> Where $n$ is the length of the input array, and $L, L_1, L_2$ are the numbers of non-zero elements in the vectors.

---

## Common Pitfalls

### Storing the Entire Array Without Compression

Saving the original `nums` array directly and multiplying element by element defeats the purpose of the sparse representation, wasting $O(n)$ memory and $O(n)$ query time even when almost every entry is zero. Always filter out zero entries during construction.

### Iterating Over the Larger Structure

In both the Hash Map and Binary Search approaches, iterating over the larger vector instead of the smaller one degrades performance significantly when one vector is sparse and the other is dense. Swapping references so the outer loop always runs over the smaller collection ensures optimal query time.

### Relying Only on Hash Maps Without Considering Trade-offs

In interviews, hash maps are often followed up with questions about hash collisions, memory overhead, and poor cache locality on very large sparse vectors. Storing sorted `(index, value)` pairs avoids hashing altogether and supports both two-pointer and binary-search dot products cleanly.
