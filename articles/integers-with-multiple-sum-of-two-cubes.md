## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Counting how many times each value appears
- **Nested Loops with Pruning** - Enumerating pairs $(a, b)$ with $a \le b$ and stopping early once the sum exceeds the limit
- **Sorting** - Putting values in order so equal values sit next to each other

---

## 1. Hash Map of Sums

### Intuition

A good integer needs at least two different pairs $(a, b)$ with $a \le b$ and $a^3 + b^3 \le n$. Since $b^3 \le n \le 10^9$, both $a$ and $b$ are at most about $n^{1/3} \le 1000$. That means we can simply try every pair.

For each pair we compute the sum and add one to its count in a hash map. Fixing $a \le b$ means each pair is counted once, so a sum with count at least `2` really has two different ways. At the end we keep the sums with count at least `2` and sort them.

We can stop early: once $2a^3 > n$ there is no valid $b \ge a$, and for a fixed $a$ the loop over $b$ stops as soon as $a^3 + b^3 > n$ because the sum only grows with $b$.

### Algorithm

1. Create an empty hash map `count` from a sum to the number of pairs producing it.
2. For `a` starting at `1`, while `2 * a^3 <= n`:
    - For `b` starting at `a`, while `a^3 + b^3 <= n`:
        - Add one to `count[a^3 + b^3]`.
3. Collect every sum whose count is at least `2`.
4. Sort the collected sums in ascending order and return them.

::tabs-start

```python
class Solution:
    def findGoodIntegers(self, n: int) -> List[int]:
        count = defaultdict(int)

        a = 1
        while 2 * a * a * a <= n:
            b = a
            while a * a * a + b * b * b <= n:
                count[a * a * a + b * b * b] += 1
                b += 1
            a += 1

        return sorted(s for s, c in count.items() if c >= 2)
```

```java
public class Solution {
    public List<Integer> findGoodIntegers(int n) {
        Map<Integer, Integer> count = new HashMap<>();

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                int sum = a * a * a + b * b * b;
                count.put(sum, count.getOrDefault(sum, 0) + 1);
            }
        }

        List<Integer> res = new ArrayList<>();
        for (Map.Entry<Integer, Integer> entry : count.entrySet()) {
            if (entry.getValue() >= 2) {
                res.add(entry.getKey());
            }
        }

        Collections.sort(res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findGoodIntegers(int n) {
        unordered_map<int, int> count;

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                count[a * a * a + b * b * b]++;
            }
        }

        vector<int> res;
        for (auto& [sum, c] : count) {
            if (c >= 2) {
                res.push_back(sum);
            }
        }

        sort(res.begin(), res.end());
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    findGoodIntegers(n) {
        const count = new Map();

        for (let a = 1; 2 * a * a * a <= n; a++) {
            for (let b = a; a * a * a + b * b * b <= n; b++) {
                const sum = a * a * a + b * b * b;
                count.set(sum, (count.get(sum) || 0) + 1);
            }
        }

        const res = [];
        for (const [sum, c] of count) {
            if (c >= 2) {
                res.push(sum);
            }
        }

        res.sort((x, y) => x - y);
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> FindGoodIntegers(int n) {
        Dictionary<int, int> count = new Dictionary<int, int>();

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                int sum = a * a * a + b * b * b;
                count[sum] = count.GetValueOrDefault(sum, 0) + 1;
            }
        }

        List<int> res = new List<int>();
        foreach (var entry in count) {
            if (entry.Value >= 2) {
                res.Add(entry.Key);
            }
        }

        res.Sort();
        return res;
    }
}
```

```go
func findGoodIntegers(n int) []int {
    count := make(map[int]int)

    for a := 1; 2*a*a*a <= n; a++ {
        for b := a; a*a*a+b*b*b <= n; b++ {
            count[a*a*a+b*b*b]++
        }
    }

    res := []int{}
    for sum, c := range count {
        if c >= 2 {
            res = append(res, sum)
        }
    }

    sort.Ints(res)
    return res
}
```

```kotlin
class Solution {
    fun findGoodIntegers(n: Int): List<Int> {
        val count = HashMap<Int, Int>()

        var a = 1
        while (2 * a * a * a <= n) {
            var b = a
            while (a * a * a + b * b * b <= n) {
                val sum = a * a * a + b * b * b
                count[sum] = (count[sum] ?: 0) + 1
                b++
            }
            a++
        }

        return count.filter { it.value >= 2 }.keys.sorted()
    }
}
```

```swift
class Solution {
    func findGoodIntegers(_ n: Int) -> [Int] {
        var count = [Int: Int]()

        var a = 1
        while 2 * a * a * a <= n {
            var b = a
            while a * a * a + b * b * b <= n {
                count[a * a * a + b * b * b, default: 0] += 1
                b += 1
            }
            a += 1
        }

        return count.filter { $0.value >= 2 }.map { $0.key }.sorted()
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_good_integers(n: i32) -> Vec<i32> {
        let mut count: HashMap<i32, i32> = HashMap::new();

        let mut a = 1;
        while 2 * a * a * a <= n {
            let mut b = a;
            while a * a * a + b * b * b <= n {
                *count.entry(a * a * a + b * b * b).or_insert(0) += 1;
                b += 1;
            }
            a += 1;
        }

        let mut res: Vec<i32> = count
            .into_iter()
            .filter(|&(_, c)| c >= 2)
            .map(|(sum, _)| sum)
            .collect();
        res.sort();
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    findGoodIntegers(n: number): number[] {
        const count = new Map<number, number>();

        for (let a = 1; 2 * a * a * a <= n; a++) {
            for (let b = a; a * a * a + b * b * b <= n; b++) {
                const sum = a * a * a + b * b * b;
                count.set(sum, (count.get(sum) || 0) + 1);
            }
        }

        const res: number[] = [];
        for (const [sum, c] of count) {
            if (c >= 2) {
                res.push(sum);
            }
        }

        res.sort((x, y) => x - y);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^{2/3})$
- Space complexity: $O(n^{2/3})$

> Where $n$ is the given limit. There are $O(n^{2/3})$ pairs $(a, b)$ with $a \le b$ and $a^3 + b^3 \le n$.

---

## 2. Sort All Sums

### Intuition

The hash map is only there to find sums that appear at least twice. Another way to find repeated values is to sort them: after sorting, equal values are adjacent, so a value that appears twice shows up as two neighbors that match.

We generate every sum $a^3 + b^3 \le n$ with $a \le b$ into one list, sort it, and scan from left to right. Whenever an element equals the one before it and we have not already recorded it, we add it to the answer. Because we scan in sorted order, the answer comes out already sorted, with no extra sort at the end.

### Algorithm

1. Build a list `sums` containing $a^3 + b^3$ for every pair $a \le b$ with $a^3 + b^3 \le n$.
2. Sort `sums`.
3. For each index `i` from `1` to the end:
    - If `sums[i] == sums[i - 1]` and the answer is empty or its last value differs from `sums[i]`, append `sums[i]` to the answer.
4. Return the answer.

::tabs-start

```python
class Solution:
    def findGoodIntegers(self, n: int) -> List[int]:
        sums = []

        a = 1
        while 2 * a * a * a <= n:
            b = a
            while a * a * a + b * b * b <= n:
                sums.append(a * a * a + b * b * b)
                b += 1
            a += 1

        sums.sort()
        res = []
        for i in range(1, len(sums)):
            if sums[i] == sums[i - 1] and (not res or res[-1] != sums[i]):
                res.append(sums[i])

        return res
```

```java
public class Solution {
    public List<Integer> findGoodIntegers(int n) {
        List<Integer> sums = new ArrayList<>();

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                sums.add(a * a * a + b * b * b);
            }
        }

        Collections.sort(sums);
        List<Integer> res = new ArrayList<>();
        for (int i = 1; i < sums.size(); i++) {
            if (sums.get(i).equals(sums.get(i - 1)) &&
                (res.isEmpty() || !res.get(res.size() - 1).equals(sums.get(i)))) {
                res.add(sums.get(i));
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> findGoodIntegers(int n) {
        vector<int> sums;

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                sums.push_back(a * a * a + b * b * b);
            }
        }

        sort(sums.begin(), sums.end());
        vector<int> res;
        for (int i = 1; i < (int)sums.size(); i++) {
            if (sums[i] == sums[i - 1] && (res.empty() || res.back() != sums[i])) {
                res.push_back(sums[i]);
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    findGoodIntegers(n) {
        const sums = [];

        for (let a = 1; 2 * a * a * a <= n; a++) {
            for (let b = a; a * a * a + b * b * b <= n; b++) {
                sums.push(a * a * a + b * b * b);
            }
        }

        sums.sort((x, y) => x - y);
        const res = [];
        for (let i = 1; i < sums.length; i++) {
            if (sums[i] === sums[i - 1] &&
                (res.length === 0 || res[res.length - 1] !== sums[i])) {
                res.push(sums[i]);
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public IList<int> FindGoodIntegers(int n) {
        List<int> sums = new List<int>();

        for (int a = 1; 2 * a * a * a <= n; a++) {
            for (int b = a; a * a * a + b * b * b <= n; b++) {
                sums.Add(a * a * a + b * b * b);
            }
        }

        sums.Sort();
        List<int> res = new List<int>();
        for (int i = 1; i < sums.Count; i++) {
            if (sums[i] == sums[i - 1] &&
                (res.Count == 0 || res[res.Count - 1] != sums[i])) {
                res.Add(sums[i]);
            }
        }

        return res;
    }
}
```

```go
func findGoodIntegers(n int) []int {
    sums := []int{}

    for a := 1; 2*a*a*a <= n; a++ {
        for b := a; a*a*a+b*b*b <= n; b++ {
            sums = append(sums, a*a*a+b*b*b)
        }
    }

    sort.Ints(sums)
    res := []int{}
    for i := 1; i < len(sums); i++ {
        if sums[i] == sums[i-1] && (len(res) == 0 || res[len(res)-1] != sums[i]) {
            res = append(res, sums[i])
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun findGoodIntegers(n: Int): List<Int> {
        val sums = ArrayList<Int>()

        var a = 1
        while (2 * a * a * a <= n) {
            var b = a
            while (a * a * a + b * b * b <= n) {
                sums.add(a * a * a + b * b * b)
                b++
            }
            a++
        }

        sums.sort()
        val res = ArrayList<Int>()
        for (i in 1 until sums.size) {
            if (sums[i] == sums[i - 1] && (res.isEmpty() || res.last() != sums[i])) {
                res.add(sums[i])
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func findGoodIntegers(_ n: Int) -> [Int] {
        var sums = [Int]()

        var a = 1
        while 2 * a * a * a <= n {
            var b = a
            while a * a * a + b * b * b <= n {
                sums.append(a * a * a + b * b * b)
                b += 1
            }
            a += 1
        }

        sums.sort()
        var res = [Int]()
        if sums.count > 1 {
            for i in 1..<sums.count {
                if sums[i] == sums[i - 1] && (res.isEmpty || res[res.count - 1] != sums[i]) {
                    res.append(sums[i])
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn find_good_integers(n: i32) -> Vec<i32> {
        let mut sums: Vec<i32> = Vec::new();

        let mut a = 1;
        while 2 * a * a * a <= n {
            let mut b = a;
            while a * a * a + b * b * b <= n {
                sums.push(a * a * a + b * b * b);
                b += 1;
            }
            a += 1;
        }

        sums.sort();
        let mut res: Vec<i32> = Vec::new();
        for i in 1..sums.len() {
            if sums[i] == sums[i - 1] && (res.is_empty() || res[res.len() - 1] != sums[i]) {
                res.push(sums[i]);
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    findGoodIntegers(n: number): number[] {
        const sums: number[] = [];

        for (let a = 1; 2 * a * a * a <= n; a++) {
            for (let b = a; a * a * a + b * b * b <= n; b++) {
                sums.push(a * a * a + b * b * b);
            }
        }

        sums.sort((x, y) => x - y);
        const res: number[] = [];
        for (let i = 1; i < sums.length; i++) {
            if (sums[i] === sums[i - 1] &&
                (res.length === 0 || res[res.length - 1] !== sums[i])) {
                res.push(sums[i]);
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^{2/3} \log n)$
- Space complexity: $O(n^{2/3})$

> Where $n$ is the given limit. Sorting the $O(n^{2/3})$ sums costs the extra $\log n$ factor.

---

## Common Pitfalls

### Counting the Same Pair Twice

If both `a` and `b` run over all values from `1`, the pair $(1, 12)$ is also counted as $(12, 1)$, so every sum with $a \ne b$ would appear to have two ways. Starting `b` at `a` makes each pair $(a, b)$ with $a \le b$ count exactly once.

### Reporting a Sum More Than Once

A sum can have three or more pairs: `87539319` is $167^3 + 436^3$, $228^3 + 423^3$ and $255^3 + 414^3$, so it appears three times in the list. In the sorted-list approach, check that the value is not already the last entry of the answer before appending it. Otherwise it would be listed repeatedly.

### Looping Up to `n` Instead of Its Cube Root

Iterating `a` and `b` up to `n` is far too slow for $n = 10^9$. Since both cubes must be at most `n`, each of `a` and `b` is at most about $n^{1/3}$, so break out of the loops as soon as the sum exceeds `n`.
