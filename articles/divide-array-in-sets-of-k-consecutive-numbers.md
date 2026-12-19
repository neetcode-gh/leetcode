## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Using a frequency map to count occurrences and track which values are still available
- **Sorting** - Processing values in increasing order so the smallest remaining value is always known
- **Greedy Algorithms** - Starting each group from the smallest unused value, since nothing smaller can precede it

---

## 1. Sorting and Frequency Map

### Intuition

Every group is a run of `k` consecutive integers, so the smallest value still unused must be the first element of its group. No smaller value is left to come before it. That forces our hand: take the smallest remaining value `x`, and remove one copy each of `x`, `x + 1`, ..., `x + k - 1`. If any of them is missing, no valid split exists.

If `nums.length` is not a multiple of `k`, the groups cannot cover every element, so we return `false` right away.

We count each value in a map, sort the array, and walk through it in increasing order. A value whose count has already dropped to `0` was used by an earlier group, so we skip it. Otherwise it starts a new group.

### Algorithm

1. If `nums.length % k != 0`, return `false`.
2. Build a map `count` from each value to how many times it appears.
3. Sort `nums`.
4. For each `num` in the sorted array:
    - If `count[num] == 0`, skip it.
    - Otherwise, for each `value` from `num` to `num + k - 1`:
        - If `count[value]` is `0` or missing, return `false`.
        - Decrement `count[value]`.
5. Return `true`.

::tabs-start

```python
class Solution:
    def isPossibleDivide(self, nums: List[int], k: int) -> bool:
        if len(nums) % k != 0:
            return False

        count = Counter(nums)
        nums.sort()
        for num in nums:
            if count[num] > 0:
                for value in range(num, num + k):
                    if count[value] == 0:
                        return False
                    count[value] -= 1
        return True
```

```java
public class Solution {
    public boolean isPossibleDivide(int[] nums, int k) {
        if (nums.length % k != 0) {
            return false;
        }

        Map<Integer, Integer> count = new HashMap<>();
        for (int num : nums) {
            count.put(num, count.getOrDefault(num, 0) + 1);
        }

        Arrays.sort(nums);
        for (int num : nums) {
            if (count.get(num) > 0) {
                for (int value = num; value < num + k; value++) {
                    if (count.getOrDefault(value, 0) == 0) {
                        return false;
                    }
                    count.put(value, count.get(value) - 1);
                }
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool isPossibleDivide(vector<int>& nums, int k) {
        if (nums.size() % k != 0) {
            return false;
        }

        unordered_map<int, int> count;
        for (int num : nums) {
            count[num]++;
        }

        sort(nums.begin(), nums.end());
        for (int num : nums) {
            if (count[num] > 0) {
                for (int value = num; value < num + k; value++) {
                    if (count[value] == 0) {
                        return false;
                    }
                    count[value]--;
                }
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    isPossibleDivide(nums, k) {
        if (nums.length % k !== 0) {
            return false;
        }

        const count = new Map();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        nums.sort((a, b) => a - b);
        for (const num of nums) {
            if (count.get(num) > 0) {
                for (let value = num; value < num + k; value++) {
                    if (!count.get(value)) {
                        return false;
                    }
                    count.set(value, count.get(value) - 1);
                }
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool IsPossibleDivide(int[] nums, int k) {
        if (nums.Length % k != 0) {
            return false;
        }

        Dictionary<int, int> count = new Dictionary<int, int>();
        foreach (int num in nums) {
            count[num] = count.GetValueOrDefault(num) + 1;
        }

        Array.Sort(nums);
        foreach (int num in nums) {
            if (count[num] > 0) {
                for (int value = num; value < num + k; value++) {
                    if (count.GetValueOrDefault(value) == 0) {
                        return false;
                    }
                    count[value]--;
                }
            }
        }
        return true;
    }
}
```

```go
func isPossibleDivide(nums []int, k int) bool {
    if len(nums)%k != 0 {
        return false
    }

    count := map[int]int{}
    for _, num := range nums {
        count[num]++
    }

    sort.Ints(nums)
    for _, num := range nums {
        if count[num] > 0 {
            for value := num; value < num+k; value++ {
                if count[value] == 0 {
                    return false
                }
                count[value]--
            }
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun isPossibleDivide(nums: IntArray, k: Int): Boolean {
        if (nums.size % k != 0) {
            return false
        }

        val count = HashMap<Int, Int>()
        for (num in nums) {
            count[num] = (count[num] ?: 0) + 1
        }

        nums.sort()
        for (num in nums) {
            if (count[num]!! > 0) {
                for (value in num until num + k) {
                    val have = count[value] ?: 0
                    if (have == 0) {
                        return false
                    }
                    count[value] = have - 1
                }
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func isPossibleDivide(_ nums: [Int], _ k: Int) -> Bool {
        if nums.count % k != 0 {
            return false
        }

        var count: [Int: Int] = [:]
        for num in nums {
            count[num, default: 0] += 1
        }

        for num in nums.sorted() {
            if count[num]! > 0 {
                for value in num..<(num + k) {
                    if count[value, default: 0] == 0 {
                        return false
                    }
                    count[value]! -= 1
                }
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn is_possible_divide(nums: Vec<i32>, k: i32) -> bool {
        if nums.len() % k as usize != 0 {
            return false;
        }

        let mut count: HashMap<i32, i32> = HashMap::new();
        for &num in &nums {
            *count.entry(num).or_insert(0) += 1;
        }

        let mut sorted = nums.clone();
        sorted.sort();
        for num in sorted {
            if count[&num] > 0 {
                for value in num..num + k {
                    match count.get_mut(&value) {
                        Some(have) if *have > 0 => *have -= 1,
                        _ => return false,
                    }
                }
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    isPossibleDivide(nums: number[], k: number): boolean {
        if (nums.length % k !== 0) {
            return false;
        }

        const count = new Map<number, number>();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        nums.sort((a, b) => a - b);
        for (const num of nums) {
            if (count.get(num)! > 0) {
                for (let value = num; value < num + k; value++) {
                    if (!count.get(value)) {
                        return false;
                    }
                    count.set(value, count.get(value)! - 1);
                }
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Ordered Counts, Removing Whole Groups at Once

### Intuition

The first approach starts one group at a time, even when a value appears many times. If a value `x` appears `c` times and is the smallest one left, then `c` groups must start at `x`, and they use `c` copies of each of `x + 1`, ..., `x + k - 1` as well.

So we can work with the distinct values only. Sort the distinct values, and for each `start` with `need = count[start]` copies left, subtract `need` from every count in `start` to `start + k - 1`. If any of those counts is smaller than `need`, the split is impossible. Handling all `need` groups at once means we only touch `k` counts per distinct value, instead of repeating the same work for every duplicate.

In Java and Kotlin we use a sorted map, in C++ an ordered `map`, and in Rust a `BTreeMap`. Other languages sort the distinct keys.

### Algorithm

1. If `nums.length % k != 0`, return `false`.
2. Build `count` and get the distinct values in increasing order.
3. For each `start` in that order:
    - Let `need = count[start]`. If `need == 0`, skip it.
    - For each `value` from `start` to `start + k - 1`:
        - If `count[value] < need` (or `value` is missing), return `false`.
        - Subtract `need` from `count[value]`.
4. Return `true`.

::tabs-start

```python
class Solution:
    def isPossibleDivide(self, nums: List[int], k: int) -> bool:
        if len(nums) % k != 0:
            return False
        count = Counter(nums)
        for start in sorted(count):
            need = count[start]
            if need == 0:
                continue
            for value in range(start, start + k):
                if count[value] < need:
                    return False
                count[value] -= need
        return True
```

```java
class Solution {
    public boolean isPossibleDivide(int[] nums, int k) {
        if (nums.length % k != 0) {
            return false;
        }
        TreeMap<Integer, Integer> count = new TreeMap<>();
        for (int num : nums) {
            count.merge(num, 1, Integer::sum);
        }
        for (int start : count.keySet()) {
            int need = count.get(start);
            if (need == 0) {
                continue;
            }
            for (int value = start; value < start + k; value++) {
                int have = count.getOrDefault(value, 0);
                if (have < need) {
                    return false;
                }
                count.put(value, have - need);
            }
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool isPossibleDivide(vector<int>& nums, int k) {
        if (nums.size() % k != 0) {
            return false;
        }
        map<int, int> count;
        for (int num : nums) {
            count[num]++;
        }
        for (auto& [start, need] : count) {
            if (need == 0) {
                continue;
            }
            int take = need;
            for (int value = start; value < start + k; value++) {
                auto it = count.find(value);
                if (it == count.end() || it->second < take) {
                    return false;
                }
                it->second -= take;
            }
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    isPossibleDivide(nums, k) {
        if (nums.length % k !== 0) {
            return false;
        }
        const count = new Map();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }
        const starts = [...count.keys()].sort((a, b) => a - b);
        for (const start of starts) {
            const need = count.get(start);
            if (need === 0) {
                continue;
            }
            for (let value = start; value < start + k; value++) {
                const have = count.get(value) || 0;
                if (have < need) {
                    return false;
                }
                count.set(value, have - need);
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool IsPossibleDivide(int[] nums, int k) {
        if (nums.Length % k != 0) {
            return false;
        }
        Dictionary<int, int> count = new Dictionary<int, int>();
        foreach (int num in nums) {
            count[num] = count.GetValueOrDefault(num) + 1;
        }
        List<int> starts = new List<int>(count.Keys);
        starts.Sort();
        foreach (int start in starts) {
            int need = count[start];
            if (need == 0) {
                continue;
            }
            for (int value = start; value < start + k; value++) {
                int have = count.GetValueOrDefault(value);
                if (have < need) {
                    return false;
                }
                count[value] = have - need;
            }
        }
        return true;
    }
}
```

```go
func isPossibleDivide(nums []int, k int) bool {
    if len(nums)%k != 0 {
        return false
    }
    count := map[int]int{}
    for _, num := range nums {
        count[num]++
    }
    starts := make([]int, 0, len(count))
    for value := range count {
        starts = append(starts, value)
    }
    sort.Ints(starts)
    for _, start := range starts {
        need := count[start]
        if need == 0 {
            continue
        }
        for value := start; value < start+k; value++ {
            if count[value] < need {
                return false
            }
            count[value] -= need
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun isPossibleDivide(nums: IntArray, k: Int): Boolean {
        if (nums.size % k != 0) {
            return false
        }
        val count = TreeMap<Int, Int>()
        for (num in nums) {
            count[num] = (count[num] ?: 0) + 1
        }
        for (start in count.keys.toList()) {
            val need = count[start]!!
            if (need == 0) {
                continue
            }
            for (value in start until start + k) {
                val have = count[value] ?: 0
                if (have < need) {
                    return false
                }
                count[value] = have - need
            }
        }
        return true
    }
}
```

```swift
class Solution {
    func isPossibleDivide(_ nums: [Int], _ k: Int) -> Bool {
        if nums.count % k != 0 {
            return false
        }
        var count: [Int: Int] = [:]
        for num in nums {
            count[num, default: 0] += 1
        }
        for start in count.keys.sorted() {
            let need = count[start]!
            if need == 0 {
                continue
            }
            for value in start..<(start + k) {
                let have = count[value, default: 0]
                if have < need {
                    return false
                }
                count[value] = have - need
            }
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn is_possible_divide(nums: Vec<i32>, k: i32) -> bool {
        if nums.len() % k as usize != 0 {
            return false;
        }
        let mut count: BTreeMap<i32, i32> = BTreeMap::new();
        for &num in &nums {
            *count.entry(num).or_insert(0) += 1;
        }
        let starts: Vec<i32> = count.keys().copied().collect();
        for start in starts {
            let need = count[&start];
            if need == 0 {
                continue;
            }
            for value in start..start + k {
                match count.get_mut(&value) {
                    Some(have) if *have >= need => *have -= need,
                    _ => return false,
                }
            }
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} k
     * @return {boolean}
     */
    isPossibleDivide(nums: number[], k: number): boolean {
        if (nums.length % k !== 0) {
            return false;
        }
        const count = new Map<number, number>();
        for (const num of nums) {
            count.set(num, (count.get(num) || 0) + 1);
        }
        const starts = [...count.keys()].sort((a, b) => a - b);
        for (const start of starts) {
            const need = count.get(start)!;
            if (need === 0) {
                continue;
            }
            for (let value = start; value < start + k; value++) {
                const have = count.get(value) || 0;
                if (have < need) {
                    return false;
                }
                count.set(value, have - need);
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `nums` and $m$ is the number of distinct values. Each group start with a nonzero count removes at least `k` elements, so at most $n / k$ starts do any work and the inner loops touch $O(n)$ counts in total. With an ordered map (Java, Kotlin, C++, Rust) each of those count updates costs $O(\log m)$. With a hash map and a sort of the distinct keys (the other languages) the total is $O(n + m \log m)$.

---

## Common Pitfalls

### Starting a Group From a Value That Is Not the Smallest

Starting from an arbitrary element, such as the first in input order, can break groups that a smaller value needed. Always begin from the smallest value with a nonzero count, so the group extends upward only.

### Skipping the Zero-Count Check

After a group is removed, some values have a count of `0`. If you start a group from one of them anyway, the loop either fails wrongly or decrements a count below zero. Skip any value whose count is already `0`.

### Treating Missing Keys as Present

When you look for `num + 1`, `num + 2`, and so on, the key may not exist at all. Use a default of `0` (or check for absence) and return `false`; reading a missing key directly can crash or insert a zero entry that misleads later steps.
