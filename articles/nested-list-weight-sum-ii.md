## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Recursion / Depth First Search (DFS)** - Exploring arbitrarily nested structures and tracking recursion depth
- **Breadth First Search (BFS)** - Traversing hierarchical data level by level
- **Algebraic Rearrangement** - Separating terms in a weighted sum to eliminate a second pass

---

## 1. Two-Pass Depth First Search

### Intuition

To compute each integer's weight `maxDepth - depth + 1`, we first need to know `maxDepth`. A straightforward approach splits the work into two depth-first traversals: the first pass finds the maximum depth of any integer in `nestedList`, and the second pass traverses the structure again to accumulate `val * (maxDepth - depth + 1)` for every integer.

### Algorithm

1. Define `findMaxDepth(list, depth)` to recursively traverse all elements:
   - If an element is an integer, update the maximum depth with `depth`.
   - If an element is a nested list, recurse on its inner list with `depth + 1`.
2. Call `findMaxDepth(nestedList, 1)` to obtain `maxDepth`.
3. Define `dfs(list, depth, maxDepth)` to compute the inverse weighted sum:
   - For each integer, add `val * (maxDepth - depth + 1)` to the sum.
   - For each nested list, add `dfs(innerList, depth + 1, maxDepth)`.
4. Return `dfs(nestedList, 1, maxDepth)`.

::tabs-start

```python
class Solution:
    def depthSumInverse(self, nestedList: List[NestedInteger]) -> int:
        def findMaxDepth(curr_list: List[NestedInteger], depth: int) -> int:
            max_depth = 0
            for ni in curr_list:
                if ni.isInteger():
                    max_depth = max(max_depth, depth)
                else:
                    max_depth = max(max_depth, findMaxDepth(ni.getList(), depth + 1))
            return max_depth

        def dfs(curr_list: List[NestedInteger], depth: int, max_depth: int) -> int:
            total = 0
            for ni in curr_list:
                if ni.isInteger():
                    total += ni.getInteger() * (max_depth - depth + 1)
                else:
                    total += dfs(ni.getList(), depth + 1, max_depth)
            return total

        max_depth = findMaxDepth(nestedList, 1)
        return dfs(nestedList, 1, max_depth)
```

```java
class Solution {
    public int depthSumInverse(List<NestedInteger> nestedList) {
        int maxDepth = findMaxDepth(nestedList, 1);
        return dfs(nestedList, 1, maxDepth);
    }

    private int findMaxDepth(List<NestedInteger> list, int depth) {
        int maxDepth = 0;
        for (NestedInteger ni : list) {
            if (ni.isInteger()) {
                maxDepth = Math.max(maxDepth, depth);
            } else {
                maxDepth = Math.max(maxDepth, findMaxDepth(ni.getList(), depth + 1));
            }
        }
        return maxDepth;
    }

    private int dfs(List<NestedInteger> list, int depth, int maxDepth) {
        int total = 0;
        for (NestedInteger ni : list) {
            if (ni.isInteger()) {
                total += ni.getInteger() * (maxDepth - depth + 1);
            } else {
                total += dfs(ni.getList(), depth + 1, maxDepth);
            }
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int depthSumInverse(vector<NestedInteger>& nestedList) {
        int maxDepth = findMaxDepth(nestedList, 1);
        return dfs(nestedList, 1, maxDepth);
    }

private:
    int findMaxDepth(const vector<NestedInteger>& list, int depth) {
        int maxDepth = 0;
        for (const NestedInteger& ni : list) {
            if (ni.isInteger()) {
                maxDepth = max(maxDepth, depth);
            } else {
                maxDepth = max(maxDepth, findMaxDepth(ni.getList(), depth + 1));
            }
        }
        return maxDepth;
    }

    int dfs(const vector<NestedInteger>& list, int depth, int maxDepth) {
        int total = 0;
        for (const NestedInteger& ni : list) {
            if (ni.isInteger()) {
                total += ni.getInteger() * (maxDepth - depth + 1);
            } else {
                total += dfs(ni.getList(), depth + 1, maxDepth);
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
    depthSumInverse(nestedList) {
        const findMaxDepth = (list, depth) => {
            let maxDepth = 0;
            for (const ni of list) {
                if (ni.isInteger()) {
                    maxDepth = Math.max(maxDepth, depth);
                } else {
                    maxDepth = Math.max(maxDepth, findMaxDepth(ni.getList(), depth + 1));
                }
            }
            return maxDepth;
        };

        const dfs = (list, depth, maxDepth) => {
            let total = 0;
            for (const ni of list) {
                if (ni.isInteger()) {
                    total += ni.getInteger() * (maxDepth - depth + 1);
                } else {
                    total += dfs(ni.getList(), depth + 1, maxDepth);
                }
            }
            return total;
        };

        const maxDepth = findMaxDepth(nestedList, 1);
        return dfs(nestedList, 1, maxDepth);
    }
}
```

```csharp
public class Solution {
    public int DepthSumInverse(IList<INestedInteger> nestedList) {
        int maxDepth = FindMaxDepth(nestedList, 1);
        return Dfs(nestedList, 1, maxDepth);
    }

    private int FindMaxDepth(IList<INestedInteger> list, int depth) {
        int maxDepth = 0;
        foreach (INestedInteger ni in list) {
            if (ni.IsInteger()) {
                maxDepth = Math.Max(maxDepth, depth);
            } else {
                maxDepth = Math.Max(maxDepth, FindMaxDepth(ni.GetList(), depth + 1));
            }
        }
        return maxDepth;
    }

    private int Dfs(IList<INestedInteger> list, int depth, int maxDepth) {
        int total = 0;
        foreach (INestedInteger ni in list) {
            if (ni.IsInteger()) {
                total += ni.GetInteger() * (maxDepth - depth + 1);
            } else {
                total += Dfs(ni.GetList(), depth + 1, maxDepth);
            }
        }
        return total;
    }
}
```

```go
func depthSumInverse(nestedList []NestedInteger) int {
    var findMaxDepth func(list []NestedInteger, depth int) int
    findMaxDepth = func(list []NestedInteger, depth int) int {
        maxDepth := 0
        for _, ni := range list {
            if ni.IsInteger() {
                if depth > maxDepth {
                    maxDepth = depth
                }
            } else {
                sub := findMaxDepth(ni.GetList(), depth+1)
                if sub > maxDepth {
                    maxDepth = sub
                }
            }
        }
        return maxDepth
    }

    var dfs func(list []NestedInteger, depth int, maxDepth int) int
    dfs = func(list []NestedInteger, depth int, maxDepth int) int {
        total := 0
        for _, ni := range list {
            if ni.IsInteger() {
                total += ni.GetInteger() * (maxDepth - depth + 1)
            } else {
                total += dfs(ni.GetList(), depth+1, maxDepth)
            }
        }
        return total
    }

    maxDepth := findMaxDepth(nestedList, 1)
    return dfs(nestedList, 1, maxDepth)
}
```

```kotlin
class Solution {
    fun depthSumInverse(nestedList: List<NestedInteger>): Int {
        val maxDepth = findMaxDepth(nestedList, 1)
        return dfs(nestedList, 1, maxDepth)
    }

    private fun findMaxDepth(list: List<NestedInteger>, depth: Int): Int {
        var maxDepth = 0
        for (ni in list) {
            if (ni.isInteger()) {
                maxDepth = maxOf(maxDepth, depth)
            } else {
                maxDepth = maxOf(maxDepth, findMaxDepth(ni.getList()!!, depth + 1))
            }
        }
        return maxDepth
    }

    private fun dfs(list: List<NestedInteger>, depth: Int, maxDepth: Int): Int {
        var total = 0
        for (ni in list) {
            if (ni.isInteger()) {
                total += ni.getInteger()!! * (maxDepth - depth + 1)
            } else {
                total += dfs(ni.getList()!!, depth + 1, maxDepth)
            }
        }
        return total
    }
}
```

```swift
class Solution {
    func depthSumInverse(_ nestedList: [NestedInteger]) -> Int {
        let maxDepth = findMaxDepth(nestedList, 1)
        return dfs(nestedList, 1, maxDepth)
    }

    private func findMaxDepth(_ list: [NestedInteger], _ depth: Int) -> Int {
        var maxDepth = 0
        for ni in list {
            if ni.isInteger() {
                maxDepth = max(maxDepth, depth)
            } else {
                maxDepth = max(maxDepth, findMaxDepth(ni.getList(), depth + 1))
            }
        }
        return maxDepth
    }

    private func dfs(_ list: [NestedInteger], _ depth: Int, _ maxDepth: Int) -> Int {
        var total = 0
        for ni in list {
            if ni.isInteger() {
                total += ni.getInteger()! * (maxDepth - depth + 1)
            } else {
                total += dfs(ni.getList(), depth + 1, maxDepth)
            }
        }
        return total
    }
}
```

```rust
impl Solution {
    pub fn depth_sum_inverse(nested_list: Vec<NestedInteger>) -> i32 {
        fn find_max_depth(list: &[NestedInteger], depth: i32) -> i32 {
            let mut max_depth = 0;
            for ni in list {
                match ni {
                    NestedInteger::Int(_) => {
                        max_depth = max_depth.max(depth);
                    }
                    NestedInteger::List(inner) => {
                        max_depth = max_depth.max(find_max_depth(inner, depth + 1));
                    }
                }
            }
            max_depth
        }

        fn dfs(list: &[NestedInteger], depth: i32, max_depth: i32) -> i32 {
            let mut total = 0;
            for ni in list {
                match ni {
                    NestedInteger::Int(val) => {
                        total += val * (max_depth - depth + 1);
                    }
                    NestedInteger::List(inner) => {
                        total += dfs(inner, depth + 1, max_depth);
                    }
                }
            }
            total
        }

        let max_depth = find_max_depth(&nested_list, 1);
        dfs(&nested_list, 1, max_depth)
    }
}
```

```typescript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSumInverse(nestedList: NestedInteger[]): number {
        const findMaxDepth = (list: NestedInteger[], depth: number): number => {
            let maxDepth = 0;
            for (const ni of list) {
                if (ni.isInteger()) {
                    maxDepth = Math.max(maxDepth, depth);
                } else {
                    maxDepth = Math.max(maxDepth, findMaxDepth(ni.getList(), depth + 1));
                }
            }
            return maxDepth;
        };

        const dfs = (list: NestedInteger[], depth: number, maxDepth: number): number => {
            let total = 0;
            for (const ni of list) {
                if (ni.isInteger()) {
                    total += ni.getInteger() * (maxDepth - depth + 1);
                } else {
                    total += dfs(ni.getList(), depth + 1, maxDepth);
                }
            }
            return total;
        };

        const maxDepth = findMaxDepth(nestedList, 1);
        return dfs(nestedList, 1, maxDepth);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(d)$

> Where $n$ is the total number of nested elements (integers and nested lists) and $d$ is the maximum nesting depth, which determines the recursion stack size.

---

## 2. Single-Pass Depth First Search

### Intuition

We can avoid traversing the nested list twice by rewriting the weighted sum algebraically. Expanding the weight formula for every integer $x_i$ at depth $d_i$ gives $\sum x_i \cdot (\text{maxDepth} - d_i + 1) = (\text{maxDepth} + 1) \cdot \sum x_i - \sum (x_i \cdot d_i)$. Because none of `maxDepth`, $\sum x_i$, or $\sum (x_i \cdot d_i)$ requires knowing `maxDepth` in advance, we can compute all three in a single DFS pass and combine them at the end.

### Algorithm

1. Initialize three accumulators: `maxDepth = 0`, `sumOfElements = 0`, and `sumOfProducts = 0`.
2. Run a single recursive `dfs(list, depth)` starting at `depth = 1`:
   - If an element is an integer `val`, update `maxDepth = max(maxDepth, depth)`, add `val` to `sumOfElements`, and add `val * depth` to `sumOfProducts`.
   - If an element is a list, recurse on its inner list at `depth + 1`.
3. Return `(maxDepth + 1) * sumOfElements - sumOfProducts`.

::tabs-start

```python
class Solution:
    def depthSumInverse(self, nestedList: List[NestedInteger]) -> int:
        max_depth = 0
        sum_of_elements = 0
        sum_of_products = 0

        def dfs(curr_list: List[NestedInteger], depth: int) -> None:
            nonlocal max_depth, sum_of_elements, sum_of_products
            for ni in curr_list:
                if ni.isInteger():
                    val = ni.getInteger()
                    max_depth = max(max_depth, depth)
                    sum_of_elements += val
                    sum_of_products += val * depth
                else:
                    dfs(ni.getList(), depth + 1)

        dfs(nestedList, 1)
        return (max_depth + 1) * sum_of_elements - sum_of_products
```

```java
class Solution {
    private int maxDepth;
    private int sumOfElements;
    private int sumOfProducts;

    public int depthSumInverse(List<NestedInteger> nestedList) {
        maxDepth = 0;
        sumOfElements = 0;
        sumOfProducts = 0;
        dfs(nestedList, 1);
        return (maxDepth + 1) * sumOfElements - sumOfProducts;
    }

    private void dfs(List<NestedInteger> list, int depth) {
        for (NestedInteger ni : list) {
            if (ni.isInteger()) {
                int val = ni.getInteger();
                maxDepth = Math.max(maxDepth, depth);
                sumOfElements += val;
                sumOfProducts += val * depth;
            } else {
                dfs(ni.getList(), depth + 1);
            }
        }
    }
}
```

```cpp
class Solution {
public:
    int depthSumInverse(vector<NestedInteger>& nestedList) {
        int maxDepth = 0;
        int sumOfElements = 0;
        int sumOfProducts = 0;
        dfs(nestedList, 1, maxDepth, sumOfElements, sumOfProducts);
        return (maxDepth + 1) * sumOfElements - sumOfProducts;
    }

private:
    void dfs(const vector<NestedInteger>& list, int depth,
             int& maxDepth, int& sumOfElements, int& sumOfProducts) {
        for (const NestedInteger& ni : list) {
            if (ni.isInteger()) {
                int val = ni.getInteger();
                maxDepth = max(maxDepth, depth);
                sumOfElements += val;
                sumOfProducts += val * depth;
            } else {
                dfs(ni.getList(), depth + 1, maxDepth, sumOfElements, sumOfProducts);
            }
        }
    }
};
```

```javascript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSumInverse(nestedList) {
        let maxDepth = 0;
        let sumOfElements = 0;
        let sumOfProducts = 0;

        const dfs = (list, depth) => {
            for (const ni of list) {
                if (ni.isInteger()) {
                    const val = ni.getInteger();
                    maxDepth = Math.max(maxDepth, depth);
                    sumOfElements += val;
                    sumOfProducts += val * depth;
                } else {
                    dfs(ni.getList(), depth + 1);
                }
            }
        };

        dfs(nestedList, 1);
        return (maxDepth + 1) * sumOfElements - sumOfProducts;
    }
}
```

```csharp
public class Solution {
    private int maxDepth;
    private int sumOfElements;
    private int sumOfProducts;

    public int DepthSumInverse(IList<INestedInteger> nestedList) {
        maxDepth = 0;
        sumOfElements = 0;
        sumOfProducts = 0;
        Dfs(nestedList, 1);
        return (maxDepth + 1) * sumOfElements - sumOfProducts;
    }

    private void Dfs(IList<INestedInteger> list, int depth) {
        foreach (INestedInteger ni in list) {
            if (ni.IsInteger()) {
                int val = ni.GetInteger();
                maxDepth = Math.Max(maxDepth, depth);
                sumOfElements += val;
                sumOfProducts += val * depth;
            } else {
                Dfs(ni.GetList(), depth + 1);
            }
        }
    }
}
```

```go
func depthSumInverse(nestedList []NestedInteger) int {
    maxDepth := 0
    sumOfElements := 0
    sumOfProducts := 0

    var dfs func(list []NestedInteger, depth int)
    dfs = func(list []NestedInteger, depth int) {
        for _, ni := range list {
            if ni.IsInteger() {
                val := ni.GetInteger()
                if depth > maxDepth {
                    maxDepth = depth
                }
                sumOfElements += val
                sumOfProducts += val * depth
            } else {
                dfs(ni.GetList(), depth+1)
            }
        }
    }

    dfs(nestedList, 1)
    return (maxDepth+1)*sumOfElements - sumOfProducts
}
```

```kotlin
class Solution {
    fun depthSumInverse(nestedList: List<NestedInteger>): Int {
        var maxDepth = 0
        var sumOfElements = 0
        var sumOfProducts = 0

        fun dfs(list: List<NestedInteger>, depth: Int) {
            for (ni in list) {
                if (ni.isInteger()) {
                    val value = ni.getInteger()!!
                    maxDepth = maxOf(maxDepth, depth)
                    sumOfElements += value
                    sumOfProducts += value * depth
                } else {
                    dfs(ni.getList()!!, depth + 1)
                }
            }
        }

        dfs(nestedList, 1)
        return (maxDepth + 1) * sumOfElements - sumOfProducts
    }
}
```

```swift
class Solution {
    func depthSumInverse(_ nestedList: [NestedInteger]) -> Int {
        var maxDepth = 0
        var sumOfElements = 0
        var sumOfProducts = 0

        func dfs(_ list: [NestedInteger], _ depth: Int) {
            for ni in list {
                if ni.isInteger() {
                    let val = ni.getInteger()!
                    maxDepth = max(maxDepth, depth)
                    sumOfElements += val
                    sumOfProducts += val * depth
                } else {
                    dfs(ni.getList(), depth + 1)
                }
            }
        }

        dfs(nestedList, 1)
        return (maxDepth + 1) * sumOfElements - sumOfProducts
    }
}
```

```rust
impl Solution {
    pub fn depth_sum_inverse(nested_list: Vec<NestedInteger>) -> i32 {
        fn dfs(
            list: &[NestedInteger],
            depth: i32,
            max_depth: &mut i32,
            sum_of_elements: &mut i32,
            sum_of_products: &mut i32,
        ) {
            for ni in list {
                match ni {
                    NestedInteger::Int(val) => {
                        *max_depth = (*max_depth).max(depth);
                        *sum_of_elements += val;
                        *sum_of_products += val * depth;
                    }
                    NestedInteger::List(inner) => {
                        dfs(inner, depth + 1, max_depth, sum_of_elements, sum_of_products);
                    }
                }
            }
        }

        let (mut max_depth, mut sum_of_elements, mut sum_of_products) = (0, 0, 0);
        dfs(
            &nested_list,
            1,
            &mut max_depth,
            &mut sum_of_elements,
            &mut sum_of_products,
        );
        (max_depth + 1) * sum_of_elements - sum_of_products
    }
}
```

```typescript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSumInverse(nestedList: NestedInteger[]): number {
        let maxDepth = 0;
        let sumOfElements = 0;
        let sumOfProducts = 0;

        const dfs = (list: NestedInteger[], depth: number): void => {
            for (const ni of list) {
                if (ni.isInteger()) {
                    const val = ni.getInteger();
                    maxDepth = Math.max(maxDepth, depth);
                    sumOfElements += val;
                    sumOfProducts += val * depth;
                } else {
                    dfs(ni.getList(), depth + 1);
                }
            }
        };

        dfs(nestedList, 1);
        return (maxDepth + 1) * sumOfElements - sumOfProducts;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(d)$

> Where $n$ is the total number of nested elements (integers and nested lists) and $d$ is the maximum nesting depth.

---

## 3. Breadth First Search

### Intuition

Instead of multiplying by `maxDepth - depth + 1` explicitly, we can process the nested list one depth level at a time while keeping a running `unweightedSum` of all integers discovered so far. After finishing each level, we add `unweightedSum` to `weightedSum`. An integer found at depth `d` gets added to `weightedSum` once at depth `d`, again at depth `d + 1`, and so on through `maxDepth`, contributing a total of `maxDepth - d + 1` times without ever needing to know `maxDepth` ahead of time.

### Algorithm

1. Initialize `unweightedSum = 0`, `weightedSum = 0`, and set the current level to `nestedList`.
2. While the current level is non-empty:
   - Create an empty `nextLevel` list.
   - For each element in the current level:
     - If it is an integer, add its value to `unweightedSum`.
     - Otherwise, append all items from its nested list to `nextLevel`.
   - Add `unweightedSum` to `weightedSum`.
   - Replace the current level with `nextLevel`.
3. Return `weightedSum`.

::tabs-start

```python
class Solution:
    def depthSumInverse(self, nestedList: List[NestedInteger]) -> int:
        unweighted_sum = 0
        weighted_sum = 0
        level = nestedList

        while level:
            next_level = []
            for ni in level:
                if ni.isInteger():
                    unweighted_sum += ni.getInteger()
                else:
                    next_level.extend(ni.getList())
            weighted_sum += unweighted_sum
            level = next_level

        return weighted_sum
```

```java
class Solution {
    public int depthSumInverse(List<NestedInteger> nestedList) {
        int unweightedSum = 0;
        int weightedSum = 0;
        List<NestedInteger> level = nestedList;

        while (!level.isEmpty()) {
            List<NestedInteger> nextLevel = new ArrayList<>();
            for (NestedInteger ni : level) {
                if (ni.isInteger()) {
                    unweightedSum += ni.getInteger();
                } else {
                    nextLevel.addAll(ni.getList());
                }
            }
            weightedSum += unweightedSum;
            level = nextLevel;
        }

        return weightedSum;
    }
}
```

```cpp
class Solution {
public:
    int depthSumInverse(vector<NestedInteger>& nestedList) {
        int unweightedSum = 0;
        int weightedSum = 0;
        vector<const NestedInteger*> level;
        for (const NestedInteger& ni : nestedList) {
            level.push_back(&ni);
        }

        while (!level.empty()) {
            vector<const NestedInteger*> nextLevel;
            for (const NestedInteger* ni : level) {
                if (ni->isInteger()) {
                    unweightedSum += ni->getInteger();
                } else {
                    for (const NestedInteger& child : ni->getList()) {
                        nextLevel.push_back(&child);
                    }
                }
            }
            weightedSum += unweightedSum;
            level = move(nextLevel);
        }

        return weightedSum;
    }
};
```

```javascript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSumInverse(nestedList) {
        let unweightedSum = 0;
        let weightedSum = 0;
        let level = nestedList;

        while (level.length > 0) {
            const nextLevel = [];
            for (const ni of level) {
                if (ni.isInteger()) {
                    unweightedSum += ni.getInteger();
                } else {
                    nextLevel.push(...ni.getList());
                }
            }
            weightedSum += unweightedSum;
            level = nextLevel;
        }

        return weightedSum;
    }
}
```

```csharp
public class Solution {
    public int DepthSumInverse(IList<INestedInteger> nestedList) {
        int unweightedSum = 0;
        int weightedSum = 0;
        IList<INestedInteger> level = nestedList;

        while (level.Count > 0) {
            List<INestedInteger> nextLevel = new List<INestedInteger>();
            foreach (INestedInteger ni in level) {
                if (ni.IsInteger()) {
                    unweightedSum += ni.GetInteger();
                } else {
                    foreach (INestedInteger child in ni.GetList()) {
                        nextLevel.Add(child);
                    }
                }
            }
            weightedSum += unweightedSum;
            level = nextLevel;
        }

        return weightedSum;
    }
}
```

```go
func depthSumInverse(nestedList []NestedInteger) int {
    unweightedSum := 0
    weightedSum := 0
    level := nestedList

    for len(level) > 0 {
        var nextLevel []NestedInteger
        for _, ni := range level {
            if ni.IsInteger() {
                unweightedSum += ni.GetInteger()
            } else {
                nextLevel = append(nextLevel, ni.GetList()...)
            }
        }
        weightedSum += unweightedSum
        level = nextLevel
    }

    return weightedSum
}
```

```kotlin
class Solution {
    fun depthSumInverse(nestedList: List<NestedInteger>): Int {
        var unweightedSum = 0
        var weightedSum = 0
        var level = nestedList

        while (level.isNotEmpty()) {
            val nextLevel = mutableListOf<NestedInteger>()
            for (ni in level) {
                if (ni.isInteger()) {
                    unweightedSum += ni.getInteger()!!
                } else {
                    nextLevel.addAll(ni.getList()!!)
                }
            }
            weightedSum += unweightedSum
            level = nextLevel
        }

        return weightedSum
    }
}
```

```swift
class Solution {
    func depthSumInverse(_ nestedList: [NestedInteger]) -> Int {
        var unweightedSum = 0
        var weightedSum = 0
        var level = nestedList

        while !level.isEmpty {
            var nextLevel: [NestedInteger] = []
            for ni in level {
                if ni.isInteger() {
                    unweightedSum += ni.getInteger()!
                } else {
                    nextLevel.append(contentsOf: ni.getList())
                }
            }
            weightedSum += unweightedSum
            level = nextLevel
        }

        return weightedSum
    }
}
```

```rust
impl Solution {
    pub fn depth_sum_inverse(nested_list: Vec<NestedInteger>) -> i32 {
        let mut unweighted_sum = 0;
        let mut weighted_sum = 0;
        let mut level = nested_list;

        while !level.is_empty() {
            let mut next_level = Vec::new();
            for ni in level {
                match ni {
                    NestedInteger::Int(val) => {
                        unweighted_sum += val;
                    }
                    NestedInteger::List(inner) => {
                        next_level.extend(inner);
                    }
                }
            }
            weighted_sum += unweighted_sum;
            level = next_level;
        }

        weighted_sum
    }
}
```

```typescript
class Solution {
    /**
     * @param {NestedInteger[]} nestedList
     * @return {number}
     */
    depthSumInverse(nestedList: NestedInteger[]): number {
        let unweightedSum = 0;
        let weightedSum = 0;
        let level: NestedInteger[] = nestedList;

        while (level.length > 0) {
            const nextLevel: NestedInteger[] = [];
            for (const ni of level) {
                if (ni.isInteger()) {
                    unweightedSum += ni.getInteger();
                } else {
                    nextLevel.push(...ni.getList());
                }
            }
            weightedSum += unweightedSum;
            level = nextLevel;
        }

        return weightedSum;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(w)$

> Where $n$ is the total number of nested elements and $w$ is the maximum number of elements at any single depth level (up to $O(n)$ in the worst case).

---

## Common Pitfalls

### Confusing Top-Down Depth with Inverse Weight

In Nested List Weight Sum I, deeper elements receive larger weights (`val * depth`). Here, weights are inverted to `maxDepth - depth + 1`, so shallow integers carry the largest weight and the deepest integers have weight `1`. Double-check the sign and the `+ 1` offset when applying `(maxDepth + 1) * sumOfElements - sumOfProducts`.

### Resetting `unweightedSum` Between BFS Levels

In the BFS approach, `unweightedSum` must persist across levels rather than reset to `0` on every iteration. Resetting it only adds each level's integers once (giving every integer weight `1`), instead of repeatedly accumulating shallower integers for every deeper level.

### Mishandling Empty Nested Lists in Variants Without the Guarantee

This problem guarantees there are no empty lists, which ensures the deepest BFS level always contains at least one integer. In variants where empty lists like `[1, [[]]]` are allowed, `maxDepth` is defined by the deepest *integer*, not the deepest empty list, so only updating `maxDepth` upon encountering an integer (as in Approaches 1 and 2) avoids inflating weights by empty shells.
