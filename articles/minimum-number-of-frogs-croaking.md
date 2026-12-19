## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Strings** - Scanning a string character by character and mapping letters to positions in a fixed word
- **Greedy** - Reusing an existing resource (a frog) before creating a new one
- **Simulation / State Counting** - Tracking how many items are currently in each stage of a process

---

## 1. Simulate Each Frog

### Intuition

Every frog goes through the sounds `c`, `r`, `o`, `a`, `k` in order, and then it is free to start a new croak. So we can simulate the frogs directly. For each frog we remember its state: how many sounds of its current croak it has made, from `0` (idle) up to `4` (about to say `'k'`).

When a character arrives, it has a position `k` in `"croak"`. It must come from a frog that has made exactly `k` sounds, because that frog is waiting for this letter. We find such a frog and advance it. For `'c'` (`k = 0`) a matching frog is an idle one, and if every frog is busy we need a new frog. For any other letter, if no frog is waiting for it, the string is invalid and the answer is `-1`.

Reusing an idle frog before adding a new one keeps the number of frogs as small as possible. At the end, every frog must be idle, or some croak was left unfinished.

### Algorithm

1. Keep a list `frogs` of states, initially empty.
2. For each character `ch` of `croakOfFrogs`, let `k` be its index in `"croak"`.
    - Search `frogs` for a frog whose state equals `k`.
    - If one exists, set its state to `(k + 1) % 5` (the last letter returns it to idle).
    - Otherwise, if `k == 0`, add a new frog with state `1`.
    - Otherwise, return `-1`.
3. If any frog has a nonzero state, return `-1`.
4. Return the number of frogs.

::tabs-start

```python
class Solution:
    def minNumberOfFrogs(self, croakOfFrogs: str) -> int:
        frogs = []

        for ch in croakOfFrogs:
            k = "croak".index(ch)
            found = False
            for i in range(len(frogs)):
                if frogs[i] == k:
                    frogs[i] = (k + 1) % 5
                    found = True
                    break
            if not found:
                if k != 0:
                    return -1
                frogs.append(1)

        if any(state != 0 for state in frogs):
            return -1

        return len(frogs)
```

```java
public class Solution {
    public int minNumberOfFrogs(String croakOfFrogs) {
        List<Integer> frogs = new ArrayList<>();

        for (char ch : croakOfFrogs.toCharArray()) {
            int k = "croak".indexOf(ch);
            boolean found = false;
            for (int i = 0; i < frogs.size(); i++) {
                if (frogs.get(i) == k) {
                    frogs.set(i, (k + 1) % 5);
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (k != 0) {
                    return -1;
                }
                frogs.add(1);
            }
        }

        for (int state : frogs) {
            if (state != 0) {
                return -1;
            }
        }

        return frogs.size();
    }
}
```

```cpp
class Solution {
public:
    int minNumberOfFrogs(string croakOfFrogs) {
        string croak = "croak";
        vector<int> frogs;

        for (char ch : croakOfFrogs) {
            int k = croak.find(ch);
            bool found = false;
            for (int i = 0; i < (int)frogs.size(); i++) {
                if (frogs[i] == k) {
                    frogs[i] = (k + 1) % 5;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (k != 0) {
                    return -1;
                }
                frogs.push_back(1);
            }
        }

        for (int state : frogs) {
            if (state != 0) {
                return -1;
            }
        }

        return frogs.size();
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} croakOfFrogs
     * @return {number}
     */
    minNumberOfFrogs(croakOfFrogs) {
        const frogs = [];

        for (const ch of croakOfFrogs) {
            const k = 'croak'.indexOf(ch);
            let found = false;
            for (let i = 0; i < frogs.length; i++) {
                if (frogs[i] === k) {
                    frogs[i] = (k + 1) % 5;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (k !== 0) {
                    return -1;
                }
                frogs.push(1);
            }
        }

        if (frogs.some(state => state !== 0)) {
            return -1;
        }

        return frogs.length;
    }
}
```

```csharp
public class Solution {
    public int MinNumberOfFrogs(string croakOfFrogs) {
        string croak = "croak";
        List<int> frogs = new List<int>();

        foreach (char ch in croakOfFrogs) {
            int k = croak.IndexOf(ch);
            bool found = false;
            for (int i = 0; i < frogs.Count; i++) {
                if (frogs[i] == k) {
                    frogs[i] = (k + 1) % 5;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (k != 0) {
                    return -1;
                }
                frogs.Add(1);
            }
        }

        foreach (int state in frogs) {
            if (state != 0) {
                return -1;
            }
        }

        return frogs.Count;
    }
}
```

```go
func minNumberOfFrogs(croakOfFrogs string) int {
    frogs := []int{}

    for i := 0; i < len(croakOfFrogs); i++ {
        k := strings.IndexByte("croak", croakOfFrogs[i])
        found := false
        for j := range frogs {
            if frogs[j] == k {
                frogs[j] = (k + 1) % 5
                found = true
                break
            }
        }
        if !found {
            if k != 0 {
                return -1
            }
            frogs = append(frogs, 1)
        }
    }

    for _, state := range frogs {
        if state != 0 {
            return -1
        }
    }

    return len(frogs)
}
```

```kotlin
class Solution {
    fun minNumberOfFrogs(croakOfFrogs: String): Int {
        val frogs = mutableListOf<Int>()

        for (ch in croakOfFrogs) {
            val k = "croak".indexOf(ch)
            var found = false
            for (i in frogs.indices) {
                if (frogs[i] == k) {
                    frogs[i] = (k + 1) % 5
                    found = true
                    break
                }
            }
            if (!found) {
                if (k != 0) {
                    return -1
                }
                frogs.add(1)
            }
        }

        if (frogs.any { it != 0 }) {
            return -1
        }

        return frogs.size
    }
}
```

```swift
class Solution {
    func minNumberOfFrogs(_ croakOfFrogs: String) -> Int {
        let croak = Array("croak")
        var frogs: [Int] = []

        for ch in croakOfFrogs {
            let k = croak.firstIndex(of: ch)!
            var found = false
            for i in 0..<frogs.count {
                if frogs[i] == k {
                    frogs[i] = (k + 1) % 5
                    found = true
                    break
                }
            }
            if !found {
                if k != 0 {
                    return -1
                }
                frogs.append(1)
            }
        }

        if frogs.contains(where: { $0 != 0 }) {
            return -1
        }

        return frogs.count
    }
}
```

```rust
impl Solution {
    pub fn min_number_of_frogs(croak_of_frogs: String) -> i32 {
        let croak = b"croak";
        let mut frogs: Vec<usize> = Vec::new();

        for &ch in croak_of_frogs.as_bytes() {
            let k = croak.iter().position(|&x| x == ch).unwrap();
            match frogs.iter().position(|&state| state == k) {
                Some(i) => frogs[i] = (k + 1) % 5,
                None => {
                    if k != 0 {
                        return -1;
                    }
                    frogs.push(1);
                }
            }
        }

        if frogs.iter().any(|&state| state != 0) {
            return -1;
        }

        frogs.len() as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} croakOfFrogs
     * @return {number}
     */
    minNumberOfFrogs(croakOfFrogs: string): number {
        const frogs: number[] = [];

        for (const ch of croakOfFrogs) {
            const k = 'croak'.indexOf(ch);
            let found = false;
            for (let i = 0; i < frogs.length; i++) {
                if (frogs[i] === k) {
                    frogs[i] = (k + 1) % 5;
                    found = true;
                    break;
                }
            }
            if (!found) {
                if (k !== 0) {
                    return -1;
                }
                frogs.push(1);
            }
        }

        if (frogs.some(state => state !== 0)) {
            return -1;
        }

        return frogs.length;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \cdot f)$
- Space complexity: $O(f)$

> Where $n$ is the length of `croakOfFrogs` and $f$ is the number of frogs used.

---

## 2. Count Frogs at Each Stage

### Intuition

The simulation searches for a frog in the right state, but frogs in the same state are interchangeable, so we only need to know how many frogs are in each state. Keep `waiting[k]`, the number of frogs that have just made the sound at position `k` and are waiting for position `k + 1`, for `k = 0..3`, and a counter `active` of frogs currently in the middle of a croak.

Reading `'c'` starts a croak, so `active` goes up by one and we record a frog waiting for `'r'`. Reading `'r'`, `'o'`, `'a'` or `'k'` needs a frog waiting for it. If `waiting[k - 1]` is zero, nobody can make that sound and the answer is `-1`; otherwise we move one frog forward. Reading `'k'` finishes the croak, so `active` goes down and that frog is free again.

The minimum number of frogs is the maximum value `active` ever reaches, since that many croaks overlap at that moment. The string is valid only if `active` is zero at the end.

### Algorithm

1. Initialize `waiting = [0, 0, 0, 0]`, `active = 0` and `res = 0`.
2. For each character, let `k` be its index in `"croak"`.
    - If `k == 0`, increment `active` and set `res = max(res, active)`.
    - Otherwise, if `waiting[k - 1] == 0`, return `-1`. Else decrement `waiting[k - 1]`, and if `k == 4` decrement `active`.
    - If `k < 4`, increment `waiting[k]`.
3. If `active == 0`, return `res`. Otherwise return `-1`.

::tabs-start

```python
class Solution:
    def minNumberOfFrogs(self, croakOfFrogs: str) -> int:
        waiting = [0] * 4
        active = 0
        res = 0

        for ch in croakOfFrogs:
            k = "croak".index(ch)
            if k == 0:
                active += 1
                res = max(res, active)
            else:
                if waiting[k - 1] == 0:
                    return -1
                waiting[k - 1] -= 1
                if k == 4:
                    active -= 1
            if k < 4:
                waiting[k] += 1

        return res if active == 0 else -1
```

```java
public class Solution {
    public int minNumberOfFrogs(String croakOfFrogs) {
        int[] waiting = new int[4];
        int active = 0;
        int res = 0;

        for (char ch : croakOfFrogs.toCharArray()) {
            int k = "croak".indexOf(ch);
            if (k == 0) {
                active++;
                res = Math.max(res, active);
            } else {
                if (waiting[k - 1] == 0) {
                    return -1;
                }
                waiting[k - 1]--;
                if (k == 4) {
                    active--;
                }
            }
            if (k < 4) {
                waiting[k]++;
            }
        }

        return active == 0 ? res : -1;
    }
}
```

```cpp
class Solution {
public:
    int minNumberOfFrogs(string croakOfFrogs) {
        string croak = "croak";
        int waiting[4] = {0, 0, 0, 0};
        int active = 0;
        int res = 0;

        for (char ch : croakOfFrogs) {
            int k = croak.find(ch);
            if (k == 0) {
                active++;
                res = max(res, active);
            } else {
                if (waiting[k - 1] == 0) {
                    return -1;
                }
                waiting[k - 1]--;
                if (k == 4) {
                    active--;
                }
            }
            if (k < 4) {
                waiting[k]++;
            }
        }

        return active == 0 ? res : -1;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} croakOfFrogs
     * @return {number}
     */
    minNumberOfFrogs(croakOfFrogs) {
        const waiting = [0, 0, 0, 0];
        let active = 0;
        let res = 0;

        for (const ch of croakOfFrogs) {
            const k = 'croak'.indexOf(ch);
            if (k === 0) {
                active++;
                res = Math.max(res, active);
            } else {
                if (waiting[k - 1] === 0) {
                    return -1;
                }
                waiting[k - 1]--;
                if (k === 4) {
                    active--;
                }
            }
            if (k < 4) {
                waiting[k]++;
            }
        }

        return active === 0 ? res : -1;
    }
}
```

```csharp
public class Solution {
    public int MinNumberOfFrogs(string croakOfFrogs) {
        string croak = "croak";
        int[] waiting = new int[4];
        int active = 0;
        int res = 0;

        foreach (char ch in croakOfFrogs) {
            int k = croak.IndexOf(ch);
            if (k == 0) {
                active++;
                res = Math.Max(res, active);
            } else {
                if (waiting[k - 1] == 0) {
                    return -1;
                }
                waiting[k - 1]--;
                if (k == 4) {
                    active--;
                }
            }
            if (k < 4) {
                waiting[k]++;
            }
        }

        return active == 0 ? res : -1;
    }
}
```

```go
func minNumberOfFrogs(croakOfFrogs string) int {
    waiting := [4]int{}
    active := 0
    res := 0

    for i := 0; i < len(croakOfFrogs); i++ {
        k := strings.IndexByte("croak", croakOfFrogs[i])
        if k == 0 {
            active++
            if active > res {
                res = active
            }
        } else {
            if waiting[k-1] == 0 {
                return -1
            }
            waiting[k-1]--
            if k == 4 {
                active--
            }
        }
        if k < 4 {
            waiting[k]++
        }
    }

    if active == 0 {
        return res
    }
    return -1
}
```

```kotlin
class Solution {
    fun minNumberOfFrogs(croakOfFrogs: String): Int {
        val waiting = IntArray(4)
        var active = 0
        var res = 0

        for (ch in croakOfFrogs) {
            val k = "croak".indexOf(ch)
            if (k == 0) {
                active++
                res = maxOf(res, active)
            } else {
                if (waiting[k - 1] == 0) {
                    return -1
                }
                waiting[k - 1]--
                if (k == 4) {
                    active--
                }
            }
            if (k < 4) {
                waiting[k]++
            }
        }

        return if (active == 0) res else -1
    }
}
```

```swift
class Solution {
    func minNumberOfFrogs(_ croakOfFrogs: String) -> Int {
        let croak = Array("croak")
        var waiting = [0, 0, 0, 0]
        var active = 0
        var res = 0

        for ch in croakOfFrogs {
            let k = croak.firstIndex(of: ch)!
            if k == 0 {
                active += 1
                res = max(res, active)
            } else {
                if waiting[k - 1] == 0 {
                    return -1
                }
                waiting[k - 1] -= 1
                if k == 4 {
                    active -= 1
                }
            }
            if k < 4 {
                waiting[k] += 1
            }
        }

        return active == 0 ? res : -1
    }
}
```

```rust
impl Solution {
    pub fn min_number_of_frogs(croak_of_frogs: String) -> i32 {
        let croak = b"croak";
        let mut waiting = [0; 4];
        let mut active = 0;
        let mut res = 0;

        for &ch in croak_of_frogs.as_bytes() {
            let k = croak.iter().position(|&x| x == ch).unwrap();
            if k == 0 {
                active += 1;
                res = res.max(active);
            } else {
                if waiting[k - 1] == 0 {
                    return -1;
                }
                waiting[k - 1] -= 1;
                if k == 4 {
                    active -= 1;
                }
            }
            if k < 4 {
                waiting[k] += 1;
            }
        }

        if active == 0 { res } else { -1 }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} croakOfFrogs
     * @return {number}
     */
    minNumberOfFrogs(croakOfFrogs: string): number {
        const waiting: number[] = [0, 0, 0, 0];
        let active = 0;
        let res = 0;

        for (const ch of croakOfFrogs) {
            const k = 'croak'.indexOf(ch);
            if (k === 0) {
                active++;
                res = Math.max(res, active);
            } else {
                if (waiting[k - 1] === 0) {
                    return -1;
                }
                waiting[k - 1]--;
                if (k === 4) {
                    active--;
                }
            }
            if (k < 4) {
                waiting[k]++;
            }
        }

        return active === 0 ? res : -1;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(1)$

> Where $n$ is the length of `croakOfFrogs`.

---

## Common Pitfalls

### Not Checking That Every Croak Is Finished

A string such as `"croa"` never produces a violation while scanning, since each letter follows its predecessor. The check that `active == 0` at the end (or that every frog is idle) is what rejects croaks that were started but not completed.

### Starting a New Frog Instead of Reusing One

When a `'c'` arrives and some frog has just said `'k'`, that frog can start again. Always count `active` frogs, which drops when a croak ends, rather than the total number of `'c'` characters seen, or the answer will be too large.

### Letting a Letter Through Without a Waiting Frog

A letter like `'o'` is valid only if some frog just made the `'r'` sound. If you only compare totals, a string like `"corak"` slips through: it has one of each letter, but its `'o'` arrives before any frog has said `'r'`. Check the count of frogs waiting for that exact letter before using one.
