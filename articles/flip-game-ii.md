## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking & Game Trees** - Modeling two-player impartial games where a state is winning if any move leads to a losing state for the opponent
- **Memoization** - Caching solved game states to avoid exponential recomputation
- **Bit Manipulation** - Encoding run-length parities in an integer bitmask and combining game values with XOR
- **Sprague-Grundy Theorem** - Computing Grundy numbers (nimbers) via the minimum excludant ($\text{mex}$) to solve independent subgames in polynomial time

---

## 1. Backtracking with Memoization (Run-Parity Bitmask)

### Intuition

A game state is completely determined by the lengths of its contiguous runs of `+` characters that have length at least `2`, because `-` characters and isolated `+` characters never allow a move, and the order of runs does not matter. Flipping a `++` inside a run of length $r$ splits it into two independent runs of lengths `left` and `r - 2 - left`, and by symmetry we only need to try `0 <= left < r / 2`.

Furthermore, any pair of identical runs of the same length $r$ cancels out: whatever move one player makes in one copy, the other player can immediately mirror in the second copy. Thus only the parity (even or odd count) of each run length matters. Since every run has length at most `20`, we can represent the entire normalized game state as a single integer bitmask `mask` where bit `r` is set if and only if run length `r` appears an odd number of times, and memoize on `mask`.

### Algorithm

1. Scan `currentState` to find all contiguous runs of `+`. For each run of length $r \ge 2$, toggle bit `r` in `initialMask` (`initialMask ^= 1 << r`) and track `maxRun`.
2. Define a memoized recursive function `dfs(mask)`:
    - If `mask == 0`, return `false` (no active runs remain, or all runs cancel in symmetric pairs).
    - If `mask` is in `memo`, return `memo[mask]`.
    - For each run length `r` from `2` to `maxRun` where bit `r` is set in `mask`:
        - Remove one copy of `r` via `base = mask ^ (1 << r)`.
        - For each `left` from `0` to `r / 2 - 1`:
            - Let `right = r - 2 - left` and `nxt = base`.
            - Toggle bit `left` if `left >= 2`, and toggle bit `right` if `right >= 2`.
            - If `!dfs(nxt)`, store `memo[mask] = true` and return `true`.
    - Store `memo[mask] = false` and return `false`.
3. Return `dfs(initialMask)`.

::tabs-start

```python
class Solution:
    def canWin(self, currentState: str) -> bool:
        initial_mask = 0
        max_run = 0
        run = 0

        for c in currentState:
            if c == "+":
                run += 1
            else:
                if run >= 2:
                    initial_mask ^= 1 << run
                    if run > max_run:
                        max_run = run
                run = 0
        if run >= 2:
            initial_mask ^= 1 << run
            if run > max_run:
                max_run = run

        memo = {}

        def dfs(mask: int) -> bool:
            if mask == 0:
                return False
            if mask in memo:
                return memo[mask]

            for r in range(2, max_run + 1):
                if not (mask & (1 << r)):
                    continue
                base = mask ^ (1 << r)
                for left in range(r // 2):
                    right = r - 2 - left
                    nxt = base
                    if left >= 2:
                        nxt ^= 1 << left
                    if right >= 2:
                        nxt ^= 1 << right
                    if not dfs(nxt):
                        memo[mask] = True
                        return True

            memo[mask] = False
            return False

        return dfs(initial_mask)
```

```java
public class Solution {
    public boolean canWin(String currentState) {
        int initialMask = 0;
        int maxRun = 0;
        int run = 0;

        for (int i = 0; i < currentState.length(); i++) {
            if (currentState.charAt(i) == '+') {
                run++;
            } else {
                if (run >= 2) {
                    initialMask ^= (1 << run);
                    maxRun = Math.max(maxRun, run);
                }
                run = 0;
            }
        }
        if (run >= 2) {
            initialMask ^= (1 << run);
            maxRun = Math.max(maxRun, run);
        }

        Map<Integer, Boolean> memo = new HashMap<>();
        return dfs(initialMask, maxRun, memo);
    }

    private boolean dfs(int mask, int maxRun, Map<Integer, Boolean> memo) {
        if (mask == 0) {
            return false;
        }
        Boolean cached = memo.get(mask);
        if (cached != null) {
            return cached;
        }

        for (int r = 2; r <= maxRun; r++) {
            if ((mask & (1 << r)) == 0) {
                continue;
            }
            int base = mask ^ (1 << r);
            for (int left = 0; left < r / 2; left++) {
                int right = r - 2 - left;
                int nxt = base;
                if (left >= 2) nxt ^= (1 << left);
                if (right >= 2) nxt ^= (1 << right);
                if (!dfs(nxt, maxRun, memo)) {
                    memo.put(mask, true);
                    return true;
                }
            }
        }

        memo.put(mask, false);
        return false;
    }
}
```

```cpp
class Solution {
public:
    bool canWin(string currentState) {
        int initialMask = 0, maxRun = 0, run = 0;
        for (char c : currentState) {
            if (c == '+') {
                run++;
            } else {
                if (run >= 2) {
                    initialMask ^= (1 << run);
                    maxRun = max(maxRun, run);
                }
                run = 0;
            }
        }
        if (run >= 2) {
            initialMask ^= (1 << run);
            maxRun = max(maxRun, run);
        }

        unordered_map<int, bool> memo;
        return dfs(initialMask, maxRun, memo);
    }

private:
    bool dfs(int mask, int maxRun, unordered_map<int, bool>& memo) {
        if (mask == 0) return false;
        auto it = memo.find(mask);
        if (it != memo.end()) return it->second;

        for (int r = 2; r <= maxRun; r++) {
            if (!(mask & (1 << r))) continue;
            int base = mask ^ (1 << r);
            for (int left = 0; left < r / 2; left++) {
                int right = r - 2 - left;
                int nxt = base;
                if (left >= 2) nxt ^= (1 << left);
                if (right >= 2) nxt ^= (1 << right);
                if (!dfs(nxt, maxRun, memo)) {
                    return memo[mask] = true;
                }
            }
        }

        return memo[mask] = false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} currentState
     * @return {boolean}
     */
    canWin(currentState) {
        let initialMask = 0;
        let maxRun = 0;
        let run = 0;

        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
            } else {
                if (run >= 2) {
                    initialMask ^= 1 << run;
                    if (run > maxRun) maxRun = run;
                }
                run = 0;
            }
        }
        if (run >= 2) {
            initialMask ^= 1 << run;
            if (run > maxRun) maxRun = run;
        }

        const memo = new Map();

        const dfs = (mask) => {
            if (mask === 0) return false;
            if (memo.has(mask)) return memo.get(mask);

            for (let r = 2; r <= maxRun; r++) {
                if ((mask & (1 << r)) === 0) continue;
                const base = mask ^ (1 << r);
                for (let left = 0; left < r >> 1; left++) {
                    const right = r - 2 - left;
                    let nxt = base;
                    if (left >= 2) nxt ^= 1 << left;
                    if (right >= 2) nxt ^= 1 << right;
                    if (!dfs(nxt)) {
                        memo.set(mask, true);
                        return true;
                    }
                }
            }

            memo.set(mask, false);
            return false;
        };

        return dfs(initialMask);
    }
}
```

```csharp
public class Solution {
    public bool CanWin(string currentState) {
        int initialMask = 0, maxRun = 0, run = 0;
        foreach (char c in currentState) {
            if (c == '+') {
                run++;
            } else {
                if (run >= 2) {
                    initialMask ^= (1 << run);
                    if (run > maxRun) maxRun = run;
                }
                run = 0;
            }
        }
        if (run >= 2) {
            initialMask ^= (1 << run);
            if (run > maxRun) maxRun = run;
        }

        var memo = new Dictionary<int, bool>();
        return Dfs(initialMask, maxRun, memo);
    }

    private bool Dfs(int mask, int maxRun, Dictionary<int, bool> memo) {
        if (mask == 0) return false;
        if (memo.TryGetValue(mask, out bool cached)) return cached;

        for (int r = 2; r <= maxRun; r++) {
            if ((mask & (1 << r)) == 0) continue;
            int baseMask = mask ^ (1 << r);
            for (int left = 0; left < r / 2; left++) {
                int right = r - 2 - left;
                int nxt = baseMask;
                if (left >= 2) nxt ^= (1 << left);
                if (right >= 2) nxt ^= (1 << right);
                if (!Dfs(nxt, maxRun, memo)) {
                    memo[mask] = true;
                    return true;
                }
            }
        }

        memo[mask] = false;
        return false;
    }
}
```

```go
func canWin(currentState string) bool {
    initialMask, maxRun, run := 0, 0, 0
    for i := 0; i < len(currentState); i++ {
        if currentState[i] == '+' {
            run++
        } else {
            if run >= 2 {
                initialMask ^= 1 << run
                if run > maxRun {
                    maxRun = run
                }
            }
            run = 0
        }
    }
    if run >= 2 {
        initialMask ^= 1 << run
        if run > maxRun {
            maxRun = run
        }
    }

    memo := make(map[int]bool)

    var dfs func(mask int) bool
    dfs = func(mask int) bool {
        if mask == 0 {
            return false
        }
        if val, ok := memo[mask]; ok {
            return val
        }

        for r := 2; r <= maxRun; r++ {
            if mask&(1<<r) == 0 {
                continue
            }
            base := mask ^ (1 << r)
            for left := 0; left < r/2; left++ {
                right := r - 2 - left
                nxt := base
                if left >= 2 {
                    nxt ^= 1 << left
                }
                if right >= 2 {
                    nxt ^= 1 << right
                }
                if !dfs(nxt) {
                    memo[mask] = true
                    return true
                }
            }
        }

        memo[mask] = false
        return false
    }

    return dfs(initialMask)
}
```

```kotlin
class Solution {
    fun canWin(currentState: String): Boolean {
        var initialMask = 0
        var maxRun = 0
        var run = 0

        for (c in currentState) {
            if (c == '+') {
                run++
            } else {
                if (run >= 2) {
                    initialMask = initialMask xor (1 shl run)
                    maxRun = maxOf(maxRun, run)
                }
                run = 0
            }
        }
        if (run >= 2) {
            initialMask = initialMask xor (1 shl run)
            maxRun = maxOf(maxRun, run)
        }

        val memo = mutableMapOf<Int, Boolean>()

        fun dfs(mask: Int): Boolean {
            if (mask == 0) return false
            memo[mask]?.let { return it }

            for (r in 2..maxRun) {
                if (mask and (1 shl r) == 0) continue
                val base = mask xor (1 shl r)
                for (left in 0 until r / 2) {
                    val right = r - 2 - left
                    var nxt = base
                    if (left >= 2) nxt = nxt xor (1 shl left)
                    if (right >= 2) nxt = nxt xor (1 shl right)
                    if (!dfs(nxt)) {
                        memo[mask] = true
                        return true
                    }
                }
            }

            memo[mask] = false
            return false
        }

        return dfs(initialMask)
    }
}
```

```swift
class Solution {
    func canWin(_ currentState: String) -> Bool {
        var initialMask = 0
        var maxRun = 0
        var run = 0

        for c in currentState {
            if c == "+" {
                run += 1
            } else {
                if run >= 2 {
                    initialMask ^= (1 << run)
                    maxRun = max(maxRun, run)
                }
                run = 0
            }
        }
        if run >= 2 {
            initialMask ^= (1 << run)
            maxRun = max(maxRun, run)
        }

        var memo: [Int: Bool] = [:]

        func dfs(_ mask: Int) -> Bool {
            if mask == 0 { return false }
            if let cached = memo[mask] { return cached }

            if maxRun >= 2 {
                for r in 2...maxRun {
                    if (mask & (1 << r)) == 0 { continue }
                    let base = mask ^ (1 << r)
                    for left in 0..<(r / 2) {
                        let right = r - 2 - left
                        var nxt = base
                        if left >= 2 { nxt ^= (1 << left) }
                        if right >= 2 { nxt ^= (1 << right) }
                        if !dfs(nxt) {
                            memo[mask] = true
                            return true
                        }
                    }
                }
            }

            memo[mask] = false
            return false
        }

        return dfs(initialMask)
    }
}
```

```rust
impl Solution {
    pub fn can_win(current_state: String) -> bool {
        let mut initial_mask = 0u32;
        let mut max_run = 0usize;
        let mut run = 0usize;

        for b in current_state.bytes() {
            if b == b'+' {
                run += 1;
            } else {
                if run >= 2 {
                    initial_mask ^= 1u32 << run;
                    max_run = max_run.max(run);
                }
                run = 0;
            }
        }
        if run >= 2 {
            initial_mask ^= 1u32 << run;
            max_run = max_run.max(run);
        }

        fn dfs(
            mask: u32,
            max_run: usize,
            memo: &mut std::collections::HashMap<u32, bool>,
        ) -> bool {
            if mask == 0 {
                return false;
            }
            if let Some(&cached) = memo.get(&mask) {
                return cached;
            }

            for r in 2..=max_run {
                if mask & (1u32 << r) == 0 {
                    continue;
                }
                let base = mask ^ (1u32 << r);
                for left in 0..(r / 2) {
                    let right = r - 2 - left;
                    let mut nxt = base;
                    if left >= 2 {
                        nxt ^= 1u32 << left;
                    }
                    if right >= 2 {
                        nxt ^= 1u32 << right;
                    }
                    if !dfs(nxt, max_run, memo) {
                        memo.insert(mask, true);
                        return true;
                    }
                }
            }

            memo.insert(mask, false);
            false
        }

        let mut memo = std::collections::HashMap::new();
        dfs(initial_mask, max_run, &mut memo)
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} currentState
     * @return {boolean}
     */
    canWin(currentState: string): boolean {
        let initialMask = 0;
        let maxRun = 0;
        let run = 0;

        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
            } else {
                if (run >= 2) {
                    initialMask ^= 1 << run;
                    if (run > maxRun) maxRun = run;
                }
                run = 0;
            }
        }
        if (run >= 2) {
            initialMask ^= 1 << run;
            if (run > maxRun) maxRun = run;
        }

        const memo = new Map<number, boolean>();

        const dfs = (mask: number): boolean => {
            if (mask === 0) return false;
            const cached = memo.get(mask);
            if (cached !== undefined) return cached;

            for (let r = 2; r <= maxRun; r++) {
                if ((mask & (1 << r)) === 0) continue;
                const base = mask ^ (1 << r);
                for (let left = 0; left < r >> 1; left++) {
                    const right = r - 2 - left;
                    let nxt = base;
                    if (left >= 2) nxt ^= 1 << left;
                    if (right >= 2) nxt ^= 1 << right;
                    if (!dfs(nxt)) {
                        memo.set(mask, true);
                        return true;
                    }
                }
            }

            memo.set(mask, false);
            return false;
        };

        return dfs(initialMask);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M^2 \cdot 2^M)$
- Space complexity: $O(2^M)$

> Where $n$ is the length of `currentState` and $M$ is the length of the longest contiguous run of `+` ($M \le 20$).

---

## 2. Sprague-Grundy Theorem (Dynamic Programming)

### Intuition

Flip Game II is a finite, impartial two-player game under normal play (the player with no legal move loses), and each contiguous run of `+` acts as an independent subgame. By the **Sprague-Grundy theorem**, every impartial game position is equivalent to a single Nim heap whose size is its Grundy number $g(L)$, and a combined game of independent runs of lengths $L_1, L_2, \dots, L_k$ is a winning position for the first player if and only if:

$g(L_1) \oplus g(L_2) \oplus \dots \oplus g(L_k) \neq 0$

For a run of length $L$, flipping a pair `++` splits it into two independent runs of lengths `left` and `L - 2 - left`, whose combined Grundy value is $g(\text{left}) \oplus g(L - 2 - \text{left})$. Therefore, $g(L)$ is simply the minimum excludant ($\text{mex}$)—the smallest non-negative integer not present among those reachable XOR values—with base cases $g(0) = g(1) = 0$.

### Algorithm

1. Scan `currentState` once to find `maxRun`, the longest contiguous run of `+`. If `maxRun < 2`, return `false`.
2. Create an array `grundy` of length `maxRun + 1` initialized to `0`.
3. For each `length` from `2` to `maxRun`:
    - Collect `grundy[left] ^ grundy[length - 2 - left]` for all `0 <= left < length / 2` in a hash set `seen`.
    - Find the smallest non-negative integer `mex` not in `seen` and assign `grundy[length] = mex`.
4. Scan `currentState` again, XORing `grundy[run]` into `xorSum` at the end of every contiguous run of `+`.
5. Return `xorSum != 0`.

::tabs-start

```python
class Solution:
    def canWin(self, currentState: str) -> bool:
        max_run = 0
        run = 0
        for c in currentState:
            if c == "+":
                run += 1
                if run > max_run:
                    max_run = run
            else:
                run = 0

        if max_run < 2:
            return False

        grundy = [0] * (max_run + 1)
        for length in range(2, max_run + 1):
            seen = {grundy[left] ^ grundy[length - 2 - left] for left in range(length // 2)}
            mex = 0
            while mex in seen:
                mex += 1
            grundy[length] = mex

        xor_sum = 0
        run = 0
        for c in currentState:
            if c == "+":
                run += 1
            else:
                xor_sum ^= grundy[run]
                run = 0
        xor_sum ^= grundy[run]

        return xor_sum != 0
```

```java
public class Solution {
    public boolean canWin(String currentState) {
        int maxRun = 0, run = 0;
        for (int i = 0; i < currentState.length(); i++) {
            if (currentState.charAt(i) == '+') {
                run++;
                if (run > maxRun) maxRun = run;
            } else {
                run = 0;
            }
        }
        if (maxRun < 2) {
            return false;
        }

        int[] grundy = new int[maxRun + 1];
        for (int length = 2; length <= maxRun; length++) {
            Set<Integer> seen = new HashSet<>();
            for (int left = 0; left < length / 2; left++) {
                seen.add(grundy[left] ^ grundy[length - 2 - left]);
            }
            int mex = 0;
            while (seen.contains(mex)) {
                mex++;
            }
            grundy[length] = mex;
        }

        int xorSum = 0;
        run = 0;
        for (int i = 0; i < currentState.length(); i++) {
            if (currentState.charAt(i) == '+') {
                run++;
            } else {
                xorSum ^= grundy[run];
                run = 0;
            }
        }
        xorSum ^= grundy[run];

        return xorSum != 0;
    }
}
```

```cpp
class Solution {
public:
    bool canWin(string currentState) {
        int maxRun = 0, run = 0;
        for (char c : currentState) {
            if (c == '+') {
                run++;
                maxRun = max(maxRun, run);
            } else {
                run = 0;
            }
        }
        if (maxRun < 2) {
            return false;
        }

        vector<int> grundy(maxRun + 1, 0);
        for (int length = 2; length <= maxRun; length++) {
            unordered_set<int> seen;
            for (int left = 0; left < length / 2; left++) {
                seen.insert(grundy[left] ^ grundy[length - 2 - left]);
            }
            int mex = 0;
            while (seen.count(mex)) {
                mex++;
            }
            grundy[length] = mex;
        }

        int xorSum = 0;
        run = 0;
        for (char c : currentState) {
            if (c == '+') {
                run++;
            } else {
                xorSum ^= grundy[run];
                run = 0;
            }
        }
        xorSum ^= grundy[run];

        return xorSum != 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} currentState
     * @return {boolean}
     */
    canWin(currentState) {
        let maxRun = 0;
        let run = 0;
        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
                if (run > maxRun) maxRun = run;
            } else {
                run = 0;
            }
        }
        if (maxRun < 2) return false;

        const grundy = new Int32Array(maxRun + 1);
        for (let length = 2; length <= maxRun; length++) {
            const seen = new Set();
            for (let left = 0; left < length >> 1; left++) {
                seen.add(grundy[left] ^ grundy[length - 2 - left]);
            }
            let mex = 0;
            while (seen.has(mex)) mex++;
            grundy[length] = mex;
        }

        let xorSum = 0;
        run = 0;
        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
            } else {
                xorSum ^= grundy[run];
                run = 0;
            }
        }
        xorSum ^= grundy[run];

        return xorSum !== 0;
    }
}
```

```csharp
public class Solution {
    public bool CanWin(string currentState) {
        int maxRun = 0, run = 0;
        foreach (char c in currentState) {
            if (c == '+') {
                run++;
                if (run > maxRun) maxRun = run;
            } else {
                run = 0;
            }
        }
        if (maxRun < 2) {
            return false;
        }

        int[] grundy = new int[maxRun + 1];
        for (int length = 2; length <= maxRun; length++) {
            var seen = new HashSet<int>();
            for (int left = 0; left < length / 2; left++) {
                seen.Add(grundy[left] ^ grundy[length - 2 - left]);
            }
            int mex = 0;
            while (seen.Contains(mex)) {
                mex++;
            }
            grundy[length] = mex;
        }

        int xorSum = 0;
        run = 0;
        foreach (char c in currentState) {
            if (c == '+') {
                run++;
            } else {
                xorSum ^= grundy[run];
                run = 0;
            }
        }
        xorSum ^= grundy[run];

        return xorSum != 0;
    }
}
```

```go
func canWin(currentState string) bool {
    maxRun, run := 0, 0
    for i := 0; i < len(currentState); i++ {
        if currentState[i] == '+' {
            run++
            if run > maxRun {
                maxRun = run
            }
        } else {
            run = 0
        }
    }
    if maxRun < 2 {
        return false
    }

    grundy := make([]int, maxRun+1)
    for length := 2; length <= maxRun; length++ {
        seen := make(map[int]bool)
        for left := 0; left < length/2; left++ {
            seen[grundy[left]^grundy[length-2-left]] = true
        }
        mex := 0
        for seen[mex] {
            mex++
        }
        grundy[length] = mex
    }

    xorSum := 0
    run = 0
    for i := 0; i < len(currentState); i++ {
        if currentState[i] == '+' {
            run++
        } else {
            xorSum ^= grundy[run]
            run = 0
        }
    }
    xorSum ^= grundy[run]

    return xorSum != 0
}
```

```kotlin
class Solution {
    fun canWin(currentState: String): Boolean {
        var maxRun = 0
        var run = 0
        for (c in currentState) {
            if (c == '+') {
                run++
                maxRun = maxOf(maxRun, run)
            } else {
                run = 0
            }
        }
        if (maxRun < 2) return false

        val grundy = IntArray(maxRun + 1)
        for (length in 2..maxRun) {
            val seen = mutableSetOf<Int>()
            for (left in 0 until length / 2) {
                seen.add(grundy[left] xor grundy[length - 2 - left])
            }
            var mex = 0
            while (mex in seen) {
                mex++
            }
            grundy[length] = mex
        }

        var xorSum = 0
        run = 0
        for (c in currentState) {
            if (c == '+') {
                run++
            } else {
                xorSum = xorSum xor grundy[run]
                run = 0
            }
        }
        xorSum = xorSum xor grundy[run]

        return xorSum != 0
    }
}
```

```swift
class Solution {
    func canWin(_ currentState: String) -> Bool {
        var maxRun = 0
        var run = 0
        for c in currentState {
            if c == "+" {
                run += 1
                maxRun = max(maxRun, run)
            } else {
                run = 0
            }
        }
        if maxRun < 2 { return false }

        var grundy = Array(repeating: 0, count: maxRun + 1)
        for length in 2...maxRun {
            var seen = Set<Int>()
            for left in 0..<(length / 2) {
                seen.insert(grundy[left] ^ grundy[length - 2 - left])
            }
            var mex = 0
            while seen.contains(mex) {
                mex += 1
            }
            grundy[length] = mex
        }

        var xorSum = 0
        run = 0
        for c in currentState {
            if c == "+" {
                run += 1
            } else {
                xorSum ^= grundy[run]
                run = 0
            }
        }
        xorSum ^= grundy[run]

        return xorSum != 0
    }
}
```

```rust
impl Solution {
    pub fn can_win(current_state: String) -> bool {
        let mut max_run = 0usize;
        let mut run = 0usize;
        for b in current_state.bytes() {
            if b == b'+' {
                run += 1;
                max_run = max_run.max(run);
            } else {
                run = 0;
            }
        }
        if max_run < 2 {
            return false;
        }

        let mut grundy = vec![0usize; max_run + 1];
        for length in 2..=max_run {
            let mut seen = std::collections::HashSet::new();
            for left in 0..(length / 2) {
                seen.insert(grundy[left] ^ grundy[length - 2 - left]);
            }
            let mut mex = 0;
            while seen.contains(&mex) {
                mex += 1;
            }
            grundy[length] = mex;
        }

        let mut xor_sum = 0;
        run = 0;
        for b in current_state.bytes() {
            if b == b'+' {
                run += 1;
            } else {
                xor_sum ^= grundy[run];
                run = 0;
            }
        }
        xor_sum ^= grundy[run];

        xor_sum != 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} currentState
     * @return {boolean}
     */
    canWin(currentState: string): boolean {
        let maxRun = 0;
        let run = 0;
        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
                if (run > maxRun) maxRun = run;
            } else {
                run = 0;
            }
        }
        if (maxRun < 2) return false;

        const grundy = new Int32Array(maxRun + 1);
        for (let length = 2; length <= maxRun; length++) {
            const seen = new Set<number>();
            for (let left = 0; left < length >> 1; left++) {
                seen.add(grundy[left] ^ grundy[length - 2 - left]);
            }
            let mex = 0;
            while (seen.has(mex)) mex++;
            grundy[length] = mex;
        }

        let xorSum = 0;
        run = 0;
        for (let i = 0; i < currentState.length; i++) {
            if (currentState[i] === '+') {
                run++;
            } else {
                xorSum ^= grundy[run];
                run = 0;
            }
        }
        xorSum ^= grundy[run];

        return xorSum !== 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + M^2)$
- Space complexity: $O(M)$

> Where $n$ is the length of `currentState` and $M$ is the length of the longest contiguous run of `+` ($M \le 20$).

---

## Common Pitfalls

### Memoizing Only on the Raw String State

Caching results keyed by the full string `currentState` fails to exploit the independence and symmetry of separate `+` runs. On long inputs with multiple runs of length `20` (such as `"++++++++++++++++++++-++++++++++++++++++++"`), the Cartesian product of reachable string states explodes and causes Time Limit Exceeded. Decomposing into independent runs or computing Grundy numbers avoids this blowup completely.

### Checking Whether Any Winning Sequence Exists Instead of Forced Wins

A common game-tree mistake is returning `true` when there is *some* path where the first player wins, rather than when the first player can force a win against *every* optimal response. The first player wins from a state if and only if there exists at least one move whose resulting state returns `false` (meaning the opponent cannot force a win from there).

### Treating Separated Runs with Boolean OR Instead of XOR

Because two winning subgames can cancel each other out (for instance, `"++-++"` consists of two winning `"++"` runs, yet the first player loses), combining subgames with logical OR gives the wrong answer. Independent impartial subgames must be combined using the bitwise XOR of their Grundy numbers.
