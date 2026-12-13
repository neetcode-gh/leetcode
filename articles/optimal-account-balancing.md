## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Hash Maps** - Aggregating net debt balances for each person across multiple transactions
- **Backtracking (DFS)** - Exploring ways to settle debts and pruning redundant branches
- **Bitmask Dynamic Programming** - Representing subsets of people as bitmasks to partition them into zero-sum groups

---

## 1. Backtracking (DFS)

### Intuition

The original transaction graph does not matter once we know each person's net balance: if person `from` gives `amount` to person `to`, we add `amount` to `balance[from]` and subtract `amount` from `balance[to]`. Anyone with a net balance of `0` is already settled and can be ignored.

For the remaining `n` people with non-zero balances, we settle them one by one from left to right. To settle `debts[idx]`, we transfer its entire balance to some later person `debts[i]` with the opposite sign (a creditor settles with a debtor or vice versa) and recursively solve the remaining balances from `idx + 1`. If `debts[idx] + debts[i] == 0`, the two balances cancel out completely in a single transaction—forming the smallest possible zero-sum group—so we can stop trying other candidates for `idx`.

### Algorithm

1. Compute the net balance of every person using a hash map, and store all non-zero balances in `debts`.
2. Define a recursive function `dfs(idx, debts)`:
   - Skip indices where `debts[idx] == 0`. If `idx == len(debts)`, return `0`.
   - Initialize `res = infinity`.
   - For each `i` from `idx + 1` to `len(debts) - 1`:
     - If `debts[idx]` and `debts[i]` have opposite signs (`debts[idx] * debts[i] < 0`):
       - Add `debts[idx]` to `debts[i]`.
       - Update `res = min(res, 1 + dfs(idx + 1, debts))`.
       - Restore `debts[i] -= debts[idx]`.
       - If `debts[i] + debts[idx] == 0`, break early since an exact pair cancellation is always optimal.
   - Return `res`.
3. Return `dfs(0, debts)`.

::tabs-start

```python
class Solution:
    def minTransfers(self, transactions: List[List[int]]) -> int:
        balance = collections.defaultdict(int)
        for frm, to, amount in transactions:
            balance[frm] += amount
            balance[to] -= amount

        debts = [amt for amt in balance.values() if amt != 0]
        n = len(debts)

        def dfs(idx: int) -> int:
            while idx < n and debts[idx] == 0:
                idx += 1
            if idx == n:
                return 0

            res = float("inf")
            for i in range(idx + 1, n):
                if debts[idx] * debts[i] < 0:
                    debts[i] += debts[idx]
                    res = min(res, 1 + dfs(idx + 1))
                    debts[i] -= debts[idx]
                    if debts[i] + debts[idx] == 0:
                        break
            return res

        return dfs(0)
```

```java
class Solution {
    public int minTransfers(int[][] transactions) {
        Map<Integer, Integer> balance = new HashMap<>();
        for (int[] t : transactions) {
            balance.put(t[0], balance.getOrDefault(t[0], 0) + t[2]);
            balance.put(t[1], balance.getOrDefault(t[1], 0) - t[2]);
        }

        List<Integer> list = new ArrayList<>();
        for (int amt : balance.values()) {
            if (amt != 0) {
                list.add(amt);
            }
        }

        int[] debts = new int[list.size()];
        for (int i = 0; i < list.size(); i++) {
            debts[i] = list.get(i);
        }

        return dfs(0, debts);
    }

    private int dfs(int idx, int[] debts) {
        while (idx < debts.length && debts[idx] == 0) {
            idx++;
        }
        if (idx == debts.length) {
            return 0;
        }

        int res = Integer.MAX_VALUE;
        for (int i = idx + 1; i < debts.length; i++) {
            if (debts[idx] * debts[i] < 0) {
                debts[i] += debts[idx];
                res = Math.min(res, 1 + dfs(idx + 1, debts));
                debts[i] -= debts[idx];
                if (debts[i] + debts[idx] == 0) {
                    break;
                }
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int minTransfers(vector<vector<int>>& transactions) {
        unordered_map<int, int> balance;
        for (const auto& t : transactions) {
            balance[t[0]] += t[2];
            balance[t[1]] -= t[2];
        }

        vector<int> debts;
        for (const auto& [person, amt] : balance) {
            if (amt != 0) {
                debts.push_back(amt);
            }
        }

        return dfs(0, debts);
    }

private:
    int dfs(int idx, vector<int>& debts) {
        int n = debts.size();
        while (idx < n && debts[idx] == 0) {
            idx++;
        }
        if (idx == n) {
            return 0;
        }

        int res = INT_MAX;
        for (int i = idx + 1; i < n; i++) {
            if (debts[idx] * debts[i] < 0) {
                debts[i] += debts[idx];
                res = min(res, 1 + dfs(idx + 1, debts));
                debts[i] -= debts[idx];
                if (debts[i] + debts[idx] == 0) {
                    break;
                }
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions) {
        const balance = new Map();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const dfs = (idx) => {
            while (idx < n && debts[idx] === 0) {
                idx++;
            }
            if (idx === n) {
                return 0;
            }

            let res = Infinity;
            for (let i = idx + 1; i < n; i++) {
                if (debts[idx] * debts[i] < 0) {
                    debts[i] += debts[idx];
                    res = Math.min(res, 1 + dfs(idx + 1));
                    debts[i] -= debts[idx];
                    if (debts[i] + debts[idx] === 0) {
                        break;
                    }
                }
            }

            return res;
        };

        return dfs(0);
    }
}
```

```csharp
public class Solution {
    public int MinTransfers(int[][] transactions) {
        Dictionary<int, int> balance = new Dictionary<int, int>();
        foreach (int[] t in transactions) {
            balance[t[0]] = balance.GetValueOrDefault(t[0], 0) + t[2];
            balance[t[1]] = balance.GetValueOrDefault(t[1], 0) - t[2];
        }

        List<int> list = new List<int>();
        foreach (int amt in balance.Values) {
            if (amt != 0) {
                list.Add(amt);
            }
        }

        int[] debts = list.ToArray();
        return Dfs(0, debts);
    }

    private int Dfs(int idx, int[] debts) {
        while (idx < debts.Length && debts[idx] == 0) {
            idx++;
        }
        if (idx == debts.Length) {
            return 0;
        }

        int res = int.MaxValue;
        for (int i = idx + 1; i < debts.Length; i++) {
            if (debts[idx] * debts[i] < 0) {
                debts[i] += debts[idx];
                res = Math.Min(res, 1 + Dfs(idx + 1, debts));
                debts[i] -= debts[idx];
                if (debts[i] + debts[idx] == 0) {
                    break;
                }
            }
        }

        return res;
    }
}
```

```go
func minTransfers(transactions [][]int) int {
    balance := make(map[int]int)
    for _, t := range transactions {
        balance[t[0]] += t[2]
        balance[t[1]] -= t[2]
    }

    debts := []int{}
    for _, amt := range balance {
        if amt != 0 {
            debts = append(debts, amt)
        }
    }

    n := len(debts)
    var dfs func(idx int) int
    dfs = func(idx int) int {
        for idx < n && debts[idx] == 0 {
            idx++
        }
        if idx == n {
            return 0
        }

        res := 1 << 30
        for i := idx + 1; i < n; i++ {
            if debts[idx]*debts[i] < 0 {
                debts[i] += debts[idx]
                cand := 1 + dfs(idx+1)
                if cand < res {
                    res = cand
                }
                debts[i] -= debts[idx]
                if debts[i]+debts[idx] == 0 {
                    break
                }
            }
        }

        return res
    }

    return dfs(0)
}
```

```kotlin
class Solution {
    fun minTransfers(transactions: Array<IntArray>): Int {
        val balance = mutableMapOf<Int, Int>()
        for (t in transactions) {
            balance[t[0]] = balance.getOrDefault(t[0], 0) + t[2]
            balance[t[1]] = balance.getOrDefault(t[1], 0) - t[2]
        }

        val debts = balance.values.filter { it != 0 }.toIntArray()
        return dfs(0, debts)
    }

    private fun dfs(start: Int, debts: IntArray): Int {
        var idx = start
        while (idx < debts.size && debts[idx] == 0) {
            idx++
        }
        if (idx == debts.size) {
            return 0
        }

        var res = Int.MAX_VALUE
        for (i in idx + 1 until debts.size) {
            if (debts[idx] * debts[i] < 0) {
                debts[i] += debts[idx]
                res = minOf(res, 1 + dfs(idx + 1, debts))
                debts[i] -= debts[idx]
                if (debts[i] + debts[idx] == 0) {
                    break
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func minTransfers(_ transactions: [[Int]]) -> Int {
        var balance: [Int: Int] = [:]
        for t in transactions {
            balance[t[0], default: 0] += t[2]
            balance[t[1], default: 0] -= t[2]
        }

        var debts = balance.values.filter { $0 != 0 }
        return dfs(0, &debts)
    }

    private func dfs(_ start: Int, _ debts: inout [Int]) -> Int {
        var idx = start
        while idx < debts.count && debts[idx] == 0 {
            idx += 1
        }
        if idx == debts.count {
            return 0
        }

        var res = Int.max
        for i in (idx + 1)..<debts.count {
            if debts[idx] * debts[i] < 0 {
                debts[i] += debts[idx]
                res = min(res, 1 + dfs(idx + 1, &debts))
                debts[i] -= debts[idx]
                if debts[i] + debts[idx] == 0 {
                    break
                }
            }
        }

        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn min_transfers(transactions: Vec<Vec<i32>>) -> i32 {
        let mut balance: HashMap<i32, i32> = HashMap::new();
        for t in &transactions {
            *balance.entry(t[0]).or_insert(0) += t[2];
            *balance.entry(t[1]).or_insert(0) -= t[2];
        }

        let mut debts: Vec<i32> = balance.values().copied().filter(|&x| x != 0).collect();
        Self::dfs(0, &mut debts)
    }

    fn dfs(mut idx: usize, debts: &mut Vec<i32>) -> i32 {
        while idx < debts.len() && debts[idx] == 0 {
            idx += 1;
        }
        if idx == debts.len() {
            return 0;
        }

        let mut res = i32::MAX;
        for i in (idx + 1)..debts.len() {
            if debts[idx] * debts[i] < 0 {
                debts[i] += debts[idx];
                res = res.min(1 + Self::dfs(idx + 1, debts));
                debts[i] -= debts[idx];
                if debts[i] + debts[idx] == 0 {
                    break;
                }
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions: number[][]): number {
        const balance = new Map<number, number>();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts: number[] = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const dfs = (idx: number): number => {
            while (idx < n && debts[idx] === 0) {
                idx++;
            }
            if (idx === n) {
                return 0;
            }

            let res = Infinity;
            for (let i = idx + 1; i < n; i++) {
                if (debts[idx] * debts[i] < 0) {
                    debts[i] += debts[idx];
                    res = Math.min(res, 1 + dfs(idx + 1));
                    debts[i] -= debts[idx];
                    if (debts[i] + debts[idx] === 0) {
                        break;
                    }
                }
            }

            return res;
        };

        return dfs(0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O((n - 1)!)$
- Space complexity: $O(n)$

> Where $n$ is the number of people with a non-zero net balance ($n \le 12$).

---

## 2. Bitmask Dynamic Programming (Top-Down)

### Intuition

Any group of $k$ people whose net balances sum to $0$ can always be settled in at most $k - 1$ transactions. If we partition the $n$ non-zero balances into $g$ disjoint non-empty zero-sum groups, settling each group independently takes $(k_1 - 1) + (k_2 - 1) + \dots + (k_g - 1) = n - g$ transactions. Therefore, minimizing transactions is equivalent to maximizing the number of disjoint zero-sum subsets $g$.

We represent any subset of people with a bitmask `mask` of length $n$. Define `dfs(mask)` as the maximum number of zero-sum prefix subsets encountered along any sequence of removing people one by one from `mask`. Whenever the sum of `mask` itself equals `0`, we add `1` on top of the maximum `dfs(mask ^ (1 << i))` over all bits `i` in `mask`. Each increment marks the completion of an independent zero-sum group, so `n - dfs((1 << n) - 1)` yields the exact minimum number of transfers.

### Algorithm

1. Compute each person's net balance and collect all non-zero values into `debts` of length `n`.
2. Create a memoization array `memo` of size `2^n` initialized to `-1`, with `memo[0] = 0`.
3. Define `dfs(mask)`:
   - If `memo[mask] != -1`, return `memo[mask]`.
   - Iterate `i` from `0` to `n - 1`: if bit `i` is set in `mask`, add `debts[i]` to `balanceSum` and update `best = max(best, dfs(mask ^ (1 << i)))`.
   - Set `memo[mask] = best + (1 if balanceSum == 0 else 0)` and return it.
4. Return `n - dfs((1 << n) - 1)`.

::tabs-start

```python
class Solution:
    def minTransfers(self, transactions: List[List[int]]) -> int:
        balance = collections.defaultdict(int)
        for frm, to, amount in transactions:
            balance[frm] += amount
            balance[to] -= amount

        debts = [amt for amt in balance.values() if amt != 0]
        n = len(debts)
        memo = [-1] * (1 << n)
        memo[0] = 0

        def dfs(mask: int) -> int:
            if memo[mask] != -1:
                return memo[mask]

            balance_sum = 0
            best = 0
            for i in range(n):
                bit = 1 << i
                if mask & bit:
                    balance_sum += debts[i]
                    best = max(best, dfs(mask ^ bit))

            memo[mask] = best + (1 if balance_sum == 0 else 0)
            return memo[mask]

        return n - dfs((1 << n) - 1)
```

```java
class Solution {
    public int minTransfers(int[][] transactions) {
        Map<Integer, Integer> balance = new HashMap<>();
        for (int[] t : transactions) {
            balance.put(t[0], balance.getOrDefault(t[0], 0) + t[2]);
            balance.put(t[1], balance.getOrDefault(t[1], 0) - t[2]);
        }

        List<Integer> list = new ArrayList<>();
        for (int amt : balance.values()) {
            if (amt != 0) {
                list.add(amt);
            }
        }

        int n = list.size();
        int[] debts = new int[n];
        for (int i = 0; i < n; i++) {
            debts[i] = list.get(i);
        }

        int[] memo = new int[1 << n];
        Arrays.fill(memo, -1);
        memo[0] = 0;
        return n - dfs((1 << n) - 1, debts, memo);
    }

    private int dfs(int mask, int[] debts, int[] memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int balanceSum = 0;
        int best = 0;
        for (int i = 0; i < debts.length; i++) {
            int bit = 1 << i;
            if ((mask & bit) != 0) {
                balanceSum += debts[i];
                best = Math.max(best, dfs(mask ^ bit, debts, memo));
            }
        }

        memo[mask] = best + (balanceSum == 0 ? 1 : 0);
        return memo[mask];
    }
}
```

```cpp
class Solution {
public:
    int minTransfers(vector<vector<int>>& transactions) {
        unordered_map<int, int> balance;
        for (const auto& t : transactions) {
            balance[t[0]] += t[2];
            balance[t[1]] -= t[2];
        }

        vector<int> debts;
        for (const auto& [person, amt] : balance) {
            if (amt != 0) {
                debts.push_back(amt);
            }
        }

        int n = debts.size();
        vector<int> memo(1 << n, -1);
        memo[0] = 0;
        return n - dfs((1 << n) - 1, debts, memo);
    }

private:
    int dfs(int mask, const vector<int>& debts, vector<int>& memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int balanceSum = 0;
        int best = 0;
        for (int i = 0; i < (int)debts.size(); i++) {
            int bit = 1 << i;
            if (mask & bit) {
                balanceSum += debts[i];
                best = max(best, dfs(mask ^ bit, debts, memo));
            }
        }

        memo[mask] = best + (balanceSum == 0 ? 1 : 0);
        return memo[mask];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions) {
        const balance = new Map();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const memo = new Array(1 << n).fill(-1);
        memo[0] = 0;

        const dfs = (mask) => {
            if (memo[mask] !== -1) {
                return memo[mask];
            }

            let balanceSum = 0;
            let best = 0;
            for (let i = 0; i < n; i++) {
                const bit = 1 << i;
                if (mask & bit) {
                    balanceSum += debts[i];
                    best = Math.max(best, dfs(mask ^ bit));
                }
            }

            memo[mask] = best + (balanceSum === 0 ? 1 : 0);
            return memo[mask];
        };

        return n - dfs((1 << n) - 1);
    }
}
```

```csharp
public class Solution {
    public int MinTransfers(int[][] transactions) {
        Dictionary<int, int> balance = new Dictionary<int, int>();
        foreach (int[] t in transactions) {
            balance[t[0]] = balance.GetValueOrDefault(t[0], 0) + t[2];
            balance[t[1]] = balance.GetValueOrDefault(t[1], 0) - t[2];
        }

        List<int> list = new List<int>();
        foreach (int amt in balance.Values) {
            if (amt != 0) {
                list.Add(amt);
            }
        }

        int n = list.Count;
        int[] debts = list.ToArray();
        int[] memo = new int[1 << n];
        Array.Fill(memo, -1);
        memo[0] = 0;
        return n - Dfs((1 << n) - 1, debts, memo);
    }

    private int Dfs(int mask, int[] debts, int[] memo) {
        if (memo[mask] != -1) {
            return memo[mask];
        }

        int balanceSum = 0;
        int best = 0;
        for (int i = 0; i < debts.Length; i++) {
            int bit = 1 << i;
            if ((mask & bit) != 0) {
                balanceSum += debts[i];
                best = Math.Max(best, Dfs(mask ^ bit, debts, memo));
            }
        }

        memo[mask] = best + (balanceSum == 0 ? 1 : 0);
        return memo[mask];
    }
}
```

```go
func minTransfers(transactions [][]int) int {
    balance := make(map[int]int)
    for _, t := range transactions {
        balance[t[0]] += t[2]
        balance[t[1]] -= t[2]
    }

    debts := []int{}
    for _, amt := range balance {
        if amt != 0 {
            debts = append(debts, amt)
        }
    }

    n := len(debts)
    memo := make([]int, 1<<n)
    for i := range memo {
        memo[i] = -1
    }
    memo[0] = 0

    var dfs func(mask int) int
    dfs = func(mask int) int {
        if memo[mask] != -1 {
            return memo[mask]
        }

        balanceSum := 0
        best := 0
        for i := 0; i < n; i++ {
            bit := 1 << i
            if mask&bit != 0 {
                balanceSum += debts[i]
                cand := dfs(mask ^ bit)
                if cand > best {
                    best = cand
                }
            }
        }

        if balanceSum == 0 {
            memo[mask] = best + 1
        } else {
            memo[mask] = best
        }
        return memo[mask]
    }

    return n - dfs((1<<n)-1)
}
```

```kotlin
class Solution {
    fun minTransfers(transactions: Array<IntArray>): Int {
        val balance = mutableMapOf<Int, Int>()
        for (t in transactions) {
            balance[t[0]] = balance.getOrDefault(t[0], 0) + t[2]
            balance[t[1]] = balance.getOrDefault(t[1], 0) - t[2]
        }

        val debts = balance.values.filter { it != 0 }.toIntArray()
        val n = debts.size
        val memo = IntArray(1 shl n) { -1 }
        memo[0] = 0
        return n - dfs((1 shl n) - 1, debts, memo)
    }

    private fun dfs(mask: Int, debts: IntArray, memo: IntArray): Int {
        if (memo[mask] != -1) {
            return memo[mask]
        }

        var balanceSum = 0
        var best = 0
        for (i in debts.indices) {
            val bit = 1 shl i
            if ((mask and bit) != 0) {
                balanceSum += debts[i]
                best = maxOf(best, dfs(mask xor bit, debts, memo))
            }
        }

        memo[mask] = best + if (balanceSum == 0) 1 else 0
        return memo[mask]
    }
}
```

```swift
class Solution {
    func minTransfers(_ transactions: [[Int]]) -> Int {
        var balance: [Int: Int] = [:]
        for t in transactions {
            balance[t[0], default: 0] += t[2]
            balance[t[1], default: 0] -= t[2]
        }

        let debts = balance.values.filter { $0 != 0 }
        let n = debts.count
        var memo = Array(repeating: -1, count: 1 << n)
        memo[0] = 0
        return n - dfs((1 << n) - 1, debts, &memo)
    }

    private func dfs(_ mask: Int, _ debts: [Int], _ memo: inout [Int]) -> Int {
        if memo[mask] != -1 {
            return memo[mask]
        }

        var balanceSum = 0
        var best = 0
        for i in 0..<debts.count {
            let bit = 1 << i
            if (mask & bit) != 0 {
                balanceSum += debts[i]
                best = max(best, dfs(mask ^ bit, debts, &memo))
            }
        }

        memo[mask] = best + (balanceSum == 0 ? 1 : 0)
        return memo[mask]
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn min_transfers(transactions: Vec<Vec<i32>>) -> i32 {
        let mut balance: HashMap<i32, i32> = HashMap::new();
        for t in &transactions {
            *balance.entry(t[0]).or_insert(0) += t[2];
            *balance.entry(t[1]).or_insert(0) -= t[2];
        }

        let debts: Vec<i32> = balance.values().copied().filter(|&x| x != 0).collect();
        let n = debts.len();
        let mut memo = vec![-1; 1 << n];
        memo[0] = 0;

        (n as i32) - Self::dfs((1 << n) - 1, &debts, &mut memo)
    }

    fn dfs(mask: usize, debts: &[i32], memo: &mut [i32]) -> i32 {
        if memo[mask] != -1 {
            return memo[mask];
        }

        let mut balance_sum = 0;
        let mut best = 0;
        for i in 0..debts.len() {
            let bit = 1 << i;
            if (mask & bit) != 0 {
                balance_sum += debts[i];
                best = best.max(Self::dfs(mask ^ bit, debts, memo));
            }
        }

        memo[mask] = best + if balance_sum == 0 { 1 } else { 0 };
        memo[mask]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions: number[][]): number {
        const balance = new Map<number, number>();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts: number[] = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const memo: number[] = new Array(1 << n).fill(-1);
        memo[0] = 0;

        const dfs = (mask: number): number => {
            if (memo[mask] !== -1) {
                return memo[mask];
            }

            let balanceSum = 0;
            let best = 0;
            for (let i = 0; i < n; i++) {
                const bit = 1 << i;
                if (mask & bit) {
                    balanceSum += debts[i];
                    best = Math.max(best, dfs(mask ^ bit));
                }
            }

            memo[mask] = best + (balanceSum === 0 ? 1 : 0);
            return memo[mask];
        };

        return n - dfs((1 << n) - 1);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(2^n)$

> Where $n$ is the number of people with a non-zero net balance ($n \le 12$).

---

## 3. Bitmask Dynamic Programming (Bottom-Up)

### Intuition

Because every transition from `mask` only depends on strictly smaller bitmasks `mask ^ (1 << i)`, we can evaluate all bitmasks iteratively from `1` up to `(1 << n) - 1`. This eliminates recursion overhead while keeping the exact same state definition and transitions as the top-down bitmask DP.

### Algorithm

1. Compute net balances and collect all non-zero balances into `debts` of length `n`.
2. Initialize an array `dp` of size `2^n` filled with `0`.
3. For each `mask` from `1` to `(1 << n) - 1`:
   - Initialize `balanceSum = 0` and `best = 0`.
   - For each `i` from `0` to `n - 1`:
     - If bit `i` is set in `mask`, add `debts[i]` to `balanceSum` and update `best = max(best, dp[mask ^ (1 << i)])`.
   - Set `dp[mask] = best + (1 if balanceSum == 0 else 0)`.
4. Return `n - dp[(1 << n) - 1]`.

::tabs-start

```python
class Solution:
    def minTransfers(self, transactions: List[List[int]]) -> int:
        balance = collections.defaultdict(int)
        for frm, to, amount in transactions:
            balance[frm] += amount
            balance[to] -= amount

        debts = [amt for amt in balance.values() if amt != 0]
        n = len(debts)
        dp = [0] * (1 << n)

        for mask in range(1, 1 << n):
            balance_sum = 0
            best = 0
            for i in range(n):
                bit = 1 << i
                if mask & bit:
                    balance_sum += debts[i]
                    best = max(best, dp[mask ^ bit])
            dp[mask] = best + (1 if balance_sum == 0 else 0)

        return n - dp[(1 << n) - 1]
```

```java
class Solution {
    public int minTransfers(int[][] transactions) {
        Map<Integer, Integer> balance = new HashMap<>();
        for (int[] t : transactions) {
            balance.put(t[0], balance.getOrDefault(t[0], 0) + t[2]);
            balance.put(t[1], balance.getOrDefault(t[1], 0) - t[2]);
        }

        List<Integer> list = new ArrayList<>();
        for (int amt : balance.values()) {
            if (amt != 0) {
                list.add(amt);
            }
        }

        int n = list.size();
        int[] debts = new int[n];
        for (int i = 0; i < n; i++) {
            debts[i] = list.get(i);
        }

        int totalMasks = 1 << n;
        int[] dp = new int[totalMasks];

        for (int mask = 1; mask < totalMasks; mask++) {
            int balanceSum = 0;
            int best = 0;
            for (int i = 0; i < n; i++) {
                int bit = 1 << i;
                if ((mask & bit) != 0) {
                    balanceSum += debts[i];
                    best = Math.max(best, dp[mask ^ bit]);
                }
            }
            dp[mask] = best + (balanceSum == 0 ? 1 : 0);
        }

        return n - dp[totalMasks - 1];
    }
}
```

```cpp
class Solution {
public:
    int minTransfers(vector<vector<int>>& transactions) {
        unordered_map<int, int> balance;
        for (const auto& t : transactions) {
            balance[t[0]] += t[2];
            balance[t[1]] -= t[2];
        }

        vector<int> debts;
        for (const auto& [person, amt] : balance) {
            if (amt != 0) {
                debts.push_back(amt);
            }
        }

        int n = debts.size();
        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, 0);

        for (int mask = 1; mask < totalMasks; mask++) {
            int balanceSum = 0;
            int best = 0;
            for (int i = 0; i < n; i++) {
                int bit = 1 << i;
                if (mask & bit) {
                    balanceSum += debts[i];
                    best = max(best, dp[mask ^ bit]);
                }
            }
            dp[mask] = best + (balanceSum == 0 ? 1 : 0);
        }

        return n - dp[totalMasks - 1];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions) {
        const balance = new Map();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const totalMasks = 1 << n;
        const dp = new Array(totalMasks).fill(0);

        for (let mask = 1; mask < totalMasks; mask++) {
            let balanceSum = 0;
            let best = 0;
            for (let i = 0; i < n; i++) {
                const bit = 1 << i;
                if (mask & bit) {
                    balanceSum += debts[i];
                    best = Math.max(best, dp[mask ^ bit]);
                }
            }
            dp[mask] = best + (balanceSum === 0 ? 1 : 0);
        }

        return n - dp[totalMasks - 1];
    }
}
```

```csharp
public class Solution {
    public int MinTransfers(int[][] transactions) {
        Dictionary<int, int> balance = new Dictionary<int, int>();
        foreach (int[] t in transactions) {
            balance[t[0]] = balance.GetValueOrDefault(t[0], 0) + t[2];
            balance[t[1]] = balance.GetValueOrDefault(t[1], 0) - t[2];
        }

        List<int> list = new List<int>();
        foreach (int amt in balance.Values) {
            if (amt != 0) {
                list.Add(amt);
            }
        }

        int n = list.Count;
        int[] debts = list.ToArray();
        int totalMasks = 1 << n;
        int[] dp = new int[totalMasks];

        for (int mask = 1; mask < totalMasks; mask++) {
            int balanceSum = 0;
            int best = 0;
            for (int i = 0; i < n; i++) {
                int bit = 1 << i;
                if ((mask & bit) != 0) {
                    balanceSum += debts[i];
                    best = Math.Max(best, dp[mask ^ bit]);
                }
            }
            dp[mask] = best + (balanceSum == 0 ? 1 : 0);
        }

        return n - dp[totalMasks - 1];
    }
}
```

```go
func minTransfers(transactions [][]int) int {
    balance := make(map[int]int)
    for _, t := range transactions {
        balance[t[0]] += t[2]
        balance[t[1]] -= t[2]
    }

    debts := []int{}
    for _, amt := range balance {
        if amt != 0 {
            debts = append(debts, amt)
        }
    }

    n := len(debts)
    totalMasks := 1 << n
    dp := make([]int, totalMasks)

    for mask := 1; mask < totalMasks; mask++ {
        balanceSum := 0
        best := 0
        for i := 0; i < n; i++ {
            bit := 1 << i
            if mask&bit != 0 {
                balanceSum += debts[i]
                if dp[mask^bit] > best {
                    best = dp[mask^bit]
                }
            }
        }
        if balanceSum == 0 {
            dp[mask] = best + 1
        } else {
            dp[mask] = best
        }
    }

    return n - dp[totalMasks-1]
}
```

```kotlin
class Solution {
    fun minTransfers(transactions: Array<IntArray>): Int {
        val balance = mutableMapOf<Int, Int>()
        for (t in transactions) {
            balance[t[0]] = balance.getOrDefault(t[0], 0) + t[2]
            balance[t[1]] = balance.getOrDefault(t[1], 0) - t[2]
        }

        val debts = balance.values.filter { it != 0 }.toIntArray()
        val n = debts.size
        val totalMasks = 1 shl n
        val dp = IntArray(totalMasks)

        for (mask in 1 until totalMasks) {
            var balanceSum = 0
            var best = 0
            for (i in 0 until n) {
                val bit = 1 shl i
                if ((mask and bit) != 0) {
                    balanceSum += debts[i]
                    best = maxOf(best, dp[mask xor bit])
                }
            }
            dp[mask] = best + if (balanceSum == 0) 1 else 0
        }

        return n - dp[totalMasks - 1]
    }
}
```

```swift
class Solution {
    func minTransfers(_ transactions: [[Int]]) -> Int {
        var balance: [Int: Int] = [:]
        for t in transactions {
            balance[t[0], default: 0] += t[2]
            balance[t[1], default: 0] -= t[2]
        }

        let debts = balance.values.filter { $0 != 0 }
        let n = debts.count
        let totalMasks = 1 << n
        var dp = Array(repeating: 0, count: totalMasks)

        for mask in 1..<totalMasks {
            var balanceSum = 0
            var best = 0
            for i in 0..<n {
                let bit = 1 << i
                if (mask & bit) != 0 {
                    balanceSum += debts[i]
                    best = max(best, dp[mask ^ bit])
                }
            }
            dp[mask] = best + (balanceSum == 0 ? 1 : 0)
        }

        return n - dp[totalMasks - 1]
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn min_transfers(transactions: Vec<Vec<i32>>) -> i32 {
        let mut balance: HashMap<i32, i32> = HashMap::new();
        for t in &transactions {
            *balance.entry(t[0]).or_insert(0) += t[2];
            *balance.entry(t[1]).or_insert(0) -= t[2];
        }

        let debts: Vec<i32> = balance.values().copied().filter(|&x| x != 0).collect();
        let n = debts.len();
        let total_masks = 1usize << n;
        let mut dp = vec![0i32; total_masks];

        for mask in 1..total_masks {
            let mut balance_sum = 0;
            let mut best = 0;
            for i in 0..n {
                let bit = 1 << i;
                if (mask & bit) != 0 {
                    balance_sum += debts[i];
                    best = best.max(dp[mask ^ bit]);
                }
            }
            dp[mask] = best + if balance_sum == 0 { 1 } else { 0 };
        }

        (n as i32) - dp[total_masks - 1]
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} transactions
     * @return {number}
     */
    minTransfers(transactions: number[][]): number {
        const balance = new Map<number, number>();
        for (const [from, to, amount] of transactions) {
            balance.set(from, (balance.get(from) || 0) + amount);
            balance.set(to, (balance.get(to) || 0) - amount);
        }

        const debts: number[] = [];
        for (const amt of balance.values()) {
            if (amt !== 0) {
                debts.push(amt);
            }
        }

        const n = debts.length;
        const totalMasks = 1 << n;
        const dp: number[] = new Array(totalMasks).fill(0);

        for (let mask = 1; mask < totalMasks; mask++) {
            let balanceSum = 0;
            let best = 0;
            for (let i = 0; i < n; i++) {
                const bit = 1 << i;
                if (mask & bit) {
                    balanceSum += debts[i];
                    best = Math.max(best, dp[mask ^ bit]);
                }
            }
            dp[mask] = best + (balanceSum === 0 ? 1 : 0);
        }

        return n - dp[totalMasks - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(2^n)$

> Where $n$ is the number of people with a non-zero net balance ($n \le 12$).

---

## Common Pitfalls

### Forgetting to Filter Out Zero Balances

If you include people whose net balance is already `0` in `debts`, they inflate `n` (dramatically increasing `2^n` or `(n - 1)!`) and can corrupt zero-sum subset counts by creating artificial single-element zero-sum groups. Always strip all `0` entries before running backtracking or bitmask DP.

### Using Greedy Pairwise Matching

Greedily matching the largest creditor with the largest debtor does not always minimize the number of transactions. For example, given balances `[6, 5, -3, -3, -5]`, matching `6` with `-5` first forces `4` transactions, whereas partitioning into `{5, -5}` and `{6, -3, -3}` settles all debts in only `3` transactions. Exploring partitions via backtracking or bitmask DP is required to guarantee the minimum count.
