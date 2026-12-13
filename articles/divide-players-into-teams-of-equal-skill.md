## 1. Sorting

::tabs-start

```python
class Solution:
    def dividePlayers(self, skill: List[int]) -> int:
        skill.sort()
        n = len(skill)
        target = skill[0] + skill[-1]
        res = 0
        for i in range(n // 2):
            j = n - 1 - i
            if skill[i] + skill[j] != target:
                return -1
            res += skill[i] * skill[j]
        return res
```

```java
public class Solution {
    public long dividePlayers(int[] skill) {
        Arrays.sort(skill);
        int n = skill.length;
        int target = skill[0] + skill[n - 1];
        long res = 0;
        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;
            if (skill[i] + skill[j] != target) {
                return -1;
            }
            res += (long) skill[i] * skill[j];
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long dividePlayers(vector<int>& skill) {
        sort(skill.begin(), skill.end());
        int n = skill.size();
        int target = skill[0] + skill[n - 1];
        long long res = 0;
        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;
            if (skill[i] + skill[j] != target) {
                return -1;
            }
            res += (long long) skill[i] * skill[j];
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill) {
        skill.sort((a, b) => a - b);
        const n = skill.length;
        const target = skill[0] + skill[n - 1];
        let res = 0;
        for (let i = 0; i < n / 2; i++) {
            const j = n - 1 - i;
            if (skill[i] + skill[j] !== target) {
                return -1;
            }
            res += skill[i] * skill[j];
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long DividePlayers(int[] skill) {
        Array.Sort(skill);
        int n = skill.Length;
        int target = skill[0] + skill[n - 1];
        long res = 0;
        for (int i = 0; i < n / 2; i++) {
            int j = n - 1 - i;
            if (skill[i] + skill[j] != target) {
                return -1;
            }
            res += (long) skill[i] * skill[j];
        }
        return res;
    }
}
```

```go
func dividePlayers(skill []int) int64 {
    sort.Ints(skill)
    n := len(skill)
    target := skill[0] + skill[n-1]
    var res int64
    for i := 0; i < n/2; i++ {
        j := n - 1 - i
        if skill[i]+skill[j] != target {
            return -1
        }
        res += int64(skill[i] * skill[j])
    }
    return res
}
```

```kotlin
class Solution {
    fun dividePlayers(skill: IntArray): Long {
        skill.sort()
        val n = skill.size
        val target = skill[0] + skill[n - 1]
        var res = 0L
        for (i in 0 until n / 2) {
            val j = n - 1 - i
            if (skill[i] + skill[j] != target) {
                return -1
            }
            res += skill[i].toLong() * skill[j]
        }
        return res
    }
}
```

```swift
class Solution {
    func dividePlayers(_ skill: [Int]) -> Int {
        let s = skill.sorted()
        let n = s.count
        let target = s[0] + s[n - 1]
        var res = 0
        for i in 0..<(n / 2) {
            let j = n - 1 - i
            if s[i] + s[j] != target {
                return -1
            }
            res += s[i] * s[j]
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn divide_players(skill: Vec<i32>) -> i64 {
        let mut skill = skill;
        skill.sort();
        let n = skill.len();
        let target = skill[0] + skill[n - 1];
        let mut res: i64 = 0;
        for i in 0..n / 2 {
            let j = n - 1 - i;
            if skill[i] + skill[j] != target {
                return -1;
            }
            res += skill[i] as i64 * skill[j] as i64;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill: number[]): number {
        skill.sort((a, b) => a - b);
        const n = skill.length;
        const target = skill[0] + skill[n - 1];
        let res = 0;
        for (let i = 0; i < n / 2; i++) {
            const j = n - 1 - i;
            if (skill[i] + skill[j] !== target) {
                return -1;
            }
            res += skill[i] * skill[j];
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

> Where $n$ is the length of the array $skill$.

---

## 2. Hash Map

::tabs-start

```python
class Solution:
    def dividePlayers(self, skill: List[int]) -> int:
        teams = len(skill) // 2
        total = sum(skill)
        if total % teams != 0:
            return -1
        target = total // teams

        count = {}
        for x in skill:
            count[x] = count.get(x, 0) + 1

        res = 0
        for x in skill:
            if count[x] == 0:
                continue
            count[x] -= 1
            y = target - x
            if count.get(y, 0) == 0:
                return -1
            count[y] -= 1
            res += x * y
        return res
```

```java
public class Solution {
    public long dividePlayers(int[] skill) {
        int teams = skill.length / 2;
        long total = 0;
        for (int x : skill) {
            total += x;
        }
        if (total % teams != 0) {
            return -1;
        }
        int target = (int) (total / teams);

        Map<Integer, Integer> count = new HashMap<>();
        for (int x : skill) {
            count.merge(x, 1, Integer::sum);
        }

        long res = 0;
        for (int x : skill) {
            if (count.get(x) == 0) {
                continue;
            }
            count.merge(x, -1, Integer::sum);
            int y = target - x;
            if (count.getOrDefault(y, 0) == 0) {
                return -1;
            }
            count.merge(y, -1, Integer::sum);
            res += (long) x * y;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long dividePlayers(vector<int>& skill) {
        int teams = skill.size() / 2;
        long long total = accumulate(skill.begin(), skill.end(), 0LL);
        if (total % teams != 0) {
            return -1;
        }
        int target = total / teams;

        unordered_map<int, int> count;
        for (int x : skill) {
            count[x]++;
        }

        long long res = 0;
        for (int x : skill) {
            if (count[x] == 0) {
                continue;
            }
            count[x]--;
            int y = target - x;
            auto it = count.find(y);
            if (it == count.end() || it->second == 0) {
                return -1;
            }
            it->second--;
            res += (long long) x * y;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill) {
        const teams = skill.length / 2;
        const total = skill.reduce((a, b) => a + b, 0);
        if (total % teams !== 0) {
            return -1;
        }
        const target = total / teams;

        const count = new Map();
        for (const x of skill) {
            count.set(x, (count.get(x) || 0) + 1);
        }

        let res = 0;
        for (const x of skill) {
            if (count.get(x) === 0) {
                continue;
            }
            count.set(x, count.get(x) - 1);
            const y = target - x;
            if (!count.get(y)) {
                return -1;
            }
            count.set(y, count.get(y) - 1);
            res += x * y;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long DividePlayers(int[] skill) {
        int teams = skill.Length / 2;
        long total = 0;
        foreach (int x in skill) {
            total += x;
        }
        if (total % teams != 0) {
            return -1;
        }
        int target = (int) (total / teams);

        Dictionary<int, int> count = new Dictionary<int, int>();
        foreach (int x in skill) {
            count[x] = count.GetValueOrDefault(x, 0) + 1;
        }

        long res = 0;
        foreach (int x in skill) {
            if (count[x] == 0) {
                continue;
            }
            count[x]--;
            int y = target - x;
            if (count.GetValueOrDefault(y, 0) == 0) {
                return -1;
            }
            count[y]--;
            res += (long) x * y;
        }
        return res;
    }
}
```

```go
func dividePlayers(skill []int) int64 {
    teams := len(skill) / 2
    total := 0
    for _, x := range skill {
        total += x
    }
    if total%teams != 0 {
        return -1
    }
    target := total / teams

    count := map[int]int{}
    for _, x := range skill {
        count[x]++
    }

    var res int64
    for _, x := range skill {
        if count[x] == 0 {
            continue
        }
        count[x]--
        y := target - x
        if count[y] == 0 {
            return -1
        }
        count[y]--
        res += int64(x * y)
    }
    return res
}
```

```kotlin
class Solution {
    fun dividePlayers(skill: IntArray): Long {
        val teams = skill.size / 2
        val total = skill.sumOf { it.toLong() }
        if (total % teams != 0L) {
            return -1
        }
        val target = (total / teams).toInt()

        val count = HashMap<Int, Int>()
        for (x in skill) {
            count[x] = count.getOrDefault(x, 0) + 1
        }

        var res = 0L
        for (x in skill) {
            if (count[x] == 0) {
                continue
            }
            count[x] = count[x]!! - 1
            val y = target - x
            if (count.getOrDefault(y, 0) == 0) {
                return -1
            }
            count[y] = count[y]!! - 1
            res += x.toLong() * y
        }
        return res
    }
}
```

```swift
class Solution {
    func dividePlayers(_ skill: [Int]) -> Int {
        let teams = skill.count / 2
        let total = skill.reduce(0, +)
        if total % teams != 0 {
            return -1
        }
        let target = total / teams

        var count = [Int: Int]()
        for x in skill {
            count[x, default: 0] += 1
        }

        var res = 0
        for x in skill {
            if count[x, default: 0] == 0 {
                continue
            }
            count[x, default: 0] -= 1
            let y = target - x
            if count[y, default: 0] == 0 {
                return -1
            }
            count[y, default: 0] -= 1
            res += x * y
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn divide_players(skill: Vec<i32>) -> i64 {
        let teams = (skill.len() / 2) as i64;
        let total: i64 = skill.iter().map(|&x| x as i64).sum();
        if total % teams != 0 {
            return -1;
        }
        let target = (total / teams) as i32;

        let mut count: HashMap<i32, i32> = HashMap::new();
        for &x in &skill {
            *count.entry(x).or_insert(0) += 1;
        }

        let mut res: i64 = 0;
        for &x in &skill {
            if count[&x] == 0 {
                continue;
            }
            *count.get_mut(&x).unwrap() -= 1;
            let y = target - x;
            match count.get_mut(&y) {
                Some(c) if *c > 0 => *c -= 1,
                _ => return -1,
            }
            res += x as i64 * y as i64;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill: number[]): number {
        const teams = skill.length / 2;
        const total = skill.reduce((a, b) => a + b, 0);
        if (total % teams !== 0) {
            return -1;
        }
        const target = total / teams;

        const count = new Map<number, number>();
        for (const x of skill) {
            count.set(x, (count.get(x) || 0) + 1);
        }

        let res = 0;
        for (const x of skill) {
            if (count.get(x) === 0) {
                continue;
            }
            count.set(x, (count.get(x) as number) - 1);
            const y = target - x;
            if (!count.get(y)) {
                return -1;
            }
            count.set(y, (count.get(y) as number) - 1);
            res += x * y;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $skill$.

---

## 3. Frequency Count

::tabs-start

```python
class Solution:
    def dividePlayers(self, skill: List[int]) -> int:
        teams = len(skill) // 2
        total = sum(skill)
        if total % teams != 0:
            return -1
        target = total // teams

        count = [0] * 1001
        for x in skill:
            count[x] += 1

        res = 0
        for x in skill:
            if count[x] == 0:
                continue
            count[x] -= 1
            y = target - x
            if y < 1 or y > 1000 or count[y] == 0:
                return -1
            count[y] -= 1
            res += x * y
        return res
```

```java
public class Solution {
    public long dividePlayers(int[] skill) {
        int teams = skill.length / 2;
        long total = 0;
        for (int x : skill) {
            total += x;
        }
        if (total % teams != 0) {
            return -1;
        }
        int target = (int) (total / teams);

        int[] count = new int[1001];
        for (int x : skill) {
            count[x]++;
        }

        long res = 0;
        for (int x : skill) {
            if (count[x] == 0) {
                continue;
            }
            count[x]--;
            int y = target - x;
            if (y < 1 || y > 1000 || count[y] == 0) {
                return -1;
            }
            count[y]--;
            res += (long) x * y;
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    long long dividePlayers(vector<int>& skill) {
        int teams = skill.size() / 2;
        long long total = accumulate(skill.begin(), skill.end(), 0LL);
        if (total % teams != 0) {
            return -1;
        }
        int target = total / teams;

        vector<int> count(1001, 0);
        for (int x : skill) {
            count[x]++;
        }

        long long res = 0;
        for (int x : skill) {
            if (count[x] == 0) {
                continue;
            }
            count[x]--;
            int y = target - x;
            if (y < 1 || y > 1000 || count[y] == 0) {
                return -1;
            }
            count[y]--;
            res += (long long) x * y;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill) {
        const teams = skill.length / 2;
        const total = skill.reduce((a, b) => a + b, 0);
        if (total % teams !== 0) {
            return -1;
        }
        const target = total / teams;

        const count = new Array(1001).fill(0);
        for (const x of skill) {
            count[x]++;
        }

        let res = 0;
        for (const x of skill) {
            if (count[x] === 0) {
                continue;
            }
            count[x]--;
            const y = target - x;
            if (y < 1 || y > 1000 || count[y] === 0) {
                return -1;
            }
            count[y]--;
            res += x * y;
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public long DividePlayers(int[] skill) {
        int teams = skill.Length / 2;
        long total = 0;
        foreach (int x in skill) {
            total += x;
        }
        if (total % teams != 0) {
            return -1;
        }
        int target = (int) (total / teams);

        int[] count = new int[1001];
        foreach (int x in skill) {
            count[x]++;
        }

        long res = 0;
        foreach (int x in skill) {
            if (count[x] == 0) {
                continue;
            }
            count[x]--;
            int y = target - x;
            if (y < 1 || y > 1000 || count[y] == 0) {
                return -1;
            }
            count[y]--;
            res += (long) x * y;
        }
        return res;
    }
}
```

```go
func dividePlayers(skill []int) int64 {
    teams := len(skill) / 2
    total := 0
    for _, x := range skill {
        total += x
    }
    if total%teams != 0 {
        return -1
    }
    target := total / teams

    count := make([]int, 1001)
    for _, x := range skill {
        count[x]++
    }

    var res int64
    for _, x := range skill {
        if count[x] == 0 {
            continue
        }
        count[x]--
        y := target - x
        if y < 1 || y > 1000 || count[y] == 0 {
            return -1
        }
        count[y]--
        res += int64(x * y)
    }
    return res
}
```

```kotlin
class Solution {
    fun dividePlayers(skill: IntArray): Long {
        val teams = skill.size / 2
        val total = skill.sumOf { it.toLong() }
        if (total % teams != 0L) {
            return -1
        }
        val target = (total / teams).toInt()

        val count = IntArray(1001)
        for (x in skill) {
            count[x]++
        }

        var res = 0L
        for (x in skill) {
            if (count[x] == 0) {
                continue
            }
            count[x]--
            val y = target - x
            if (y < 1 || y > 1000 || count[y] == 0) {
                return -1
            }
            count[y]--
            res += x.toLong() * y
        }
        return res
    }
}
```

```swift
class Solution {
    func dividePlayers(_ skill: [Int]) -> Int {
        let teams = skill.count / 2
        let total = skill.reduce(0, +)
        if total % teams != 0 {
            return -1
        }
        let target = total / teams

        var count = [Int](repeating: 0, count: 1001)
        for x in skill {
            count[x] += 1
        }

        var res = 0
        for x in skill {
            if count[x] == 0 {
                continue
            }
            count[x] -= 1
            let y = target - x
            if y < 1 || y > 1000 || count[y] == 0 {
                return -1
            }
            count[y] -= 1
            res += x * y
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn divide_players(skill: Vec<i32>) -> i64 {
        let teams = (skill.len() / 2) as i64;
        let total: i64 = skill.iter().map(|&x| x as i64).sum();
        if total % teams != 0 {
            return -1;
        }
        let target = (total / teams) as i32;

        let mut count = vec![0; 1001];
        for &x in &skill {
            count[x as usize] += 1;
        }

        let mut res: i64 = 0;
        for &x in &skill {
            if count[x as usize] == 0 {
                continue;
            }
            count[x as usize] -= 1;
            let y = target - x;
            if y < 1 || y > 1000 || count[y as usize] == 0 {
                return -1;
            }
            count[y as usize] -= 1;
            res += x as i64 * y as i64;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} skill
     * @return {number}
     */
    dividePlayers(skill: number[]): number {
        const teams = skill.length / 2;
        const total = skill.reduce((a, b) => a + b, 0);
        if (total % teams !== 0) {
            return -1;
        }
        const target = total / teams;

        const count: number[] = new Array(1001).fill(0);
        for (const x of skill) {
            count[x]++;
        }

        let res = 0;
        for (const x of skill) {
            if (count[x] === 0) {
                continue;
            }
            count[x]--;
            const y = target - x;
            if (y < 1 || y > 1000 || count[y] === 0) {
                return -1;
            }
            count[y]--;
            res += x * y;
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$, since the count array has a fixed size of $1001$.

> Where $n$ is the length of the array $skill$.
