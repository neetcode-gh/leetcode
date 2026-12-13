## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Complete Binary Tree Indexing** - Computing a node's left child (`2 * pos - 1`), right child (`2 * pos`), and parent (`(pos + 1) // 2`) in 1-indexed level positions
- **Depth-First Search (DFS)** - Accumulating running path sums from the root down to every leaf
- **Hash Maps** - Storing sparse tree nodes keyed by their `(depth, position)` coordinates

---

## 1. Hash Map + Depth-First Search

### Intuition

Each three-digit number `DPV` encodes a node's depth `D`, 1-indexed level position `P`, and value `V`. Because the depth is at most `4`, `P` is always between `1` and `8`, so `num // 10` (`10 * D + P`) uniquely identifies every node without needing to build explicit `TreeNode` objects.

By storing `num // 10 -> num % 10` in a hash map, we can traverse the encoded tree directly with DFS starting from the root key `11`. For any node `(D, P)`, its left child is at `(D + 1, 2 * P - 1)` and its right child is at `(D + 1, 2 * P)`. Whenever neither child key exists in the map, we have reached a leaf and return the accumulated path sum.

### Algorithm

1. Build a hash map `values` mapping `num // 10` to `num % 10` for every `num` in `nums`.
2. Define a recursive helper `dfs(key, runningSum)`:
   - If `key` is not in `values`, return `0`.
   - Add `values[key]` to `runningSum`.
   - Extract `depth = key // 10` and `pos = key % 10`.
   - Compute `left = (depth + 1) * 10 + 2 * pos - 1` and `right = left + 1`.
   - If neither `left` nor `right` is in `values`, return `runningSum`.
   - Otherwise, return `dfs(left, runningSum) + dfs(right, runningSum)`.
3. Return `dfs(11, 0)`.

::tabs-start

```python
class Solution:
    def pathSum(self, nums: List[int]) -> int:
        values = {num // 10: num % 10 for num in nums}

        def dfs(key: int, running_sum: int) -> int:
            if key not in values:
                return 0
            running_sum += values[key]
            depth, pos = divmod(key, 10)
            left = (depth + 1) * 10 + 2 * pos - 1
            right = left + 1
            if left not in values and right not in values:
                return running_sum
            return dfs(left, running_sum) + dfs(right, running_sum)

        return dfs(11, 0)
```

```java
class Solution {
    public int pathSum(int[] nums) {
        Map<Integer, Integer> values = new HashMap<>();
        for (int num : nums) {
            values.put(num / 10, num % 10);
        }
        return dfs(11, 0, values);
    }

    private int dfs(int key, int runningSum, Map<Integer, Integer> values) {
        if (!values.containsKey(key)) {
            return 0;
        }
        runningSum += values.get(key);
        int depth = key / 10;
        int pos = key % 10;
        int left = (depth + 1) * 10 + 2 * pos - 1;
        int right = left + 1;
        if (!values.containsKey(left) && !values.containsKey(right)) {
            return runningSum;
        }
        return dfs(left, runningSum, values) + dfs(right, runningSum, values);
    }
}
```

```cpp
class Solution {
private:
    int dfs(int key, int runningSum, const unordered_map<int, int>& values) {
        auto it = values.find(key);
        if (it == values.end()) {
            return 0;
        }
        runningSum += it->second;
        int depth = key / 10;
        int pos = key % 10;
        int left = (depth + 1) * 10 + 2 * pos - 1;
        int right = left + 1;
        if (!values.count(left) && !values.count(right)) {
            return runningSum;
        }
        return dfs(left, runningSum, values) + dfs(right, runningSum, values);
    }

public:
    int pathSum(vector<int>& nums) {
        unordered_map<int, int> values;
        for (int num : nums) {
            values[num / 10] = num % 10;
        }
        return dfs(11, 0, values);
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    pathSum(nums) {
        const values = new Map();
        for (const num of nums) {
            values.set(Math.floor(num / 10), num % 10);
        }

        const dfs = (key, runningSum) => {
            if (!values.has(key)) {
                return 0;
            }
            runningSum += values.get(key);
            const depth = Math.floor(key / 10);
            const pos = key % 10;
            const left = (depth + 1) * 10 + 2 * pos - 1;
            const right = left + 1;
            if (!values.has(left) && !values.has(right)) {
                return runningSum;
            }
            return dfs(left, runningSum) + dfs(right, runningSum);
        };

        return dfs(11, 0);
    }
}
```

```csharp
public class Solution {
    public int PathSum(int[] nums) {
        Dictionary<int, int> values = new Dictionary<int, int>();
        foreach (int num in nums) {
            values[num / 10] = num % 10;
        }
        return Dfs(11, 0, values);
    }

    private int Dfs(int key, int runningSum, Dictionary<int, int> values) {
        if (!values.ContainsKey(key)) {
            return 0;
        }
        runningSum += values[key];
        int depth = key / 10;
        int pos = key % 10;
        int left = (depth + 1) * 10 + 2 * pos - 1;
        int right = left + 1;
        if (!values.ContainsKey(left) && !values.ContainsKey(right)) {
            return runningSum;
        }
        return Dfs(left, runningSum, values) + Dfs(right, runningSum, values);
    }
}
```

```go
func pathSum(nums []int) int {
    values := make(map[int]int, len(nums))
    for _, num := range nums {
        values[num/10] = num % 10
    }

    var dfs func(key, runningSum int) int
    dfs = func(key, runningSum int) int {
        val, ok := values[key]
        if !ok {
            return 0
        }
        runningSum += val
        depth := key / 10
        pos := key % 10
        left := (depth+1)*10 + 2*pos - 1
        right := left + 1
        _, hasLeft := values[left]
        _, hasRight := values[right]
        if !hasLeft && !hasRight {
            return runningSum
        }
        return dfs(left, runningSum) + dfs(right, runningSum)
    }

    return dfs(11, 0)
}
```

```kotlin
class Solution {
    fun pathSum(nums: IntArray): Int {
        val values = HashMap<Int, Int>()
        for (num in nums) {
            values[num / 10] = num % 10
        }

        fun dfs(key: Int, runningSum: Int): Int {
            val valAtKey = values[key] ?: return 0
            val curSum = runningSum + valAtKey
            val depth = key / 10
            val pos = key % 10
            val left = (depth + 1) * 10 + 2 * pos - 1
            val right = left + 1
            if (left !in values && right !in values) {
                return curSum
            }
            return dfs(left, curSum) + dfs(right, curSum)
        }

        return dfs(11, 0)
    }
}
```

```swift
class Solution {
    func pathSum(_ nums: [Int]) -> Int {
        var values = [Int: Int]()
        for num in nums {
            values[num / 10] = num % 10
        }

        func dfs(_ key: Int, _ runningSum: Int) -> Int {
            guard let val = values[key] else { return 0 }
            let curSum = runningSum + val
            let depth = key / 10
            let pos = key % 10
            let left = (depth + 1) * 10 + 2 * pos - 1
            let right = left + 1
            if values[left] == nil && values[right] == nil {
                return curSum
            }
            return dfs(left, curSum) + dfs(right, curSum)
        }

        return dfs(11, 0)
    }
}
```

```rust
impl Solution {
    pub fn path_sum(nums: Vec<i32>) -> i32 {
        let mut values: HashMap<i32, i32> = HashMap::new();
        for num in nums {
            values.insert(num / 10, num % 10);
        }

        fn dfs(key: i32, running_sum: i32, values: &HashMap<i32, i32>) -> i32 {
            let Some(&val) = values.get(&key) else {
                return 0;
            };
            let cur_sum = running_sum + val;
            let depth = key / 10;
            let pos = key % 10;
            let left = (depth + 1) * 10 + 2 * pos - 1;
            let right = left + 1;
            if !values.contains_key(&left) && !values.contains_key(&right) {
                return cur_sum;
            }
            dfs(left, cur_sum, values) + dfs(right, cur_sum, values)
        }

        dfs(11, 0, &values)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    pathSum(nums: number[]): number {
        const values = new Map<number, number>();
        for (const num of nums) {
            values.set(Math.floor(num / 10), num % 10);
        }

        const dfs = (key: number, runningSum: number): number => {
            if (!values.has(key)) {
                return 0;
            }
            runningSum += values.get(key)!;
            const depth = Math.floor(key / 10);
            const pos = key % 10;
            const left = (depth + 1) * 10 + 2 * pos - 1;
            const right = left + 1;
            if (!values.has(left) && !values.has(right)) {
                return runningSum;
            }
            return dfs(left, runningSum) + dfs(right, runningSum);
        };

        return dfs(11, 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the number of nodes in `nums`.

---

## 2. Bottom-Up Leaf-Count Contribution (Reverse Pass)

### Intuition

Instead of tracking full root-to-leaf paths, consider how many times each node's value `V` appears in the final total: it is added once for every leaf in its subtree. Because `nums` is sorted in ascending order, iterating from the last element back to the first visits every child before its parent.

We keep a tiny fixed `5 x 9` table `leaves` recording how many leaves lie in each `(depth, pos)` subtree. When visiting a node in reverse order, if `leaves[d][p]` is still `0`, no child propagated a count to it, meaning it is a leaf with count `1`. We add `v * leaves[d][p]` to the answer and propagate `leaves[d][p]` up to its parent at `(d - 1, (p + 1) // 2)`.

### Algorithm

1. Create a `5 x 9` integer table `leaves` initialized to `0`, and set `total = 0`.
2. Iterate `i` from `nums.length - 1` down to `0`:
   - Extract `d = nums[i] // 100`, `p = (nums[i] // 10) % 10`, and `v = nums[i] % 10`.
   - If `leaves[d][p] == 0`, set `leaves[d][p] = 1` (the node is a leaf).
   - Add `v * leaves[d][p]` to `total`.
   - If `d > 1`, add `leaves[d][p]` to `leaves[d - 1][(p + 1) // 2]`.
3. Return `total`.

::tabs-start

```python
class Solution:
    def pathSum(self, nums: List[int]) -> int:
        leaves = [[0] * 9 for _ in range(5)]
        total = 0

        for num in reversed(nums):
            d = num // 100
            p = (num // 10) % 10
            v = num % 10
            if leaves[d][p] == 0:
                leaves[d][p] = 1
            total += v * leaves[d][p]
            if d > 1:
                leaves[d - 1][(p + 1) // 2] += leaves[d][p]

        return total
```

```java
class Solution {
    public int pathSum(int[] nums) {
        int[][] leaves = new int[5][9];
        int total = 0;

        for (int i = nums.length - 1; i >= 0; i--) {
            int d = nums[i] / 100;
            int p = (nums[i] / 10) % 10;
            int v = nums[i] % 10;
            if (leaves[d][p] == 0) {
                leaves[d][p] = 1;
            }
            total += v * leaves[d][p];
            if (d > 1) {
                leaves[d - 1][(p + 1) / 2] += leaves[d][p];
            }
        }

        return total;
    }
}
```

```cpp
class Solution {
public:
    int pathSum(vector<int>& nums) {
        int leaves[5][9] = {};
        int total = 0;

        for (int i = (int)nums.size() - 1; i >= 0; i--) {
            int d = nums[i] / 100;
            int p = (nums[i] / 10) % 10;
            int v = nums[i] % 10;
            if (leaves[d][p] == 0) {
                leaves[d][p] = 1;
            }
            total += v * leaves[d][p];
            if (d > 1) {
                leaves[d - 1][(p + 1) / 2] += leaves[d][p];
            }
        }

        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    pathSum(nums) {
        const leaves = Array.from({ length: 5 }, () => new Array(9).fill(0));
        let total = 0;

        for (let i = nums.length - 1; i >= 0; i--) {
            const d = Math.floor(nums[i] / 100);
            const p = Math.floor(nums[i] / 10) % 10;
            const v = nums[i] % 10;
            if (leaves[d][p] === 0) {
                leaves[d][p] = 1;
            }
            total += v * leaves[d][p];
            if (d > 1) {
                leaves[d - 1][Math.floor((p + 1) / 2)] += leaves[d][p];
            }
        }

        return total;
    }
}
```

```csharp
public class Solution {
    public int PathSum(int[] nums) {
        int[,] leaves = new int[5, 9];
        int total = 0;

        for (int i = nums.Length - 1; i >= 0; i--) {
            int d = nums[i] / 100;
            int p = (nums[i] / 10) % 10;
            int v = nums[i] % 10;
            if (leaves[d, p] == 0) {
                leaves[d, p] = 1;
            }
            total += v * leaves[d, p];
            if (d > 1) {
                leaves[d - 1, (p + 1) / 2] += leaves[d, p];
            }
        }

        return total;
    }
}
```

```go
func pathSum(nums []int) int {
    var leaves [5][9]int
    total := 0

    for i := len(nums) - 1; i >= 0; i-- {
        d := nums[i] / 100
        p := (nums[i] / 10) % 10
        v := nums[i] % 10
        if leaves[d][p] == 0 {
            leaves[d][p] = 1
        }
        total += v * leaves[d][p]
        if d > 1 {
            leaves[d-1][(p+1)/2] += leaves[d][p]
        }
    }

    return total
}
```

```kotlin
class Solution {
    fun pathSum(nums: IntArray): Int {
        val leaves = Array(5) { IntArray(9) }
        var total = 0

        for (i in nums.size - 1 downTo 0) {
            val d = nums[i] / 100
            val p = (nums[i] / 10) % 10
            val v = nums[i] % 10
            if (leaves[d][p] == 0) {
                leaves[d][p] = 1
            }
            total += v * leaves[d][p]
            if (d > 1) {
                leaves[d - 1][(p + 1) / 2] += leaves[d][p]
            }
        }

        return total
    }
}
```

```swift
class Solution {
    func pathSum(_ nums: [Int]) -> Int {
        var leaves = Array(repeating: Array(repeating: 0, count: 9), count: 5)
        var total = 0

        for num in nums.reversed() {
            let d = num / 100
            let p = (num / 10) % 10
            let v = num % 10
            if leaves[d][p] == 0 {
                leaves[d][p] = 1
            }
            total += v * leaves[d][p]
            if d > 1 {
                leaves[d - 1][(p + 1) / 2] += leaves[d][p]
            }
        }

        return total
    }
}
```

```rust
impl Solution {
    pub fn path_sum(nums: Vec<i32>) -> i32 {
        let mut leaves = [[0i32; 9]; 5];
        let mut total = 0;

        for &num in nums.iter().rev() {
            let d = (num / 100) as usize;
            let p = ((num / 10) % 10) as usize;
            let v = num % 10;
            if leaves[d][p] == 0 {
                leaves[d][p] = 1;
            }
            total += v * leaves[d][p];
            if d > 1 {
                leaves[d - 1][(p + 1) / 2] += leaves[d][p];
            }
        }

        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @return {number}
     */
    pathSum(nums: number[]): number {
        const leaves: number[][] = Array.from({ length: 5 }, () => new Array(9).fill(0));
        let total = 0;

        for (let i = nums.length - 1; i >= 0; i--) {
            const d = Math.floor(nums[i] / 100);
            const p = Math.floor(nums[i] / 10) % 10;
            const v = nums[i] % 10;
            if (leaves[d][p] === 0) {
                leaves[d][p] = 1;
            }
            total += v * leaves[d][p];
            if (d > 1) {
                leaves[d - 1][Math.floor((p + 1) / 2)] += leaves[d][p];
            }
        }

        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of nodes in `nums`. Since tree depth is at most $4$ and positions are at most $8$, the `5 x 9` lookup table uses constant space.

---

## Common Pitfalls

### Confusing 0-Indexed and 1-Indexed Child Positions

Positions within each level start at `1`, not `0`. A node at position `p` has left child `2 * p - 1`, right child `2 * p`, and parent `(p + 1) // 2` — using `2 * p` and `2 * p + 1` will map nodes to the wrong children.

### Adding Running Sums Twice for Missing Children

In a top-down DFS, returning `runningSum` whenever a single child is missing (base case `key not in values`) will double-count every leaf and falsely count one-child internal nodes as leaves! Always check that **both** left and right children are absent before adding a leaf's path sum.

### Treating Zero-Valued Nodes as Missing

Node values range from `0` through `9`, so a node with value `0` is still a valid node in the tree. If you use a flat array instead of a hash map, initialize empty slots to `-1` (never `0`) so zero-valued nodes are not mistaken for absent nodes.
