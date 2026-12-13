## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Backtracking** - Exploring choices recursively and undoing placements when a branch reaches a dead end
- **Greedy Strategy** - Trying larger values first at the earliest open index so the first valid sequence found is lexicographically largest
- **Bitmasking** - Representing a small set of boolean flags inside a single integer for compact state tracking

---

## 1. Backtracking

### Intuition

To build the lexicographically largest sequence, we should fill the result array from left to right and always try placing the largest unused number `num` (from `n` down to `1`) at the current index `i`. Because every earlier position takes priority in lexicographical order, the very first complete valid sequence we construct is guaranteed to be the answer, so we can stop searching immediately.

If index `i` is already occupied by the second copy of an earlier number, we simply move on to `i + 1`. Otherwise, placing `1` occupies only `res[i]`, while placing `num > 1` requires both `i + num < 2 * n - 1` and `res[i + num] == 0`.

### Algorithm

1. Allocate `res` of length `2 * n - 1` initialized to `0`, and a boolean array `used` of length `n + 1` initialized to `false`.
2. Define a recursive function `backtrack(i)`:
    - If `i == 2 * n - 1`, all slots are filled; return `true`.
    - If `res[i] != 0`, recurse on `backtrack(i + 1)`.
    - Iterate `num` from `n` down to `1`:
        - Skip `num` if `used[num]` is `true`.
        - Compute the partner index: `second = i` if `num == 1`, else `i + num`.
        - If `second >= 2 * n - 1` or `res[second] != 0`, continue.
        - Set `res[i] = res[second] = num` and `used[num] = true`.
        - If `backtrack(i + 1)` returns `true`, return `true`.
        - Undo the placement: reset `res[i] = res[second] = 0` and `used[num] = false`.
    - Return `false` if no number fits at index `i`.
3. Call `backtrack(0)` and return `res`.

::tabs-start

```python
class Solution:
    def constructDistancedSequence(self, n: int) -> List[int]:
        length = 2 * n - 1
        res = [0] * length
        used = [False] * (n + 1)

        def backtrack(i: int) -> bool:
            if i == length:
                return True
            if res[i] != 0:
                return backtrack(i + 1)

            for num in range(n, 0, -1):
                if used[num]:
                    continue
                second = i if num == 1 else i + num
                if second >= length or res[second] != 0:
                    continue

                res[i] = res[second] = num
                used[num] = True
                if backtrack(i + 1):
                    return True
                res[i] = res[second] = 0
                used[num] = False

            return False

        backtrack(0)
        return res
```

```java
public class Solution {
    public int[] constructDistancedSequence(int n) {
        int[] res = new int[2 * n - 1];
        boolean[] used = new boolean[n + 1];
        backtrack(0, n, res, used);
        return res;
    }

    private boolean backtrack(int i, int n, int[] res, boolean[] used) {
        if (i == res.length) {
            return true;
        }
        if (res[i] != 0) {
            return backtrack(i + 1, n, res, used);
        }

        for (int num = n; num >= 1; num--) {
            if (used[num]) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= res.length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            used[num] = true;
            if (backtrack(i + 1, n, res, used)) {
                return true;
            }
            res[i] = res[second] = 0;
            used[num] = false;
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    vector<int> constructDistancedSequence(int n) {
        vector<int> res(2 * n - 1, 0);
        vector<bool> used(n + 1, false);
        backtrack(0, n, res, used);
        return res;
    }

private:
    bool backtrack(int i, int n, vector<int>& res, vector<bool>& used) {
        int length = res.size();
        if (i == length) {
            return true;
        }
        if (res[i] != 0) {
            return backtrack(i + 1, n, res, used);
        }

        for (int num = n; num >= 1; num--) {
            if (used[num]) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            used[num] = true;
            if (backtrack(i + 1, n, res, used)) {
                return true;
            }
            res[i] = res[second] = 0;
            used[num] = false;
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    constructDistancedSequence(n) {
        const length = 2 * n - 1;
        const res = new Array(length).fill(0);
        const used = new Array(n + 1).fill(false);

        const backtrack = (i) => {
            if (i === length) {
                return true;
            }
            if (res[i] !== 0) {
                return backtrack(i + 1);
            }

            for (let num = n; num >= 1; num--) {
                if (used[num]) {
                    continue;
                }
                const second = num === 1 ? i : i + num;
                if (second >= length || res[second] !== 0) {
                    continue;
                }

                res[i] = res[second] = num;
                used[num] = true;
                if (backtrack(i + 1)) {
                    return true;
                }
                res[i] = res[second] = 0;
                used[num] = false;
            }

            return false;
        };

        backtrack(0);
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ConstructDistancedSequence(int n) {
        int[] res = new int[2 * n - 1];
        bool[] used = new bool[n + 1];
        Backtrack(0, n, res, used);
        return res;
    }

    private bool Backtrack(int i, int n, int[] res, bool[] used) {
        if (i == res.Length) {
            return true;
        }
        if (res[i] != 0) {
            return Backtrack(i + 1, n, res, used);
        }

        for (int num = n; num >= 1; num--) {
            if (used[num]) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= res.Length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            used[num] = true;
            if (Backtrack(i + 1, n, res, used)) {
                return true;
            }
            res[i] = res[second] = 0;
            used[num] = false;
        }

        return false;
    }
}
```

```go
func constructDistancedSequence(n int) []int {
    length := 2*n - 1
    res := make([]int, length)
    used := make([]bool, n+1)

    var backtrack func(i int) bool
    backtrack = func(i int) bool {
        if i == length {
            return true
        }
        if res[i] != 0 {
            return backtrack(i + 1)
        }

        for num := n; num >= 1; num-- {
            if used[num] {
                continue
            }
            second := i
            if num > 1 {
                second = i + num
            }
            if second >= length || res[second] != 0 {
                continue
            }

            res[i] = num
            res[second] = num
            used[num] = true
            if backtrack(i + 1) {
                return true
            }
            res[i] = 0
            res[second] = 0
            used[num] = false
        }

        return false
    }

    backtrack(0)
    return res
}
```

```kotlin
class Solution {
    fun constructDistancedSequence(n: Int): IntArray {
        val length = 2 * n - 1
        val res = IntArray(length)
        val used = BooleanArray(n + 1)

        fun backtrack(i: Int): Boolean {
            if (i == length) {
                return true
            }
            if (res[i] != 0) {
                return backtrack(i + 1)
            }

            for (num in n downTo 1) {
                if (used[num]) {
                    continue
                }
                val second = if (num == 1) i else i + num
                if (second >= length || res[second] != 0) {
                    continue
                }

                res[i] = num
                res[second] = num
                used[num] = true
                if (backtrack(i + 1)) {
                    return true
                }
                res[i] = 0
                res[second] = 0
                used[num] = false
            }

            return false
        }

        backtrack(0)
        return res
    }
}
```

```swift
class Solution {
    func constructDistancedSequence(_ n: Int) -> [Int] {
        let length = 2 * n - 1
        var res = [Int](repeating: 0, count: length)
        var used = [Bool](repeating: false, count: n + 1)

        func backtrack(_ i: Int) -> Bool {
            if i == length {
                return true
            }
            if res[i] != 0 {
                return backtrack(i + 1)
            }

            for num in stride(from: n, through: 1, by: -1) {
                if used[num] {
                    continue
                }
                let second = (num == 1) ? i : i + num
                if second >= length || res[second] != 0 {
                    continue
                }

                res[i] = num
                res[second] = num
                used[num] = true
                if backtrack(i + 1) {
                    return true
                }
                res[i] = 0
                res[second] = 0
                used[num] = false
            }

            return false
        }

        _ = backtrack(0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn construct_distanced_sequence(n: i32) -> Vec<i32> {
        let length = (2 * n - 1) as usize;
        let mut res = vec![0; length];
        let mut used = vec![false; (n + 1) as usize];
        Self::backtrack(0, n, &mut res, &mut used);
        res
    }

    fn backtrack(i: usize, n: i32, res: &mut Vec<i32>, used: &mut Vec<bool>) -> bool {
        if i == res.len() {
            return true;
        }
        if res[i] != 0 {
            return Self::backtrack(i + 1, n, res, used);
        }

        for num in (1..=n).rev() {
            let u = num as usize;
            if used[u] {
                continue;
            }
            let second = if num == 1 { i } else { i + u };
            if second >= res.len() || res[second] != 0 {
                continue;
            }

            res[i] = num;
            res[second] = num;
            used[u] = true;
            if Self::backtrack(i + 1, n, res, used) {
                return true;
            }
            res[i] = 0;
            res[second] = 0;
            used[u] = false;
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    constructDistancedSequence(n: number): number[] {
        const length = 2 * n - 1;
        const res: number[] = new Array(length).fill(0);
        const used: boolean[] = new Array(n + 1).fill(false);

        const backtrack = (i: number): boolean => {
            if (i === length) {
                return true;
            }
            if (res[i] !== 0) {
                return backtrack(i + 1);
            }

            for (let num = n; num >= 1; num--) {
                if (used[num]) {
                    continue;
                }
                const second = num === 1 ? i : i + num;
                if (second >= length || res[second] !== 0) {
                    continue;
                }

                res[i] = res[second] = num;
                used[num] = true;
                if (backtrack(i + 1)) {
                    return true;
                }
                res[i] = res[second] = 0;
                used[num] = false;
            }

            return false;
        };

        backtrack(0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n!)$
- Space complexity: $O(n)$

> Where $n$ is the input integer. In the worst case each placement chooses among the remaining unused numbers, though distance constraints and early termination prune the search tree heavily in practice.

---

## 2. Backtracking with Bitmask

### Intuition

Since `n <= 20`, all `n` usage flags fit comfortably inside a single 32-bit integer `usedMask`, where bit `num - 1` indicates whether `num` has already been placed. Passing `usedMask | (1 << (num - 1))` by value removes the need to manually toggle a `used` array on backtrack.

Additionally, instead of creating a new recursive stack frame for every index that is already filled, we can advance `i` with a `while` loop until we reach the next empty slot. This cuts the maximum recursion depth from `2 * n - 1` down to `n`.

### Algorithm

1. Allocate `res` of length `2 * n - 1` initialized to `0`.
2. Define `backtrack(i, usedMask)`:
    - Advance `i` while `i < 2 * n - 1` and `res[i] != 0`.
    - If `i == 2 * n - 1`, return `true`.
    - Iterate `num` from `n` down to `1`:
        - Compute `bit = 1 << (num - 1)`. If `usedMask & bit` is nonzero, skip `num`.
        - Compute `second = i` if `num == 1`, else `i + num`.
        - If `second >= 2 * n - 1` or `res[second] != 0`, continue.
        - Place `res[i] = res[second] = num`.
        - If `backtrack(i + 1, usedMask | bit)` returns `true`, return `true`.
        - Reset `res[i] = res[second] = 0`.
    - Return `false`.
3. Call `backtrack(0, 0)` and return `res`.

::tabs-start

```python
class Solution:
    def constructDistancedSequence(self, n: int) -> List[int]:
        length = 2 * n - 1
        res = [0] * length

        def backtrack(i: int, used_mask: int) -> bool:
            while i < length and res[i] != 0:
                i += 1
            if i == length:
                return True

            for num in range(n, 0, -1):
                bit = 1 << (num - 1)
                if used_mask & bit:
                    continue
                second = i if num == 1 else i + num
                if second >= length or res[second] != 0:
                    continue

                res[i] = res[second] = num
                if backtrack(i + 1, used_mask | bit):
                    return True
                res[i] = res[second] = 0

            return False

        backtrack(0, 0)
        return res
```

```java
public class Solution {
    public int[] constructDistancedSequence(int n) {
        int[] res = new int[2 * n - 1];
        backtrack(0, 0, n, res);
        return res;
    }

    private boolean backtrack(int i, int usedMask, int n, int[] res) {
        while (i < res.length && res[i] != 0) {
            i++;
        }
        if (i == res.length) {
            return true;
        }

        for (int num = n; num >= 1; num--) {
            int bit = 1 << (num - 1);
            if ((usedMask & bit) != 0) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= res.length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            if (backtrack(i + 1, usedMask | bit, n, res)) {
                return true;
            }
            res[i] = res[second] = 0;
        }

        return false;
    }
}
```

```cpp
class Solution {
public:
    vector<int> constructDistancedSequence(int n) {
        vector<int> res(2 * n - 1, 0);
        backtrack(0, 0, n, res);
        return res;
    }

private:
    bool backtrack(int i, int usedMask, int n, vector<int>& res) {
        int length = res.size();
        while (i < length && res[i] != 0) {
            i++;
        }
        if (i == length) {
            return true;
        }

        for (int num = n; num >= 1; num--) {
            int bit = 1 << (num - 1);
            if (usedMask & bit) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            if (backtrack(i + 1, usedMask | bit, n, res)) {
                return true;
            }
            res[i] = res[second] = 0;
        }

        return false;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    constructDistancedSequence(n) {
        const length = 2 * n - 1;
        const res = new Array(length).fill(0);

        const backtrack = (i, usedMask) => {
            while (i < length && res[i] !== 0) {
                i++;
            }
            if (i === length) {
                return true;
            }

            for (let num = n; num >= 1; num--) {
                const bit = 1 << (num - 1);
                if (usedMask & bit) {
                    continue;
                }
                const second = num === 1 ? i : i + num;
                if (second >= length || res[second] !== 0) {
                    continue;
                }

                res[i] = res[second] = num;
                if (backtrack(i + 1, usedMask | bit)) {
                    return true;
                }
                res[i] = res[second] = 0;
            }

            return false;
        };

        backtrack(0, 0);
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] ConstructDistancedSequence(int n) {
        int[] res = new int[2 * n - 1];
        Backtrack(0, 0, n, res);
        return res;
    }

    private bool Backtrack(int i, int usedMask, int n, int[] res) {
        while (i < res.Length && res[i] != 0) {
            i++;
        }
        if (i == res.Length) {
            return true;
        }

        for (int num = n; num >= 1; num--) {
            int bit = 1 << (num - 1);
            if ((usedMask & bit) != 0) {
                continue;
            }
            int second = (num == 1) ? i : i + num;
            if (second >= res.Length || res[second] != 0) {
                continue;
            }

            res[i] = res[second] = num;
            if (Backtrack(i + 1, usedMask | bit, n, res)) {
                return true;
            }
            res[i] = res[second] = 0;
        }

        return false;
    }
}
```

```go
func constructDistancedSequence(n int) []int {
    length := 2*n - 1
    res := make([]int, length)

    var backtrack func(i, usedMask int) bool
    backtrack = func(i, usedMask int) bool {
        for i < length && res[i] != 0 {
            i++
        }
        if i == length {
            return true
        }

        for num := n; num >= 1; num-- {
            bit := 1 << (num - 1)
            if usedMask&bit != 0 {
                continue
            }
            second := i
            if num > 1 {
                second = i + num
            }
            if second >= length || res[second] != 0 {
                continue
            }

            res[i] = num
            res[second] = num
            if backtrack(i+1, usedMask|bit) {
                return true
            }
            res[i] = 0
            res[second] = 0
        }

        return false
    }

    backtrack(0, 0)
    return res
}
```

```kotlin
class Solution {
    fun constructDistancedSequence(n: Int): IntArray {
        val length = 2 * n - 1
        val res = IntArray(length)

        fun backtrack(start: Int, usedMask: Int): Boolean {
            var i = start
            while (i < length && res[i] != 0) {
                i++
            }
            if (i == length) {
                return true
            }

            for (num in n downTo 1) {
                val bit = 1 shl (num - 1)
                if ((usedMask and bit) != 0) {
                    continue
                }
                val second = if (num == 1) i else i + num
                if (second >= length || res[second] != 0) {
                    continue
                }

                res[i] = num
                res[second] = num
                if (backtrack(i + 1, usedMask or bit)) {
                    return true
                }
                res[i] = 0
                res[second] = 0
            }

            return false
        }

        backtrack(0, 0)
        return res
    }
}
```

```swift
class Solution {
    func constructDistancedSequence(_ n: Int) -> [Int] {
        let length = 2 * n - 1
        var res = [Int](repeating: 0, count: length)

        func backtrack(_ start: Int, _ usedMask: Int) -> Bool {
            var i = start
            while i < length && res[i] != 0 {
                i += 1
            }
            if i == length {
                return true
            }

            for num in stride(from: n, through: 1, by: -1) {
                let bit = 1 << (num - 1)
                if (usedMask & bit) != 0 {
                    continue
                }
                let second = (num == 1) ? i : i + num
                if second >= length || res[second] != 0 {
                    continue
                }

                res[i] = num
                res[second] = num
                if backtrack(i + 1, usedMask | bit) {
                    return true
                }
                res[i] = 0
                res[second] = 0
            }

            return false
        }

        _ = backtrack(0, 0)
        return res
    }
}
```

```rust
impl Solution {
    pub fn construct_distanced_sequence(n: i32) -> Vec<i32> {
        let length = (2 * n - 1) as usize;
        let mut res = vec![0; length];
        Self::backtrack(0, 0, n, &mut res);
        res
    }

    fn backtrack(mut i: usize, used_mask: u32, n: i32, res: &mut Vec<i32>) -> bool {
        while i < res.len() && res[i] != 0 {
            i += 1;
        }
        if i == res.len() {
            return true;
        }

        for num in (1..=n).rev() {
            let bit = 1u32 << (num - 1);
            if (used_mask & bit) != 0 {
                continue;
            }
            let second = if num == 1 { i } else { i + num as usize };
            if second >= res.len() || res[second] != 0 {
                continue;
            }

            res[i] = num;
            res[second] = num;
            if Self::backtrack(i + 1, used_mask | bit, n, res) {
                return true;
            }
            res[i] = 0;
            res[second] = 0;
        }

        false
    }
}
```

```typescript
class Solution {
    /**
     * @param {number} n
     * @return {number[]}
     */
    constructDistancedSequence(n: number): number[] {
        const length = 2 * n - 1;
        const res: number[] = new Array(length).fill(0);

        const backtrack = (i: number, usedMask: number): boolean => {
            while (i < length && res[i] !== 0) {
                i++;
            }
            if (i === length) {
                return true;
            }

            for (let num = n; num >= 1; num--) {
                const bit = 1 << (num - 1);
                if (usedMask & bit) {
                    continue;
                }
                const second = num === 1 ? i : i + num;
                if (second >= length || res[second] !== 0) {
                    continue;
                }

                res[i] = res[second] = num;
                if (backtrack(i + 1, usedMask | bit)) {
                    return true;
                }
                res[i] = res[second] = 0;
            }

            return false;
        };

        backtrack(0, 0);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n!)$
- Space complexity: $O(n)$

> Where $n$ is the input integer. Skipping filled positions iteratively keeps the recursion depth at most $n$, and the bitmask replaces the boolean array with a single integer.

---

## Common Pitfalls

### Placing `1` Twice Instead of Once

Unlike numbers `2` through `n`, the integer `1` appears only once in the sequence. If you apply the same `res[i + num]` check and placement logic to `1`, you will place two `1`s adjacent to each other and produce an invalid array. Always handle `num == 1` as a single-slot placement.

### Iterating by Number Instead of by Index

Trying to place numbers from `n` down to `1` in arbitrary positions does not guarantee the first valid sequence is lexicographically largest. For instance, with `n = 4`, putting `3` as far left as possible after `4` fails or yields a suboptimal earlier slot; instead, always fill the leftmost empty index `i` with the largest valid number first.

### Forgetting to Reset Both Slots on Backtrack

When a recursive call returns `false`, you must clear both `res[i]` and `res[i + num]` (when `num > 1`) before trying the next candidate. Leaving `res[i + num]` populated silently blocks future placements and can cause the search to miss the valid sequence.
