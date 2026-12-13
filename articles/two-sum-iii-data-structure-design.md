## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Storing element frequencies for $O(1)$ complement lookups
- **Two Pointers** - Scanning a sorted array from both ends to find a target pair sum
- **Binary Search** - Finding the insertion position to keep an array sorted

---

## 1. Sorted Array & Two Pointers

### Intuition

If the stored numbers are kept in sorted order, `find(value)` can scan inward from both ends using two pointers. When the current pair sum is smaller than `value`, moving the left pointer increases the sum; when it is larger, moving the right pointer decreases the sum.

Rather than re-sorting the entire list every time `find` is called after an `add`, we can use binary search inside `add` to insert each new number directly into its sorted position. This keeps the array sorted at all times and handles interleaved `add` and `find` calls cleanly.

### Algorithm

1. Maintain a list `nums` in non-decreasing order.
2. For `add(number)`:
    - Use binary search to find the first index `l` where `nums[l] >= number`.
    - Insert `number` at index `l`.
3. For `find(value)`:
    - Initialize two pointers `l = 0` and `r = len(nums) - 1`.
    - While `l < r`:
        - Compute `cur = nums[l] + nums[r]` using 64-bit arithmetic.
        - If `cur == value`, return `true`.
        - If `cur < value`, increment `l`; otherwise, decrement `r`.
    - Return `false` if no pair sums to `value`.

::tabs-start

```python
class TwoSum:
    def __init__(self):
        self.nums = []

    def add(self, number: int) -> None:
        l, r = 0, len(self.nums)
        while l < r:
            mid = (l + r) // 2
            if self.nums[mid] < number:
                l = mid + 1
            else:
                r = mid
        self.nums.insert(l, number)

    def find(self, value: int) -> bool:
        l, r = 0, len(self.nums) - 1
        while l < r:
            cur = self.nums[l] + self.nums[r]
            if cur == value:
                return True
            if cur < value:
                l += 1
            else:
                r -= 1
        return False
```

```java
class TwoSum {
    private List<Integer> nums;

    public TwoSum() {
        nums = new ArrayList<>();
    }

    public void add(int number) {
        int l = 0, r = nums.size();
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (nums.get(mid) < number) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        nums.add(l, number);
    }

    public boolean find(int value) {
        int l = 0, r = nums.size() - 1;
        while (l < r) {
            long cur = (long) nums.get(l) + nums.get(r);
            if (cur == value) {
                return true;
            }
            if (cur < value) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
}
```

```cpp
class TwoSum {
private:
    vector<int> nums;

public:
    TwoSum() {}

    void add(int number) {
        auto it = lower_bound(nums.begin(), nums.end(), number);
        nums.insert(it, number);
    }

    bool find(int value) {
        int l = 0, r = (int)nums.size() - 1;
        while (l < r) {
            long long cur = (long long)nums[l] + nums[r];
            if (cur == value) {
                return true;
            }
            if (cur < value) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
};
```

```javascript
class TwoSum {
    constructor() {
        this.nums = [];
    }

    /**
     * @param {number} number
     * @return {void}
     */
    add(number) {
        let l = 0;
        let r = this.nums.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.nums[mid] < number) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        this.nums.splice(l, 0, number);
    }

    /**
     * @param {number} value
     * @return {boolean}
     */
    find(value) {
        let l = 0;
        let r = this.nums.length - 1;
        while (l < r) {
            const cur = this.nums[l] + this.nums[r];
            if (cur === value) {
                return true;
            }
            if (cur < value) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
}
```

```csharp
public class TwoSum {
    private List<int> nums;

    public TwoSum() {
        nums = new List<int>();
    }

    public void Add(int number) {
        int l = 0, r = nums.Count;
        while (l < r) {
            int mid = l + (r - l) / 2;
            if (nums[mid] < number) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        nums.Insert(l, number);
    }

    public bool Find(int value) {
        int l = 0, r = nums.Count - 1;
        while (l < r) {
            long cur = (long)nums[l] + nums[r];
            if (cur == value) {
                return true;
            }
            if (cur < value) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
}
```

```go
type TwoSum struct {
    nums []int
}

func Constructor() TwoSum {
    return TwoSum{nums: []int{}}
}

func (this *TwoSum) Add(number int) {
    l, r := 0, len(this.nums)
    for l < r {
        mid := l + (r-l)/2
        if this.nums[mid] < number {
            l = mid + 1
        } else {
            r = mid
        }
    }
    this.nums = append(this.nums, 0)
    copy(this.nums[l+1:], this.nums[l:])
    this.nums[l] = number
}

func (this *TwoSum) Find(value int) bool {
    l, r := 0, len(this.nums)-1
    target := int64(value)
    for l < r {
        cur := int64(this.nums[l]) + int64(this.nums[r])
        if cur == target {
            return true
        }
        if cur < target {
            l++
        } else {
            r--
        }
    }
    return false
}
```

```kotlin
class TwoSum {
    private val nums = mutableListOf<Int>()

    fun add(number: Int) {
        var l = 0
        var r = nums.size
        while (l < r) {
            val mid = l + (r - l) / 2
            if (nums[mid] < number) {
                l = mid + 1
            } else {
                r = mid
            }
        }
        nums.add(l, number)
    }

    fun find(value: Int): Boolean {
        var l = 0
        var r = nums.size - 1
        val target = value.toLong()
        while (l < r) {
            val cur = nums[l].toLong() + nums[r].toLong()
            if (cur == target) {
                return true
            }
            if (cur < target) {
                l++
            } else {
                r--
            }
        }
        return false
    }
}
```

```swift
class TwoSum {
    private var nums: [Int]

    init() {
        nums = []
    }

    func add(_ number: Int) {
        var l = 0
        var r = nums.count
        while l < r {
            let mid = l + (r - l) / 2
            if nums[mid] < number {
                l = mid + 1
            } else {
                r = mid
            }
        }
        nums.insert(number, at: l)
    }

    func find(_ value: Int) -> Bool {
        var l = 0
        var r = nums.count - 1
        let target = Int64(value)
        while l < r {
            let cur = Int64(nums[l]) + Int64(nums[r])
            if cur == target {
                return true
            }
            if cur < target {
                l += 1
            } else {
                r -= 1
            }
        }
        return false
    }
}
```

```rust
struct TwoSum {
    nums: Vec<i32>,
}

impl TwoSum {
    fn new() -> Self {
        Self { nums: Vec::new() }
    }

    fn add(&mut self, number: i32) {
        let pos = self.nums.partition_point(|&x| x < number);
        self.nums.insert(pos, number);
    }

    fn find(&self, value: i32) -> bool {
        if self.nums.len() < 2 {
            return false;
        }
        let mut l = 0;
        let mut r = self.nums.len() - 1;
        let target = value as i64;
        while l < r {
            let cur = self.nums[l] as i64 + self.nums[r] as i64;
            if cur == target {
                return true;
            }
            if cur < target {
                l += 1;
            } else {
                r -= 1;
            }
        }
        false
    }
}
```

```typescript
class TwoSum {
    private nums: number[];

    constructor() {
        this.nums = [];
    }

    /**
     * @param {number} number
     * @return {void}
     */
    add(number: number): void {
        let l = 0;
        let r = this.nums.length;
        while (l < r) {
            const mid = (l + r) >> 1;
            if (this.nums[mid] < number) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        this.nums.splice(l, 0, number);
    }

    /**
     * @param {number} value
     * @return {boolean}
     */
    find(value: number): boolean {
        let l = 0;
        let r = this.nums.length - 1;
        while (l < r) {
            const cur = this.nums[l] + this.nums[r];
            if (cur === value) {
                return true;
            }
            if (cur < value) {
                l++;
            } else {
                r--;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$ for `add()` and $O(n)$ for `find()`.
- Space complexity: $O(n)$

> Where $n$ is the total number of elements added so far.

---

## 2. Hash Map

### Intuition

Instead of paying $O(n)$ on every `add` to maintain sorted order, we can store a frequency map of all inserted numbers. Recording a new number only requires incrementing its count in $O(1)$ time.

When `find(value)` is called, we iterate over each unique number `x` in the map and look up its complement `y = value - x` in $O(1)$ average time. If `y` differs from `x`, any occurrence of `y` completes a valid pair; if `y == x`, we need `x` to have been added at least twice so we do not reuse the same entry.

### Algorithm

1. Initialize an empty hash map `counts` mapping each stored number to its frequency.
2. For `add(number)`:
    - Increment `counts[number]` by `1`.
3. For `find(value)`:
    - Iterate over each `(num, count)` pair in `counts`:
        - Compute `complement = value - num` using 64-bit arithmetic to avoid signed 32-bit overflow.
        - If `complement != num` and `complement` exists in `counts`, return `true`.
        - If `complement == num` and `count > 1`, return `true`.
    - Return `false` if no valid pair is found.

::tabs-start

```python
class TwoSum:
    def __init__(self):
        self.counts = {}

    def add(self, number: int) -> None:
        self.counts[number] = self.counts.get(number, 0) + 1

    def find(self, value: int) -> bool:
        for num, count in self.counts.items():
            complement = value - num
            if complement != num:
                if complement in self.counts:
                    return True
            elif count > 1:
                return True
        return False
```

```java
class TwoSum {
    private Map<Long, Integer> counts;

    public TwoSum() {
        counts = new HashMap<>();
    }

    public void add(int number) {
        long key = number;
        counts.put(key, counts.getOrDefault(key, 0) + 1);
    }

    public boolean find(int value) {
        for (Map.Entry<Long, Integer> entry : counts.entrySet()) {
            long num = entry.getKey();
            long complement = (long) value - num;
            if (complement != num) {
                if (counts.containsKey(complement)) {
                    return true;
                }
            } else if (entry.getValue() > 1) {
                return true;
            }
        }
        return false;
    }
}
```

```cpp
class TwoSum {
private:
    unordered_map<long long, int> counts;

public:
    TwoSum() {}

    void add(int number) {
        counts[number]++;
    }

    bool find(int value) {
        for (const auto& [num, count] : counts) {
            long long complement = (long long)value - num;
            if (complement != num) {
                if (counts.count(complement)) {
                    return true;
                }
            } else if (count > 1) {
                return true;
            }
        }
        return false;
    }
};
```

```javascript
class TwoSum {
    constructor() {
        this.counts = new Map();
    }

    /**
     * @param {number} number
     * @return {void}
     */
    add(number) {
        this.counts.set(number, (this.counts.get(number) || 0) + 1);
    }

    /**
     * @param {number} value
     * @return {boolean}
     */
    find(value) {
        for (const [num, count] of this.counts) {
            const complement = value - num;
            if (complement !== num) {
                if (this.counts.has(complement)) {
                    return true;
                }
            } else if (count > 1) {
                return true;
            }
        }
        return false;
    }
}
```

```csharp
public class TwoSum {
    private Dictionary<long, int> counts;

    public TwoSum() {
        counts = new Dictionary<long, int>();
    }

    public void Add(int number) {
        long key = number;
        counts[key] = counts.TryGetValue(key, out int c) ? c + 1 : 1;
    }

    public bool Find(int value) {
        foreach (var entry in counts) {
            long num = entry.Key;
            long complement = (long)value - num;
            if (complement != num) {
                if (counts.ContainsKey(complement)) {
                    return true;
                }
            } else if (entry.Value > 1) {
                return true;
            }
        }
        return false;
    }
}
```

```go
type TwoSum struct {
    counts map[int64]int
}

func Constructor() TwoSum {
    return TwoSum{counts: make(map[int64]int)}
}

func (this *TwoSum) Add(number int) {
    this.counts[int64(number)]++
}

func (this *TwoSum) Find(value int) bool {
    target := int64(value)
    for num, count := range this.counts {
        complement := target - num
        if complement != num {
            if _, ok := this.counts[complement]; ok {
                return true
            }
        } else if count > 1 {
            return true
        }
    }
    return false
}
```

```kotlin
class TwoSum {
    private val counts = mutableMapOf<Long, Int>()

    fun add(number: Int) {
        val key = number.toLong()
        counts[key] = (counts[key] ?: 0) + 1
    }

    fun find(value: Int): Boolean {
        val target = value.toLong()
        for ((num, count) in counts) {
            val complement = target - num
            if (complement != num) {
                if (counts.containsKey(complement)) {
                    return true
                }
            } else if (count > 1) {
                return true
            }
        }
        return false
    }
}
```

```swift
class TwoSum {
    private var counts: [Int64: Int]

    init() {
        counts = [:]
    }

    func add(_ number: Int) {
        counts[Int64(number), default: 0] += 1
    }

    func find(_ value: Int) -> Bool {
        let target = Int64(value)
        for (num, count) in counts {
            let complement = target - num
            if complement != num {
                if counts[complement] != nil {
                    return true
                }
            } else if count > 1 {
                return true
            }
        }
        return false
    }
}
```

```rust
use std::collections::HashMap;

struct TwoSum {
    counts: HashMap<i64, i32>,
}

impl TwoSum {
    fn new() -> Self {
        Self {
            counts: HashMap::new(),
        }
    }

    fn add(&mut self, number: i32) {
        *self.counts.entry(number as i64).or_insert(0) += 1;
    }

    fn find(&self, value: i32) -> bool {
        let target = value as i64;
        for (&num, &count) in &self.counts {
            let complement = target - num;
            if complement != num {
                if self.counts.contains_key(&complement) {
                    return true;
                }
            } else if count > 1 {
                return true;
            }
        }
        false
    }
}
```

```typescript
class TwoSum {
    private counts: Map<number, number>;

    constructor() {
        this.counts = new Map();
    }

    /**
     * @param {number} number
     * @return {void}
     */
    add(number: number): void {
        this.counts.set(number, (this.counts.get(number) || 0) + 1);
    }

    /**
     * @param {number} value
     * @return {boolean}
     */
    find(value: number): boolean {
        for (const [num, count] of this.counts) {
            const complement = value - num;
            if (complement !== num) {
                if (this.counts.has(complement)) {
                    return true;
                }
            } else if (count > 1) {
                return true;
            }
        }
        return false;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(1)$ for `add()` and $O(n)$ for `find()`.
- Space complexity: $O(n)$

> Where $n$ is the number of unique elements added so far.

---

## Common Pitfalls

### Pairing an Element With Itself

Checking only whether `value - num` exists in the hash map fails when `value == 2 * num` and `num` was inserted only once. Always track frequencies and verify `count > 1` whenever `complement == num`.

### 32-Bit Integer Overflow When Computing the Complement

Although `number` lies within $[-10^5, 10^5]$, `value` can be as extreme as $-2^{31}$ or $2^{31} - 1$. Subtracting `value - num` in 32-bit signed integers can overflow (for example, $-2^{31} - 100000$), so promote both operands to 64-bit integers before subtracting.

### Precomputing All Pairwise Sums

Storing every pairwise sum in a hash set during `add()` would make `find()` $O(1)$, but `add()` would degrade to $O(n)$ time and $O(n^2)$ total space. On `add`-heavy sequences with up to $10^4$ calls, storing tens of millions of sums leads to Time Limit Exceeded or Memory Limit Exceeded.
