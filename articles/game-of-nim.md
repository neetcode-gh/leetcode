## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Bit Manipulation & XOR** - Understanding bitwise XOR properties (`a ^ a = 0`, `a ^ 0 = a`, commutativity, and associativity)
- **Game Theory (Impartial Games)** - Recognizing winning (N) and losing (P) states where a state is winning if at least one move leads to a losing state
- **Dynamic Programming (Memoization)** - Caching subproblem results using a canonical state key to avoid recomputing equivalent game configurations

---

## 1. Game Theory DP (Memoization)

### Intuition

This is a finite impartial game with perfect information: a position is a **winning state** for the current player if and only if there exists at least one legal move (removing `1` to `piles[i]` stones from some nonempty pile) that leaves the opponent in a **losing state**. If all piles are empty, the current player has no legal move and loses.

Because the order of the piles does not affect the outcome of the game, we can canonicalize any state by sorting the positive pile sizes and packing each size (in the range `1..7`, 3 bits per pile) into a single integer key. With at most `7` piles of size at most `7`, canonicalizing shrinks the state space from $8^7 \approx 2 \times 10^6$ states down to at most $\binom{7 + 7}{7} = 3,432$ distinct states, making memoized DFS fast.

### Algorithm

1. Initialize a memoization map `memo` mapping canonical integer state keys to booleans.
2. Define a recursive function `canWin(state)`:
   - Sort the positive pile counts and pack them 3 bits at a time into an integer `key`.
   - If `key == 0` (no stones remain), return `false`.
   - If `key` is in `memo`, return `memo[key]`.
   - Iterate over distinct positive pile sizes in the sorted state:
     - For each possible new pile size `rem` from `0` to `pile - 1`, form the next state and recursively check `canWin(nextState)`.
     - If any move returns `false` (opponent loses), store `memo[key] = true` and return `true`.
   - Store `memo[key] = false` and return `false`.
3. Return `canWin(piles)`.

::tabs-start

```python
class Solution:
    def nimGame(self, piles: List[int]) -> bool:
        memo = {}

        def can_win(state: tuple[int, ...]) -> bool:
            if not state:
                return False
            if state in memo:
                return memo[state]

            for i, pile in enumerate(state):
                if i > 0 and state[i] == state[i - 1]:
                    continue
                for rem in range(pile):
                    nxt = list(state)
                    if rem == 0:
                        nxt.pop(i)
                    else:
                        nxt[i] = rem
                        nxt.sort()
                    if not can_win(tuple(nxt)):
                        memo[state] = True
                        return True

            memo[state] = False
            return False

        return can_win(tuple(sorted(p for p in piles if p > 0)))
```

```java
public class Solution {
    public boolean nimGame(int[] piles) {
        Map<Integer, Boolean> memo = new HashMap<>();
        int[] state = piles.clone();
        Arrays.sort(state);
        return canWin(state, memo);
    }

    private boolean canWin(int[] state, Map<Integer, Boolean> memo) {
        int key = encode(state);
        if (key == 0) {
            return false;
        }
        if (memo.containsKey(key)) {
            return memo.get(key);
        }

        for (int i = 0; i < state.length; i++) {
            if (state[i] == 0 || (i > 0 && state[i] == state[i - 1])) {
                continue;
            }
            for (int rem = 0; rem < state[i]; rem++) {
                int[] next = state.clone();
                next[i] = rem;
                Arrays.sort(next);
                if (!canWin(next, memo)) {
                    memo.put(key, true);
                    return true;
                }
            }
        }

        memo.put(key, false);
        return false;
    }

    private int encode(int[] state) {
        int key = 0;
        for (int pile : state) {
            if (pile > 0) {
                key = (key << 3) | pile;
            }
        }
        return key;
    }
}
```

```cpp
class Solution {
public:
    bool nimGame(vector<int>& piles) {
        unordered_map<int, bool> memo;
        vector<int> state = piles;
        sort(state.begin(), state.end());
        return canWin(state, memo);
    }

private:
    int encode(const vector<int>& state) {
        int key = 0;
        for (int pile : state) {
            if (pile > 0) {
                key = (key << 3) | pile;
            }
        }
        return key;
    }

    bool canWin(const vector<int>& state, unordered_map<int, bool>& memo) {
        int key = encode(state);
        if (key == 0) {
            return false;
        }
        auto it = memo.find(key);
        if (it != memo.end()) {
            return it->second;
        }

        for (int i = 0; i < (int)state.size(); i++) {
            if (state[i] == 0 || (i > 0 && state[i] == state[i - 1])) {
                continue;
            }
            for (int rem = 0; rem < state[i]; rem++) {
                vector<int> next = state;
                next[i] = rem;
                sort(next.begin(), next.end());
                if (!canWin(next, memo)) {
                    return memo[key] = true;
                }
            }
        }

        return memo[key] = false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} piles
     * @return {boolean}
     */
    nimGame(piles) {
        const memo = new Map();

        const encode = (state) => {
            let key = 0;
            for (const pile of state) {
                if (pile > 0) {
                    key = (key << 3) | pile;
                }
            }
            return key;
        };

        const canWin = (state) => {
            const key = encode(state);
            if (key === 0) return false;
            if (memo.has(key)) return memo.get(key);

            for (let i = 0; i < state.length; i++) {
                if (state[i] === 0 || (i > 0 && state[i] === state[i - 1])) {
                    continue;
                }
                for (let rem = 0; rem < state[i]; rem++) {
                    const next = state.slice();
                    next[i] = rem;
                    next.sort((a, b) => a - b);
                    if (!canWin(next)) {
                        memo.set(key, true);
                        return true;
                    }
                }
            }

            memo.set(key, false);
            return false;
        };

        const initial = piles.slice().sort((a, b) => a - b);
        return canWin(initial);
    }
}
```

```csharp
public class Solution {
    public bool NimGame(int[] piles) {
        var memo = new Dictionary<int, bool>();
        int[] state = (int[])piles.Clone();
        Array.Sort(state);
        return CanWin(state, memo);
    }

    private bool CanWin(int[] state, Dictionary<int, bool> memo) {
        int key = Encode(state);
        if (key == 0) {
            return false;
        }
        if (memo.TryGetValue(key, out bool cached)) {
            return cached;
        }

        for (int i = 0; i < state.Length; i++) {
            if (state[i] == 0 || (i > 0 && state[i] == state[i - 1])) {
                continue;
            }
            for (int rem = 0; rem < state[i]; rem++) {
                int[] next = (int[])state.Clone();
                next[i] = rem;
                Array.Sort(next);
                if (!CanWin(next, memo)) {
                    memo[key] = true;
                    return true;
                }
            }
        }

        memo[key] = false;
        return false;
    }

    private int Encode(int[] state) {
        int key = 0;
        foreach (int pile in state) {
            if (pile > 0) {
                key = (key << 3) | pile;
            }
        }
        return key;
    }
}
```

```go
func nimGame(piles []int) bool {
    memo := make(map[int]bool)

    encode := func(state []int) int {
        key := 0
        for _, pile := range state {
            if pile > 0 {
                key = (key << 3) | pile
            }
        }
        return key
    }

    var canWin func(state []int) bool
    canWin = func(state []int) bool {
        key := encode(state)
        if key == 0 {
            return false
        }
        if res, ok := memo[key]; ok {
            return res
        }

        for i := 0; i < len(state); i++ {
            if state[i] == 0 || (i > 0 && state[i] == state[i-1]) {
                continue
            }
            for rem := 0; rem < state[i]; rem++ {
                next := make([]int, len(state))
                copy(next, state)
                next[i] = rem
                sort.Ints(next)
                if !canWin(next) {
                    memo[key] = true
                    return true
                }
            }
        }

        memo[key] = false
        return false
    }

    initial := make([]int, len(piles))
    copy(initial, piles)
    sort.Ints(initial)
    return canWin(initial)
}
```

```kotlin
class Solution {
    fun nimGame(piles: IntArray): Boolean {
        val memo = HashMap<Int, Boolean>()
        val initial = piles.copyOf()
        initial.sort()
        return canWin(initial, memo)
    }

    private fun encode(state: IntArray): Int {
        var key = 0
        for (pile in state) {
            if (pile > 0) {
                key = (key shl 3) or pile
            }
        }
        return key
    }

    private fun canWin(state: IntArray, memo: HashMap<Int, Boolean>): Boolean {
        val key = encode(state)
        if (key == 0) return false
        memo[key]?.let { return it }

        for (i in state.indices) {
            if (state[i] == 0 || (i > 0 && state[i] == state[i - 1])) {
                continue
            }
            for (rem in 0 until state[i]) {
                val next = state.copyOf()
                next[i] = rem
                next.sort()
                if (!canWin(next, memo)) {
                    memo[key] = true
                    return true
                }
            }
        }

        memo[key] = false
        return false
    }
}
```

```swift
class Solution {
    func nimGame(_ piles: [Int]) -> Bool {
        var memo: [Int: Bool] = [:]

        func encode(_ state: [Int]) -> Int {
            var key = 0
            for pile in state where pile > 0 {
                key = (key << 3) | pile
            }
            return key
        }

        func canWin(_ state: [Int]) -> Bool {
            let key = encode(state)
            if key == 0 {
                return false
            }
            if let cached = memo[key] {
                return cached
            }

            for i in 0..<state.count {
                if state[i] == 0 || (i > 0 && state[i] == state[i - 1]) {
                    continue
                }
                for rem in 0..<state[i] {
                    var next = state
                    next[i] = rem
                    next.sort()
                    if !canWin(next) {
                        memo[key] = true
                        return true
                    }
                }
            }

            memo[key] = false
            return false
        }

        return canWin(piles.sorted())
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn nim_game(piles: Vec<i32>) -> bool {
        let mut memo = HashMap::new();
        let mut state = piles;
        state.sort_unstable();
        Self::can_win(&state, &mut memo)
    }

    fn encode(state: &[i32]) -> i32 {
        let mut key = 0;
        for &pile in state {
            if pile > 0 {
                key = (key << 3) | pile;
            }
        }
        key
    }

    fn can_win(state: &[i32], memo: &mut HashMap<i32, bool>) -> bool {
        let key = Self::encode(state);
        if key == 0 {
            return false;
        }
        if let Some(&cached) = memo.get(&key) {
            return cached;
        }

        for i in 0..state.len() {
            if state[i] == 0 || (i > 0 && state[i] == state[i - 1]) {
                continue;
            }
            for rem in 0..state[i] {
                let mut next = state.to_vec();
                next[i] = rem;
                next.sort_unstable();
                if !Self::can_win(&next, memo) {
                    memo.insert(key, true);
                    return true;
                }
            }
        }

        memo.insert(key, false);
        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} piles
     * @return {boolean}
     */
    nimGame(piles: number[]): boolean {
        const memo = new Map<number, boolean>();

        const encode = (state: number[]): number => {
            let key = 0;
            for (const pile of state) {
                if (pile > 0) {
                    key = (key << 3) | pile;
                }
            }
            return key;
        };

        const canWin = (state: number[]): boolean => {
            const key = encode(state);
            if (key === 0) return false;
            const cached = memo.get(key);
            if (cached !== undefined) return cached;

            for (let i = 0; i < state.length; i++) {
                if (state[i] === 0 || (i > 0 && state[i] === state[i - 1])) {
                    continue;
                }
                for (let rem = 0; rem < state[i]; rem++) {
                    const next = state.slice();
                    next[i] = rem;
                    next.sort((a, b) => a - b);
                    if (!canWin(next)) {
                        memo.set(key, true);
                        return true;
                    }
                }
            }

            memo.set(key, false);
            return false;
        };

        const initial = piles.slice().sort((a, b) => a - b);
        return canWin(initial);
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(\binom{n + m}{n} \cdot n \cdot m \cdot n \log n)$
- Space complexity: $O(\binom{n + m}{n})$

> Where $n$ is the number of piles and $m$ is the maximum pile size. With $n, m \le 7$, there are at most $\binom{14}{7} = 3,432$ distinct canonical states.

---

## 2. Bit Manipulation (Nim-Sum / Sprague-Grundy Theorem)

### Intuition

By the Sprague-Grundy (Bouton's) theorem for the Game of Nim, Alice can force a win if and only if the bitwise XOR of all pile sizes — called the **nim-sum** — is non-zero.

Three facts prove this invariant:
- **Terminal state**: When all piles are `0`, the nim-sum is `0` and the player to move loses.
- **From nim-sum `0` to non-zero**: Changing any single pile modifies at least one bit of the XOR, so every legal move from a nim-sum of `0` leaves a non-zero nim-sum.
- **From non-zero nim-sum `s` to `0`**: Let $b$ be the highest set bit of `s`. At least one pile `p` must also have bit $b$ set. Setting that pile to `p ^ s` clears bit $b$, which guarantees `p ^ s < p` (a valid reduction) and transforms the new nim-sum into `s ^ p ^ (p ^ s) = 0`.

Thus, starting from a non-zero nim-sum, Alice can always hand Bob a nim-sum of `0` until Bob faces all empty piles and loses.

### Algorithm

1. Initialize `nimSum = 0`.
2. For each `pile` in `piles`, update `nimSum ^= pile`.
3. Return `nimSum != 0`.

::tabs-start

```python
class Solution:
    def nimGame(self, piles: List[int]) -> bool:
        nim_sum = 0
        for pile in piles:
            nim_sum ^= pile
        return nim_sum != 0
```

```java
public class Solution {
    public boolean nimGame(int[] piles) {
        int nimSum = 0;
        for (int pile : piles) {
            nimSum ^= pile;
        }
        return nimSum != 0;
    }
}
```

```cpp
class Solution {
public:
    bool nimGame(vector<int>& piles) {
        int nimSum = 0;
        for (int pile : piles) {
            nimSum ^= pile;
        }
        return nimSum != 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} piles
     * @return {boolean}
     */
    nimGame(piles) {
        let nimSum = 0;
        for (const pile of piles) {
            nimSum ^= pile;
        }
        return nimSum !== 0;
    }
}
```

```csharp
public class Solution {
    public bool NimGame(int[] piles) {
        int nimSum = 0;
        foreach (int pile in piles) {
            nimSum ^= pile;
        }
        return nimSum != 0;
    }
}
```

```go
func nimGame(piles []int) bool {
    nimSum := 0
    for _, pile := range piles {
        nimSum ^= pile
    }
    return nimSum != 0
}
```

```kotlin
class Solution {
    fun nimGame(piles: IntArray): Boolean {
        var nimSum = 0
        for (pile in piles) {
            nimSum = nimSum xor pile
        }
        return nimSum != 0
    }
}
```

```swift
class Solution {
    func nimGame(_ piles: [Int]) -> Bool {
        var nimSum = 0
        for pile in piles {
            nimSum ^= pile
        }
        return nimSum != 0
    }
}
```

```rust
impl Solution {
    pub fn nim_game(piles: Vec<i32>) -> bool {
        let mut nim_sum = 0;
        for pile in piles {
            nim_sum ^= pile;
        }
        nim_sum != 0
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} piles
     * @return {boolean}
     */
    nimGame(piles: number[]): boolean {
        let nimSum = 0;
        for (const pile of piles) {
            nimSum ^= pile;
        }
        return nimSum !== 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the number of piles.

---

## Common Pitfalls

### Checking Total Stone Parity Instead of XOR

Testing whether the sum of `piles` is odd fails on inputs like `[1, 1, 2]`: the sum is `4` (even), yet `1 ^ 1 ^ 2 = 2 != 0`, so Alice wins immediately by removing the entire pile of `2` stones and mirroring Bob's moves on `[1, 1]`.

### Forgetting to Canonicalize States in Memoized DP

Using the unsorted `piles` tuple directly as a memoization key expands the state space up to $(m + 1)^n = 8^7 \approx 2 \times 10^6$ states instead of $\binom{14}{7} = 3,432$ canonical multisets, which can easily cause Time Limit Exceeded on full test suites.

### Confusing Normal-Play Nim with Misère Nim

In this problem, a player with no legal move loses (normal-play Nim), so the last player to remove a stone wins. The condition `nimSum != 0` applies to all inputs without the all-singletons exception required in Misère Nim.
