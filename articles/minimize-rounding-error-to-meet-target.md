## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Selecting optimal choices based on marginal cost changes
- **Dynamic Programming** - Solving subset-count optimization problems with state compression
- **Fixed-Point Integer Arithmetic** - Scaling decimal values to integers to avoid floating-point precision errors
- **Sorting & Counting Sort** - Ordering bounded integer keys in linear time

---

## 1. Dynamic Programming

### Intuition

Every price has exactly three decimal places, so multiplying each price by `1000` (removing the decimal point) converts it into an exact integer `v`, avoiding all floating-point rounding bugs. For each price, its floor is `v / 1000` and its fractional part in thousandths is `r = v % 1000`.

If we round every price down, the total integer sum is the sum of all floors, and we must round up exactly `need = target - sum(floors)` prices to hit `target`. A price with `r = 0` is already an integer and cannot increase the sum by rounding up, so `target` is reachable if and only if `0 <= need <= count(r > 0)`. For the remaining non-integer prices, we can use 1D dynamic programming where `dp[j]` tracks the minimum total error (in thousandths) achieved when exactly `j` prices among those processed so far are rounded up.

### Algorithm

1. Initialize `need = target` and an empty list `fractions`.
2. For each price string `p`:
    - Remove `"."` and parse it as an integer `v`.
    - Subtract `v / 1000` from `need`.
    - If `v % 1000 != 0`, append `v % 1000` to `fractions`.
3. If `need < 0` or `need > len(fractions)`, return `"-1"`.
4. Create an array `dp` of size `need + 1` initialized to a large sentinel `INF = 10^9`, with `dp[0] = 0`.
5. For each fractional part `r` at index `i` in `fractions`:
    - Iterate `j` backwards from `min(i + 1, need)` down to `0`:
        - Compute the cost of rounding down: `dp[j] + r`.
        - If `j > 0`, compute the cost of rounding up: `dp[j - 1] + (1000 - r)`.
        - Set `dp[j]` to the smaller of the two options.
6. Format `dp[need]` as `"{dp[need] / 1000}.{dp[need] % 1000:03d}"` and return it.

::tabs-start

```python
class Solution:
    def minimizeError(self, prices: List[str], target: int) -> str:
        need = target
        fractions = []
        for p in prices:
            v = int(p.replace(".", ""))
            need -= v // 1000
            if v % 1000 != 0:
                fractions.append(v % 1000)

        if need < 0 or need > len(fractions):
            return "-1"

        INF = 10**9
        dp = [INF] * (need + 1)
        dp[0] = 0

        for i, r in enumerate(fractions):
            limit = min(i + 1, need)
            for j in range(limit, -1, -1):
                best = dp[j] + r
                if j > 0 and dp[j - 1] + (1000 - r) < best:
                    best = dp[j - 1] + (1000 - r)
                dp[j] = best

        err = dp[need]
        return f"{err // 1000}.{err % 1000:03d}"
```

```java
public class Solution {
    public String minimizeError(String[] prices, int target) {
        int need = target;
        List<Integer> fractions = new ArrayList<>();
        for (String p : prices) {
            int v = Integer.parseInt(p.replace(".", ""));
            need -= v / 1000;
            if (v % 1000 != 0) {
                fractions.add(v % 1000);
            }
        }

        if (need < 0 || need > fractions.size()) {
            return "-1";
        }

        int INF = 1_000_000_000;
        int[] dp = new int[need + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;

        for (int i = 0; i < fractions.size(); i++) {
            int r = fractions.get(i);
            int limit = Math.min(i + 1, need);
            for (int j = limit; j >= 0; j--) {
                int best = dp[j] + r;
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        int err = dp[need];
        return String.format(Locale.ROOT, "%d.%03d", err / 1000, err % 1000);
    }
}
```

```cpp
class Solution {
public:
    string minimizeError(vector<string>& prices, int target) {
        int need = target;
        vector<int> fractions;
        for (string p : prices) {
            p.erase(p.find('.'), 1);
            int v = stoi(p);
            need -= v / 1000;
            if (v % 1000 != 0) {
                fractions.push_back(v % 1000);
            }
        }

        if (need < 0 || need > (int)fractions.size()) {
            return "-1";
        }

        const int INF = 1e9;
        vector<int> dp(need + 1, INF);
        dp[0] = 0;

        for (int i = 0; i < (int)fractions.size(); i++) {
            int r = fractions[i];
            int limit = min(i + 1, need);
            for (int j = limit; j >= 0; j--) {
                int best = dp[j] + r;
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        int err = dp[need];
        string tail = to_string(err % 1000);
        return to_string(err / 1000) + "." + string(3 - tail.size(), '0') + tail;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices, target) {
        let need = target;
        const fractions = [];
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            if (v % 1000 !== 0) {
                fractions.push(v % 1000);
            }
        }

        if (need < 0 || need > fractions.length) {
            return '-1';
        }

        const INF = 1e9;
        const dp = new Array(need + 1).fill(INF);
        dp[0] = 0;

        for (let i = 0; i < fractions.length; i++) {
            const r = fractions[i];
            const limit = Math.min(i + 1, need);
            for (let j = limit; j >= 0; j--) {
                let best = dp[j] + r;
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        const err = dp[need];
        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

```csharp
public class Solution {
    public string MinimizeError(string[] prices, int target) {
        int need = target;
        var fractions = new List<int>();
        foreach (string p in prices) {
            int v = int.Parse(p.Replace(".", ""));
            need -= v / 1000;
            if (v % 1000 != 0) {
                fractions.Add(v % 1000);
            }
        }

        if (need < 0 || need > fractions.Count) {
            return "-1";
        }

        int INF = 1_000_000_000;
        int[] dp = new int[need + 1];
        for (int j = 1; j <= need; j++) {
            dp[j] = INF;
        }

        for (int i = 0; i < fractions.Count; i++) {
            int r = fractions[i];
            int limit = Math.Min(i + 1, need);
            for (int j = limit; j >= 0; j--) {
                int best = dp[j] + r;
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        int err = dp[need];
        return (err / 1000) + "." + (err % 1000).ToString("D3");
    }
}
```

```go
func minimizeError(prices []string, target int) string {
    need := target
    fractions := []int{}
    for _, p := range prices {
        v, _ := strconv.Atoi(strings.ReplaceAll(p, ".", ""))
        need -= v / 1000
        if v%1000 != 0 {
            fractions = append(fractions, v%1000)
        }
    }

    if need < 0 || need > len(fractions) {
        return "-1"
    }

    const inf = 1000000000
    dp := make([]int, need+1)
    for i := 1; i <= need; i++ {
        dp[i] = inf
    }

    for i, r := range fractions {
        limit := i + 1
        if need < limit {
            limit = need
        }
        for j := limit; j >= 0; j-- {
            best := dp[j] + r
            if j > 0 && dp[j-1]+(1000-r) < best {
                best = dp[j-1] + (1000 - r)
            }
            dp[j] = best
        }
    }

    err := dp[need]
    return fmt.Sprintf("%d.%03d", err/1000, err%1000)
}
```

```kotlin
class Solution {
    fun minimizeError(prices: Array<String>, target: Int): String {
        var need = target
        val fractions = mutableListOf<Int>()
        for (p in prices) {
            val v = p.replace(".", "").toInt()
            need -= v / 1000
            if (v % 1000 != 0) {
                fractions.add(v % 1000)
            }
        }

        if (need < 0 || need > fractions.size) {
            return "-1"
        }

        val inf = 1_000_000_000
        val dp = IntArray(need + 1) { inf }
        dp[0] = 0

        for (i in fractions.indices) {
            val r = fractions[i]
            val limit = minOf(i + 1, need)
            for (j in limit downTo 0) {
                var best = dp[j] + r
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r)
                }
                dp[j] = best
            }
        }

        val err = dp[need]
        return "${err / 1000}." + (err % 1000).toString().padStart(3, '0')
    }
}
```

```swift
class Solution {
    func minimizeError(_ prices: [String], _ target: Int) -> String {
        var need = target
        var fractions = [Int]()
        for p in prices {
            let v = Int(p.replacingOccurrences(of: ".", with: ""))!
            need -= v / 1000
            if v % 1000 != 0 {
                fractions.append(v % 1000)
            }
        }

        if need < 0 || need > fractions.count {
            return "-1"
        }

        let inf = 1_000_000_000
        var dp = Array(repeating: inf, count: need + 1)
        dp[0] = 0

        for i in 0..<fractions.count {
            let r = fractions[i]
            let limit = min(i + 1, need)
            for j in stride(from: limit, through: 0, by: -1) {
                var best = dp[j] + r
                if j > 0 && dp[j - 1] + (1000 - r) < best {
                    best = dp[j - 1] + (1000 - r)
                }
                dp[j] = best
            }
        }

        let err = dp[need]
        return String(err / 1000) + "." + String(format: "%03d", err % 1000)
    }
}
```

```rust
impl Solution {
    pub fn minimize_error(prices: Vec<String>, target: i32) -> String {
        let mut need = target;
        let mut fractions = Vec::new();
        for p in prices {
            let v = p.replace('.', "").parse::<i32>().unwrap();
            need -= v / 1000;
            if v % 1000 != 0 {
                fractions.push(v % 1000);
            }
        }

        if need < 0 || need as usize > fractions.len() {
            return "-1".to_string();
        }

        let need = need as usize;
        let inf = 1_000_000_000;
        let mut dp = vec![inf; need + 1];
        dp[0] = 0;

        for (i, &r) in fractions.iter().enumerate() {
            let limit = (i + 1).min(need);
            for j in (0..=limit).rev() {
                let mut best = dp[j] + r;
                if j > 0 && dp[j - 1] + (1000 - r) < best {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        let err = dp[need];
        format!("{}.{:03}", err / 1000, err % 1000)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices: string[], target: number): string {
        let need = target;
        const fractions: number[] = [];
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            if (v % 1000 !== 0) {
                fractions.push(v % 1000);
            }
        }

        if (need < 0 || need > fractions.length) {
            return '-1';
        }

        const INF = 1e9;
        const dp: number[] = new Array(need + 1).fill(INF);
        dp[0] = 0;

        for (let i = 0; i < fractions.length; i++) {
            const r = fractions[i];
            const limit = Math.min(i + 1, need);
            for (let j = limit; j >= 0; j--) {
                let best = dp[j] + r;
                if (j > 0 && dp[j - 1] + (1000 - r) < best) {
                    best = dp[j - 1] + (1000 - r);
                }
                dp[j] = best;
            }
        }

        const err = dp[need];
        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the number of prices.

---

## 2. Greedy + Sorting

### Intuition

Start from the baseline where every price is rounded down, giving total error $\sum r_i$. Changing a single non-integer price from floor to ceiling increases the integer sum by `1` and changes the total error from `r` to `1000 - r`, which is a net change of `1000 - 2r`.

Because every round-up contributes the exact same `+1` to the sum, we minimize the total error by choosing the `need` prices with the smallest `1000 - 2r`—equivalently, the `need` prices with the **largest** fractional parts `r`. Sorting `fractions` in descending order immediately identifies which prices to round up.

### Algorithm

1. Initialize `need = target`, `err = 0`, and an empty list `fractions`.
2. For each price string `p`:
    - Parse `v` as the integer formed by removing `"."`.
    - Subtract `v / 1000` from `need`.
    - Let `r = v % 1000`. If `r != 0`, append `r` to `fractions` and add `r` to `err`.
3. If `need < 0` or `need > len(fractions)`, return `"-1"`.
4. Sort `fractions` in descending order.
5. For `i` from `0` to `need - 1`, add `1000 - 2 * fractions[i]` to `err`.
6. Format `err` as a decimal string with three fractional digits and return it.

::tabs-start

```python
class Solution:
    def minimizeError(self, prices: List[str], target: int) -> str:
        need = target
        err = 0
        fractions = []
        for p in prices:
            v = int(p.replace(".", ""))
            need -= v // 1000
            r = v % 1000
            if r != 0:
                fractions.append(r)
                err += r

        if need < 0 or need > len(fractions):
            return "-1"

        fractions.sort(reverse=True)
        for i in range(need):
            err += 1000 - 2 * fractions[i]

        return f"{err // 1000}.{err % 1000:03d}"
```

```java
public class Solution {
    public String minimizeError(String[] prices, int target) {
        int need = target;
        int err = 0;
        List<Integer> fractions = new ArrayList<>();
        for (String p : prices) {
            int v = Integer.parseInt(p.replace(".", ""));
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                fractions.add(r);
                err += r;
            }
        }

        if (need < 0 || need > fractions.size()) {
            return "-1";
        }

        fractions.sort(Collections.reverseOrder());
        for (int i = 0; i < need; i++) {
            err += 1000 - 2 * fractions.get(i);
        }

        return String.format(Locale.ROOT, "%d.%03d", err / 1000, err % 1000);
    }
}
```

```cpp
class Solution {
public:
    string minimizeError(vector<string>& prices, int target) {
        int need = target;
        int err = 0;
        vector<int> fractions;
        for (string p : prices) {
            p.erase(p.find('.'), 1);
            int v = stoi(p);
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                fractions.push_back(r);
                err += r;
            }
        }

        if (need < 0 || need > (int)fractions.size()) {
            return "-1";
        }

        sort(fractions.rbegin(), fractions.rend());
        for (int i = 0; i < need; i++) {
            err += 1000 - 2 * fractions[i];
        }

        string tail = to_string(err % 1000);
        return to_string(err / 1000) + "." + string(3 - tail.size(), '0') + tail;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices, target) {
        let need = target;
        let err = 0;
        const fractions = [];
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            const r = v % 1000;
            if (r !== 0) {
                fractions.push(r);
                err += r;
            }
        }

        if (need < 0 || need > fractions.length) {
            return '-1';
        }

        fractions.sort((a, b) => b - a);
        for (let i = 0; i < need; i++) {
            err += 1000 - 2 * fractions[i];
        }

        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

```csharp
public class Solution {
    public string MinimizeError(string[] prices, int target) {
        int need = target;
        int err = 0;
        var fractions = new List<int>();
        foreach (string p in prices) {
            int v = int.Parse(p.Replace(".", ""));
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                fractions.Add(r);
                err += r;
            }
        }

        if (need < 0 || need > fractions.Count) {
            return "-1";
        }

        fractions.Sort((a, b) => b.CompareTo(a));
        for (int i = 0; i < need; i++) {
            err += 1000 - 2 * fractions[i];
        }

        return (err / 1000) + "." + (err % 1000).ToString("D3");
    }
}
```

```go
func minimizeError(prices []string, target int) string {
    need := target
    err := 0
    fractions := []int{}
    for _, p := range prices {
        v, _ := strconv.Atoi(strings.ReplaceAll(p, ".", ""))
        need -= v / 1000
        r := v % 1000
        if r != 0 {
            fractions = append(fractions, r)
            err += r
        }
    }

    if need < 0 || need > len(fractions) {
        return "-1"
    }

    sort.Ints(fractions)
    n := len(fractions)
    for i := 0; i < need; i++ {
        err += 1000 - 2*fractions[n-1-i]
    }

    return fmt.Sprintf("%d.%03d", err/1000, err%1000)
}
```

```kotlin
class Solution {
    fun minimizeError(prices: Array<String>, target: Int): String {
        var need = target
        var err = 0
        val fractions = mutableListOf<Int>()
        for (p in prices) {
            val v = p.replace(".", "").toInt()
            need -= v / 1000
            val r = v % 1000
            if (r != 0) {
                fractions.add(r)
                err += r
            }
        }

        if (need < 0 || need > fractions.size) {
            return "-1"
        }

        fractions.sortDescending()
        for (i in 0 until need) {
            err += 1000 - 2 * fractions[i]
        }

        return "${err / 1000}." + (err % 1000).toString().padStart(3, '0')
    }
}
```

```swift
class Solution {
    func minimizeError(_ prices: [String], _ target: Int) -> String {
        var need = target
        var err = 0
        var fractions = [Int]()
        for p in prices {
            let v = Int(p.replacingOccurrences(of: ".", with: ""))!
            need -= v / 1000
            let r = v % 1000
            if r != 0 {
                fractions.append(r)
                err += r
            }
        }

        if need < 0 || need > fractions.count {
            return "-1"
        }

        fractions.sort(by: >)
        for i in 0..<need {
            err += 1000 - 2 * fractions[i]
        }

        return String(err / 1000) + "." + String(format: "%03d", err % 1000)
    }
}
```

```rust
impl Solution {
    pub fn minimize_error(prices: Vec<String>, target: i32) -> String {
        let mut need = target;
        let mut err = 0;
        let mut fractions = Vec::new();
        for p in prices {
            let v = p.replace('.', "").parse::<i32>().unwrap();
            need -= v / 1000;
            let r = v % 1000;
            if r != 0 {
                fractions.push(r);
                err += r;
            }
        }

        if need < 0 || need as usize > fractions.len() {
            return "-1".to_string();
        }

        fractions.sort_unstable_by(|a, b| b.cmp(a));
        for &r in fractions.iter().take(need as usize) {
            err += 1000 - 2 * r;
        }

        format!("{}.{:03}", err / 1000, err % 1000)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices: string[], target: number): string {
        let need = target;
        let err = 0;
        const fractions: number[] = [];
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            const r = v % 1000;
            if (r !== 0) {
                fractions.push(r);
                err += r;
            }
        }

        if (need < 0 || need > fractions.length) {
            return '-1';
        }

        fractions.sort((a, b) => b - a);
        for (let i = 0; i < need; i++) {
            err += 1000 - 2 * fractions[i];
        }

        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the number of prices.

---

## 3. Greedy + Counting Sort

### Intuition

Every non-zero fractional part `r` lies strictly in the fixed integer range `1` through `999`. Instead of sorting `fractions` with a comparison sort, we can record the frequency of each fractional value in a bucket array of size `1000`.

Sweeping the buckets from `999` down to `1` lets us greedily assign the largest fractional parts to be rounded up until `need` reaches `0`, and round all remaining prices down in linear time.

### Algorithm

1. Initialize `need = target`, `nonZero = 0`, and a frequency array `count` of size `1000` filled with `0`.
2. For each price string `p`:
    - Parse `v` as the integer formed by removing `"."`.
    - Subtract `v / 1000` from `need`.
    - Let `r = v % 1000`. If `r != 0`, increment `count[r]` and `nonZero`.
3. If `need < 0` or `need > nonZero`, return `"-1"`.
4. Initialize `err = 0`. For `r` from `999` down to `1`:
    - If `count[r] == 0`, continue.
    - Let `take = min(need, count[r])` be how many of these prices we round up.
    - Add `take * (1000 - r) + (count[r] - take) * r` to `err`.
    - Subtract `take` from `need`.
5. Format `err` as a decimal string with three fractional digits and return it.

::tabs-start

```python
class Solution:
    def minimizeError(self, prices: List[str], target: int) -> str:
        need = target
        non_zero = 0
        count = [0] * 1000
        for p in prices:
            v = int(p.replace(".", ""))
            need -= v // 1000
            r = v % 1000
            if r != 0:
                count[r] += 1
                non_zero += 1

        if need < 0 or need > non_zero:
            return "-1"

        err = 0
        for r in range(999, 0, -1):
            if count[r] == 0:
                continue
            take = min(need, count[r])
            err += take * (1000 - r) + (count[r] - take) * r
            need -= take

        return f"{err // 1000}.{err % 1000:03d}"
```

```java
public class Solution {
    public String minimizeError(String[] prices, int target) {
        int need = target;
        int nonZero = 0;
        int[] count = new int[1000];
        for (String p : prices) {
            int v = Integer.parseInt(p.replace(".", ""));
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                count[r]++;
                nonZero++;
            }
        }

        if (need < 0 || need > nonZero) {
            return "-1";
        }

        int err = 0;
        for (int r = 999; r >= 1; r--) {
            if (count[r] == 0) continue;
            int take = Math.min(need, count[r]);
            err += take * (1000 - r) + (count[r] - take) * r;
            need -= take;
        }

        return String.format(Locale.ROOT, "%d.%03d", err / 1000, err % 1000);
    }
}
```

```cpp
class Solution {
public:
    string minimizeError(vector<string>& prices, int target) {
        int need = target;
        int nonZero = 0;
        int count[1000] = {0};
        for (string p : prices) {
            p.erase(p.find('.'), 1);
            int v = stoi(p);
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                count[r]++;
                nonZero++;
            }
        }

        if (need < 0 || need > nonZero) {
            return "-1";
        }

        int err = 0;
        for (int r = 999; r >= 1; r--) {
            if (count[r] == 0) continue;
            int take = min(need, count[r]);
            err += take * (1000 - r) + (count[r] - take) * r;
            need -= take;
        }

        string tail = to_string(err % 1000);
        return to_string(err / 1000) + "." + string(3 - tail.size(), '0') + tail;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices, target) {
        let need = target;
        let nonZero = 0;
        const count = new Array(1000).fill(0);
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            const r = v % 1000;
            if (r !== 0) {
                count[r]++;
                nonZero++;
            }
        }

        if (need < 0 || need > nonZero) {
            return '-1';
        }

        let err = 0;
        for (let r = 999; r >= 1; r--) {
            if (count[r] === 0) continue;
            const take = Math.min(need, count[r]);
            err += take * (1000 - r) + (count[r] - take) * r;
            need -= take;
        }

        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

```csharp
public class Solution {
    public string MinimizeError(string[] prices, int target) {
        int need = target;
        int nonZero = 0;
        int[] count = new int[1000];
        foreach (string p in prices) {
            int v = int.Parse(p.Replace(".", ""));
            need -= v / 1000;
            int r = v % 1000;
            if (r != 0) {
                count[r]++;
                nonZero++;
            }
        }

        if (need < 0 || need > nonZero) {
            return "-1";
        }

        int err = 0;
        for (int r = 999; r >= 1; r--) {
            if (count[r] == 0) continue;
            int take = Math.Min(need, count[r]);
            err += take * (1000 - r) + (count[r] - take) * r;
            need -= take;
        }

        return (err / 1000) + "." + (err % 1000).ToString("D3");
    }
}
```

```go
func minimizeError(prices []string, target int) string {
    need := target
    nonZero := 0
    var count [1000]int
    for _, p := range prices {
        v, _ := strconv.Atoi(strings.ReplaceAll(p, ".", ""))
        need -= v / 1000
        r := v % 1000
        if r != 0 {
            count[r]++
            nonZero++
        }
    }

    if need < 0 || need > nonZero {
        return "-1"
    }

    err := 0
    for r := 999; r >= 1; r-- {
        if count[r] == 0 {
            continue
        }
        take := count[r]
        if need < take {
            take = need
        }
        err += take*(1000-r) + (count[r]-take)*r
        need -= take
    }

    return fmt.Sprintf("%d.%03d", err/1000, err%1000)
}
```

```kotlin
class Solution {
    fun minimizeError(prices: Array<String>, target: Int): String {
        var need = target
        var nonZero = 0
        val count = IntArray(1000)
        for (p in prices) {
            val v = p.replace(".", "").toInt()
            need -= v / 1000
            val r = v % 1000
            if (r != 0) {
                count[r]++
                nonZero++
            }
        }

        if (need < 0 || need > nonZero) {
            return "-1"
        }

        var err = 0
        for (r in 999 downTo 1) {
            if (count[r] == 0) continue
            val take = minOf(need, count[r])
            err += take * (1000 - r) + (count[r] - take) * r
            need -= take
        }

        return "${err / 1000}." + (err % 1000).toString().padStart(3, '0')
    }
}
```

```swift
class Solution {
    func minimizeError(_ prices: [String], _ target: Int) -> String {
        var need = target
        var nonZero = 0
        var count = Array(repeating: 0, count: 1000)
        for p in prices {
            let v = Int(p.replacingOccurrences(of: ".", with: ""))!
            need -= v / 1000
            let r = v % 1000
            if r != 0 {
                count[r] += 1
                nonZero += 1
            }
        }

        if need < 0 || need > nonZero {
            return "-1"
        }

        var err = 0
        for r in stride(from: 999, through: 1, by: -1) {
            if count[r] == 0 { continue }
            let take = min(need, count[r])
            err += take * (1000 - r) + (count[r] - take) * r
            need -= take
        }

        return String(err / 1000) + "." + String(format: "%03d", err % 1000)
    }
}
```

```rust
impl Solution {
    pub fn minimize_error(prices: Vec<String>, target: i32) -> String {
        let mut need = target;
        let mut non_zero = 0;
        let mut count = [0i32; 1000];
        for p in prices {
            let v = p.replace('.', "").parse::<i32>().unwrap();
            need -= v / 1000;
            let r = (v % 1000) as usize;
            if r != 0 {
                count[r] += 1;
                non_zero += 1;
            }
        }

        if need < 0 || need > non_zero {
            return "-1".to_string();
        }

        let mut err = 0;
        for r in (1..1000).rev() {
            if count[r] == 0 {
                continue;
            }
            let take = need.min(count[r]);
            err += take * (1000 - r as i32) + (count[r] - take) * r as i32;
            need -= take;
        }

        format!("{}.{:03}", err / 1000, err % 1000)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string[]} prices
     * @param {number} target
     * @return {string}
     */
    minimizeError(prices: string[], target: number): string {
        let need = target;
        let nonZero = 0;
        const count: number[] = new Array(1000).fill(0);
        for (const p of prices) {
            const v = Number(p.replace('.', ''));
            need -= Math.floor(v / 1000);
            const r = v % 1000;
            if (r !== 0) {
                count[r]++;
                nonZero++;
            }
        }

        if (need < 0 || need > nonZero) {
            return '-1';
        }

        let err = 0;
        for (let r = 999; r >= 1; r--) {
            if (count[r] === 0) continue;
            const take = Math.min(need, count[r]);
            err += take * (1000 - r) + (count[r] - take) * r;
            need -= take;
        }

        return (
            Math.floor(err / 1000) +
            '.' +
            String(err % 1000).padStart(3, '0')
        );
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M)$
- Space complexity: $O(M)$

> Where $n$ is the number of prices and $M = 1000$ is the number of possible three-decimal fractional values.

---

## Common Pitfalls

### Allowing Exact Integers to Round Up

A price such as `"2.000"` has the same floor and ceiling (`2`), so it cannot contribute `+1` toward `target`. Counting exact integers in the maximum reachable sum causes false positives instead of returning `"-1"`.

### Floating-Point Precision Drift

Summing `float` or `double` errors directly across up to 500 prices can accumulate binary representation errors (such as `0.9999999999999999`) and occasionally format the last digit off by `0.001`. Scaling prices by `1000` into exact integers eliminates precision drift completely.

### Missing Leading Zeros When Formatting Output

When formatting the integer thousandths `err` back into a string, the fractional part `err % 1000` must always be zero-padded to three digits. Forgetting padding turns `"1.005"` into `"1.5"` or `"1.05"`.
