## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion & Tree Representation** - Viewing nested lists as a tree where integers are leaves and lists are internal nodes
- **Depth-First Search (DFS)** - Traversing recursive structures while passing the current depth down the call stack
- **Breadth-First Search (BFS)** - Processing a tree structure one level at a time using a queue

---

## 1. Depth-First Search

### Intuition

A nested list naturally forms a tree: each list is an internal node, each integer is a leaf, and the depth of an integer is simply its level in the tree starting from `1` at the top-level `nestedList`. With Depth-First Search (DFS), we pass the current `depth` as a parameter. Whenever we encounter an integer, we add `value * depth` to our sum; whenever we encounter a nested list, we recurse on its elements with `depth + 1`.

### Algorithm

1. Define a recursive helper `dfs(list, depth)`:
   - Initialize `total = 0`.
   - For each element `nested` in `list`:
     - If `nested` holds an integer, add `nested.getInteger() * depth` to `total`.
     - Otherwise, add `dfs(nested.getList(), depth + 1)` to `total`.
   - Return `total`.
2. Call `dfs(nestedList, 1)` and return the result.

::tabs-start

```python
class Solution:
    def depthSum(self, nestedList: List[NestedInteger]) -> int:
        def dfs(curr_list: List[NestedInteger], depth: int) -> int:
            total = 0
            for nested in curr_list:
                if nested.isInteger():
                    total += nested.getInteger() * depth
                else:
                    total += dfs(nested.getList(), depth + 1)
            return total

        return dfs(nestedList, 1)
```

```java
class Solution {
    public int depthSum(List<NestedInteger> nestedList) {
        return dfs(nestedList, 1);
    }

    private int dfs(List<NestedInteger> list, int depth) {
        int total = 0;
        for (NestedInteger nested : list) {
            if (nested.isInteger()) {
                total += nested.getInteger() * depth;
            } else {
                total += dfs(nested.getList(), depth + 1);
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int depthSum(vector<NestedInteger>& nestedList) {
        return dfs(nestedList, 1);
    }

private:
    int dfs(const vector<NestedInteger>& list, int depth) {
        int total = 0;
        for (const NestedInteger& nested : list) {
            if (nested.isInteger()) {
                total += nested.getInteger() * depth;
            } else {
                total += dfs(nested.getList(), depth + 1);
            }
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSum(nestedList) {
        const dfs = (list, depth) => {
            let total = 0;
            for (const nested of list) {
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    total += dfs(nested.getList(), depth + 1);
                }
            }
            return total;
        };

        return dfs(nestedList, 1);
    }
}
```

```csharp
public class Solution {
    public int DepthSum(IList<INestedInteger> nestedList) {
        return Dfs(nestedList, 1);
    }

    private int Dfs(IList<INestedInteger> list, int depth) {
        int total = 0;
        foreach (INestedInteger nested in list) {
            if (nested.IsInteger()) {
                total += nested.GetInteger() * depth;
            } else {
                total += Dfs(nested.GetList(), depth + 1);
            }
        }
        return total;
    }
}
```

```go
func depthSum(nestedList []NestedInteger) int {
    return dfs(nestedList, 1)
}

func dfs(list []NestedInteger, depth int) int {
    total := 0
    for _, nested := range list {
        if nested.IsInteger() {
            total += nested.GetInteger() * depth
        } else {
            total += dfs(nested.GetList(), depth+1)
        }
    }
    return total
}
```

```kotlin
class Solution {
    fun depthSum(nestedList: List<NestedInteger>): Int {
        return dfs(nestedList, 1)
    }

    private fun dfs(list: List<NestedInteger>, depth: Int): Int {
        var total = 0
        for (nested in list) {
            if (nested.isInteger()) {
                total += nested.getInteger()!! * depth
            } else {
                total += dfs(nested.getList()!!, depth + 1)
            }
        }
        return total
    }
}
```

```swift
class Solution {
    func depthSum(_ nestedList: [NestedInteger]) -> Int {
        return dfs(nestedList, 1)
    }

    private func dfs(_ list: [NestedInteger], _ depth: Int) -> Int {
        var total = 0
        for nested in list {
            if nested.isInteger() {
                if let val = nested.getInteger() {
                    total += val * depth
                }
            } else {
                total += dfs(nested.getList(), depth + 1)
            }
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn depth_sum(nested_list: Vec<NestedInteger>) -> i32 {
        Self::dfs(&nested_list, 1)
    }

    fn dfs(list: &[NestedInteger], depth: i32) -> i32 {
        let mut total = 0;
        for nested in list {
            match nested {
                NestedInteger::Int(val) => {
                    total += val * depth;
                }
                NestedInteger::List(inner) => {
                    total += Self::dfs(inner, depth + 1);
                }
            }
        }
        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSum(nestedList: NestedInteger[]): number {
        const dfs = (list: NestedInteger[], depth: number): number => {
            let total = 0;
            for (const nested of list) {
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    total += dfs(nested.getList(), depth + 1);
                }
            }
            return total;
        };

        return dfs(nestedList, 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N)$
- Space complexity: $O(D)$

> Where $N$ is the total number of nested elements (both integers and lists) and $D$ is the maximum nesting depth (in the worst case $D = O(N)$).

---

## 2. Breadth-First Search

### Intuition

Instead of recursing into nested lists immediately, we can traverse the structure level by level using Breadth-First Search (BFS). All elements in the initial `nestedList` sit at `depth = 1`. On each level, we pop every element currently in the queue: integers contribute `value * depth` to the running total, while nested lists unpack their children into the queue for the next level (`depth + 1`).

### Algorithm

1. Initialize a queue with all elements of `nestedList`, `depth = 1`, and `total = 0`.
2. While the queue is not empty:
   - Record the current level size `size = queue.length`.
   - Repeat `size` times:
     - Pop an element `nested` from the front of the queue.
     - If `nested` is an integer, add `nested.getInteger() * depth` to `total`.
     - Otherwise, enqueue all elements from `nested.getList()`.
   - Increment `depth` by `1`.
3. Return `total`.

::tabs-start

```python
class Solution:
    def depthSum(self, nestedList: List[NestedInteger]) -> int:
        queue = deque(nestedList)
        depth = 1
        total = 0

        while queue:
            for _ in range(len(queue)):
                nested = queue.popleft()
                if nested.isInteger():
                    total += nested.getInteger() * depth
                else:
                    queue.extend(nested.getList())
            depth += 1

        return total
```

```java
class Solution {
    public int depthSum(List<NestedInteger> nestedList) {
        Deque<NestedInteger> queue = new ArrayDeque<>(nestedList);
        int depth = 1;
        int total = 0;

        while (!queue.isEmpty()) {
            int size = queue.size();
            for (int i = 0; i < size; i++) {
                NestedInteger nested = queue.poll();
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    queue.addAll(nested.getList());
                }
            }
            depth++;
        }

        return total;
    }
}
```

```cpp
class Solution {
public:
    int depthSum(vector<NestedInteger>& nestedList) {
        queue<NestedInteger> q;
        for (const NestedInteger& nested : nestedList) {
            q.push(nested);
        }

        int depth = 1;
        int total = 0;

        while (!q.empty()) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                NestedInteger nested = q.front();
                q.pop();
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    for (const NestedInteger& child : nested.getList()) {
                        q.push(child);
                    }
                }
            }
            depth++;
        }

        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSum(nestedList) {
        const queue = [...nestedList];
        let head = 0;
        let depth = 1;
        let total = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const nested = queue[head++];
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    for (const child of nested.getList()) {
                        queue.push(child);
                    }
                }
            }
            depth++;
        }

        return total;
    }
}
```

```csharp
public class Solution {
    public int DepthSum(IList<INestedInteger> nestedList) {
        var queue = new Queue<INestedInteger>(nestedList);
        int depth = 1;
        int total = 0;

        while (queue.Count > 0) {
            int size = queue.Count;
            for (int i = 0; i < size; i++) {
                INestedInteger nested = queue.Dequeue();
                if (nested.IsInteger()) {
                    total += nested.GetInteger() * depth;
                } else {
                    foreach (INestedInteger child in nested.GetList()) {
                        queue.Enqueue(child);
                    }
                }
            }
            depth++;
        }

        return total;
    }
}
```

```go
func depthSum(nestedList []NestedInteger) int {
    queue := make([]NestedInteger, len(nestedList))
    copy(queue, nestedList)
    depth := 1
    total := 0

    for head := 0; head < len(queue); {
        levelEnd := len(queue)
        for head < levelEnd {
            nested := queue[head]
            head++
            if nested.IsInteger() {
                total += nested.GetInteger() * depth
            } else {
                queue = append(queue, nested.GetList()...)
            }
        }
        depth++
    }

    return total
}
```

```kotlin
class Solution {
    fun depthSum(nestedList: List<NestedInteger>): Int {
        val queue = ArrayDeque<NestedInteger>(nestedList)
        var depth = 1
        var total = 0

        while (queue.isNotEmpty()) {
            repeat(queue.size) {
                val nested = queue.removeFirst()
                if (nested.isInteger()) {
                    total += nested.getInteger()!! * depth
                } else {
                    queue.addAll(nested.getList()!!)
                }
            }
            depth++
        }

        return total
    }
}
```

```swift
class Solution {
    func depthSum(_ nestedList: [NestedInteger]) -> Int {
        var queue = nestedList
        var head = 0
        var depth = 1
        var total = 0

        while head < queue.count {
            let levelEnd = queue.count
            while head < levelEnd {
                let nested = queue[head]
                head += 1
                if nested.isInteger() {
                    if let val = nested.getInteger() {
                        total += val * depth
                    }
                } else {
                    queue.append(contentsOf: nested.getList())
                }
            }
            depth += 1
        }

        return total
    }
}
```

```rust
impl Solution {
    pub fn depth_sum(nested_list: Vec<NestedInteger>) -> i32 {
        let mut queue: VecDeque<NestedInteger> = nested_list.into_iter().collect();
        let mut depth = 1;
        let mut total = 0;

        while !queue.is_empty() {
            for _ in 0..queue.len() {
                match queue.pop_front().unwrap() {
                    NestedInteger::Int(val) => {
                        total += val * depth;
                    }
                    NestedInteger::List(inner) => {
                        queue.extend(inner);
                    }
                }
            }
            depth += 1;
        }

        total
    }
}
```

```typescript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSum(nestedList: NestedInteger[]): number {
        const queue: NestedInteger[] = [...nestedList];
        let head = 0;
        let depth = 1;
        let total = 0;

        while (head < queue.length) {
            const levelEnd = queue.length;
            while (head < levelEnd) {
                const nested = queue[head++];
                if (nested.isInteger()) {
                    total += nested.getInteger() * depth;
                } else {
                    for (const child of nested.getList()) {
                        queue.push(child);
                    }
                }
            }
            depth++;
        }

        return total;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(N)$
- Space complexity: $O(N)$

> Where $N$ is the total number of nested elements (both integers and lists).

---

## Common Pitfalls

### Starting Depth at 0 Instead of 1

Top-level integers in `nestedList` are already inside one list, so they have depth `1`, not `0`. Initializing `depth = 0` drops all top-level values and shifts every deeper element's weight down by one.

### Calling `getInteger()` Without Checking `isInteger()`

The `NestedInteger` interface leaves `getInteger()` undefined (or `null`) on list elements and `getList()` undefined on integer elements. Always branch on `isInteger()` before accessing the underlying integer or sublist.

### Forgetting Empty Nested Lists

Inputs such as `[[]]` or `[1, [], 2]` contain empty sublists that contribute `0` to the sum. Both DFS and BFS handle them cleanly as long as you do not assume every list returned by `getList()` is non-empty.
