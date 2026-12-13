## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Stacks** - Resolving sequential collisions between right-moving and left-moving elements (similar to Asteroid Collision)
- **Sorting** - Ordering robots by their position on the number line before simulating interactions
- **Hash Maps / Index Arrays** - Preserving each robot's original input index so surviving healths are returned in the required order

---

## 1. Sorting + Stack (Hash Map)

### Intuition

Because all robots move at the same speed, two robots can collide only if one starts to the left moving right (`R`) and the other starts to the right moving left (`L`). To process collisions in the exact spatial order they happen, we sort the robots by their positions from left to right. Since all positions are distinct, a hash map from each position back to its original index lets us look up every robot's direction and update its health directly in `healths`.

As we sweep left to right, we push indices of right-moving robots onto a stack. When we meet a left-moving robot, it collides with the nearest surviving right-moving robot on top of the stack, repeating until either the left-moving robot is destroyed or the stack becomes empty. Marking destroyed robots with health `0` lets us filter `healths` at the end to return survivors in their original input order.

### Algorithm

1. Build a hash map `indexMap` mapping each `positions[i]` to its original index `i`.
2. Sort a copy of `positions` in ascending order and initialize an empty `stack`.
3. For each `pos` in the sorted positions:
   - Look up `i = indexMap[pos]`.
   - If `directions[i] == 'R'`, push `i` onto `stack`.
   - Otherwise (`'L'`), while `stack` is non-empty and `healths[i] > 0`:
     - Let `j` be the index on top of `stack`.
     - If `healths[j] < healths[i]`, set `healths[j] = 0`, decrement `healths[i]`, and pop `j`.
     - Else if `healths[j] > healths[i]`, decrement `healths[j]` and set `healths[i] = 0`.
     - Else set both `healths[j]` and `healths[i]` to `0` and pop `j`.
4. Return all entries in `healths` that are greater than `0`.

::tabs-start

```python
class Solution:
    def survivedRobotsHealths(
        self, positions: List[int], healths: List[int], directions: str
    ) -> List[int]:
        index_map = {pos: i for i, pos in enumerate(positions)}
        stack = []

        for pos in sorted(positions):
            i = index_map[pos]
            if directions[i] == "R":
                stack.append(i)
                continue

            while stack and healths[i] > 0:
                j = stack[-1]
                if healths[j] < healths[i]:
                    healths[j] = 0
                    healths[i] -= 1
                    stack.pop()
                elif healths[j] > healths[i]:
                    healths[j] -= 1
                    healths[i] = 0
                else:
                    healths[j] = 0
                    healths[i] = 0
                    stack.pop()

        return [h for h in healths if h > 0]
```

```java
public class Solution {
    public List<Integer> survivedRobotsHealths(int[] positions, int[] healths, String directions) {
        int n = positions.length;
        Map<Integer, Integer> indexMap = new HashMap<>();
        for (int i = 0; i < n; i++) {
            indexMap.put(positions[i], i);
        }

        int[] sortedPos = positions.clone();
        Arrays.sort(sortedPos);
        Deque<Integer> stack = new ArrayDeque<>();

        for (int pos : sortedPos) {
            int i = indexMap.get(pos);
            if (directions.charAt(i) == 'R') {
                stack.push(i);
                continue;
            }

            while (!stack.isEmpty() && healths[i] > 0) {
                int j = stack.peek();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        List<Integer> res = new ArrayList<>();
        for (int h : healths) {
            if (h > 0) {
                res.add(h);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> survivedRobotsHealths(vector<int>& positions, vector<int>& healths, string directions) {
        int n = positions.size();
        unordered_map<int, int> indexMap;
        indexMap.reserve(n);
        for (int i = 0; i < n; i++) {
            indexMap[positions[i]] = i;
        }

        vector<int> sortedPos = positions;
        sort(sortedPos.begin(), sortedPos.end());
        vector<int> stack;

        for (int pos : sortedPos) {
            int i = indexMap[pos];
            if (directions[i] == 'R') {
                stack.push_back(i);
                continue;
            }

            while (!stack.empty() && healths[i] > 0) {
                int j = stack.back();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop_back();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop_back();
                }
            }
        }

        vector<int> res;
        for (int h : healths) {
            if (h > 0) {
                res.push_back(h);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} positions
     * @param {number[]} healths
     * @param {string} directions
     * @return {number[]}
     */
    survivedRobotsHealths(positions, healths, directions) {
        const indexMap = new Map();
        for (let i = 0; i < positions.length; i++) {
            indexMap.set(positions[i], i);
        }

        const sortedPos = [...positions].sort((a, b) => a - b);
        const stack = [];

        for (const pos of sortedPos) {
            const i = indexMap.get(pos);
            if (directions[i] === 'R') {
                stack.push(i);
                continue;
            }

            while (stack.length > 0 && healths[i] > 0) {
                const j = stack[stack.length - 1];
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        return healths.filter((h) => h > 0);
    }
}
```

```csharp
public class Solution {
    public IList<int> SurvivedRobotsHealths(int[] positions, int[] healths, string directions) {
        int n = positions.Length;
        var indexMap = new Dictionary<int, int>(n);
        for (int i = 0; i < n; i++) {
            indexMap[positions[i]] = i;
        }

        int[] sortedPos = (int[])positions.Clone();
        Array.Sort(sortedPos);
        var stack = new Stack<int>();

        foreach (int pos in sortedPos) {
            int i = indexMap[pos];
            if (directions[i] == 'R') {
                stack.Push(i);
                continue;
            }

            while (stack.Count > 0 && healths[i] > 0) {
                int j = stack.Peek();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.Pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.Pop();
                }
            }
        }

        var res = new List<int>();
        foreach (int h in healths) {
            if (h > 0) {
                res.Add(h);
            }
        }
        return res;
    }
}
```

```go
func survivedRobotsHealths(positions []int, healths []int, directions string) []int {
    n := len(positions)
    indexMap := make(map[int]int, n)
    for i, pos := range positions {
        indexMap[pos] = i
    }

    sortedPos := append([]int(nil), positions...)
    sort.Ints(sortedPos)
    stack := []int{}

    for _, pos := range sortedPos {
        i := indexMap[pos]
        if directions[i] == 'R' {
            stack = append(stack, i)
            continue
        }

        for len(stack) > 0 && healths[i] > 0 {
            j := stack[len(stack)-1]
            if healths[j] < healths[i] {
                healths[j] = 0
                healths[i]--
                stack = stack[:len(stack)-1]
            } else if healths[j] > healths[i] {
                healths[j]--
                healths[i] = 0
            } else {
                healths[j] = 0
                healths[i] = 0
                stack = stack[:len(stack)-1]
            }
        }
    }

    res := []int{}
    for _, h := range healths {
        if h > 0 {
            res = append(res, h)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun survivedRobotsHealths(
        positions: IntArray,
        healths: IntArray,
        directions: String
    ): List<Int> {
        val indexMap = HashMap<Int, Int>(positions.size)
        for (i in positions.indices) {
            indexMap[positions[i]] = i
        }

        val sortedPos = positions.sortedArray()
        val stack = mutableListOf<Int>()

        for (pos in sortedPos) {
            val i = indexMap[pos]!!
            if (directions[i] == 'R') {
                stack.add(i)
                continue
            }

            while (stack.isNotEmpty() && healths[i] > 0) {
                val j = stack.last()
                if (healths[j] < healths[i]) {
                    healths[j] = 0
                    healths[i]--
                    stack.removeAt(stack.lastIndex)
                } else if (healths[j] > healths[i]) {
                    healths[j]--
                    healths[i] = 0
                } else {
                    healths[j] = 0
                    healths[i] = 0
                    stack.removeAt(stack.lastIndex)
                }
            }
        }

        return healths.filter { it > 0 }
    }
}
```

```swift
class Solution {
    func survivedRobotsHealths(_ positions: [Int], _ healths: [Int], _ directions: String) -> [Int] {
        var healths = healths
        let dirs = Array(directions)
        var indexMap = [Int: Int](minimumCapacity: positions.count)
        for (i, pos) in positions.enumerated() {
            indexMap[pos] = i
        }

        let sortedPos = positions.sorted()
        var stack = [Int]()

        for pos in sortedPos {
            let i = indexMap[pos]!
            if dirs[i] == "R" {
                stack.append(i)
                continue
            }

            while let j = stack.last, healths[i] > 0 {
                if healths[j] < healths[i] {
                    healths[j] = 0
                    healths[i] -= 1
                    stack.removeLast()
                } else if healths[j] > healths[i] {
                    healths[j] -= 1
                    healths[i] = 0
                } else {
                    healths[j] = 0
                    healths[i] = 0
                    stack.removeLast()
                }
            }
        }

        return healths.filter { $0 > 0 }
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn survived_robots_healths(
        positions: Vec<i32>,
        mut healths: Vec<i32>,
        directions: String,
    ) -> Vec<i32> {
        let mut index_map: HashMap<i32, usize> = HashMap::with_capacity(positions.len());
        for (i, &pos) in positions.iter().enumerate() {
            index_map.insert(pos, i);
        }

        let mut sorted_pos = positions;
        sorted_pos.sort_unstable();
        let dirs = directions.as_bytes();
        let mut stack: Vec<usize> = Vec::new();

        for pos in sorted_pos {
            let i = index_map[&pos];
            if dirs[i] == b'R' {
                stack.push(i);
                continue;
            }

            while let Some(&j) = stack.last() {
                if healths[i] == 0 {
                    break;
                }
                if healths[j] < healths[i] {
                    healths[j] = 0;
                    healths[i] -= 1;
                    stack.pop();
                } else if healths[j] > healths[i] {
                    healths[j] -= 1;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        healths.into_iter().filter(|&h| h > 0).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} positions
     * @param {number[]} healths
     * @param {string} directions
     * @return {number[]}
     */
    survivedRobotsHealths(
        positions: number[],
        healths: number[],
        directions: string,
    ): number[] {
        const indexMap = new Map<number, number>();
        for (let i = 0; i < positions.length; i++) {
            indexMap.set(positions[i], i);
        }

        const sortedPos = [...positions].sort((a, b) => a - b);
        const stack: number[] = [];

        for (const pos of sortedPos) {
            const i = indexMap.get(pos)!;
            if (directions[i] === 'R') {
                stack.push(i);
                continue;
            }

            while (stack.length > 0 && healths[i] > 0) {
                const j = stack[stack.length - 1];
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        return healths.filter((h) => h > 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of robots. Sorting takes $O(n \log n)$ time, and each robot is pushed and popped from the stack at most once, so the collision simulation runs in $O(n)$ time.

---

## 2. Sorting Indices + Stack

### Intuition

Instead of building a hash map from positions back to indices, we can sort an array of original indices `[0, 1, ..., n - 1]` directly by `positions[i]`. This eliminates hash table allocations and lookups while running the exact same stack-based collision simulation, reducing both memory usage and constant-factor overhead.

### Algorithm

1. Create an array `order` containing `0, 1, ..., n - 1` and sort it by `positions[i]` in ascending order.
2. Initialize an empty `stack` to hold indices of surviving right-moving robots.
3. For each index `i` in `order`:
   - If `directions[i] == 'R'`, push `i` onto `stack`.
   - Otherwise, while `stack` is non-empty and `healths[i] > 0`:
     - Let `j` be the top index on `stack`.
     - If `healths[j] < healths[i]`, set `healths[j] = 0`, decrement `healths[i]`, and pop `j`.
     - Else if `healths[j] > healths[i]`, decrement `healths[j]` and set `healths[i] = 0`.
     - Else set both `healths[j]` and `healths[i]` to `0` and pop `j`.
4. Collect and return all positive values in `healths`.

::tabs-start

```python
class Solution:
    def survivedRobotsHealths(
        self, positions: List[int], healths: List[int], directions: str
    ) -> List[int]:
        order = sorted(range(len(positions)), key=positions.__getitem__)
        stack = []

        for i in order:
            if directions[i] == "R":
                stack.append(i)
                continue

            while stack and healths[i] > 0:
                j = stack[-1]
                if healths[j] < healths[i]:
                    healths[j] = 0
                    healths[i] -= 1
                    stack.pop()
                elif healths[j] > healths[i]:
                    healths[j] -= 1
                    healths[i] = 0
                else:
                    healths[j] = 0
                    healths[i] = 0
                    stack.pop()

        return [h for h in healths if h > 0]
```

```java
public class Solution {
    public List<Integer> survivedRobotsHealths(int[] positions, int[] healths, String directions) {
        int n = positions.length;
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Arrays.sort(order, Comparator.comparingInt(i -> positions[i]));

        Deque<Integer> stack = new ArrayDeque<>();
        for (int i : order) {
            if (directions.charAt(i) == 'R') {
                stack.push(i);
                continue;
            }

            while (!stack.isEmpty() && healths[i] > 0) {
                int j = stack.peek();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        List<Integer> res = new ArrayList<>();
        for (int h : healths) {
            if (h > 0) {
                res.add(h);
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> survivedRobotsHealths(vector<int>& positions, vector<int>& healths, string directions) {
        int n = positions.size();
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return positions[a] < positions[b];
        });

        vector<int> stack;
        for (int i : order) {
            if (directions[i] == 'R') {
                stack.push_back(i);
                continue;
            }

            while (!stack.empty() && healths[i] > 0) {
                int j = stack.back();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop_back();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop_back();
                }
            }
        }

        vector<int> res;
        for (int h : healths) {
            if (h > 0) {
                res.push_back(h);
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} positions
     * @param {number[]} healths
     * @param {string} directions
     * @return {number[]}
     */
    survivedRobotsHealths(positions, healths, directions) {
        const order = positions
            .map((_, i) => i)
            .sort((a, b) => positions[a] - positions[b]);
        const stack = [];

        for (const i of order) {
            if (directions[i] === 'R') {
                stack.push(i);
                continue;
            }

            while (stack.length > 0 && healths[i] > 0) {
                const j = stack[stack.length - 1];
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        return healths.filter((h) => h > 0);
    }
}
```

```csharp
public class Solution {
    public IList<int> SurvivedRobotsHealths(int[] positions, int[] healths, string directions) {
        int n = positions.Length;
        int[] order = new int[n];
        for (int i = 0; i < n; i++) {
            order[i] = i;
        }
        Array.Sort(order, (a, b) => positions[a].CompareTo(positions[b]));

        var stack = new Stack<int>();
        foreach (int i in order) {
            if (directions[i] == 'R') {
                stack.Push(i);
                continue;
            }

            while (stack.Count > 0 && healths[i] > 0) {
                int j = stack.Peek();
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.Pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.Pop();
                }
            }
        }

        var res = new List<int>();
        foreach (int h in healths) {
            if (h > 0) {
                res.Add(h);
            }
        }
        return res;
    }
}
```

```go
func survivedRobotsHealths(positions []int, healths []int, directions string) []int {
    n := len(positions)
    order := make([]int, n)
    for i := range order {
        order[i] = i
    }
    sort.Slice(order, func(a, b int) bool {
        return positions[order[a]] < positions[order[b]]
    })

    stack := []int{}
    for _, i := range order {
        if directions[i] == 'R' {
            stack = append(stack, i)
            continue
        }

        for len(stack) > 0 && healths[i] > 0 {
            j := stack[len(stack)-1]
            if healths[j] < healths[i] {
                healths[j] = 0
                healths[i]--
                stack = stack[:len(stack)-1]
            } else if healths[j] > healths[i] {
                healths[j]--
                healths[i] = 0
            } else {
                healths[j] = 0
                healths[i] = 0
                stack = stack[:len(stack)-1]
            }
        }
    }

    res := []int{}
    for _, h := range healths {
        if h > 0 {
            res = append(res, h)
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun survivedRobotsHealths(
        positions: IntArray,
        healths: IntArray,
        directions: String
    ): List<Int> {
        val order = positions.indices.sortedBy { positions[it] }
        val stack = mutableListOf<Int>()

        for (i in order) {
            if (directions[i] == 'R') {
                stack.add(i)
                continue
            }

            while (stack.isNotEmpty() && healths[i] > 0) {
                val j = stack.last()
                if (healths[j] < healths[i]) {
                    healths[j] = 0
                    healths[i]--
                    stack.removeAt(stack.lastIndex)
                } else if (healths[j] > healths[i]) {
                    healths[j]--
                    healths[i] = 0
                } else {
                    healths[j] = 0
                    healths[i] = 0
                    stack.removeAt(stack.lastIndex)
                }
            }
        }

        return healths.filter { it > 0 }
    }
}
```

```swift
class Solution {
    func survivedRobotsHealths(_ positions: [Int], _ healths: [Int], _ directions: String) -> [Int] {
        var healths = healths
        let dirs = Array(directions)
        let order = positions.indices.sorted { positions[$0] < positions[$1] }
        var stack = [Int]()

        for i in order {
            if dirs[i] == "R" {
                stack.append(i)
                continue
            }

            while let j = stack.last, healths[i] > 0 {
                if healths[j] < healths[i] {
                    healths[j] = 0
                    healths[i] -= 1
                    stack.removeLast()
                } else if healths[j] > healths[i] {
                    healths[j] -= 1
                    healths[i] = 0
                } else {
                    healths[j] = 0
                    healths[i] = 0
                    stack.removeLast()
                }
            }
        }

        return healths.filter { $0 > 0 }
    }
}
```

```rust
impl Solution {
    pub fn survived_robots_healths(
        positions: Vec<i32>,
        mut healths: Vec<i32>,
        directions: String,
    ) -> Vec<i32> {
        let mut order: Vec<usize> = (0..positions.len()).collect();
        order.sort_unstable_by_key(|&i| positions[i]);
        let dirs = directions.as_bytes();
        let mut stack: Vec<usize> = Vec::new();

        for i in order {
            if dirs[i] == b'R' {
                stack.push(i);
                continue;
            }

            while let Some(&j) = stack.last() {
                if healths[i] == 0 {
                    break;
                }
                if healths[j] < healths[i] {
                    healths[j] = 0;
                    healths[i] -= 1;
                    stack.pop();
                } else if healths[j] > healths[i] {
                    healths[j] -= 1;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        healths.into_iter().filter(|&h| h > 0).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} positions
     * @param {number[]} healths
     * @param {string} directions
     * @return {number[]}
     */
    survivedRobotsHealths(
        positions: number[],
        healths: number[],
        directions: string,
    ): number[] {
        const order: number[] = positions
            .map((_, i) => i)
            .sort((a, b) => positions[a] - positions[b]);
        const stack: number[] = [];

        for (const i of order) {
            if (directions[i] === 'R') {
                stack.push(i);
                continue;
            }

            while (stack.length > 0 && healths[i] > 0) {
                const j = stack[stack.length - 1];
                if (healths[j] < healths[i]) {
                    healths[j] = 0;
                    healths[i]--;
                    stack.pop();
                } else if (healths[j] > healths[i]) {
                    healths[j]--;
                    healths[i] = 0;
                } else {
                    healths[j] = 0;
                    healths[i] = 0;
                    stack.pop();
                }
            }
        }

        return healths.filter((h) => h > 0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of robots.

---

## Common Pitfalls

### Returning Survivors in Position Order Instead of Input Order

Sorting the robots by position is required to simulate collisions correctly, but the output must list surviving healths in their original input order. Tracking original indices and mutating `healths` in place (setting destroyed robots to `0`) naturally preserves input order when filtering at the end.

### Stopping After a Single Collision

When a left-moving robot defeats the right-moving robot on top of the stack, its health only decreases by `1` and it keeps moving left. It must continue colliding with the next robot on the stack in a `while` loop until either its health reaches `0` or the stack becomes empty.

### Forgetting Equal-Health Mutual Destruction

If two colliding robots have equal health, both are destroyed (`healths[j] = 0` and `healths[i] = 0`) and the right-moving robot must be popped from the stack. Failing to pop `j` leaves a dead robot on the stack that can wrongly block subsequent collisions.
