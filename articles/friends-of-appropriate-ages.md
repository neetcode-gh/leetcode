## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Counting Arrays** - Tallying how many values fall into each bucket when the value range is small
- **Prefix Sums** - Answering "how many values lie in a range" in constant time
- **Counting Ordered Pairs** - Remembering that a request is one-way and that a user never asks themselves

---

## 1. Brute Force

### Intuition

The statement spells out exactly when user `x` does **not** send a request to user `y`. The most direct plan is to check every ordered pair `(x, y)` with `x != y` against the three rules and count the pairs that survive. Requests are one-way, so `(x, y)` and `(y, x)` are different pairs and are both examined.

This is simple and clearly correct, but it looks at about $n^2$ pairs, which is slow when `n` reaches `2 * 10^4`.

### Algorithm

1. Initialize `res = 0`.
2. For every index `x` and every index `y` with `y != x`:
    - Skip the pair if `ages[y] <= 0.5 * ages[x] + 7`.
    - Skip the pair if `ages[y] > ages[x]`.
    - Skip the pair if `ages[y] > 100` and `ages[x] < 100`.
    - Otherwise, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numFriendRequests(self, ages: List[int]) -> int:
        n = len(ages)
        res = 0

        for x in range(n):
            for y in range(n):
                if x == y:
                    continue
                if ages[y] <= 0.5 * ages[x] + 7:
                    continue
                if ages[y] > ages[x]:
                    continue
                if ages[y] > 100 and ages[x] < 100:
                    continue
                res += 1

        return res
```

```java
public class Solution {
    public int numFriendRequests(int[] ages) {
        int n = ages.length;
        int res = 0;

        for (int x = 0; x < n; x++) {
            for (int y = 0; y < n; y++) {
                if (x == y) continue;
                if (ages[y] <= 0.5 * ages[x] + 7) continue;
                if (ages[y] > ages[x]) continue;
                if (ages[y] > 100 && ages[x] < 100) continue;
                res++;
            }
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numFriendRequests(vector<int>& ages) {
        int n = ages.size();
        int res = 0;

        for (int x = 0; x < n; x++) {
            for (int y = 0; y < n; y++) {
                if (x == y) continue;
                if (ages[y] <= 0.5 * ages[x] + 7) continue;
                if (ages[y] > ages[x]) continue;
                if (ages[y] > 100 && ages[x] < 100) continue;
                res++;
            }
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages) {
        const n = ages.length;
        let res = 0;

        for (let x = 0; x < n; x++) {
            for (let y = 0; y < n; y++) {
                if (x === y) continue;
                if (ages[y] <= 0.5 * ages[x] + 7) continue;
                if (ages[y] > ages[x]) continue;
                if (ages[y] > 100 && ages[x] < 100) continue;
                res++;
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumFriendRequests(int[] ages) {
        int n = ages.Length;
        int res = 0;

        for (int x = 0; x < n; x++) {
            for (int y = 0; y < n; y++) {
                if (x == y) continue;
                if (ages[y] <= 0.5 * ages[x] + 7) continue;
                if (ages[y] > ages[x]) continue;
                if (ages[y] > 100 && ages[x] < 100) continue;
                res++;
            }
        }

        return res;
    }
}
```

```go
func numFriendRequests(ages []int) int {
    n := len(ages)
    res := 0

    for x := 0; x < n; x++ {
        for y := 0; y < n; y++ {
            if x == y {
                continue
            }
            if float64(ages[y]) <= 0.5*float64(ages[x])+7 {
                continue
            }
            if ages[y] > ages[x] {
                continue
            }
            if ages[y] > 100 && ages[x] < 100 {
                continue
            }
            res++
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numFriendRequests(ages: IntArray): Int {
        val n = ages.size
        var res = 0

        for (x in 0 until n) {
            for (y in 0 until n) {
                if (x == y) continue
                if (ages[y] <= 0.5 * ages[x] + 7) continue
                if (ages[y] > ages[x]) continue
                if (ages[y] > 100 && ages[x] < 100) continue
                res++
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numFriendRequests(_ ages: [Int]) -> Int {
        let n = ages.count
        var res = 0

        for x in 0..<n {
            for y in 0..<n {
                if x == y { continue }
                if Double(ages[y]) <= 0.5 * Double(ages[x]) + 7 { continue }
                if ages[y] > ages[x] { continue }
                if ages[y] > 100 && ages[x] < 100 { continue }
                res += 1
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_friend_requests(ages: Vec<i32>) -> i32 {
        let n = ages.len();
        let mut res = 0;

        for x in 0..n {
            for y in 0..n {
                if x == y {
                    continue;
                }
                if (ages[y] as f64) <= 0.5 * (ages[x] as f64) + 7.0 {
                    continue;
                }
                if ages[y] > ages[x] {
                    continue;
                }
                if ages[y] > 100 && ages[x] < 100 {
                    continue;
                }
                res += 1;
            }
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages: number[]): number {
        const n = ages.length;
        let res = 0;

        for (let x = 0; x < n; x++) {
            for (let y = 0; y < n; y++) {
                if (x === y) continue;
                if (ages[y] <= 0.5 * ages[x] + 7) continue;
                if (ages[y] > ages[x]) continue;
                if (ages[y] > 100 && ages[x] < 100) continue;
                res++;
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `ages`.

---

## 2. Counting by Age

### Intuition

Ages only range from `1` to `120`, so users with the same age behave identically. Whether `x` sends a request to `y` depends only on the two **ages**, not on who the users are. So we count how many users have each age and loop over pairs of **ages** instead of pairs of users.

For an age `a` held by `count[a]` users and an age `b` held by `count[b]` users that passes the rules, every user of age `a` sends a request to every user of age `b`, giving `count[a] * count[b]` requests. When `a == b`, a user cannot ask themselves, so each of the `count[a]` users reaches only the other `count[a] - 1`, giving `count[a] * (count[a] - 1)`.

In Example 2, `ages = [20,20,30]`: ages `20` and `20` pass the rules, which yields `2 * 1 = 2`. Age `30` needs `ages[y] > 22`, which neither `20` satisfies.

### Algorithm

1. Build `count[a]`, the number of users of each age `a` from `1` to `120`.
2. Initialize `res = 0`.
3. For each age `a` from `1` to `120` and each age `b` from `1` to `120`:
    - Skip if `count[a] == 0` or `count[b] == 0`.
    - Skip if `b <= 0.5 * a + 7`, or `b > a`, or (`b > 100` and `a < 100`).
    - Add `count[a] * count[b]` to `res`, and if `a == b` subtract `count[a]` to remove self-requests.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numFriendRequests(self, ages: List[int]) -> int:
        count = [0] * 121
        for age in ages:
            count[age] += 1

        res = 0
        for a in range(1, 121):
            if count[a] == 0:
                continue
            for b in range(1, 121):
                if count[b] == 0:
                    continue
                if b <= 0.5 * a + 7:
                    continue
                if b > a:
                    continue
                if b > 100 and a < 100:
                    continue
                res += count[a] * count[b]
                if a == b:
                    res -= count[a]

        return res
```

```java
public class Solution {
    public int numFriendRequests(int[] ages) {
        int[] count = new int[121];
        for (int age : ages) {
            count[age]++;
        }

        int res = 0;
        for (int a = 1; a <= 120; a++) {
            if (count[a] == 0) continue;
            for (int b = 1; b <= 120; b++) {
                if (count[b] == 0) continue;
                if (b <= 0.5 * a + 7) continue;
                if (b > a) continue;
                if (b > 100 && a < 100) continue;
                res += count[a] * count[b];
                if (a == b) {
                    res -= count[a];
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
    int numFriendRequests(vector<int>& ages) {
        vector<int> count(121, 0);
        for (int age : ages) {
            count[age]++;
        }

        int res = 0;
        for (int a = 1; a <= 120; a++) {
            if (count[a] == 0) continue;
            for (int b = 1; b <= 120; b++) {
                if (count[b] == 0) continue;
                if (b <= 0.5 * a + 7) continue;
                if (b > a) continue;
                if (b > 100 && a < 100) continue;
                res += count[a] * count[b];
                if (a == b) {
                    res -= count[a];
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
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages) {
        const count = new Array(121).fill(0);
        for (const age of ages) {
            count[age]++;
        }

        let res = 0;
        for (let a = 1; a <= 120; a++) {
            if (count[a] === 0) continue;
            for (let b = 1; b <= 120; b++) {
                if (count[b] === 0) continue;
                if (b <= 0.5 * a + 7) continue;
                if (b > a) continue;
                if (b > 100 && a < 100) continue;
                res += count[a] * count[b];
                if (a === b) {
                    res -= count[a];
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumFriendRequests(int[] ages) {
        int[] count = new int[121];
        foreach (int age in ages) {
            count[age]++;
        }

        int res = 0;
        for (int a = 1; a <= 120; a++) {
            if (count[a] == 0) continue;
            for (int b = 1; b <= 120; b++) {
                if (count[b] == 0) continue;
                if (b <= 0.5 * a + 7) continue;
                if (b > a) continue;
                if (b > 100 && a < 100) continue;
                res += count[a] * count[b];
                if (a == b) {
                    res -= count[a];
                }
            }
        }

        return res;
    }
}
```

```go
func numFriendRequests(ages []int) int {
    count := make([]int, 121)
    for _, age := range ages {
        count[age]++
    }

    res := 0
    for a := 1; a <= 120; a++ {
        if count[a] == 0 {
            continue
        }
        for b := 1; b <= 120; b++ {
            if count[b] == 0 {
                continue
            }
            if float64(b) <= 0.5*float64(a)+7 {
                continue
            }
            if b > a {
                continue
            }
            if b > 100 && a < 100 {
                continue
            }
            res += count[a] * count[b]
            if a == b {
                res -= count[a]
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numFriendRequests(ages: IntArray): Int {
        val count = IntArray(121)
        for (age in ages) {
            count[age]++
        }

        var res = 0
        for (a in 1..120) {
            if (count[a] == 0) continue
            for (b in 1..120) {
                if (count[b] == 0) continue
                if (b <= 0.5 * a + 7) continue
                if (b > a) continue
                if (b > 100 && a < 100) continue
                res += count[a] * count[b]
                if (a == b) {
                    res -= count[a]
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numFriendRequests(_ ages: [Int]) -> Int {
        var count = [Int](repeating: 0, count: 121)
        for age in ages {
            count[age] += 1
        }

        var res = 0
        for a in 1...120 {
            if count[a] == 0 { continue }
            for b in 1...120 {
                if count[b] == 0 { continue }
                if Double(b) <= 0.5 * Double(a) + 7 { continue }
                if b > a { continue }
                if b > 100 && a < 100 { continue }
                res += count[a] * count[b]
                if a == b {
                    res -= count[a]
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_friend_requests(ages: Vec<i32>) -> i32 {
        let mut count = vec![0i32; 121];
        for &age in &ages {
            count[age as usize] += 1;
        }

        let mut res = 0;
        for a in 1..=120usize {
            if count[a] == 0 {
                continue;
            }
            for b in 1..=120usize {
                if count[b] == 0 {
                    continue;
                }
                if (b as f64) <= 0.5 * (a as f64) + 7.0 {
                    continue;
                }
                if b > a {
                    continue;
                }
                if b > 100 && a < 100 {
                    continue;
                }
                res += count[a] * count[b];
                if a == b {
                    res -= count[a];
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
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages: number[]): number {
        const count: number[] = new Array(121).fill(0);
        for (const age of ages) {
            count[age]++;
        }

        let res = 0;
        for (let a = 1; a <= 120; a++) {
            if (count[a] === 0) continue;
            for (let b = 1; b <= 120; b++) {
                if (count[b] === 0) continue;
                if (b <= 0.5 * a + 7) continue;
                if (b > a) continue;
                if (b > 100 && a < 100) continue;
                res += count[a] * count[b];
                if (a === b) {
                    res -= count[a];
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + A^2)$
- Space complexity: $O(A)$

> Where $n$ is the length of `ages` and $A = 120$ is the largest possible age.

---

## 3. Prefix Sums Over Ages

### Intuition

For a user of age `a`, the allowed target ages form one contiguous range. The condition `b > 0.5 * a + 7` means `b >= floor(a / 2) + 8`, and the other rules say `b <= a`. The third rule (`b > 100` while `a < 100`) is already covered by `b <= a`, so it never matters.

So the number of users a person of age `a` can ask is the number of users with age in `[floor(a / 2) + 8, a]`, **minus one** because that range always contains the person themselves (whenever the range is non-empty, `a` is inside it). The range is empty for `a < 15`, where the lower bound `floor(a / 2) + 8` exceeds `a`.

Let `atMost[v]` be how many users have age at most `v`. Then the range count is `atMost[a] - atMost[lo - 1]`, and all `count[a]` users of age `a` contribute the same amount.

For `ages = [30,24,26,40]`, age `30` has range `[23, 30]`, which holds the `24`, `26` and `30`, so it contributes `3 - 1 = 2` requests.

### Algorithm

1. Build `count[a]` for each age, and `atMost[v]` as the running sum of `count[1..v]`.
2. For each age `a` from `15` to `120` with `count[a] > 0`:
    - Let `lo = a / 2 + 8` (integer division).
    - Let `targets = atMost[a] - atMost[lo - 1] - 1`.
    - Add `count[a] * targets` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numFriendRequests(self, ages: List[int]) -> int:
        count = [0] * 121
        for age in ages:
            count[age] += 1

        at_most = [0] * 121
        for v in range(1, 121):
            at_most[v] = at_most[v - 1] + count[v]

        res = 0
        for a in range(15, 121):
            if count[a] == 0:
                continue
            lo = a // 2 + 8
            targets = at_most[a] - at_most[lo - 1] - 1
            res += count[a] * targets

        return res
```

```java
public class Solution {
    public int numFriendRequests(int[] ages) {
        int[] count = new int[121];
        for (int age : ages) {
            count[age]++;
        }

        int[] atMost = new int[121];
        for (int v = 1; v <= 120; v++) {
            atMost[v] = atMost[v - 1] + count[v];
        }

        int res = 0;
        for (int a = 15; a <= 120; a++) {
            if (count[a] == 0) continue;
            int lo = a / 2 + 8;
            int targets = atMost[a] - atMost[lo - 1] - 1;
            res += count[a] * targets;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numFriendRequests(vector<int>& ages) {
        vector<int> count(121, 0);
        for (int age : ages) {
            count[age]++;
        }

        vector<int> atMost(121, 0);
        for (int v = 1; v <= 120; v++) {
            atMost[v] = atMost[v - 1] + count[v];
        }

        int res = 0;
        for (int a = 15; a <= 120; a++) {
            if (count[a] == 0) continue;
            int lo = a / 2 + 8;
            int targets = atMost[a] - atMost[lo - 1] - 1;
            res += count[a] * targets;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages) {
        const count = new Array(121).fill(0);
        for (const age of ages) {
            count[age]++;
        }

        const atMost = new Array(121).fill(0);
        for (let v = 1; v <= 120; v++) {
            atMost[v] = atMost[v - 1] + count[v];
        }

        let res = 0;
        for (let a = 15; a <= 120; a++) {
            if (count[a] === 0) continue;
            const lo = Math.floor(a / 2) + 8;
            const targets = atMost[a] - atMost[lo - 1] - 1;
            res += count[a] * targets;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumFriendRequests(int[] ages) {
        int[] count = new int[121];
        foreach (int age in ages) {
            count[age]++;
        }

        int[] atMost = new int[121];
        for (int v = 1; v <= 120; v++) {
            atMost[v] = atMost[v - 1] + count[v];
        }

        int res = 0;
        for (int a = 15; a <= 120; a++) {
            if (count[a] == 0) continue;
            int lo = a / 2 + 8;
            int targets = atMost[a] - atMost[lo - 1] - 1;
            res += count[a] * targets;
        }

        return res;
    }
}
```

```go
func numFriendRequests(ages []int) int {
    count := make([]int, 121)
    for _, age := range ages {
        count[age]++
    }

    atMost := make([]int, 121)
    for v := 1; v <= 120; v++ {
        atMost[v] = atMost[v-1] + count[v]
    }

    res := 0
    for a := 15; a <= 120; a++ {
        if count[a] == 0 {
            continue
        }
        lo := a/2 + 8
        targets := atMost[a] - atMost[lo-1] - 1
        res += count[a] * targets
    }

    return res
}
```

```kotlin
class Solution {
    fun numFriendRequests(ages: IntArray): Int {
        val count = IntArray(121)
        for (age in ages) {
            count[age]++
        }

        val atMost = IntArray(121)
        for (v in 1..120) {
            atMost[v] = atMost[v - 1] + count[v]
        }

        var res = 0
        for (a in 15..120) {
            if (count[a] == 0) continue
            val lo = a / 2 + 8
            val targets = atMost[a] - atMost[lo - 1] - 1
            res += count[a] * targets
        }

        return res
    }
}
```

```swift
class Solution {
    func numFriendRequests(_ ages: [Int]) -> Int {
        var count = [Int](repeating: 0, count: 121)
        for age in ages {
            count[age] += 1
        }

        var atMost = [Int](repeating: 0, count: 121)
        for v in 1...120 {
            atMost[v] = atMost[v - 1] + count[v]
        }

        var res = 0
        for a in 15...120 {
            if count[a] == 0 { continue }
            let lo = a / 2 + 8
            let targets = atMost[a] - atMost[lo - 1] - 1
            res += count[a] * targets
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_friend_requests(ages: Vec<i32>) -> i32 {
        let mut count = vec![0i32; 121];
        for &age in &ages {
            count[age as usize] += 1;
        }

        let mut at_most = vec![0i32; 121];
        for v in 1..=120 {
            at_most[v] = at_most[v - 1] + count[v];
        }

        let mut res = 0;
        for a in 15..=120usize {
            if count[a] == 0 {
                continue;
            }
            let lo = a / 2 + 8;
            let targets = at_most[a] - at_most[lo - 1] - 1;
            res += count[a] * targets;
        }

        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} ages
     * @return {number}
     */
    numFriendRequests(ages: number[]): number {
        const count: number[] = new Array(121).fill(0);
        for (const age of ages) {
            count[age]++;
        }

        const atMost: number[] = new Array(121).fill(0);
        for (let v = 1; v <= 120; v++) {
            atMost[v] = atMost[v - 1] + count[v];
        }

        let res = 0;
        for (let a = 15; a <= 120; a++) {
            if (count[a] === 0) continue;
            const lo = Math.floor(a / 2) + 8;
            const targets = atMost[a] - atMost[lo - 1] - 1;
            res += count[a] * targets;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + A)$
- Space complexity: $O(A)$

> Where $n$ is the length of `ages` and $A = 120$ is the largest possible age.

---

## Common Pitfalls

### Counting a User's Request to Themselves

A user of age `a` always falls inside their own allowed range, so a plain range or pair count includes the user. Forgetting to subtract that self-pair overcounts by `count[a]` for every age of at least `15`, even when no other user is in range. For `ages = [15]` the answer is `0`, but skipping the subtraction gives `1`. The same issue appears in the age-pair loop when `a == b`, where the count must be `count[a] * (count[a] - 1)`.

### Treating Requests as Mutual

A request from `x` to `y` does not imply one from `y` to `x`. In `ages = [30,24,26,40]`, the `30`-year-old asks the `24`-year-old, but the `24`-year-old never asks back since `30 > 24`. Count requests, not friendships: in `ages = [20,20,30]` the two `20`-year-olds each send one, so the answer is `2`, not `1`, while doubling every request as if it went both ways would turn the `4` requests in `[30,24,26,40]` into `8`.

### Off-By-One at the Lower Age Bound

The rule is strict: `ages[y] <= 0.5 * ages[x] + 7` blocks the request, so the smallest valid age is `floor(ages[x] / 2) + 8`, not `+ 7`. For `ages[x] = 40`, the cutoff is `27`, so a `27`-year-old is blocked while a `28`-year-old is allowed. Using integer division with the wrong offset shifts the whole range by one age.
