## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering elements or indices to bring close values adjacent to one another
- **Connected Components / Equivalence Classes** - Recognizing when transitive swaps allow arbitrary rearrangement within a group
- **Hash Maps & Queues** - Mapping values to groups and consuming the smallest available value in FIFO order

---

## 1. Sorting + Grouping with Queues

### Intuition

Two values can be swapped directly if their absolute difference is at most `limit`. Because swaps are transitive, if we sort all values in ascending order, any maximal contiguous block where consecutive elements differ by at most `limit` forms an equivalence group whose elements can be rearranged into any order among their original indices.

To make the resulting array lexicographically smallest, each original position should receive the smallest unused value from its own group. By sorting the values into FIFO groups and mapping each value to its group ID, we can scan `nums` from left to right and greedily pull the next smallest value from that element's group.

### Algorithm

1. Sort a copy of `nums` in ascending order.
2. Partition the sorted values into groups: start a new group whenever `sortedNums[i] - sortedNums[i - 1] > limit`, and store `numToGroup[val] = groupId`.
3. Maintain a read pointer (or queue) for each group so we can pop its smallest remaining value in $O(1)$ time.
4. Iterate through the original `nums`: for each `num`, look up its group `g` and assign the next smallest value from `groups[g]` to `res[i]`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def lexicographicallySmallestArray(self, nums: List[int], limit: int) -> List[int]:
        sorted_nums = sorted(nums)
        groups = []
        num_to_group = {}

        for num in sorted_nums:
            if not groups or num - groups[-1][-1] > limit:
                groups.append(deque())
            groups[-1].append(num)
            num_to_group[num] = len(groups) - 1

        res = []
        for num in nums:
            group = num_to_group[num]
            res.append(groups[group].popleft())

        return res
```

```java
public class Solution {
    public int[] lexicographicallySmallestArray(int[] nums, int limit) {
        int n = nums.length;
        int[] sorted = nums.clone();
        Arrays.sort(sorted);

        List<Deque<Integer>> groups = new ArrayList<>();
        Map<Integer, Integer> numToGroup = new HashMap<>();

        for (int num : sorted) {
            if (groups.isEmpty() || num - groups.get(groups.size() - 1).peekLast() > limit) {
                groups.add(new ArrayDeque<>());
            }
            groups.get(groups.size() - 1).addLast(num);
            numToGroup.put(num, groups.size() - 1);
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            int group = numToGroup.get(nums[i]);
            res[i] = groups.get(group).pollFirst();
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
        int n = nums.size();
        vector<int> sorted = nums;
        sort(sorted.begin(), sorted.end());

        vector<deque<int>> groups;
        unordered_map<int, int> numToGroup;

        for (int num : sorted) {
            if (groups.empty() || num - groups.back().back() > limit) {
                groups.emplace_back();
            }
            groups.back().push_back(num);
            numToGroup[num] = (int)groups.size() - 1;
        }

        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            int group = numToGroup[nums[i]];
            res[i] = groups[group].front();
            groups[group].pop_front();
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number[]}
     */
    lexicographicallySmallestArray(nums, limit) {
        const sorted = [...nums].sort((a, b) => a - b);
        const groups = [];
        const numToGroup = new Map();

        for (const num of sorted) {
            if (
                groups.length === 0 ||
                num - groups[groups.length - 1][groups[groups.length - 1].length - 1] > limit
            ) {
                groups.push([]);
            }
            groups[groups.length - 1].push(num);
            numToGroup.set(num, groups.length - 1);
        }

        const head = new Array(groups.length).fill(0);
        const res = new Array(nums.length);
        for (let i = 0; i < nums.length; i++) {
            const g = numToGroup.get(nums[i]);
            res[i] = groups[g][head[g]++];
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LexicographicallySmallestArray(int[] nums, int limit) {
        int n = nums.Length;
        int[] sorted = (int[])nums.Clone();
        Array.Sort(sorted);

        var groups = new List<Queue<int>>();
        var groupLast = new List<int>();
        var numToGroup = new Dictionary<int, int>();

        foreach (int num in sorted) {
            if (groups.Count == 0 || num - groupLast[groupLast.Count - 1] > limit) {
                groups.Add(new Queue<int>());
                groupLast.Add(num);
            } else {
                groupLast[groupLast.Count - 1] = num;
            }
            groups[groups.Count - 1].Enqueue(num);
            numToGroup[num] = groups.Count - 1;
        }

        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            int group = numToGroup[nums[i]];
            res[i] = groups[group].Dequeue();
        }

        return res;
    }
}
```

```go
func lexicographicallySmallestArray(nums []int, limit int) []int {
    n := len(nums)
    sorted := append([]int{}, nums...)
    sort.Ints(sorted)

    var groups [][]int
    numToGroup := make(map[int]int)

    for _, num := range sorted {
        if len(groups) == 0 || num-groups[len(groups)-1][len(groups[len(groups)-1])-1] > limit {
            groups = append(groups, []int{})
        }
        last := len(groups) - 1
        groups[last] = append(groups[last], num)
        numToGroup[num] = last
    }

    res := make([]int, n)
    for i, num := range nums {
        g := numToGroup[num]
        res[i] = groups[g][0]
        groups[g] = groups[g][1:]
    }

    return res
}
```

```kotlin
class Solution {
    fun lexicographicallySmallestArray(nums: IntArray, limit: Int): IntArray {
        val sorted = nums.sortedArray()
        val groups = mutableListOf<MutableList<Int>>()
        val numToGroup = HashMap<Int, Int>()

        for (num in sorted) {
            if (groups.isEmpty() || num - groups.last().last() > limit) {
                groups.add(mutableListOf())
            }
            groups.last().add(num)
            numToGroup[num] = groups.size - 1
        }

        val head = IntArray(groups.size)
        val res = IntArray(nums.size)
        for (i in nums.indices) {
            val g = numToGroup[nums[i]]!!
            res[i] = groups[g][head[g]++]
        }

        return res
    }
}
```

```swift
class Solution {
    func lexicographicallySmallestArray(_ nums: [Int], _ limit: Int) -> [Int] {
        let sorted = nums.sorted()
        var groups = [[Int]]()
        var numToGroup = [Int: Int]()

        for num in sorted {
            if groups.isEmpty || num - groups[groups.count - 1].last! > limit {
                groups.append([])
            }
            groups[groups.count - 1].append(num)
            numToGroup[num] = groups.count - 1
        }

        var head = Array(repeating: 0, count: groups.count)
        var res = Array(repeating: 0, count: nums.count)
        for i in nums.indices {
            let g = numToGroup[nums[i]]!
            res[i] = groups[g][head[g]]
            head[g] += 1
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn lexicographically_smallest_array(nums: Vec<i32>, limit: i32) -> Vec<i32> {
        let mut sorted = nums.clone();
        sorted.sort_unstable();

        let mut groups: Vec<VecDeque<i32>> = Vec::new();
        let mut num_to_group: HashMap<i32, usize> = HashMap::new();

        for num in sorted {
            if groups.is_empty() || num - *groups.last().unwrap().back().unwrap() > limit {
                groups.push(VecDeque::new());
            }
            let g = groups.len() - 1;
            groups[g].push_back(num);
            num_to_group.insert(num, g);
        }

        nums.iter()
            .map(|&num| {
                let g = num_to_group[&num];
                groups[g].pop_front().unwrap()
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number[]}
     */
    lexicographicallySmallestArray(nums: number[], limit: number): number[] {
        const sorted = [...nums].sort((a, b) => a - b);
        const groups: number[][] = [];
        const numToGroup = new Map<number, number>();

        for (const num of sorted) {
            if (
                groups.length === 0 ||
                num - groups[groups.length - 1][groups[groups.length - 1].length - 1] > limit
            ) {
                groups.push([]);
            }
            groups[groups.length - 1].push(num);
            numToGroup.set(num, groups.length - 1);
        }

        const head: number[] = new Array(groups.length).fill(0);
        const res: number[] = new Array(nums.length);
        for (let i = 0; i < nums.length; i++) {
            const g = numToGroup.get(nums[i])!;
            res[i] = groups[g][head[g]++];
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## 2. Sorting Indices by Value (No Hash Map)

### Intuition

Instead of building a hash map from values to queues, we can sort the array of indices `0, 1, ..., n - 1` by their corresponding values `nums[i]`. Every maximal contiguous slice `[start, end)` where consecutive elements satisfy `nums[order[k]] - nums[order[k - 1]] <= limit` already holds the group's values in sorted order. Sorting just the original indices in that slice lets us write the smallest values directly into the earliest indices of the result array, avoiding hash map overhead entirely.

### Algorithm

1. Build an array `order = [0, 1, ..., n - 1]` and sort it in ascending order of `nums[i]`.
2. Initialize `res` of length `n` and set `start = 0`.
3. While `start < n`:
    - Advance `end` starting from `start + 1` while `end < n` and `nums[order[end]] - nums[order[end - 1]] <= limit`.
    - Copy `order[start..end]` into `positions` and sort `positions` in ascending order.
    - For each offset `j` from `0` to `end - start - 1`, set `res[positions[j]] = nums[order[start + j]]`.
    - Set `start = end`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def lexicographicallySmallestArray(self, nums: List[int], limit: int) -> List[int]:
        n = len(nums)
        order = sorted(range(n), key=lambda i: nums[i])
        res = [0] * n
        start = 0

        while start < n:
            end = start + 1
            while end < n and nums[order[end]] - nums[order[end - 1]] <= limit:
                end += 1
            positions = sorted(order[start:end])
            for j, pos in enumerate(positions):
                res[pos] = nums[order[start + j]]
            start = end

        return res
```

```java
public class Solution {
    public int[] lexicographicallySmallestArray(int[] nums, int limit) {
        int n = nums.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, (a, b) -> Integer.compare(nums[a], nums[b]));

        int[] res = new int[n];
        for (int start = 0; start < n; ) {
            int end = start + 1;
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++;
            }
            Integer[] positions = Arrays.copyOfRange(order, start, end);
            Arrays.sort(positions);
            for (int j = 0; j < positions.length; j++) {
                res[positions[j]] = nums[order[start + j]];
            }
            start = end;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> lexicographicallySmallestArray(vector<int>& nums, int limit) {
        int n = nums.size();
        vector<int> order(n), res(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return nums[a] < nums[b];
        });

        for (int start = 0; start < n; ) {
            int end = start + 1;
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++;
            }
            vector<int> positions(order.begin() + start, order.begin() + end);
            sort(positions.begin(), positions.end());
            for (int j = 0; j < (int)positions.size(); j++) {
                res[positions[j]] = nums[order[start + j]];
            }
            start = end;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number[]}
     */
    lexicographicallySmallestArray(nums, limit) {
        const n = nums.length;
        const order = Array.from({ length: n }, (_, i) => i).sort(
            (a, b) => nums[a] - nums[b],
        );
        const res = new Array(n);

        for (let start = 0; start < n; ) {
            let end = start + 1;
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++;
            }
            const positions = order.slice(start, end).sort((a, b) => a - b);
            for (let j = 0; j < positions.length; j++) {
                res[positions[j]] = nums[order[start + j]];
            }
            start = end;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int[] LexicographicallySmallestArray(int[] nums, int limit) {
        int n = nums.Length;
        int[] order = new int[n];
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => nums[a].CompareTo(nums[b]));

        for (int start = 0; start < n; ) {
            int end = start + 1;
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++;
            }
            int[] positions = new int[end - start];
            Array.Copy(order, start, positions, 0, end - start);
            Array.Sort(positions);
            for (int j = 0; j < positions.Length; j++) {
                res[positions[j]] = nums[order[start + j]];
            }
            start = end;
        }

        return res;
    }
}
```

```go
func lexicographicallySmallestArray(nums []int, limit int) []int {
    n := len(nums)
    order := make([]int, n)
    res := make([]int, n)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(i, j int) bool {
        return nums[order[i]] < nums[order[j]]
    })

    for start := 0; start < n; {
        end := start + 1
        for end < n && nums[order[end]]-nums[order[end-1]] <= limit {
            end++
        }
        positions := append([]int{}, order[start:end]...)
        sort.Ints(positions)
        for j, pos := range positions {
            res[pos] = nums[order[start+j]]
        }
        start = end
    }

    return res
}
```

```kotlin
class Solution {
    fun lexicographicallySmallestArray(nums: IntArray, limit: Int): IntArray {
        val n = nums.size
        val order = nums.indices.sortedBy { nums[it] }
        val res = IntArray(n)
        var start = 0

        while (start < n) {
            var end = start + 1
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++
            }
            val positions = order.subList(start, end).sorted()
            for (j in positions.indices) {
                res[positions[j]] = nums[order[start + j]]
            }
            start = end
        }

        return res
    }
}
```

```swift
class Solution {
    func lexicographicallySmallestArray(_ nums: [Int], _ limit: Int) -> [Int] {
        let n = nums.count
        let order = nums.indices.sorted { nums[$0] < nums[$1] }
        var res = Array(repeating: 0, count: n)
        var start = 0

        while start < n {
            var end = start + 1
            while end < n && nums[order[end]] - nums[order[end - 1]] <= limit {
                end += 1
            }
            let positions = order[start..<end].sorted()
            for j in positions.indices {
                res[positions[j]] = nums[order[start + j]]
            }
            start = end
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn lexicographically_smallest_array(nums: Vec<i32>, limit: i32) -> Vec<i32> {
        let n = nums.len();
        let mut order: Vec<usize> = (0..n).collect();
        order.sort_unstable_by_key(|&i| nums[i]);

        let mut res = vec![0; n];
        let mut start = 0;

        while start < n {
            let mut end = start + 1;
            while end < n && nums[order[end]] - nums[order[end - 1]] <= limit {
                end += 1;
            }
            let mut positions = order[start..end].to_vec();
            positions.sort_unstable();
            for (j, &pos) in positions.iter().enumerate() {
                res[pos] = nums[order[start + j]];
            }
            start = end;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} limit
     * @return {number[]}
     */
    lexicographicallySmallestArray(nums: number[], limit: number): number[] {
        const n = nums.length;
        const order = Array.from({ length: n }, (_, i) => i).sort(
            (a, b) => nums[a] - nums[b],
        );
        const res: number[] = new Array(n);

        for (let start = 0; start < n; ) {
            let end = start + 1;
            while (end < n && nums[order[end]] - nums[order[end - 1]] <= limit) {
                end++;
            }
            const positions = order.slice(start, end).sort((a, b) => a - b);
            for (let j = 0; j < positions.length; j++) {
                res[positions[j]] = nums[order[start + j]];
            }
            start = end;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `nums`.

---

## Common Pitfalls

### Comparing Against the First Element of a Group Instead of the Previous Element

Swap reachability is transitive: if `1`, `3`, and `5` are present with `limit = 2`, then `1` and `5` can still swap positions via `3` even though `5 - 1 > 2`. Always compare each sorted value against the immediately preceding value in the group, not the group's minimum value.

### Using $O(n)$ Array Removal When Popping From Groups

In JavaScript, TypeScript, and Swift, calling `shift()` or `removeFirst()` repeatedly on a plain array takes $O(n)$ per operation, degrading worst-case runtime to $O(n^2)$ when all elements fall into one group. Use a true deque or maintain a head-index pointer for each group to keep pops $O(1)$.
