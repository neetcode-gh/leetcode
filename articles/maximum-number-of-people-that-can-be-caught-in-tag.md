## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Greedy Algorithms** - Making locally optimal left-to-right matching choices that preserve future options
- **Two Pointers** - Advancing two monotonic indices across sorted positions in linear time

---

## 1. Index Lists + Two Pointers

### Intuition

Every person in `team` is either a catcher (`1`) or a catchable runner (`0`). If we separate their indices into two arrays, `catchers` and `runners`, both arrays are naturally sorted in ascending order.

By a greedy exchange argument, we should always pair the leftmost available catcher with the leftmost reachable runner. Pairing a catcher with a runner further to the right never helps later catchers (who are themselves further to the right and can reach those later runners just as easily, if not more easily). If the current catcher and runner are more than `dist` apart, whichever one sits further left can never be matched with any remaining partner on the right, so we safely discard it by advancing its pointer.

### Algorithm

1. Traverse `team` and append each index `i` to `catchers` if `team[i] == 1`, or to `runners` if `team[i] == 0`.
2. Initialize pointers `i = 0`, `j = 0`, and `res = 0`.
3. While `i < catchers.length` and `j < runners.length`:
   - If `|catchers[i] - runners[j]| <= dist`, record a match (`res++`, `i++`, `j++`).
   - Else if `catchers[i] < runners[j]`, catcher `i` cannot reach runner `j` or any later runner, so increment `i`.
   - Else, runner `j` cannot be reached by catcher `i` or any later catcher, so increment `j`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def catchMaximumAmountofPeople(self, team: List[int], dist: int) -> int:
        catchers = [i for i, role in enumerate(team) if role == 1]
        runners = [i for i, role in enumerate(team) if role == 0]

        i = j = res = 0
        while i < len(catchers) and j < len(runners):
            if abs(catchers[i] - runners[j]) <= dist:
                res += 1
                i += 1
                j += 1
            elif catchers[i] < runners[j]:
                i += 1
            else:
                j += 1

        return res
```

```java
public class Solution {
    public int catchMaximumAmountofPeople(int[] team, int dist) {
        List<Integer> catchers = new ArrayList<>();
        List<Integer> runners = new ArrayList<>();
        for (int i = 0; i < team.length; i++) {
            if (team[i] == 1) {
                catchers.add(i);
            } else {
                runners.add(i);
            }
        }

        int i = 0, j = 0, res = 0;
        while (i < catchers.size() && j < runners.size()) {
            if (Math.abs(catchers.get(i) - runners.get(j)) <= dist) {
                res++;
                i++;
                j++;
            } else if (catchers.get(i) < runners.get(j)) {
                i++;
            } else {
                j++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int catchMaximumAmountofPeople(vector<int>& team, int dist) {
        vector<int> catchers, runners;
        for (int i = 0; i < (int)team.size(); i++) {
            if (team[i] == 1) {
                catchers.push_back(i);
            } else {
                runners.push_back(i);
            }
        }

        int i = 0, j = 0, res = 0;
        while (i < (int)catchers.size() && j < (int)runners.size()) {
            if (abs(catchers[i] - runners[j]) <= dist) {
                res++;
                i++;
                j++;
            } else if (catchers[i] < runners[j]) {
                i++;
            } else {
                j++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} team
     * @param {number} dist
     * @return {number}
     */
    catchMaximumAmountofPeople(team, dist) {
        const catchers = [];
        const runners = [];
        for (let i = 0; i < team.length; i++) {
            if (team[i] === 1) {
                catchers.push(i);
            } else {
                runners.push(i);
            }
        }

        let i = 0;
        let j = 0;
        let res = 0;
        while (i < catchers.length && j < runners.length) {
            if (Math.abs(catchers[i] - runners[j]) <= dist) {
                res++;
                i++;
                j++;
            } else if (catchers[i] < runners[j]) {
                i++;
            } else {
                j++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CatchMaximumAmountofPeople(int[] team, int dist) {
        var catchers = new List<int>();
        var runners = new List<int>();
        for (int k = 0; k < team.Length; k++) {
            if (team[k] == 1) {
                catchers.Add(k);
            } else {
                runners.Add(k);
            }
        }

        int i = 0, j = 0, res = 0;
        while (i < catchers.Count && j < runners.Count) {
            if (Math.Abs(catchers[i] - runners[j]) <= dist) {
                res++;
                i++;
                j++;
            } else if (catchers[i] < runners[j]) {
                i++;
            } else {
                j++;
            }
        }

        return res;
    }
}
```

```go
func catchMaximumAmountofPeople(team []int, dist int) int {
    catchers := []int{}
    runners := []int{}
    for i, role := range team {
        if role == 1 {
            catchers = append(catchers, i)
        } else {
            runners = append(runners, i)
        }
    }

    i, j, res := 0, 0, 0
    for i < len(catchers) && j < len(runners) {
        diff := catchers[i] - runners[j]
        if diff < 0 {
            diff = -diff
        }
        if diff <= dist {
            res++
            i++
            j++
        } else if catchers[i] < runners[j] {
            i++
        } else {
            j++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun catchMaximumAmountofPeople(team: IntArray, dist: Int): Int {
        val catchers = mutableListOf<Int>()
        val runners = mutableListOf<Int>()
        for (i in team.indices) {
            if (team[i] == 1) {
                catchers.add(i)
            } else {
                runners.add(i)
            }
        }

        var i = 0
        var j = 0
        var res = 0
        while (i < catchers.size && j < runners.size) {
            if (kotlin.math.abs(catchers[i] - runners[j]) <= dist) {
                res++
                i++
                j++
            } else if (catchers[i] < runners[j]) {
                i++
            } else {
                j++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func catchMaximumAmountofPeople(_ team: [Int], _ dist: Int) -> Int {
        var catchers = [Int]()
        var runners = [Int]()
        for (i, role) in team.enumerated() {
            if role == 1 {
                catchers.append(i)
            } else {
                runners.append(i)
            }
        }

        var i = 0
        var j = 0
        var res = 0
        while i < catchers.count && j < runners.count {
            if abs(catchers[i] - runners[j]) <= dist {
                res += 1
                i += 1
                j += 1
            } else if catchers[i] < runners[j] {
                i += 1
            } else {
                j += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn catch_maximum_amount_of_people(team: Vec<i32>, dist: i32) -> i32 {
        let mut catchers = Vec::new();
        let mut runners = Vec::new();
        for (i, &role) in team.iter().enumerate() {
            if role == 1 {
                catchers.push(i as i32);
            } else {
                runners.push(i as i32);
            }
        }

        let (mut i, mut j, mut res) = (0, 0, 0);
        while i < catchers.len() && j < runners.len() {
            if (catchers[i] - runners[j]).abs() <= dist {
                res += 1;
                i += 1;
                j += 1;
            } else if catchers[i] < runners[j] {
                i += 1;
            } else {
                j += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} team
     * @param {number} dist
     * @return {number}
     */
    catchMaximumAmountofPeople(team: number[], dist: number): number {
        const catchers: number[] = [];
        const runners: number[] = [];
        for (let i = 0; i < team.length; i++) {
            if (team[i] === 1) {
                catchers.push(i);
            } else {
                runners.push(i);
            }
        }

        let i = 0;
        let j = 0;
        let res = 0;
        while (i < catchers.length && j < runners.length) {
            if (Math.abs(catchers[i] - runners[j]) <= dist) {
                res++;
                i++;
                j++;
            } else if (catchers[i] < runners[j]) {
                i++;
            } else {
                j++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array `team`.

---

## 2. Two Pointers (In-Place)

### Intuition

We do not need extra arrays to store the indices of catchers and runners because `team` already keeps them in sorted index order. We can scan `team` with index `i` to find each catcher (`team[i] == 1`) while maintaining a single monotonic pointer `j` for the leftmost unmatched runner (`0`).

For a catcher at `i`, its reachable window is `[i - dist, i + dist]`. Any index before `i - dist` can never be caught by `i` or any subsequent catcher, so we can immediately jump `j` forward to at least `i - dist`, skip any `1`s within `[j, i + dist]`, and match the first `0` we find. Because `j` only ever moves forward, the entire scan takes linear time and constant extra space.

### Algorithm

1. Initialize `j = 0` and `res = 0`, and let `n = team.length`.
2. Iterate `i` from `0` to `n - 1`:
   - If `team[i] != 1`, continue.
   - Advance `j` to `max(j, i - dist)`.
   - While `j < n` and `j <= i + dist` and `team[j] != 0`, increment `j`.
   - If `j < n` and `j <= i + dist`, we found the leftmost reachable unmatched runner: increment `res` and increment `j`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def catchMaximumAmountofPeople(self, team: List[int], dist: int) -> int:
        n = len(team)
        j = 0
        res = 0

        for i in range(n):
            if team[i] != 1:
                continue
            j = max(j, i - dist)
            while j < n and j <= i + dist and team[j] != 0:
                j += 1
            if j < n and j <= i + dist:
                res += 1
                j += 1

        return res
```

```java
public class Solution {
    public int catchMaximumAmountofPeople(int[] team, int dist) {
        int n = team.length;
        int j = 0, res = 0;

        for (int i = 0; i < n; i++) {
            if (team[i] != 1) {
                continue;
            }
            j = Math.max(j, i - dist);
            while (j < n && j <= i + dist && team[j] != 0) {
                j++;
            }
            if (j < n && j <= i + dist) {
                res++;
                j++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int catchMaximumAmountofPeople(vector<int>& team, int dist) {
        int n = team.size();
        int j = 0, res = 0;

        for (int i = 0; i < n; i++) {
            if (team[i] != 1) {
                continue;
            }
            j = max(j, i - dist);
            while (j < n && j <= i + dist && team[j] != 0) {
                j++;
            }
            if (j < n && j <= i + dist) {
                res++;
                j++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} team
     * @param {number} dist
     * @return {number}
     */
    catchMaximumAmountofPeople(team, dist) {
        const n = team.length;
        let j = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (team[i] !== 1) {
                continue;
            }
            j = Math.max(j, i - dist);
            while (j < n && j <= i + dist && team[j] !== 0) {
                j++;
            }
            if (j < n && j <= i + dist) {
                res++;
                j++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int CatchMaximumAmountofPeople(int[] team, int dist) {
        int n = team.Length;
        int j = 0, res = 0;

        for (int i = 0; i < n; i++) {
            if (team[i] != 1) {
                continue;
            }
            j = Math.Max(j, i - dist);
            while (j < n && j <= i + dist && team[j] != 0) {
                j++;
            }
            if (j < n && j <= i + dist) {
                res++;
                j++;
            }
        }

        return res;
    }
}
```

```go
func catchMaximumAmountofPeople(team []int, dist int) int {
    n := len(team)
    j, res := 0, 0

    for i := 0; i < n; i++ {
        if team[i] != 1 {
            continue
        }
        if i-dist > j {
            j = i - dist
        }
        for j < n && j <= i+dist && team[j] != 0 {
            j++
        }
        if j < n && j <= i+dist {
            res++
            j++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun catchMaximumAmountofPeople(team: IntArray, dist: Int): Int {
        val n = team.size
        var j = 0
        var res = 0

        for (i in 0 until n) {
            if (team[i] != 1) {
                continue
            }
            if (i - dist > j) {
                j = i - dist
            }
            while (j < n && j <= i + dist && team[j] != 0) {
                j++
            }
            if (j < n && j <= i + dist) {
                res++
                j++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func catchMaximumAmountofPeople(_ team: [Int], _ dist: Int) -> Int {
        let n = team.count
        var j = 0
        var res = 0

        for i in 0..<n {
            if team[i] != 1 {
                continue
            }
            j = max(j, i - dist)
            while j < n && j <= i + dist && team[j] != 0 {
                j += 1
            }
            if j < n && j <= i + dist {
                res += 1
                j += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn catch_maximum_amount_of_people(team: Vec<i32>, dist: i32) -> i32 {
        let n = team.len();
        let dist = dist as usize;
        let mut j = 0;
        let mut res = 0;

        for i in 0..n {
            if team[i] != 1 {
                continue;
            }
            let min_pos = i.saturating_sub(dist);
            if j < min_pos {
                j = min_pos;
            }
            let max_pos = i + dist;
            while j < n && j <= max_pos && team[j] != 0 {
                j += 1;
            }
            if j < n && j <= max_pos {
                res += 1;
                j += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} team
     * @param {number} dist
     * @return {number}
     */
    catchMaximumAmountofPeople(team: number[], dist: number): number {
        const n = team.length;
        let j = 0;
        let res = 0;

        for (let i = 0; i < n; i++) {
            if (team[i] !== 1) {
                continue;
            }
            j = Math.max(j, i - dist);
            while (j < n && j <= i + dist && team[j] !== 0) {
                j++;
            }
            if (j < n && j <= i + dist) {
                res++;
                j++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array `team`.

---

## Common Pitfalls

### Matching a Catcher With the Closest Runner Instead of the Leftmost Reachable Runner

Matching a catcher at `i` with the nearest `0` (for example, preferring `i + 1` over `i - dist`) can steal a runner that a future catcher needs while leaving an earlier runner permanently out of reach. Always pair each catcher from left to right with the **leftmost** unmatched runner within `[i - dist, i + dist]`.

### Resetting the Runner Pointer Inside the Loop

Restarting the search for a runner from `max(0, i - dist)` on every catcher turns the algorithm into $O(n \cdot dist)$ time, which times out when $n$ and `dist` are both up to $10^5$. Maintain `j` monotonically across iterations so each index is visited at most once.

### Reusing an Already Caught Runner

Forgetting to advance `j` after recording a catch lets multiple catchers claim the same `0`. Increment `j` immediately after incrementing `res` so every runner is counted at most once.
