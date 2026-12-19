## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Ordering monsters by power so the ones a hero can defeat form a prefix
- **Prefix Sum** - Adding up the coins of the weakest monsters once and reusing the totals
- **Binary Search** - Finding how many monsters a hero can defeat in logarithmic time

---

## 1. Brute Force

### Intuition

Every hero fights on their own, and defeating a monster never weakens the hero or removes the monster for anyone else. So each hero's answer is just the total coins of all monsters whose power is at most the hero's power.

For every hero we can scan all the monsters and add `coins[j]` whenever `monsters[j] <= heroes[i]`. This is simple, but it repeats the same work for every hero.

### Algorithm

1. Create a result array `res` of length `n`.
2. For each hero `i`:
    - Set `total = 0`.
    - For each monster `j`, if `monsters[j] <= heroes[i]`, add `coins[j]` to `total`.
    - Store `total` in `res[i]`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def maximumCoins(self, heroes: List[int], monsters: List[int], coins: List[int]) -> List[int]:
        res = []
        for hero in heroes:
            total = 0
            for j in range(len(monsters)):
                if monsters[j] <= hero:
                    total += coins[j]
            res.append(total)
        return res
```

```java
public class Solution {
    public long[] maximumCoins(int[] heroes, int[] monsters, int[] coins) {
        long[] res = new long[heroes.length];

        for (int i = 0; i < heroes.length; i++) {
            long total = 0;
            for (int j = 0; j < monsters.length; j++) {
                if (monsters[j] <= heroes[i]) {
                    total += coins[j];
                }
            }
            res[i] = total;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<long long> maximumCoins(vector<int>& heroes, vector<int>& monsters, vector<int>& coins) {
        vector<long long> res(heroes.size());

        for (int i = 0; i < heroes.size(); i++) {
            long long total = 0;
            for (int j = 0; j < monsters.size(); j++) {
                if (monsters[j] <= heroes[i]) {
                    total += coins[j];
                }
            }
            res[i] = total;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heroes
     * @param {number[]} monsters
     * @param {number[]} coins
     * @return {number[]}
     */
    maximumCoins(heroes, monsters, coins) {
        const res = [];

        for (const hero of heroes) {
            let total = 0;
            for (let j = 0; j < monsters.length; j++) {
                if (monsters[j] <= hero) {
                    total += coins[j];
                }
            }
            res.push(total);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long[] MaximumCoins(int[] heroes, int[] monsters, int[] coins) {
        long[] res = new long[heroes.Length];

        for (int i = 0; i < heroes.Length; i++) {
            long total = 0;
            for (int j = 0; j < monsters.Length; j++) {
                if (monsters[j] <= heroes[i]) {
                    total += coins[j];
                }
            }
            res[i] = total;
        }

        return res;
    }
}
```

```go
func maximumCoins(heroes []int, monsters []int, coins []int) []int64 {
    res := make([]int64, len(heroes))

    for i, hero := range heroes {
        var total int64
        for j := range monsters {
            if monsters[j] <= hero {
                total += int64(coins[j])
            }
        }
        res[i] = total
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumCoins(heroes: IntArray, monsters: IntArray, coins: IntArray): LongArray {
        val res = LongArray(heroes.size)

        for (i in heroes.indices) {
            var total = 0L
            for (j in monsters.indices) {
                if (monsters[j] <= heroes[i]) {
                    total += coins[j]
                }
            }
            res[i] = total
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumCoins(_ heroes: [Int], _ monsters: [Int], _ coins: [Int]) -> [Int] {
        var res = [Int]()

        for hero in heroes {
            var total = 0
            for j in 0..<monsters.count {
                if monsters[j] <= hero {
                    total += coins[j]
                }
            }
            res.append(total)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_coins(heroes: Vec<i32>, monsters: Vec<i32>, coins: Vec<i32>) -> Vec<i64> {
        let mut res = Vec::with_capacity(heroes.len());

        for &hero in &heroes {
            let mut total: i64 = 0;
            for j in 0..monsters.len() {
                if monsters[j] <= hero {
                    total += coins[j] as i64;
                }
            }
            res.push(total);
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heroes
     * @param {number[]} monsters
     * @param {number[]} coins
     * @return {number[]}
     */
    maximumCoins(
        heroes: number[],
        monsters: number[],
        coins: number[],
    ): number[] {
        const res: number[] = [];

        for (const hero of heroes) {
            let total = 0;
            for (let j = 0; j < monsters.length; j++) {
                if (monsters[j] <= hero) {
                    total += coins[j];
                }
            }
            res.push(total);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n * m)$
- Space complexity: $O(1)$ extra space, ignoring the output array.

> Where $n$ is the length of `heroes` and $m$ is the length of `monsters`.

---

## 2. Sorting + Prefix Sum + Binary Search

### Intuition

If we sort the monsters by power, the monsters a hero can defeat are always a prefix of the sorted list: every monster up to the last one with power at most the hero's power. So the hero's answer is the sum of the coins in that prefix.

We can precompute the prefix sums of the coins in sorted order once. Then for each hero, a binary search finds how many monsters have power at most `heroes[i]`, and the prefix sum at that position is the answer. Monsters with equal power stay together in the same prefix, so ties are handled by searching for the first monster with power strictly greater than the hero.

The totals can reach about $10^5 * 10^9 = 10^{14}$, so they need a 64-bit integer in languages with fixed-width ints.

### Algorithm

1. Pair each monster's power with its coins and sort the pairs by power.
2. Build `prefix` of length `m + 1`, where `prefix[k]` is the sum of the coins of the first `k` monsters in sorted order.
3. For each hero:
    - Binary search for the first index `k` where the sorted monster power is greater than the hero's power. This is also the number of monsters the hero can defeat.
    - Set the answer for this hero to `prefix[k]`.
4. Return the answers.

::tabs-start

```python
class Solution:
    def maximumCoins(self, heroes: List[int], monsters: List[int], coins: List[int]) -> List[int]:
        order = sorted(range(len(monsters)), key=lambda j: monsters[j])
        powers = [monsters[j] for j in order]
        prefix = [0]
        for j in order:
            prefix.append(prefix[-1] + coins[j])
        return [prefix[bisect_right(powers, hero)] for hero in heroes]
```

```java
public class Solution {
    public long[] maximumCoins(int[] heroes, int[] monsters, int[] coins) {
        int m = monsters.length;
        int[][] pairs = new int[m][2];
        for (int j = 0; j < m; j++) {
            pairs[j][0] = monsters[j];
            pairs[j][1] = coins[j];
        }
        Arrays.sort(pairs, (a, b) -> Integer.compare(a[0], b[0]));

        long[] prefix = new long[m + 1];
        for (int j = 0; j < m; j++) {
            prefix[j + 1] = prefix[j] + pairs[j][1];
        }

        long[] res = new long[heroes.length];
        for (int i = 0; i < heroes.length; i++) {
            int l = 0, r = m;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (pairs[mid][0] <= heroes[i]) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = prefix[l];
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<long long> maximumCoins(vector<int>& heroes, vector<int>& monsters, vector<int>& coins) {
        int m = monsters.size();
        vector<pair<int, int>> pairs(m);
        for (int j = 0; j < m; j++) {
            pairs[j] = {monsters[j], coins[j]};
        }
        sort(pairs.begin(), pairs.end());

        vector<long long> prefix(m + 1, 0);
        for (int j = 0; j < m; j++) {
            prefix[j + 1] = prefix[j] + pairs[j].second;
        }

        vector<long long> res(heroes.size());
        for (int i = 0; i < heroes.size(); i++) {
            int l = 0, r = m;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (pairs[mid].first <= heroes[i]) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = prefix[l];
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} heroes
     * @param {number[]} monsters
     * @param {number[]} coins
     * @return {number[]}
     */
    maximumCoins(heroes, monsters, coins) {
        const m = monsters.length;
        const pairs = monsters.map((power, j) => [power, coins[j]]);
        pairs.sort((a, b) => a[0] - b[0]);

        const prefix = new Array(m + 1).fill(0);
        for (let j = 0; j < m; j++) {
            prefix[j + 1] = prefix[j] + pairs[j][1];
        }

        const res = [];
        for (const hero of heroes) {
            let l = 0, r = m;
            while (l < r) {
                const mid = Math.floor((l + r) / 2);
                if (pairs[mid][0] <= hero) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res.push(prefix[l]);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public long[] MaximumCoins(int[] heroes, int[] monsters, int[] coins) {
        int m = monsters.Length;
        int[][] pairs = new int[m][];
        for (int j = 0; j < m; j++) {
            pairs[j] = new int[] { monsters[j], coins[j] };
        }
        Array.Sort(pairs, (a, b) => a[0].CompareTo(b[0]));

        long[] prefix = new long[m + 1];
        for (int j = 0; j < m; j++) {
            prefix[j + 1] = prefix[j] + pairs[j][1];
        }

        long[] res = new long[heroes.Length];
        for (int i = 0; i < heroes.Length; i++) {
            int l = 0, r = m;
            while (l < r) {
                int mid = l + (r - l) / 2;
                if (pairs[mid][0] <= heroes[i]) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res[i] = prefix[l];
        }

        return res;
    }
}
```

```go
func maximumCoins(heroes []int, monsters []int, coins []int) []int64 {
    m := len(monsters)
    pairs := make([][2]int, m)
    for j := 0; j < m; j++ {
        pairs[j] = [2]int{monsters[j], coins[j]}
    }
    sort.Slice(pairs, func(a, b int) bool {
        return pairs[a][0] < pairs[b][0]
    })

    prefix := make([]int64, m+1)
    for j := 0; j < m; j++ {
        prefix[j+1] = prefix[j] + int64(pairs[j][1])
    }

    res := make([]int64, len(heroes))
    for i, hero := range heroes {
        l, r := 0, m
        for l < r {
            mid := l + (r-l)/2
            if pairs[mid][0] <= hero {
                l = mid + 1
            } else {
                r = mid
            }
        }
        res[i] = prefix[l]
    }

    return res
}
```

```kotlin
class Solution {
    fun maximumCoins(heroes: IntArray, monsters: IntArray, coins: IntArray): LongArray {
        val m = monsters.size
        val order = monsters.indices.sortedBy { monsters[it] }

        val prefix = LongArray(m + 1)
        for (k in 0 until m) {
            prefix[k + 1] = prefix[k] + coins[order[k]]
        }

        val res = LongArray(heroes.size)
        for (i in heroes.indices) {
            var l = 0
            var r = m
            while (l < r) {
                val mid = l + (r - l) / 2
                if (monsters[order[mid]] <= heroes[i]) {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            res[i] = prefix[l]
        }

        return res
    }
}
```

```swift
class Solution {
    func maximumCoins(_ heroes: [Int], _ monsters: [Int], _ coins: [Int]) -> [Int] {
        let m = monsters.count
        let order = (0..<m).sorted { monsters[$0] < monsters[$1] }

        var prefix = [Int](repeating: 0, count: m + 1)
        for k in 0..<m {
            prefix[k + 1] = prefix[k] + coins[order[k]]
        }

        var res = [Int]()
        for hero in heroes {
            var l = 0
            var r = m
            while l < r {
                let mid = l + (r - l) / 2
                if monsters[order[mid]] <= hero {
                    l = mid + 1
                } else {
                    r = mid
                }
            }
            res.append(prefix[l])
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn maximum_coins(heroes: Vec<i32>, monsters: Vec<i32>, coins: Vec<i32>) -> Vec<i64> {
        let m = monsters.len();
        let mut pairs: Vec<(i32, i32)> = monsters.into_iter().zip(coins).collect();
        pairs.sort();

        let mut prefix = vec![0i64; m + 1];
        for j in 0..m {
            prefix[j + 1] = prefix[j] + pairs[j].1 as i64;
        }

        heroes
            .iter()
            .map(|&hero| {
                let k = pairs.partition_point(|&(power, _)| power <= hero);
                prefix[k]
            })
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} heroes
     * @param {number[]} monsters
     * @param {number[]} coins
     * @return {number[]}
     */
    maximumCoins(
        heroes: number[],
        monsters: number[],
        coins: number[],
    ): number[] {
        const m = monsters.length;
        const pairs: number[][] = monsters.map((power, j) => [power, coins[j]]);
        pairs.sort((a, b) => a[0] - b[0]);

        const prefix: number[] = new Array(m + 1).fill(0);
        for (let j = 0; j < m; j++) {
            prefix[j + 1] = prefix[j] + pairs[j][1];
        }

        const res: number[] = [];
        for (const hero of heroes) {
            let l = 0, r = m;
            while (l < r) {
                const mid = Math.floor((l + r) / 2);
                if (pairs[mid][0] <= hero) {
                    l = mid + 1;
                } else {
                    r = mid;
                }
            }
            res.push(prefix[l]);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m \log m + n \log m)$
- Space complexity: $O(m)$

> Where $n$ is the length of `heroes` and $m$ is the length of `monsters`.

---

## Common Pitfalls

### Overflowing 32-Bit Integers

A hero can collect up to $10^5$ coin values of up to $10^9$ each, which is about $10^{14}$. That does not fit in a 32-bit integer. Use `long`, `long long`, `int64` or `i64` for the running totals, the prefix sums and the returned array.

### Sorting Powers Without Their Coins

If you sort only `monsters`, the order of `coins` no longer matches, and the prefix sums add the wrong values. Sort the monsters and their coins together, either as pairs or by sorting indices.

### Using a Strict Comparison for the Hero's Power

A hero can defeat monsters whose power is **equal** to the hero's power. When binary searching, the boundary is the first monster with power strictly greater than the hero, which is an upper bound. Using a lower bound (the first monster with power at least the hero's) would skip every monster whose power equals the hero's.
