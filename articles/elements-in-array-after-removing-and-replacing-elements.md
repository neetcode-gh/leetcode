## 1. Simulation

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
