## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Modular Arithmetic** - The array repeats its exact sequence of states every $2n$ minutes, so large query times can be reduced modulo $2n$.
- **Array Indexing and Slicing** - Mapping a query index to its original position in `nums` requires tracking front removals and back insertions cleanly.
- **Cycle Detection / Periodicity** - Recognizing the two-phase removal-and-restoration cycle eliminates the need to simulate up to the maximum query time.

---

## 1. Simulation

### Intuition

At minute `0`, the array starts as `nums`. Over the first $n$ minutes, one element is removed from the front each minute until the array becomes empty at minute $n$. Over the next $n$ minutes, elements are appended back one by one in their original order until `nums` is completely restored at minute $2n$. Because the process repeats identically every $2n$ minutes, we can precompute all $2n$ array states once and answer each query by indexing into `states[time % (2 * n)]`.

### Algorithm

1. Initialize an empty list `states` and a copy `cur` of `nums`.
2. Loop `t` from `0` to `2 * n - 1`:
   - Append the current array `cur` to `states`.
   - If `t < n`, remove the first element from `cur`; otherwise, append `nums[t - n]` to `cur`.
3. For each query `[time, index]`, retrieve `state = states[time % (2 * n)]`.
4. Append `state[index]` to the result if `index < len(state)`, otherwise append `-1`.
5. Return the result array.

::tabs-start

```python
class Solution:
    def elementInNums(self, nums: List[int], queries: List[List[int]]) -> List[int]:
        n = len(nums)
        states = []
        cur = nums[:]
        for t in range(2 * n):
            states.append(cur)
            if t < n:
                cur = cur[1:]
            else:
                cur = cur + [nums[t - n]]

        res = []
        for time, index in queries:
            state = states[time % (2 * n)]
            res.append(state[index] if index < len(state) else -1)
        return res
```

```java
public class Solution {
    public int[] elementInNums(int[] nums, int[][] queries) {
        int n = nums.length;
        List<int[]> states = new ArrayList<>();
        int[] cur = nums.clone();
        for (int t = 0; t < 2 * n; t++) {
            states.add(cur);
            if (t < n) {
                cur = Arrays.copyOfRange(cur, 1, cur.length);
            } else {
                cur = Arrays.copyOf(cur, cur.length + 1);
                cur[cur.length - 1] = nums[t - n];
            }
        }

        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int[] state = states.get(queries[i][0] % (2 * n));
            int index = queries[i][1];
            res[i] = index < state.length ? state[index] : -1;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> elementInNums(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<vector<int>> states;
        vector<int> cur = nums;
        for (int t = 0; t < 2 * n; t++) {
            states.push_back(cur);
            if (t < n) {
                cur.erase(cur.begin());
            } else {
                cur.push_back(nums[t - n]);
            }
        }

        vector<int> res;
        for (auto& q : queries) {
            vector<int>& state = states[q[0] % (2 * n)];
            int index = q[1];
            res.push_back(index < state.size() ? state[index] : -1);
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    elementInNums(nums, queries) {
        const n = nums.length;
        const states = [];
        let cur = [...nums];
        for (let t = 0; t < 2 * n; t++) {
            states.push(cur);
            if (t < n) {
                cur = cur.slice(1);
            } else {
                cur = [...cur, nums[t - n]];
            }
        }

        const res = [];
        for (const [time, index] of queries) {
            const state = states[time % (2 * n)];
            res.push(index < state.length ? state[index] : -1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ElementInNums(int[] nums, int[][] queries) {
        int n = nums.Length;
        var states = new List<List<int>>();
        var cur = new List<int>(nums);
        for (int t = 0; t < 2 * n; t++) {
            states.Add(cur);
            cur = new List<int>(cur);
            if (t < n) {
                cur.RemoveAt(0);
            } else {
                cur.Add(nums[t - n]);
            }
        }

        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            var state = states[queries[i][0] % (2 * n)];
            int index = queries[i][1];
            res[i] = index < state.Count ? state[index] : -1;
        }
        return res;
    }
}
```

```go
func elementInNums(nums []int, queries [][]int) []int {
    n := len(nums)
    states := [][]int{}
    cur := append([]int{}, nums...)
    for t := 0; t < 2*n; t++ {
        states = append(states, cur)
        if t < n {
            cur = append([]int{}, cur[1:]...)
        } else {
            cur = append(append([]int{}, cur...), nums[t-n])
        }
    }

    res := make([]int, len(queries))
    for i, q := range queries {
        state := states[q[0]%(2*n)]
        index := q[1]
        if index < len(state) {
            res[i] = state[index]
        } else {
            res[i] = -1
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun elementInNums(nums: IntArray, queries: Array<IntArray>): IntArray {
        val n = nums.size
        val states = mutableListOf<List<Int>>()
        var cur = nums.toList()
        for (t in 0 until 2 * n) {
            states.add(cur)
            cur = if (t < n) cur.drop(1) else cur + nums[t - n]
        }

        val res = IntArray(queries.size)
        for (i in queries.indices) {
            val state = states[queries[i][0] % (2 * n)]
            val index = queries[i][1]
            res[i] = if (index < state.size) state[index] else -1
        }
        return res
    }
}
```

```swift
class Solution {
    func elementInNums(_ nums: [Int], _ queries: [[Int]]) -> [Int] {
        let n = nums.count
        var states = [[Int]]()
        var cur = nums
        for t in 0..<(2 * n) {
            states.append(cur)
            if t < n {
                cur = Array(cur.dropFirst())
            } else {
                cur.append(nums[t - n])
            }
        }

        var res = [Int]()
        for q in queries {
            let state = states[q[0] % (2 * n)]
            let index = q[1]
            res.append(index < state.count ? state[index] : -1)
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn element_in_nums(nums: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = nums.len();
        let mut states: Vec<Vec<i32>> = Vec::new();
        let mut cur = nums.clone();
        for t in 0..2 * n {
            states.push(cur.clone());
            if t < n {
                cur.remove(0);
            } else {
                cur.push(nums[t - n]);
            }
        }

        let mut res = Vec::new();
        for q in &queries {
            let state = &states[q[0] as usize % (2 * n)];
            let index = q[1] as usize;
            res.push(if index < state.len() { state[index] } else { -1 });
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number[][]} queries
     * @return {number[]}
     */
    elementInNums(nums: number[], queries: number[][]): number[] {
        const n = nums.length;
        const states: number[][] = [];
        let cur = [...nums];
        for (let t = 0; t < 2 * n; t++) {
            states.push(cur);
            if (t < n) {
                cur = cur.slice(1);
            } else {
                cur = [...cur, nums[t - n]];
            }
        }

        const res: number[] = [];
        for (const [time, index] of queries) {
            const state = states[time % (2 * n)];
            res.push(index < state.length ? state[index] : -1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2 + q)$
- Space complexity:
    - $O(n ^ 2)$ extra space.
    - $O(q)$ space for the output array.

> Where $n$ is the size of the array $nums$ and $q$ is the number of queries.

---

## 2. Math

### Intuition

We do not need to build or store any intermediate arrays because the state at time `t = time % (2 * n)` is determined by a simple offset into `nums`. During the removal phase (`t < n`), the first `t` elements have been removed, so the current array is the suffix `nums[t..n - 1]` of length $n - t$, placing `nums[index + t]` at position `index`. During the replacement phase (`t >= n`), the first `t - n` elements have been restored in order, so the current array is the prefix `nums[0..t - n - 1]` of length $t - n$, placing `nums[index]` at position `index`.

### Algorithm

1. Let `n` be the length of `nums` and initialize the result array `res`.
2. For each query `[time, index]`, compute `t = time % (2 * n)`.
3. If `t < n`:
   - If `index + t < n`, append `nums[index + t]` to `res`; otherwise append `-1`.
4. Else (`t >= n`):
   - If `index < t - n`, append `nums[index]` to `res`; otherwise append `-1`.
5. Return `res`.

::tabs-start

```python
class Solution:
    def elementInNums(self, nums: List[int], queries: List[List[int]]) -> List[int]:
        n = len(nums)
        res = []
        for time, index in queries:
            t = time % (2 * n)
            if t < n:
                res.append(nums[index + t] if index + t < n else -1)
            else:
                res.append(nums[index] if index < t - n else -1)
        return res
```

```java
public class Solution {
    public int[] elementInNums(int[] nums, int[][] queries) {
        int n = nums.length;
        int[] res = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int t = queries[i][0] % (2 * n);
            int index = queries[i][1];
            if (t < n) {
                res[i] = index + t < n ? nums[index + t] : -1;
            } else {
                res[i] = index < t - n ? nums[index] : -1;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> elementInNums(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<int> res;
        for (auto& q : queries) {
            int t = q[0] % (2 * n);
            int index = q[1];
            if (t < n) {
                res.push_back(index + t < n ? nums[index + t] : -1);
            } else {
                res.push_back(index < t - n ? nums[index] : -1);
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
     * @param {number[][]} queries
     * @return {number[]}
     */
    elementInNums(nums, queries) {
        const n = nums.length;
        const res = [];
        for (const [time, index] of queries) {
            const t = time % (2 * n);
            if (t < n) {
                res.push(index + t < n ? nums[index + t] : -1);
            } else {
                res.push(index < t - n ? nums[index] : -1);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ElementInNums(int[] nums, int[][] queries) {
        int n = nums.Length;
        int[] res = new int[queries.Length];
        for (int i = 0; i < queries.Length; i++) {
            int t = queries[i][0] % (2 * n);
            int index = queries[i][1];
            if (t < n) {
                res[i] = index + t < n ? nums[index + t] : -1;
            } else {
                res[i] = index < t - n ? nums[index] : -1;
            }
        }
        return res;
    }
}
```

```go
func elementInNums(nums []int, queries [][]int) []int {
    n := len(nums)
    res := make([]int, len(queries))
    for i, q := range queries {
        t := q[0] % (2 * n)
        index := q[1]
        res[i] = -1
        if t < n {
            if index+t < n {
                res[i] = nums[index+t]
            }
        } else if index < t-n {
            res[i] = nums[index]
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun elementInNums(nums: IntArray, queries: Array<IntArray>): IntArray {
        val n = nums.size
        val res = IntArray(queries.size)
        for (i in queries.indices) {
            val t = queries[i][0] % (2 * n)
            val index = queries[i][1]
            res[i] = if (t < n) {
                if (index + t < n) nums[index + t] else -1
            } else {
                if (index < t - n) nums[index] else -1
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func elementInNums(_ nums: [Int], _ queries: [[Int]]) -> [Int] {
        let n = nums.count
        var res = [Int]()
        for q in queries {
            let t = q[0] % (2 * n)
            let index = q[1]
            if t < n {
                res.append(index + t < n ? nums[index + t] : -1)
            } else {
                res.append(index < t - n ? nums[index] : -1)
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn element_in_nums(nums: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let n = nums.len();
        let mut res = Vec::new();
        for q in &queries {
            let t = q[0] as usize % (2 * n);
            let index = q[1] as usize;
            if t < n {
                res.push(if index + t < n { nums[index + t] } else { -1 });
            } else {
                res.push(if index < t - n { nums[index] } else { -1 });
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
     * @param {number[][]} queries
     * @return {number[]}
     */
    elementInNums(nums: number[], queries: number[][]): number[] {
        const n = nums.length;
        const res: number[] = [];
        for (const [time, index] of queries) {
            const t = time % (2 * n);
            if (t < n) {
                res.push(index + t < n ? nums[index + t] : -1);
            } else {
                res.push(index < t - n ? nums[index] : -1);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(q)$
- Space complexity:
    - $O(1)$ extra space.
    - $O(q)$ space for the output array.

> Where $q$ is the number of queries.

---

## Common Pitfalls

### Using the Wrong Cycle Length

A common mistake is reducing `time` modulo $n$ or $2n - 1$ instead of $2n$. Shrinking the array to empty takes $n$ minutes (reaching `[]` at minute $n$), and restoring all $n$ elements takes another $n$ minutes (returning to the full `nums` at minute $2n$), so the period is strictly $2n$.

### Off-by-One Errors in the Replacement Phase

When $t \ge n$, the array currently holds the first $t - n$ elements (`nums[0]` through `nums[t - n - 1]`), meaning it is empty at $t = n$. Using `index <= t - n` instead of `index < t - n` or accidentally adding `t` to `index` in this phase causes out-of-bounds access or wrong answers.

### Simulating Up to the Maximum Query Time

Because `time` can be as large as $10^5$ while `nums.length` is at most $100$, simulating minute by minute up to the largest query time wastes time and memory. Always reduce `time` modulo $2n$ first.
