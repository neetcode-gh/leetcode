## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting & Two Pointers** - Ordering values so opposite ends can be paired greedily to balance pair sums
- **Hash Maps & Frequency Counting** - Tracking remaining occurrences of each skill to match complements in $O(1)$ time
- **64-Bit Integer Arithmetic** - Preventing overflow when accumulating products across up to $5 \times 10^4$ teams

---

## 1. Sorting

### Intuition

For every team of two players to share the same skill sum, the weakest player must pair with the strongest player; otherwise, the strongest player would pair with someone stronger than the weakest player, making their team's sum strictly larger than any sum the weakest player can form. By repeating this argument on the remaining players, sorting `skill` and pairing opposite ends (`skill[i]` with `skill[n - 1 - i]`) is the only viable pairing.

### Algorithm

1. Sort `skill` in ascending order and let `target = skill[0] + skill[n - 1]`.
2. Initialize `res = 0` and iterate `i` from `0` to `n / 2 - 1` with `j = n - 1 - i`:
    - If `skill[i] + skill[j] != target`, return `-1`.
    - Add `skill[i] * skill[j]` to `res`.
3. Return `res`.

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

### Intuition

Since all `teams = n / 2` teams must have the same total skill, the sum of all skills `total` must be divisible by `teams`, and every team must sum to `target = total / teams`. That uniquely determines each player `x`'s required partner as `y = target - x`. Using a frequency hash map, we can match every unpaired player with its complement in $O(n)$ time without sorting.

### Algorithm

1. Compute `teams = n / 2` and `total = sum(skill)`. If `total % teams != 0`, return `-1`; otherwise set `target = total / teams`.
2. Build a hash map `count` recording the frequency of each value in `skill`.
3. Initialize `res = 0` and iterate over each `x` in `skill`:
    - If `count[x] == 0`, skip `x` (it has already been paired).
    - Decrement `count[x]` and compute `y = target - x`.
    - If `y` has no remaining occurrences (`count.get(y, 0) == 0`), return `-1`.
    - Decrement `count[y]` and add `x * y` to `res`.
4. Return `res`.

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

### Intuition

This follows the exact same complement-matching logic as the hash map approach, but takes advantage of the problem constraint $1 \le \text{skill}[i] \le 1000$. Replacing the hash map with a fixed-size array `count` of length `1001` avoids hashing overhead and reduces auxiliary space to $O(1)$.

### Algorithm

1. Compute `teams = n / 2` and `total = sum(skill)`. If `total % teams != 0`, return `-1`; otherwise set `target = total / teams`.
2. Allocate an integer array `count` of size `1001` and count the frequency of each skill `x`.
3. Initialize `res = 0` and iterate over each `x` in `skill`:
    - If `count[x] == 0`, skip `x`.
    - Decrement `count[x]` and compute `y = target - x`.
    - If `y < 1`, `y > 1000`, or `count[y] == 0`, return `-1`.
    - Decrement `count[y]` and add `x * y` to `res`.
4. Return `res`.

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

---

## Common Pitfalls

### 32-Bit Integer Overflow on Total Chemistry

With up to $10^5$ players ($5 \times 10^4$ teams) and skills up to $1000$, the total chemistry can reach $5 \times 10^4 \times 10^6 = 5 \times 10^{10}$, which overflows a 32-bit signed integer. Store the result in a 64-bit integer (`long`, `long long`, `int64`) and cast before multiplying `x * y`.

### Allowing a Player to Pair With Themselves

When `target` is even and `x == target / 2`, a player needs a *second* player with skill `x`. Always decrement `count[x]` before checking `count[y] == 0` so an odd frequency of `target / 2` is properly rejected instead of pairing a player with themselves.

### Out-of-Bounds Array Access on `target - x`

In the fixed-size frequency array approach, if no valid division exists, `y = target - x` can fall outside `[1, 1000]` (for example, `skill = [1, 1, 1, 9]` gives `target = 6` and `y = -3` for `x = 9`). Always check `1 <= y <= 1000` before indexing `count[y]`.
