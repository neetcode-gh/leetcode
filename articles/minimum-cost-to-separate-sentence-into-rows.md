## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming (1D)** - Breaking a sequence optimization problem into overlapping suffix subproblems
- **Memoization & Tabulation** - Implementing both top-down recursive caching and bottom-up iterative DP
- **String Splitting** - Extracting word lengths from a space-separated sentence

---

## 1. Dynamic Programming (Top-Down)

### Intuition

Only the length of each word matters when deciding where line breaks occur. After splitting `sentence` into an array `lengths` of `n` word lengths, any valid arrangement places some contiguous prefix of the remaining words on the current row and recursively arranges the rest.

If we are currently starting a new row at word index `i`, we try extending this row through indices `j = i, i + 1, ...` while the total row length (sum of word lengths plus one space between adjacent words) stays at most `k`. If `j` reaches the last word `n - 1`, this row is the final row and contributes `0` cost; otherwise, ending the row at `j` costs `(k - used)^2` plus the minimum cost for the suffix starting at `j + 1`. Since many line-break choices lead to the same starting word index `i`, we memoize the minimum cost for each `i`.

### Algorithm

1. Split `sentence` by spaces and record the length of each word in an array `lengths` of size `n`.
2. Initialize a `memo` array of size `n` with `-1` to cache computed suffix results.
3. Define `dfs(i)` to return the minimum cost to arrange words from index `i` to `n - 1`:
   - If `memo[i] != -1`, return `memo[i]`.
   - Set `used = -1` (so adding `lengths[j] + 1` accounts for the space before every word except the first) and `best = INF`.
   - Iterate `j` from `i` to `n - 1`:
     - Update `used += lengths[j] + 1`. If `used > k`, break out of the loop.
     - If `j == n - 1`, the remaining words fit on the last row with cost `0`, so set `best = 0` and break.
     - Otherwise, compute `cost = (k - used) * (k - used) + dfs(j + 1)` and update `best = min(best, cost)`.
   - Store and return `memo[i] = best`.
4. Return `dfs(0)`.

::tabs-start

```python
class Solution:
    def minimumCost(self, sentence: str, k: int) -> int:
        import sys
        lengths = [len(word) for word in sentence.split()]
        n = len(lengths)
        sys.setrecursionlimit(max(10000, n + 100))
        memo = [-1] * n

        def dfs(i: int) -> int:
            if memo[i] != -1:
                return memo[i]

            used = -1
            best = 10**9
            for j in range(i, n):
                used += lengths[j] + 1
                if used > k:
                    break
                if j == n - 1:
                    best = 0
                    break
                cost = (k - used) * (k - used) + dfs(j + 1)
                if cost < best:
                    best = cost

            memo[i] = best
            return best

        return dfs(0)
```

```java
class Solution {
    public int minimumCost(String sentence, int k) {
        String[] words = sentence.split(" ");
        int n = words.length;
        int[] lengths = new int[n];
        for (int i = 0; i < n; i++) {
            lengths[i] = words[i].length();
        }
        int[] memo = new int[n];
        Arrays.fill(memo, -1);
        return dfs(0, lengths, k, memo);
    }

    private int dfs(int i, int[] lengths, int k, int[] memo) {
        if (memo[i] != -1) {
            return memo[i];
        }

        int n = lengths.length;
        int used = -1;
        int best = 1_000_000_000;
        for (int j = i; j < n; j++) {
            used += lengths[j] + 1;
            if (used > k) {
                break;
            }
            if (j == n - 1) {
                best = 0;
                break;
            }
            int cost = (k - used) * (k - used) + dfs(j + 1, lengths, k, memo);
            best = Math.min(best, cost);
        }

        return memo[i] = best;
    }
}
```

```cpp
class Solution {
public:
    int minimumCost(string sentence, int k) {
        istringstream stream(sentence);
        string word;
        vector<int> lengths;
        while (stream >> word) {
            lengths.push_back(word.size());
        }
        int n = lengths.size();
        vector<int> memo(n, -1);
        return dfs(0, lengths, k, memo);
    }

private:
    int dfs(int i, const vector<int>& lengths, int k, vector<int>& memo) {
        if (memo[i] != -1) {
            return memo[i];
        }

        int n = lengths.size();
        int used = -1;
        int best = 1000000000;
        for (int j = i; j < n; j++) {
            used += lengths[j] + 1;
            if (used > k) {
                break;
            }
            if (j == n - 1) {
                best = 0;
                break;
            }
            int cost = (k - used) * (k - used) + dfs(j + 1, lengths, k, memo);
            best = min(best, cost);
        }

        return memo[i] = best;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} sentence
     * @param {number} k
     * @return {number}
     */
    minimumCost(sentence, k) {
        const lengths = sentence.split(' ').map((w) => w.length);
        const n = lengths.length;
        const memo = new Array(n).fill(-1);

        const dfs = (i) => {
            if (memo[i] !== -1) {
                return memo[i];
            }

            let used = -1;
            let best = 1e9;
            for (let j = i; j < n; j++) {
                used += lengths[j] + 1;
                if (used > k) {
                    break;
                }
                if (j === n - 1) {
                    best = 0;
                    break;
                }
                const cost = (k - used) * (k - used) + dfs(j + 1);
                if (cost < best) {
                    best = cost;
                }
            }

            memo[i] = best;
            return best;
        };

        return dfs(0);
    }
}
```

```csharp
public class Solution {
    public int MinimumCost(string sentence, int k) {
        string[] words = sentence.Split(' ');
        int n = words.Length;
        int[] lengths = new int[n];
        for (int i = 0; i < n; i++) {
            lengths[i] = words[i].Length;
        }
        int[] memo = new int[n];
        Array.Fill(memo, -1);
        return Dfs(0, lengths, k, memo);
    }

    private int Dfs(int i, int[] lengths, int k, int[] memo) {
        if (memo[i] != -1) {
            return memo[i];
        }

        int n = lengths.Length;
        int used = -1;
        int best = 1_000_000_000;
        for (int j = i; j < n; j++) {
            used += lengths[j] + 1;
            if (used > k) {
                break;
            }
            if (j == n - 1) {
                best = 0;
                break;
            }
            int cost = (k - used) * (k - used) + Dfs(j + 1, lengths, k, memo);
            best = Math.Min(best, cost);
        }

        memo[i] = best;
        return best;
    }
}
```

```go
func minimumCost(sentence string, k int) int {
    words := strings.Fields(sentence)
    n := len(words)
    lengths := make([]int, n)
    for i, w := range words {
        lengths[i] = len(w)
    }

    memo := make([]int, n)
    for i := range memo {
        memo[i] = -1
    }

    var dfs func(i int) int
    dfs = func(i int) int {
        if memo[i] != -1 {
            return memo[i]
        }

        used := -1
        best := 1000000000
        for j := i; j < n; j++ {
            used += lengths[j] + 1
            if used > k {
                break
            }
            if j == n-1 {
                best = 0
                break
            }
            cost := (k-used)*(k-used) + dfs(j+1)
            if cost < best {
                best = cost
            }
        }

        memo[i] = best
        return best
    }

    return dfs(0)
}
```

```kotlin
class Solution {
    fun minimumCost(sentence: String, k: Int): Int {
        val lengths = sentence.split(" ").map { it.length }
        val n = lengths.size
        val memo = IntArray(n) { -1 }

        fun dfs(i: Int): Int {
            if (memo[i] != -1) {
                return memo[i]
            }

            var used = -1
            var best = 1_000_000_000
            for (j in i until n) {
                used += lengths[j] + 1
                if (used > k) {
                    break
                }
                if (j == n - 1) {
                    best = 0
                    break
                }
                val cost = (k - used) * (k - used) + dfs(j + 1)
                if (cost < best) {
                    best = cost
                }
            }

            memo[i] = best
            return best
        }

        return dfs(0)
    }
}
```

```swift
class Solution {
    func minimumCost(_ sentence: String, _ k: Int) -> Int {
        let words = sentence.split(separator: " ")
        let lengths = words.map { $0.count }
        let n = lengths.count
        var memo = Array(repeating: -1, count: n)

        func dfs(_ i: Int) -> Int {
            if memo[i] != -1 {
                return memo[i]
            }

            var used = -1
            var best = 1_000_000_000
            for j in i..<n {
                used += lengths[j] + 1
                if used > k {
                    break
                }
                if j == n - 1 {
                    best = 0
                    break
                }
                let cost = (k - used) * (k - used) + dfs(j + 1)
                if cost < best {
                    best = cost
                }
            }

            memo[i] = best
            return best
        }

        return dfs(0)
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(sentence: String, k: i32) -> i32 {
        let lengths: Vec<i32> = sentence
            .split_whitespace()
            .map(|w| w.len() as i32)
            .collect();
        let n = lengths.len();
        let mut memo = vec![-1; n];

        fn dfs(i: usize, lengths: &[i32], k: i32, memo: &mut [i32]) -> i32 {
            if memo[i] != -1 {
                return memo[i];
            }

            let n = lengths.len();
            let mut used = -1;
            let mut best = 1_000_000_000;
            for j in i..n {
                used += lengths[j] + 1;
                if used > k {
                    break;
                }
                if j == n - 1 {
                    best = 0;
                    break;
                }
                let cost = (k - used) * (k - used) + dfs(j + 1, lengths, k, memo);
                best = best.min(cost);
            }

            memo[i] = best;
            best
        }

        dfs(0, &lengths, k, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} sentence
     * @param {number} k
     * @return {number}
     */
    minimumCost(sentence: string, k: number): number {
        const lengths = sentence.split(' ').map((w) => w.length);
        const n = lengths.length;
        const memo: number[] = new Array(n).fill(-1);

        const dfs = (i: number): number => {
            if (memo[i] !== -1) {
                return memo[i];
            }

            let used = -1;
            let best = 1e9;
            for (let j = i; j < n; j++) {
                used += lengths[j] + 1;
                if (used > k) {
                    break;
                }
                if (j === n - 1) {
                    best = 0;
                    break;
                }
                const cost = (k - used) * (k - used) + dfs(j + 1);
                if (cost < best) {
                    best = cost;
                }
            }

            memo[i] = best;
            return best;
        };

        return dfs(0);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L + n \cdot \min(n, k))$
- Space complexity: $O(L)$

> Where $L$ is the length of `sentence`, $n$ is the number of words, and $k$ is the maximum row length. Each of the $n$ states scans at most $\min(n, (k + 1) / 2)$ words before exceeding $k$, and splitting the sentence takes $O(L)$ time and space.

---

## 2. Dynamic Programming (Bottom-Up)

### Intuition

Notice that `dfs(i)` only depends on larger indices `j + 1 > i`. By computing the DP table from right to left (`i = n - 1` down to `0`), we eliminate recursion overhead and stack usage completely.

Let `dp[i]` be the minimum cost to format the suffix of words `i..n - 1`. When filling `dp[i]`, we greedily scan words `j = i, i + 1, ...` into the current row until adding the next word would exceed `k`. Whenever `j == n - 1`, all remaining words fit on the final free row, so `dp[i] = 0`; otherwise we relax `dp[i]` with `(k - used)^2 + dp[j + 1]`.

### Algorithm

1. Split `sentence` into word lengths `lengths` of size `n`.
2. Create an integer array `dp` of size `n + 1` with `dp[n] = 0`.
3. Loop `i` from `n - 1` down to `0`:
   - Initialize `used = -1` and `dp[i] = INF`.
   - Loop `j` from `i` to `n - 1`:
     - Update `used += lengths[j] + 1`. If `used > k`, break.
     - If `j == n - 1`, set `dp[i] = 0` and break (this row is the last row).
     - Otherwise, update `dp[i] = min(dp[i], (k - used) * (k - used) + dp[j + 1])`.
4. Return `dp[0]`.

::tabs-start

```python
class Solution:
    def minimumCost(self, sentence: str, k: int) -> int:
        lengths = [len(word) for word in sentence.split()]
        n = len(lengths)
        dp = [0] * (n + 1)

        for i in range(n - 1, -1, -1):
            used = -1
            dp[i] = 10**9
            for j in range(i, n):
                used += lengths[j] + 1
                if used > k:
                    break
                if j == n - 1:
                    dp[i] = 0
                    break
                cost = (k - used) * (k - used) + dp[j + 1]
                if cost < dp[i]:
                    dp[i] = cost

        return dp[0]
```

```java
class Solution {
    public int minimumCost(String sentence, int k) {
        String[] words = sentence.split(" ");
        int n = words.length;
        int[] dp = new int[n + 1];

        for (int i = n - 1; i >= 0; i--) {
            int used = -1;
            dp[i] = 1_000_000_000;
            for (int j = i; j < n; j++) {
                used += words[j].length() + 1;
                if (used > k) {
                    break;
                }
                if (j == n - 1) {
                    dp[i] = 0;
                    break;
                }
                int cost = (k - used) * (k - used) + dp[j + 1];
                dp[i] = Math.min(dp[i], cost);
            }
        }

        return dp[0];
    }
}
```

```cpp
class Solution {
public:
    int minimumCost(string sentence, int k) {
        istringstream stream(sentence);
        string word;
        vector<int> lengths;
        while (stream >> word) {
            lengths.push_back(word.size());
        }
        int n = lengths.size();
        vector<int> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; i--) {
            int used = -1;
            dp[i] = 1000000000;
            for (int j = i; j < n; j++) {
                used += lengths[j] + 1;
                if (used > k) {
                    break;
                }
                if (j == n - 1) {
                    dp[i] = 0;
                    break;
                }
                int cost = (k - used) * (k - used) + dp[j + 1];
                dp[i] = min(dp[i], cost);
            }
        }

        return dp[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} sentence
     * @param {number} k
     * @return {number}
     */
    minimumCost(sentence, k) {
        const lengths = sentence.split(' ').map((w) => w.length);
        const n = lengths.length;
        const dp = new Array(n + 1).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            let used = -1;
            dp[i] = 1e9;
            for (let j = i; j < n; j++) {
                used += lengths[j] + 1;
                if (used > k) {
                    break;
                }
                if (j === n - 1) {
                    dp[i] = 0;
                    break;
                }
                const cost = (k - used) * (k - used) + dp[j + 1];
                if (cost < dp[i]) {
                    dp[i] = cost;
                }
            }
        }

        return dp[0];
    }
}
```

```csharp
public class Solution {
    public int MinimumCost(string sentence, int k) {
        string[] words = sentence.Split(' ');
        int n = words.Length;
        int[] dp = new int[n + 1];

        for (int i = n - 1; i >= 0; i--) {
            int used = -1;
            dp[i] = 1_000_000_000;
            for (int j = i; j < n; j++) {
                used += words[j].Length + 1;
                if (used > k) {
                    break;
                }
                if (j == n - 1) {
                    dp[i] = 0;
                    break;
                }
                int cost = (k - used) * (k - used) + dp[j + 1];
                dp[i] = Math.Min(dp[i], cost);
            }
        }

        return dp[0];
    }
}
```

```go
func minimumCost(sentence string, k int) int {
    words := strings.Fields(sentence)
    n := len(words)
    dp := make([]int, n+1)

    for i := n - 1; i >= 0; i-- {
        used := -1
        dp[i] = 1000000000
        for j := i; j < n; j++ {
            used += len(words[j]) + 1
            if used > k {
                break
            }
            if j == n-1 {
                dp[i] = 0
                break
            }
            cost := (k-used)*(k-used) + dp[j+1]
            if cost < dp[i] {
                dp[i] = cost
            }
        }
    }

    return dp[0]
}
```

```kotlin
class Solution {
    fun minimumCost(sentence: String, k: Int): Int {
        val lengths = sentence.split(" ").map { it.length }
        val n = lengths.size
        val dp = IntArray(n + 1)

        for (i in n - 1 downTo 0) {
            var used = -1
            dp[i] = 1_000_000_000
            for (j in i until n) {
                used += lengths[j] + 1
                if (used > k) {
                    break
                }
                if (j == n - 1) {
                    dp[i] = 0
                    break
                }
                val cost = (k - used) * (k - used) + dp[j + 1]
                if (cost < dp[i]) {
                    dp[i] = cost
                }
            }
        }

        return dp[0]
    }
}
```

```swift
class Solution {
    func minimumCost(_ sentence: String, _ k: Int) -> Int {
        let words = sentence.split(separator: " ")
        let lengths = words.map { $0.count }
        let n = lengths.count
        var dp = Array(repeating: 0, count: n + 1)

        for i in stride(from: n - 1, through: 0, by: -1) {
            var used = -1
            dp[i] = 1_000_000_000
            for j in i..<n {
                used += lengths[j] + 1
                if used > k {
                    break
                }
                if j == n - 1 {
                    dp[i] = 0
                    break
                }
                let cost = (k - used) * (k - used) + dp[j + 1]
                if cost < dp[i] {
                    dp[i] = cost
                }
            }
        }

        return dp[0]
    }
}
```

```rust
impl Solution {
    pub fn minimum_cost(sentence: String, k: i32) -> i32 {
        let lengths: Vec<i32> = sentence
            .split_whitespace()
            .map(|w| w.len() as i32)
            .collect();
        let n = lengths.len();
        let mut dp = vec![0; n + 1];

        for i in (0..n).rev() {
            let mut used = -1;
            dp[i] = 1_000_000_000;
            for j in i..n {
                used += lengths[j] + 1;
                if used > k {
                    break;
                }
                if j == n - 1 {
                    dp[i] = 0;
                    break;
                }
                let cost = (k - used) * (k - used) + dp[j + 1];
                dp[i] = dp[i].min(cost);
            }
        }

        dp[0]
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} sentence
     * @param {number} k
     * @return {number}
     */
    minimumCost(sentence: string, k: number): number {
        const lengths = sentence.split(' ').map((w) => w.length);
        const n = lengths.length;
        const dp: number[] = new Array(n + 1).fill(0);

        for (let i = n - 1; i >= 0; i--) {
            let used = -1;
            dp[i] = 1e9;
            for (let j = i; j < n; j++) {
                used += lengths[j] + 1;
                if (used > k) {
                    break;
                }
                if (j === n - 1) {
                    dp[i] = 0;
                    break;
                }
                const cost = (k - used) * (k - used) + dp[j + 1];
                if (cost < dp[i]) {
                    dp[i] = cost;
                }
            }
        }

        return dp[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L + n \cdot \min(n, k))$
- Space complexity: $O(L)$

> Where $L$ is the length of `sentence`, $n$ is the number of words, and $k$ is the maximum row length. The DP array itself uses $O(n)$ space, while splitting `sentence` into words uses $O(L)$ space.

---

## Common Pitfalls

### Charging Cost for the Last Row

A common mistake is applying `(k - used)^2` uniformly to every row, including the last row. Because the last row always contributes `0` cost, whenever a row starting at `i` can include the final word `n - 1` within length `k`, its total remaining cost is immediately `0`.

### Off-by-One Space Counting

Adjacent words in the same row are separated by a single space, while there are no leading or trailing spaces. Initializing `used = -1` and adding `lengths[j] + 1` for each word cleanly ensures `m` words on a row incur exactly `m - 1` spaces; forgetting to subtract one space for the first word makes every row appear one character too long.

### Greedy Line Packing

Greedily fitting as many words as possible onto each row fails because the penalty is quadratic. Leaving a little extra space on an earlier row can avoid a very short penultimate row with a huge `(k - length)^2` penalty, as shown in `"cat to be words"` with `k = 6`.
