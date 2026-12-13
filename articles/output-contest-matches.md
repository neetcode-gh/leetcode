## Prerequisites

Before attempting this problem, you should be comfortable with:

- **String Manipulation** - Building and concatenating formatted strings efficiently
- **Simulation** - Modeling round-by-round tournament elimination using an array
- **Recursion / Binary Trees** - Constructing nested parenthesized structures top-down

---

## 1. Iterative Simulation

### Intuition

The problem directly describes a round-by-round process. We start with `n` strings `"1"` through `"n"` in rank order. In each round, we pair the strongest remaining entry `teams[i]` with the weakest remaining entry `teams[size - 1 - i]` as `"(a,b)"`, preserving their order from `i = 0` to `size / 2 - 1`.

Because `n` is a power of two, each round halves the number of active entries. After $\log_2 n$ rounds, only one entry remains in `teams[0]`, which is the complete tournament bracket.

### Algorithm

1. Initialize an array `teams` of size `n` where `teams[i]` is the string representation of `i + 1`.
2. Maintain the current active length `size = n`.
3. While `size > 1`:
    - For `i` from `0` to `size / 2 - 1`, set `teams[i] = "(" + teams[i] + "," + teams[size - 1 - i] + ")"`.
    - Divide `size` by `2`.
4. Return `teams[0]`.

::tabs-start

```python
class Solution:
    def findContestMatch(self, n: int) -> str:
        teams = [str(i) for i in range(1, n + 1)]
        while len(teams) > 1:
            half = len(teams) // 2
            teams = [
                f"({teams[i]},{teams[-1 - i]})" for i in range(half)
            ]
        return teams[0]
```

```java
public class Solution {
    public String findContestMatch(int n) {
        String[] teams = new String[n];
        for (int i = 0; i < n; i++) {
            teams[i] = String.valueOf(i + 1);
        }

        int size = n;
        while (size > 1) {
            for (int i = 0; i < size / 2; i++) {
                teams[i] = "(" + teams[i] + "," + teams[size - 1 - i] + ")";
            }
            size /= 2;
        }
        return teams[0];
    }
}
```

```cpp
class Solution {
public:
    string findContestMatch(int n) {
        vector<string> teams(n);
        for (int i = 0; i < n; i++) {
            teams[i] = to_string(i + 1);
        }

        while (n > 1) {
            for (int i = 0; i < n / 2; i++) {
                teams[i] = "(" + teams[i] + "," + teams[n - 1 - i] + ")";
            }
            n /= 2;
        }
        return teams[0];
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    findContestMatch(n) {
        const teams = Array.from({ length: n }, (_, i) => String(i + 1));
        let size = n;
        while (size > 1) {
            for (let i = 0; i < size / 2; i++) {
                teams[i] = `(${teams[i]},${teams[size - 1 - i]})`;
            }
            size /= 2;
        }
        return teams[0];
    }
}
```

```csharp
public class Solution {
    public string FindContestMatch(int n) {
        string[] teams = new string[n];
        for (int i = 0; i < n; i++) {
            teams[i] = (i + 1).ToString();
        }

        int size = n;
        while (size > 1) {
            for (int i = 0; i < size / 2; i++) {
                teams[i] = "(" + teams[i] + "," + teams[size - 1 - i] + ")";
            }
            size /= 2;
        }
        return teams[0];
    }
}
```

```go
func findContestMatch(n int) string {
    teams := make([]string, n)
    for i := range teams {
        teams[i] = strconv.Itoa(i + 1)
    }

    for size := n; size > 1; size /= 2 {
        for i := 0; i < size/2; i++ {
            teams[i] = "(" + teams[i] + "," + teams[size-1-i] + ")"
        }
    }
    return teams[0]
}
```

```kotlin
class Solution {
    fun findContestMatch(n: Int): String {
        val teams = Array(n) { (it + 1).toString() }
        var size = n
        while (size > 1) {
            for (i in 0 until size / 2) {
                teams[i] = "(${teams[i]},${teams[size - 1 - i]})"
            }
            size /= 2
        }
        return teams[0]
    }
}
```

```swift
class Solution {
    func findContestMatch(_ n: Int) -> String {
        var teams = (1...n).map { String($0) }
        var size = n
        while size > 1 {
            for i in 0..<(size / 2) {
                teams[i] = "(\(teams[i]),\(teams[size - 1 - i]))"
            }
            size /= 2
        }
        return teams[0]
    }
}
```

```rust
impl Solution {
    pub fn find_contest_match(n: i32) -> String {
        let mut size = n as usize;
        let mut teams: Vec<String> = (1..=size).map(|i| i.to_string()).collect();

        while size > 1 {
            for i in 0..(size / 2) {
                teams[i] = format!("({},{})", teams[i], teams[size - 1 - i]);
            }
            size /= 2;
        }
        teams.swap_remove(0)
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    findContestMatch(n: number): string {
        const teams: string[] = Array.from({ length: n }, (_, i) => String(i + 1));
        let size = n;
        while (size > 1) {
            for (let i = 0; i < size / 2; i++) {
                teams[i] = `(${teams[i]},${teams[size - 1 - i]})`;
            }
            size /= 2;
        }
        return teams[0];
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Treating each team number's formatting as $O(1)$ (since $n \le 4096$), the final bracket has $O(n)$ characters. Across $\log_2 n$ rounds, iterative concatenation copies all $O(n)$ tokens in every round, taking $O(n \log n)$ total time and $O(n)$ space.

---

## 2. Top-Down Recursive Construction

### Intuition

Iterative simulation copies every character $\log_2 n$ times because it rebuilds larger strings in every round. Instead, we can emit the final string directly in a single left-to-right pass by viewing the bracket as a complete binary tree built top-down.

Suppose we assume the stronger (smaller-numbered) team always wins each match. At the root (the champion, `roundSize = 1`), the winner is team `1`. Working backward from the final to the first round:
- In a round of size `nextSize = roundSize * 2`, every surviving team `t` must have defeated `nextSize + 1 - t` because pairs always sum to `nextSize + 1` (for example, `1` expands to `(1, 2)`, then `1` expands to `(1, 4)` and `2` expands to `(2, 3)`, and so on).
- Once `roundSize == n`, `t` is an individual team, so we write `t` directly to an output buffer.

Because each character is appended once to a single buffer, this eliminates all repeated string copying.

### Algorithm

1. Initialize an empty string builder / character buffer `res`.
2. Define a recursive helper `build(team, roundSize)`:
    - If `roundSize == n`, append `team` (as a string) to `res` and return.
    - Let `nextSize = roundSize * 2`.
    - Append `'('`, recursively call `build(team, nextSize)`, append `','`, recursively call `build(nextSize + 1 - team, nextSize)`, and append `')'`.
3. Call `build(1, 1)` and return the built string.

::tabs-start

```python
class Solution:
    def findContestMatch(self, n: int) -> str:
        res = []

        def build(team: int, round_size: int) -> None:
            if round_size == n:
                res.append(str(team))
                return
            next_size = round_size * 2
            res.append("(")
            build(team, next_size)
            res.append(",")
            build(next_size + 1 - team, next_size)
            res.append(")")

        build(1, 1)
        return "".join(res)
```

```java
public class Solution {
    public String findContestMatch(int n) {
        StringBuilder res = new StringBuilder();
        build(1, 1, n, res);
        return res.toString();
    }

    private void build(int team, int roundSize, int n, StringBuilder res) {
        if (roundSize == n) {
            res.append(team);
            return;
        }
        int nextSize = roundSize * 2;
        res.append('(');
        build(team, nextSize, n, res);
        res.append(',');
        build(nextSize + 1 - team, nextSize, n, res);
        res.append(')');
    }
}
```

```cpp
class Solution {
public:
    string findContestMatch(int n) {
        string res;
        build(1, 1, n, res);
        return res;
    }

private:
    void build(int team, int roundSize, int n, string& res) {
        if (roundSize == n) {
            res += to_string(team);
            return;
        }
        int nextSize = roundSize * 2;
        res.push_back('(');
        build(team, nextSize, n, res);
        res.push_back(',');
        build(nextSize + 1 - team, nextSize, n, res);
        res.push_back(')');
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    findContestMatch(n) {
        const res = [];

        const build = (team, roundSize) => {
            if (roundSize === n) {
                res.push(String(team));
                return;
            }
            const nextSize = roundSize * 2;
            res.push('(');
            build(team, nextSize);
            res.push(',');
            build(nextSize + 1 - team, nextSize);
            res.push(')');
        };

        build(1, 1);
        return res.join('');
    }
}
```

```csharp
public class Solution {
    public string FindContestMatch(int n) {
        var res = new System.Text.StringBuilder();
        Build(1, 1, n, res);
        return res.ToString();
    }

    private void Build(int team, int roundSize, int n, System.Text.StringBuilder res) {
        if (roundSize == n) {
            res.Append(team);
            return;
        }
        int nextSize = roundSize * 2;
        res.Append('(');
        Build(team, nextSize, n, res);
        res.Append(',');
        Build(nextSize + 1 - team, nextSize, n, res);
        res.Append(')');
    }
}
```

```go
func findContestMatch(n int) string {
    var sb strings.Builder
    var build func(team, roundSize int)
    build = func(team, roundSize int) {
        if roundSize == n {
            sb.WriteString(strconv.Itoa(team))
            return
        }
        nextSize := roundSize * 2
        sb.WriteByte('(')
        build(team, nextSize)
        sb.WriteByte(',')
        build(nextSize+1-team, nextSize)
        sb.WriteByte(')')
    }
    build(1, 1)
    return sb.String()
}
```

```kotlin
class Solution {
    fun findContestMatch(n: Int): String {
        val res = StringBuilder()

        fun build(team: Int, roundSize: Int) {
            if (roundSize == n) {
                res.append(team)
                return
            }
            val nextSize = roundSize * 2
            res.append('(')
            build(team, nextSize)
            res.append(',')
            build(nextSize + 1 - team, nextSize)
            res.append(')')
        }

        build(1, 1)
        return res.toString()
    }
}
```

```swift
class Solution {
    func findContestMatch(_ n: Int) -> String {
        var res = ""

        func build(_ team: Int, _ roundSize: Int) {
            if roundSize == n {
                res.append(String(team))
                return
            }
            let nextSize = roundSize * 2
            res.append("(")
            build(team, nextSize)
            res.append(",")
            build(nextSize + 1 - team, nextSize)
            res.append(")")
        }

        build(1, 1)
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_contest_match(n: i32) -> String {
        fn build(team: i32, round_size: i32, n: i32, res: &mut String) {
            if round_size == n {
                res.push_str(&team.to_string());
                return;
            }
            let next_size = round_size * 2;
            res.push('(');
            build(team, next_size, n, res);
            res.push(',');
            build(next_size + 1 - team, next_size, n, res);
            res.push(')');
        }

        let mut res = String::new();
        build(1, 1, n, &mut res);
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {string}
     */
    findContestMatch(n: number): string {
        const res: string[] = [];

        const build = (team: number, roundSize: number): void => {
            if (roundSize === n) {
                res.push(String(team));
                return;
            }
            const nextSize = roundSize * 2;
            res.push('(');
            build(team, nextSize);
            res.push(',');
            build(nextSize + 1 - team, nextSize);
            res.push(')');
        };

        build(1, 1);
        return res.join('');
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity:
    - $O(\log n)$ auxiliary space for the recursion stack.
    - $O(n)$ total space including the output string buffer.

> Treating each team number's formatting as $O(1)$ (since $n \le 4096$), the binary tree has $2n - 1$ nodes and every character of the $O(n)$-length output is written exactly once.

---

## Common Pitfalls

### Adding Extra Spaces Around Commas

The problem requires the exact format `(a,b)` with no spaces. Inserting a space after the comma (such as `(1, 4)`) will fail every test case even if the pairings are otherwise right.

### Pairing Adjacent Entries Instead of Opposite Ends

A common mistake is pairing `teams[2 * i]` with `teams[2 * i + 1]` in each round. The tournament always matches the strongest remaining entry with the weakest remaining entry (`teams[i]` with `teams[size - 1 - i]`), which is why for `n = 8` the semifinals pair `(1,8)` with `(4,5)` rather than `(2,7)`.

### Using Mutable Instance State in Recursive Construction

In languages like Java, C++, or C#, storing the `StringBuilder` or result string as a field on the `Solution` class without resetting it will leak output across multiple test calls on the same instance. Pass the buffer as a parameter or declare it locally inside `findContestMatch`.
