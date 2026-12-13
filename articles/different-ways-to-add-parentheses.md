## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Divide and Conquer / Recursion** - Splitting an expression at each operator into independent left and right subexpressions
- **Memoization (Top-Down DP)** - Caching computed result lists for repeated subexpressions
- **Interval Dynamic Programming (Bottom-Up DP)** - Pre-parsing tokens and filling a 2D table by increasing subexpression length

---

## 1. Recursion (Divide and Conquer)

### Intuition

Any full parenthesization of `expression` has one last binary operator that gets evaluated at the very end. If we pick operator `expression[i]` as the last operator, it divides the expression into an independent left subexpression `expression[0..i - 1]` and right subexpression `expression[i + 1..n - 1]`.

By recursively computing every possible result of the left side and every possible result of the right side, we can combine every pair `(a, b)` using `expression[i]` to produce all results whose final operation is at index `i`. When a subexpression contains no operators, it is a single integer, which is our base case.

Note that intermediate subexpressions (such as `99*99*99*99*99` inside `99*99*99*99*99*0`) can temporarily exceed signed 32-bit integer limits even though every final answer fits in 32 bits, so fixed-width languages should compute intermediate values in 64-bit integers.

### Algorithm

1. Define a recursive helper `solve(expr)` that returns all possible 64-bit results for the subexpression `expr`:
   - Initialize an empty list `res`.
   - Iterate through every character `op = expr[i]`:
     - If `op` is `'+'`, `'-'`, or `'*'`:
       - Compute `left = solve(expr[0..i - 1])` and `right = solve(expr[i + 1..])`.
       - For every `a` in `left` and `b` in `right`, append `a op b` to `res`.
   - If `res` is still empty, `expr` contains no operators, so parse `expr` as an integer and append it to `res`.
   - Return `res`.
2. Call `solve(expression)` and convert the final results to 32-bit integers if needed.

::tabs-start

```python
class Solution:
    def diffWaysToCompute(self, expression: str) -> List[int]:
        def solve(expr: str) -> List[int]:
            res = []
            for i, op in enumerate(expr):
                if op in "+-*":
                    left = solve(expr[:i])
                    right = solve(expr[i + 1:])
                    for a in left:
                        for b in right:
                            if op == "+":
                                res.append(a + b)
                            elif op == "-":
                                res.append(a - b)
                            else:
                                res.append(a * b)
            if not res:
                res.append(int(expr))
            return res

        return solve(expression)
```

```java
public class Solution {
    public List<Integer> diffWaysToCompute(String expression) {
        List<Long> vals = solve(expression);
        List<Integer> res = new ArrayList<>(vals.size());
        for (long v : vals) {
            res.add((int) v);
        }
        return res;
    }

    private List<Long> solve(String expr) {
        List<Long> res = new ArrayList<>();
        for (int i = 0; i < expr.length(); i++) {
            char op = expr.charAt(i);
            if (op == '+' || op == '-' || op == '*') {
                List<Long> left = solve(expr.substring(0, i));
                List<Long> right = solve(expr.substring(i + 1));
                for (long a : left) {
                    for (long b : right) {
                        if (op == '+') {
                            res.add(a + b);
                        } else if (op == '-') {
                            res.add(a - b);
                        } else {
                            res.add(a * b);
                        }
                    }
                }
            }
        }
        if (res.isEmpty()) {
            res.add(Long.parseLong(expr));
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {
        vector<long long> vals = solve(expression);
        return vector<int>(vals.begin(), vals.end());
    }

private:
    vector<long long> solve(const string& expr) {
        vector<long long> res;
        for (int i = 0; i < (int)expr.size(); i++) {
            char op = expr[i];
            if (op == '+' || op == '-' || op == '*') {
                vector<long long> left = solve(expr.substr(0, i));
                vector<long long> right = solve(expr.substr(i + 1));
                for (long long a : left) {
                    for (long long b : right) {
                        if (op == '+') {
                            res.push_back(a + b);
                        } else if (op == '-') {
                            res.push_back(a - b);
                        } else {
                            res.push_back(a * b);
                        }
                    }
                }
            }
        }
        if (res.empty()) {
            res.push_back(stoll(expr));
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression) {
        const solve = (expr) => {
            const res = [];
            for (let i = 0; i < expr.length; i++) {
                const op = expr[i];
                if (op === '+' || op === '-' || op === '*') {
                    const left = solve(expr.slice(0, i));
                    const right = solve(expr.slice(i + 1));
                    for (const a of left) {
                        for (const b of right) {
                            if (op === '+') {
                                res.push(a + b);
                            } else if (op === '-') {
                                res.push(a - b);
                            } else {
                                res.push(a * b);
                            }
                        }
                    }
                }
            }
            if (res.length === 0) {
                res.push(Number(expr));
            }
            return res;
        };

        return solve(expression);
    }
}
```

```csharp
public class Solution {
    public IList<int> DiffWaysToCompute(string expression) {
        List<long> Solve(string expr) {
            var res = new List<long>();
            for (int i = 0; i < expr.Length; i++) {
                char op = expr[i];
                if (op == '+' || op == '-' || op == '*') {
                    var left = Solve(expr.Substring(0, i));
                    var right = Solve(expr.Substring(i + 1));
                    foreach (long a in left) {
                        foreach (long b in right) {
                            if (op == '+') {
                                res.Add(a + b);
                            } else if (op == '-') {
                                res.Add(a - b);
                            } else {
                                res.Add(a * b);
                            }
                        }
                    }
                }
            }
            if (res.Count == 0) {
                res.Add(long.Parse(expr));
            }
            return res;
        }

        return Solve(expression).Select(v => (int)v).ToList();
    }
}
```

```go
func diffWaysToCompute(expression string) []int {
    var solve func(expr string) []int64
    solve = func(expr string) []int64 {
        var res []int64
        for i := 0; i < len(expr); i++ {
            op := expr[i]
            if op == '+' || op == '-' || op == '*' {
                left := solve(expr[:i])
                right := solve(expr[i+1:])
                for _, a := range left {
                    for _, b := range right {
                        if op == '+' {
                            res = append(res, a+b)
                        } else if op == '-' {
                            res = append(res, a-b)
                        } else {
                            res = append(res, a*b)
                        }
                    }
                }
            }
        }
        if len(res) == 0 {
            var val int64
            for i := 0; i < len(expr); i++ {
                val = val*10 + int64(expr[i]-'0')
            }
            res = append(res, val)
        }
        return res
    }

    vals := solve(expression)
    ans := make([]int, len(vals))
    for i, v := range vals {
        ans[i] = int(v)
    }
    return ans
}
```

```kotlin
class Solution {
    fun diffWaysToCompute(expression: String): List<Int> {
        fun solve(expr: String): List<Long> {
            val res = ArrayList<Long>()
            for (i in expr.indices) {
                val op = expr[i]
                if (op == '+' || op == '-' || op == '*') {
                    val left = solve(expr.substring(0, i))
                    val right = solve(expr.substring(i + 1))
                    for (a in left) {
                        for (b in right) {
                            res.add(
                                when (op) {
                                    '+' -> a + b
                                    '-' -> a - b
                                    else -> a * b
                                }
                            )
                        }
                    }
                }
            }
            if (res.isEmpty()) {
                res.add(expr.toLong())
            }
            return res
        }

        return solve(expression).map { it.toInt() }
    }
}
```

```swift
class Solution {
    func diffWaysToCompute(_ expression: String) -> [Int] {
        func solve(_ expr: String) -> [Int] {
            let chars = Array(expr)
            var res = [Int]()
            for i in chars.indices {
                let op = chars[i]
                if op == "+" || op == "-" || op == "*" {
                    let left = solve(String(chars[..<i]))
                    let right = solve(String(chars[(i + 1)...]))
                    for a in left {
                        for b in right {
                            if op == "+" {
                                res.append(a + b)
                            } else if op == "-" {
                                res.append(a - b)
                            } else {
                                res.append(a * b)
                            }
                        }
                    }
                }
            }
            if res.isEmpty {
                res.append(Int(expr)!)
            }
            return res
        }

        return solve(expression)
    }
}
```

```rust
impl Solution {
    pub fn diff_ways_to_compute(expression: String) -> Vec<i32> {
        fn solve(expr: &str) -> Vec<i64> {
            let mut res = Vec::new();
            for (i, op) in expr.bytes().enumerate() {
                if op == b'+' || op == b'-' || op == b'*' {
                    let left = solve(&expr[..i]);
                    let right = solve(&expr[i + 1..]);
                    for &a in &left {
                        for &b in &right {
                            res.push(match op {
                                b'+' => a + b,
                                b'-' => a - b,
                                _ => a * b,
                            });
                        }
                    }
                }
            }
            if res.is_empty() {
                res.push(expr.parse::<i64>().unwrap());
            }
            res
        }

        solve(&expression).into_iter().map(|v| v as i32).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression: string): number[] {
        const solve = (expr: string): number[] => {
            const res: number[] = [];
            for (let i = 0; i < expr.length; i++) {
                const op = expr[i];
                if (op === '+' || op === '-' || op === '*') {
                    const left = solve(expr.slice(0, i));
                    const right = solve(expr.slice(i + 1));
                    for (const a of left) {
                        for (const b of right) {
                            if (op === '+') {
                                res.push(a + b);
                            } else if (op === '-') {
                                res.push(a - b);
                            } else {
                                res.push(a * b);
                            }
                        }
                    }
                }
            }
            if (res.length === 0) {
                res.push(Number(expr));
            }
            return res;
        };

        return solve(expression);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(2^n)$

> Where $n$ is the length of `expression`. An expression of length $n$ has at most $k \le \lfloor n / 2 \rfloor$ operators, and the number of full parenthesizations is the $k$-th Catalan number $C_k = O(4^k / k^{3/2}) = O(2^n)$.

---

## 2. Dynamic Programming (Top-Down)

### Intuition

Plain recursion repeatedly evaluates the exact same subexpressions along different split paths. For example, in `2*3-4*5`, the subexpression `4*5` is evaluated both when splitting at `*` (first) and when splitting at `-`.

By caching the computed list of results for each subexpression string in a hash map `memo`, every distinct subexpression is solved only once. Keying by the subexpression string also reuses results across identical subexpressions appearing at different positions (such as repeated `1+1` chunks).

### Algorithm

1. Initialize an empty hash map `memo` mapping a subexpression string to its list of 64-bit results.
2. Define `solve(expr)`:
   - If `expr` is already in `memo`, return `memo[expr]`.
   - Initialize an empty list `res`.
   - For each operator `expr[i]` in `{'+', '-', '*'}`:
     - Recursively get `left = solve(expr[0..i - 1])` and `right = solve(expr[i + 1..])`.
     - Combine every `(a, b)` pair using `expr[i]` and append to `res`.
   - If `res` is empty, parse `expr` as an integer and append it to `res`.
   - Store `memo[expr] = res` and return `res`.
3. Call `solve(expression)` and convert the final list to 32-bit integers if needed.

::tabs-start

```python
class Solution:
    def diffWaysToCompute(self, expression: str) -> List[int]:
        memo = {}

        def solve(expr: str) -> List[int]:
            if expr in memo:
                return memo[expr]
            res = []
            for i, op in enumerate(expr):
                if op in "+-*":
                    left = solve(expr[:i])
                    right = solve(expr[i + 1:])
                    for a in left:
                        for b in right:
                            if op == "+":
                                res.append(a + b)
                            elif op == "-":
                                res.append(a - b)
                            else:
                                res.append(a * b)
            if not res:
                res.append(int(expr))
            memo[expr] = res
            return res

        return solve(expression)
```

```java
public class Solution {
    public List<Integer> diffWaysToCompute(String expression) {
        Map<String, List<Long>> memo = new HashMap<>();
        List<Long> vals = solve(expression, memo);
        List<Integer> res = new ArrayList<>(vals.size());
        for (long v : vals) {
            res.add((int) v);
        }
        return res;
    }

    private List<Long> solve(String expr, Map<String, List<Long>> memo) {
        if (memo.containsKey(expr)) {
            return memo.get(expr);
        }
        List<Long> res = new ArrayList<>();
        for (int i = 0; i < expr.length(); i++) {
            char op = expr.charAt(i);
            if (op == '+' || op == '-' || op == '*') {
                List<Long> left = solve(expr.substring(0, i), memo);
                List<Long> right = solve(expr.substring(i + 1), memo);
                for (long a : left) {
                    for (long b : right) {
                        if (op == '+') {
                            res.add(a + b);
                        } else if (op == '-') {
                            res.add(a - b);
                        } else {
                            res.add(a * b);
                        }
                    }
                }
            }
        }
        if (res.isEmpty()) {
            res.add(Long.parseLong(expr));
        }
        memo.put(expr, res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {
        unordered_map<string, vector<long long>> memo;
        const vector<long long>& vals = solve(expression, memo);
        return vector<int>(vals.begin(), vals.end());
    }

private:
    const vector<long long>& solve(const string& expr, unordered_map<string, vector<long long>>& memo) {
        auto it = memo.find(expr);
        if (it != memo.end()) {
            return it->second;
        }
        vector<long long> res;
        for (int i = 0; i < (int)expr.size(); i++) {
            char op = expr[i];
            if (op == '+' || op == '-' || op == '*') {
                const vector<long long>& left = solve(expr.substr(0, i), memo);
                const vector<long long>& right = solve(expr.substr(i + 1), memo);
                for (long long a : left) {
                    for (long long b : right) {
                        if (op == '+') {
                            res.push_back(a + b);
                        } else if (op == '-') {
                            res.push_back(a - b);
                        } else {
                            res.push_back(a * b);
                        }
                    }
                }
            }
        }
        if (res.empty()) {
            res.push_back(stoll(expr));
        }
        return memo[expr] = move(res);
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression) {
        const memo = new Map();

        const solve = (expr) => {
            if (memo.has(expr)) {
                return memo.get(expr);
            }
            const res = [];
            for (let i = 0; i < expr.length; i++) {
                const op = expr[i];
                if (op === '+' || op === '-' || op === '*') {
                    const left = solve(expr.slice(0, i));
                    const right = solve(expr.slice(i + 1));
                    for (const a of left) {
                        for (const b of right) {
                            if (op === '+') {
                                res.push(a + b);
                            } else if (op === '-') {
                                res.push(a - b);
                            } else {
                                res.push(a * b);
                            }
                        }
                    }
                }
            }
            if (res.length === 0) {
                res.push(Number(expr));
            }
            memo.set(expr, res);
            return res;
        };

        return solve(expression);
    }
}
```

```csharp
public class Solution {
    public IList<int> DiffWaysToCompute(string expression) {
        var memo = new Dictionary<string, List<long>>();

        List<long> Solve(string expr) {
            if (memo.TryGetValue(expr, out var cached)) {
                return cached;
            }
            var res = new List<long>();
            for (int i = 0; i < expr.Length; i++) {
                char op = expr[i];
                if (op == '+' || op == '-' || op == '*') {
                    var left = Solve(expr.Substring(0, i));
                    var right = Solve(expr.Substring(i + 1));
                    foreach (long a in left) {
                        foreach (long b in right) {
                            if (op == '+') {
                                res.Add(a + b);
                            } else if (op == '-') {
                                res.Add(a - b);
                            } else {
                                res.Add(a * b);
                            }
                        }
                    }
                }
            }
            if (res.Count == 0) {
                res.Add(long.Parse(expr));
            }
            memo[expr] = res;
            return res;
        }

        return Solve(expression).Select(v => (int)v).ToList();
    }
}
```

```go
func diffWaysToCompute(expression string) []int {
    memo := make(map[string][]int64)

    var solve func(expr string) []int64
    solve = func(expr string) []int64 {
        if cached, ok := memo[expr]; ok {
            return cached
        }
        var res []int64
        for i := 0; i < len(expr); i++ {
            op := expr[i]
            if op == '+' || op == '-' || op == '*' {
                left := solve(expr[:i])
                right := solve(expr[i+1:])
                for _, a := range left {
                    for _, b := range right {
                        if op == '+' {
                            res = append(res, a+b)
                        } else if op == '-' {
                            res = append(res, a-b)
                        } else {
                            res = append(res, a*b)
                        }
                    }
                }
            }
        }
        if len(res) == 0 {
            var val int64
            for i := 0; i < len(expr); i++ {
                val = val*10 + int64(expr[i]-'0')
            }
            res = append(res, val)
        }
        memo[expr] = res
        return res
    }

    vals := solve(expression)
    ans := make([]int, len(vals))
    for i, v := range vals {
        ans[i] = int(v)
    }
    return ans
}
```

```kotlin
class Solution {
    fun diffWaysToCompute(expression: String): List<Int> {
        val memo = HashMap<String, List<Long>>()

        fun solve(expr: String): List<Long> {
            memo[expr]?.let { return it }
            val res = ArrayList<Long>()
            for (i in expr.indices) {
                val op = expr[i]
                if (op == '+' || op == '-' || op == '*') {
                    val left = solve(expr.substring(0, i))
                    val right = solve(expr.substring(i + 1))
                    for (a in left) {
                        for (b in right) {
                            res.add(
                                when (op) {
                                    '+' -> a + b
                                    '-' -> a - b
                                    else -> a * b
                                }
                            )
                        }
                    }
                }
            }
            if (res.isEmpty()) {
                res.add(expr.toLong())
            }
            memo[expr] = res
            return res
        }

        return solve(expression).map { it.toInt() }
    }
}
```

```swift
class Solution {
    func diffWaysToCompute(_ expression: String) -> [Int] {
        var memo = [String: [Int]]()

        func solve(_ expr: String) -> [Int] {
            if let cached = memo[expr] {
                return cached
            }
            let chars = Array(expr)
            var res = [Int]()
            for i in chars.indices {
                let op = chars[i]
                if op == "+" || op == "-" || op == "*" {
                    let left = solve(String(chars[..<i]))
                    let right = solve(String(chars[(i + 1)...]))
                    for a in left {
                        for b in right {
                            if op == "+" {
                                res.append(a + b)
                            } else if op == "-" {
                                res.append(a - b)
                            } else {
                                res.append(a * b)
                            }
                        }
                    }
                }
            }
            if res.isEmpty {
                res.append(Int(expr)!)
            }
            memo[expr] = res
            return res
        }

        return solve(expression)
    }
}
```

```rust
impl Solution {
    pub fn diff_ways_to_compute(expression: String) -> Vec<i32> {
        fn solve<'a>(
            expr: &'a str,
            memo: &mut std::collections::HashMap<&'a str, Vec<i64>>,
        ) -> Vec<i64> {
            if let Some(cached) = memo.get(expr) {
                return cached.clone();
            }
            let mut res = Vec::new();
            for (i, op) in expr.bytes().enumerate() {
                if op == b'+' || op == b'-' || op == b'*' {
                    let left = solve(&expr[..i], memo);
                    let right = solve(&expr[i + 1..], memo);
                    for &a in &left {
                        for &b in &right {
                            res.push(match op {
                                b'+' => a + b,
                                b'-' => a - b,
                                _ => a * b,
                            });
                        }
                    }
                }
            }
            if res.is_empty() {
                res.push(expr.parse::<i64>().unwrap());
            }
            memo.insert(expr, res.clone());
            res
        }

        let mut memo = std::collections::HashMap::new();
        solve(&expression, &mut memo)
            .into_iter()
            .map(|v| v as i32)
            .collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression: string): number[] {
        const memo = new Map<string, number[]>();

        const solve = (expr: string): number[] => {
            const cached = memo.get(expr);
            if (cached !== undefined) {
                return cached;
            }
            const res: number[] = [];
            for (let i = 0; i < expr.length; i++) {
                const op = expr[i];
                if (op === '+' || op === '-' || op === '*') {
                    const left = solve(expr.slice(0, i));
                    const right = solve(expr.slice(i + 1));
                    for (const a of left) {
                        for (const b of right) {
                            if (op === '+') {
                                res.push(a + b);
                            } else if (op === '-') {
                                res.push(a - b);
                            } else {
                                res.push(a * b);
                            }
                        }
                    }
                }
            }
            if (res.length === 0) {
                res.push(Number(expr));
            }
            memo.set(expr, res);
            return res;
        };

        return solve(expression);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot 2^n)$
- Space complexity: $O(2^n)$

> Where $n$ is the length of `expression`. Because Catalan numbers grow geometrically, the total work and cached values across all $O(n^2)$ subexpressions are dominated by the top-level $C_k = O(4^k / k^{3/2}) = O(2^n)$ results, where $k \le \lfloor n / 2 \rfloor$ is the number of operators.

---

## 3. Dynamic Programming (Bottom-Up)

### Intuition

Instead of slicing strings and recursing, we can parse `expression` once into an array `nums` of $m$ integers and an array `ops` of $m - 1$ operators, where `ops[i]` connects `nums[i]` and `nums[i + 1]`.

Then `dp[l][r]` stores all possible results of parenthesizing the subexpression from `nums[l]` through `nums[r]`. Starting from single numbers (`dp[i][i] = [nums[i]]`), we iteratively compute intervals of length `2, 3, ..., m` by combining `dp[l][mid]` and `dp[mid + 1][r]` across every split point `mid` in `[l, r - 1]`.

### Algorithm

1. Parse `expression` into `nums` (length `m`) and `ops` (length `m - 1`).
2. Create an `m x m` table `dp` of lists, and set `dp[i][i] = [nums[i]]` for `0 <= i < m`.
3. For `length` from `2` to `m`:
   - For `l` from `0` to `m - length`:
     - Set `r = l + length - 1`.
     - For `mid` from `l` to `r - 1`:
       - Let `op = ops[mid]`.
       - For every `a` in `dp[l][mid]` and `b` in `dp[mid + 1][r]`, append `a op b` to `dp[l][r]`.
4. Return `dp[0][m - 1]` (converting elements to 32-bit integers where needed).

::tabs-start

```python
class Solution:
    def diffWaysToCompute(self, expression: str) -> List[int]:
        nums = []
        ops = []
        val = 0
        for c in expression:
            if c.isdigit():
                val = val * 10 + int(c)
            else:
                nums.append(val)
                val = 0
                ops.append(c)
        nums.append(val)

        m = len(nums)
        dp = [[[] for _ in range(m)] for _ in range(m)]
        for i in range(m):
            dp[i][i].append(nums[i])

        for length in range(2, m + 1):
            for l in range(m - length + 1):
                r = l + length - 1
                for mid in range(l, r):
                    op = ops[mid]
                    for a in dp[l][mid]:
                        for b in dp[mid + 1][r]:
                            if op == "+":
                                dp[l][r].append(a + b)
                            elif op == "-":
                                dp[l][r].append(a - b)
                            else:
                                dp[l][r].append(a * b)

        return dp[0][m - 1]
```

```java
public class Solution {
    public List<Integer> diffWaysToCompute(String expression) {
        List<Long> nums = new ArrayList<>();
        List<Character> ops = new ArrayList<>();
        long val = 0;
        for (int i = 0; i < expression.length(); i++) {
            char c = expression.charAt(i);
            if (c >= '0' && c <= '9') {
                val = val * 10 + (c - '0');
            } else {
                nums.add(val);
                val = 0;
                ops.add(c);
            }
        }
        nums.add(val);

        int m = nums.size();
        @SuppressWarnings("unchecked")
        List<Long>[][] dp = new ArrayList[m][m];
        for (int i = 0; i < m; i++) {
            dp[i][i] = new ArrayList<>();
            dp[i][i].add(nums.get(i));
        }

        for (int length = 2; length <= m; length++) {
            for (int l = 0; l + length <= m; l++) {
                int r = l + length - 1;
                dp[l][r] = new ArrayList<>();
                for (int mid = l; mid < r; mid++) {
                    char op = ops.get(mid);
                    for (long a : dp[l][mid]) {
                        for (long b : dp[mid + 1][r]) {
                            if (op == '+') {
                                dp[l][r].add(a + b);
                            } else if (op == '-') {
                                dp[l][r].add(a - b);
                            } else {
                                dp[l][r].add(a * b);
                            }
                        }
                    }
                }
            }
        }

        List<Integer> res = new ArrayList<>(dp[0][m - 1].size());
        for (long v : dp[0][m - 1]) {
            res.add((int) v);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> diffWaysToCompute(string expression) {
        vector<long long> nums;
        vector<char> ops;
        long long val = 0;
        for (char c : expression) {
            if (c >= '0' && c <= '9') {
                val = val * 10 + (c - '0');
            } else {
                nums.push_back(val);
                val = 0;
                ops.push_back(c);
            }
        }
        nums.push_back(val);

        int m = nums.size();
        vector<vector<vector<long long>>> dp(m, vector<vector<long long>>(m));
        for (int i = 0; i < m; i++) {
            dp[i][i].push_back(nums[i]);
        }

        for (int length = 2; length <= m; length++) {
            for (int l = 0; l + length <= m; l++) {
                int r = l + length - 1;
                for (int mid = l; mid < r; mid++) {
                    char op = ops[mid];
                    for (long long a : dp[l][mid]) {
                        for (long long b : dp[mid + 1][r]) {
                            if (op == '+') {
                                dp[l][r].push_back(a + b);
                            } else if (op == '-') {
                                dp[l][r].push_back(a - b);
                            } else {
                                dp[l][r].push_back(a * b);
                            }
                        }
                    }
                }
            }
        }

        return vector<int>(dp[0][m - 1].begin(), dp[0][m - 1].end());
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression) {
        const nums = [];
        const ops = [];
        let val = 0;
        for (const c of expression) {
            if (c >= '0' && c <= '9') {
                val = val * 10 + (c.charCodeAt(0) - 48);
            } else {
                nums.push(val);
                val = 0;
                ops.push(c);
            }
        }
        nums.push(val);

        const m = nums.length;
        const dp = Array.from({ length: m }, () =>
            Array.from({ length: m }, () => []),
        );
        for (let i = 0; i < m; i++) {
            dp[i][i].push(nums[i]);
        }

        for (let length = 2; length <= m; length++) {
            for (let l = 0; l + length <= m; l++) {
                const r = l + length - 1;
                for (let mid = l; mid < r; mid++) {
                    const op = ops[mid];
                    for (const a of dp[l][mid]) {
                        for (const b of dp[mid + 1][r]) {
                            if (op === '+') {
                                dp[l][r].push(a + b);
                            } else if (op === '-') {
                                dp[l][r].push(a - b);
                            } else {
                                dp[l][r].push(a * b);
                            }
                        }
                    }
                }
            }
        }

        return dp[0][m - 1];
    }
}
```

```csharp
public class Solution {
    public IList<int> DiffWaysToCompute(string expression) {
        var nums = new List<long>();
        var ops = new List<char>();
        long val = 0;
        foreach (char c in expression) {
            if (c >= '0' && c <= '9') {
                val = val * 10 + (c - '0');
            } else {
                nums.Add(val);
                val = 0;
                ops.Add(c);
            }
        }
        nums.Add(val);

        int m = nums.Count;
        var dp = new List<long>[m, m];
        for (int i = 0; i < m; i++) {
            dp[i, i] = new List<long> { nums[i] };
        }

        for (int length = 2; length <= m; length++) {
            for (int l = 0; l + length <= m; l++) {
                int r = l + length - 1;
                dp[l, r] = new List<long>();
                for (int mid = l; mid < r; mid++) {
                    char op = ops[mid];
                    foreach (long a in dp[l, mid]) {
                        foreach (long b in dp[mid + 1, r]) {
                            if (op == '+') {
                                dp[l, r].Add(a + b);
                            } else if (op == '-') {
                                dp[l, r].Add(a - b);
                            } else {
                                dp[l, r].Add(a * b);
                            }
                        }
                    }
                }
            }
        }

        return dp[0, m - 1].Select(v => (int)v).ToList();
    }
}
```

```go
func diffWaysToCompute(expression string) []int {
    var nums []int64
    var ops []byte
    var val int64
    for i := 0; i < len(expression); i++ {
        c := expression[i]
        if c >= '0' && c <= '9' {
            val = val*10 + int64(c-'0')
        } else {
            nums = append(nums, val)
            val = 0
            ops = append(ops, c)
        }
    }
    nums = append(nums, val)

    m := len(nums)
    dp := make([][][]int64, m)
    for i := range dp {
        dp[i] = make([][]int64, m)
        dp[i][i] = []int64{nums[i]}
    }

    for length := 2; length <= m; length++ {
        for l := 0; l+length <= m; l++ {
            r := l + length - 1
            for mid := l; mid < r; mid++ {
                op := ops[mid]
                for _, a := range dp[l][mid] {
                    for _, b := range dp[mid+1][r] {
                        if op == '+' {
                            dp[l][r] = append(dp[l][r], a+b)
                        } else if op == '-' {
                            dp[l][r] = append(dp[l][r], a-b)
                        } else {
                            dp[l][r] = append(dp[l][r], a*b)
                        }
                    }
                }
            }
        }
    }

    res := make([]int, len(dp[0][m-1]))
    for i, v := range dp[0][m-1] {
        res[i] = int(v)
    }
    return res
}
```

```kotlin
class Solution {
    fun diffWaysToCompute(expression: String): List<Int> {
        val nums = ArrayList<Long>()
        val ops = ArrayList<Char>()
        var valNum = 0L
        for (c in expression) {
            if (c in '0'..'9') {
                valNum = valNum * 10 + (c - '0')
            } else {
                nums.add(valNum)
                valNum = 0L
                ops.add(c)
            }
        }
        nums.add(valNum)

        val m = nums.size
        val dp = Array(m) { Array(m) { ArrayList<Long>() } }
        for (i in 0 until m) {
            dp[i][i].add(nums[i])
        }

        for (length in 2..m) {
            for (l in 0..m - length) {
                val r = l + length - 1
                for (mid in l until r) {
                    val op = ops[mid]
                    for (a in dp[l][mid]) {
                        for (b in dp[mid + 1][r]) {
                            dp[l][r].add(
                                when (op) {
                                    '+' -> a + b
                                    '-' -> a - b
                                    else -> a * b
                                }
                            )
                        }
                    }
                }
            }
        }

        return dp[0][m - 1].map { it.toInt() }
    }
}
```

```swift
class Solution {
    func diffWaysToCompute(_ expression: String) -> [Int] {
        var nums = [Int]()
        var ops = [Character]()
        var val = 0
        for c in expression {
            if let digit = c.wholeNumberValue {
                val = val * 10 + digit
            } else {
                nums.append(val)
                val = 0
                ops.append(c)
            }
        }
        nums.append(val)

        let m = nums.count
        var dp = Array(repeating: Array(repeating: [Int](), count: m), count: m)
        for i in 0..<m {
            dp[i][i].append(nums[i])
        }

        if m >= 2 {
            for length in 2...m {
                for l in 0...(m - length) {
                    let r = l + length - 1
                    for mid in l..<r {
                        let op = ops[mid]
                        for a in dp[l][mid] {
                            for b in dp[mid + 1][r] {
                                if op == "+" {
                                    dp[l][r].append(a + b)
                                } else if op == "-" {
                                    dp[l][r].append(a - b)
                                } else {
                                    dp[l][r].append(a * b)
                                }
                            }
                        }
                    }
                }
            }
        }

        return dp[0][m - 1]
    }
}
```

```rust
impl Solution {
    pub fn diff_ways_to_compute(expression: String) -> Vec<i32> {
        let mut nums: Vec<i64> = Vec::new();
        let mut ops: Vec<u8> = Vec::new();
        let mut val: i64 = 0;
        for b in expression.bytes() {
            if b.is_ascii_digit() {
                val = val * 10 + (b - b'0') as i64;
            } else {
                nums.push(val);
                val = 0;
                ops.push(b);
            }
        }
        nums.push(val);

        let m = nums.len();
        let mut dp: Vec<Vec<Vec<i64>>> = vec![vec![Vec::new(); m]; m];
        for i in 0..m {
            dp[i][i].push(nums[i]);
        }

        for length in 2..=m {
            for l in 0..=(m - length) {
                let r = l + length - 1;
                let mut cur = Vec::new();
                for mid in l..r {
                    let op = ops[mid];
                    for &a in &dp[l][mid] {
                        for &b in &dp[mid + 1][r] {
                            cur.push(match op {
                                b'+' => a + b,
                                b'-' => a - b,
                                _ => a * b,
                            });
                        }
                    }
                }
                dp[l][r] = cur;
            }
        }

        dp[0][m - 1].iter().map(|&v| v as i32).collect()
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} expression
     * @return {number[]}
     */
    diffWaysToCompute(expression: string): number[] {
        const nums: number[] = [];
        const ops: string[] = [];
        let val = 0;
        for (const c of expression) {
            if (c >= '0' && c <= '9') {
                val = val * 10 + (c.charCodeAt(0) - 48);
            } else {
                nums.push(val);
                val = 0;
                ops.push(c);
            }
        }
        nums.push(val);

        const m = nums.length;
        const dp: number[][][] = Array.from({ length: m }, () =>
            Array.from({ length: m }, () => []),
        );
        for (let i = 0; i < m; i++) {
            dp[i][i].push(nums[i]);
        }

        for (let length = 2; length <= m; length++) {
            for (let l = 0; l + length <= m; l++) {
                const r = l + length - 1;
                for (let mid = l; mid < r; mid++) {
                    const op = ops[mid];
                    for (const a of dp[l][mid]) {
                        for (const b of dp[mid + 1][r]) {
                            if (op === '+') {
                                dp[l][r].push(a + b);
                            } else if (op === '-') {
                                dp[l][r].push(a - b);
                            } else {
                                dp[l][r].push(a * b);
                            }
                        }
                    }
                }
            }
        }

        return dp[0][m - 1];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(2^n)$
- Space complexity: $O(2^n)$

> Where $n$ is the length of `expression`. Pre-parsing takes $O(n)$ time and produces $m \le \lceil n / 2 \rceil$ numbers; combining subintervals across the table takes work proportional to the $(m - 1)$-th Catalan number $C_{m - 1} = O(4^m / m^{3/2}) = O(2^n)$.

---

## Common Pitfalls

### Deduplicating Identical Values

Different parenthesizations can yield the same numerical value (for example, `(1 + 1) + 1 = 3` and `1 + (1 + 1) = 3`), and the problem requires keeping every duplicate. Always store subexpression results in a list rather than a set.

### Handling Multi-Digit Numbers and Intermediate 32-Bit Overflow

Integers in `expression` can have two digits (`0` to `99`), so assuming every character at an even index is a single-digit number will fail. Additionally, intermediate subexpressions such as `99*99*99*99*99` inside `99*99*99*99*99*0` can overflow signed 32-bit integers even though the final answer fits in 32 bits, so compute intermediate products in 64-bit integers before casting to 32-bit at the end.
