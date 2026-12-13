## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Dynamic Programming** - Counting valid subsequences of fixed length ending at each index
- **Combinatorics** - Multiplying independent left and right choices around a fixed middle element
- **Binary Indexed Tree (Fenwick Tree)** - Performing prefix sum queries and point updates in $O(\log n)$ time

---

## 1. Dynamic Programming (Bottom-Up)

### Intuition

A valid team is either a strictly increasing subsequence of length `3` or a strictly decreasing subsequence of length `3`. Instead of enumerating all triples directly in $O(n^3)$ time, we can track the number of valid length-`2` subsequences ending at each index.

Let `inc[i]` be the number of earlier elements smaller than `rating[i]` (increasing pairs ending at `i`), and let `dec[i]` be the number of earlier elements larger than `rating[i]` (decreasing pairs ending at `i`). When we inspect a pair `(j, i)` with `j < i`:
- If `rating[j] < rating[i]`, every increasing pair ending at `j` can be extended with `i` to form a valid increasing team, adding `inc[j]` to the answer, and `(j, i)` itself increments `inc[i]`.
- Otherwise (since all ratings are distinct, `rating[j] > rating[i]`), every decreasing pair ending at `j` can be extended with `i`, adding `dec[j]` to the answer, and `(j, i)` increments `dec[i]`.

### Algorithm

1. Initialize two arrays `inc` and `dec` of length `n` with all zeros, and set `res = 0`.
2. For each index `i` from `0` to `n - 1`:
    - For each earlier index `j` from `0` to `i - 1`:
        - If `rating[j] < rating[i]`:
            - Add `inc[j]` to `res`.
            - Increment `inc[i]` by `1`.
        - Else:
            - Add `dec[j]` to `res`.
            - Increment `dec[i]` by `1`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numTeams(self, rating: List[int]) -> int:
        n = len(rating)
        inc = [0] * n
        dec = [0] * n
        res = 0

        for i in range(n):
            for j in range(i):
                if rating[j] < rating[i]:
                    res += inc[j]
                    inc[i] += 1
                else:
                    res += dec[j]
                    dec[i] += 1

        return res
```

```java
class Solution {
    public int numTeams(int[] rating) {
        int n = rating.length;
        int[] inc = new int[n];
        int[] dec = new int[n];
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (rating[j] < rating[i]) {
                    res += inc[j];
                    inc[i]++;
                } else {
                    res += dec[j];
                    dec[i]++;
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
    int numTeams(vector<int>& rating) {
        int n = rating.size();
        vector<int> inc(n, 0), dec(n, 0);
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (rating[j] < rating[i]) {
                    res += inc[j];
                    inc[i]++;
                } else {
                    res += dec[j];
                    dec[i]++;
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
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating) {
        const n = rating.length;
        const inc = new Array(n).fill(0);
        const dec = new Array(n).fill(0);
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < i; j++) {
                if (rating[j] < rating[i]) {
                    res += inc[j];
                    inc[i]++;
                } else {
                    res += dec[j];
                    dec[i]++;
                }
            }
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumTeams(int[] rating) {
        int n = rating.Length;
        int[] inc = new int[n];
        int[] dec = new int[n];
        int res = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (rating[j] < rating[i]) {
                    res += inc[j];
                    inc[i]++;
                } else {
                    res += dec[j];
                    dec[i]++;
                }
            }
        }

        return res;
    }
}
```

```go
func numTeams(rating []int) int {
    n := len(rating)
    inc := make([]int, n)
    dec := make([]int, n)
    res := 0

    for i := 0; i < n; i++ {
        for j := 0; j < i; j++ {
            if rating[j] < rating[i] {
                res += inc[j]
                inc[i]++
            } else {
                res += dec[j]
                dec[i]++
            }
        }
    }

    return res
}
```

```kotlin
class Solution {
    fun numTeams(rating: IntArray): Int {
        val n = rating.size
        val inc = IntArray(n)
        val dec = IntArray(n)
        var res = 0

        for (i in 0 until n) {
            for (j in 0 until i) {
                if (rating[j] < rating[i]) {
                    res += inc[j]
                    inc[i]++
                } else {
                    res += dec[j]
                    dec[i]++
                }
            }
        }

        return res
    }
}
```

```swift
class Solution {
    func numTeams(_ rating: [Int]) -> Int {
        let n = rating.count
        var inc = Array(repeating: 0, count: n)
        var dec = Array(repeating: 0, count: n)
        var res = 0

        for i in 0..<n {
            for j in 0..<i {
                if rating[j] < rating[i] {
                    res += inc[j]
                    inc[i] += 1
                } else {
                    res += dec[j]
                    dec[i] += 1
                }
            }
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_teams(rating: Vec<i32>) -> i32 {
        let n = rating.len();
        let mut inc = vec![0; n];
        let mut dec = vec![0; n];
        let mut res = 0;

        for i in 0..n {
            for j in 0..i {
                if rating[j] < rating[i] {
                    res += inc[j];
                    inc[i] += 1;
                } else {
                    res += dec[j];
                    dec[i] += 1;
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
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating: number[]): number {
        const n = rating.length;
        const inc: number[] = new Array(n).fill(0);
        const dec: number[] = new Array(n).fill(0);
        let res = 0;

        for (let i = 0; i < n; i++) {
            for (let j = 0; j < i; j++) {
                if (rating[j] < rating[i]) {
                    res += inc[j];
                    inc[i]++;
                } else {
                    res += dec[j];
                    dec[i]++;
                }
            }
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(n)$

> Where $n$ is the length of `rating`.

---

## 2. Count Left and Right (Middle Element)

### Intuition

Every valid triple `(i, j, k)` has a unique middle element at index `j`. If we fix `j`, the choices for `i < j` and `k > j` are completely independent:
- Any element to the left of `j` with a smaller rating can be paired with any element to the right of `j` with a larger rating to form an increasing team.
- Any element to the left of `j` with a larger rating can be paired with any element to the right of `j` with a smaller rating to form a decreasing team.

Since all ratings are distinct, once we count `leftSmaller` and `rightSmaller`, the remaining counts are simply `leftLarger = j - leftSmaller` and `rightLarger = (n - 1 - j) - rightSmaller`. This eliminates the need for any DP arrays.

### Algorithm

1. Initialize `res = 0`.
2. For each middle index `j` from `1` to `n - 2`:
    - Count `leftSmaller`: elements at indices `i < j` with `rating[i] < rating[j]`.
    - Count `rightSmaller`: elements at indices `k > j` with `rating[k] < rating[j]`.
    - Compute `leftLarger = j - leftSmaller` and `rightLarger = (n - 1 - j) - rightSmaller`.
    - Add `leftSmaller * rightLarger + leftLarger * rightSmaller` to `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def numTeams(self, rating: List[int]) -> int:
        n = len(rating)
        res = 0

        for j in range(1, n - 1):
            left_smaller = 0
            for i in range(j):
                if rating[i] < rating[j]:
                    left_smaller += 1

            right_smaller = 0
            for k in range(j + 1, n):
                if rating[k] < rating[j]:
                    right_smaller += 1

            left_larger = j - left_smaller
            right_larger = (n - 1 - j) - right_smaller
            res += left_smaller * right_larger + left_larger * right_smaller

        return res
```

```java
class Solution {
    public int numTeams(int[] rating) {
        int n = rating.length;
        int res = 0;

        for (int j = 1; j < n - 1; j++) {
            int leftSmaller = 0;
            for (int i = 0; i < j; i++) {
                if (rating[i] < rating[j]) {
                    leftSmaller++;
                }
            }

            int rightSmaller = 0;
            for (int k = j + 1; k < n; k++) {
                if (rating[k] < rating[j]) {
                    rightSmaller++;
                }
            }

            int leftLarger = j - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
        }

        return res;
    }
}
```

```cpp
class Solution {
public:
    int numTeams(vector<int>& rating) {
        int n = rating.size();
        int res = 0;

        for (int j = 1; j < n - 1; j++) {
            int leftSmaller = 0;
            for (int i = 0; i < j; i++) {
                if (rating[i] < rating[j]) {
                    leftSmaller++;
                }
            }

            int rightSmaller = 0;
            for (int k = j + 1; k < n; k++) {
                if (rating[k] < rating[j]) {
                    rightSmaller++;
                }
            }

            int leftLarger = j - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
        }

        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating) {
        const n = rating.length;
        let res = 0;

        for (let j = 1; j < n - 1; j++) {
            let leftSmaller = 0;
            for (let i = 0; i < j; i++) {
                if (rating[i] < rating[j]) {
                    leftSmaller++;
                }
            }

            let rightSmaller = 0;
            for (let k = j + 1; k < n; k++) {
                if (rating[k] < rating[j]) {
                    rightSmaller++;
                }
            }

            const leftLarger = j - leftSmaller;
            const rightLarger = n - 1 - j - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumTeams(int[] rating) {
        int n = rating.Length;
        int res = 0;

        for (int j = 1; j < n - 1; j++) {
            int leftSmaller = 0;
            for (int i = 0; i < j; i++) {
                if (rating[i] < rating[j]) {
                    leftSmaller++;
                }
            }

            int rightSmaller = 0;
            for (int k = j + 1; k < n; k++) {
                if (rating[k] < rating[j]) {
                    rightSmaller++;
                }
            }

            int leftLarger = j - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
        }

        return res;
    }
}
```

```go
func numTeams(rating []int) int {
    n := len(rating)
    res := 0

    for j := 1; j < n-1; j++ {
        leftSmaller := 0
        for i := 0; i < j; i++ {
            if rating[i] < rating[j] {
                leftSmaller++
            }
        }

        rightSmaller := 0
        for k := j + 1; k < n; k++ {
            if rating[k] < rating[j] {
                rightSmaller++
            }
        }

        leftLarger := j - leftSmaller
        rightLarger := (n - 1 - j) - rightSmaller
        res += leftSmaller*rightLarger + leftLarger*rightSmaller
    }

    return res
}
```

```kotlin
class Solution {
    fun numTeams(rating: IntArray): Int {
        val n = rating.size
        var res = 0

        for (j in 1 until n - 1) {
            var leftSmaller = 0
            for (i in 0 until j) {
                if (rating[i] < rating[j]) {
                    leftSmaller++
                }
            }

            var rightSmaller = 0
            for (k in j + 1 until n) {
                if (rating[k] < rating[j]) {
                    rightSmaller++
                }
            }

            val leftLarger = j - leftSmaller
            val rightLarger = (n - 1 - j) - rightSmaller
            res += leftSmaller * rightLarger + leftLarger * rightSmaller
        }

        return res
    }
}
```

```swift
class Solution {
    func numTeams(_ rating: [Int]) -> Int {
        let n = rating.count
        var res = 0

        for j in 1..<(n - 1) {
            var leftSmaller = 0
            for i in 0..<j {
                if rating[i] < rating[j] {
                    leftSmaller += 1
                }
            }

            var rightSmaller = 0
            for k in (j + 1)..<n {
                if rating[k] < rating[j] {
                    rightSmaller += 1
                }
            }

            let leftLarger = j - leftSmaller
            let rightLarger = (n - 1 - j) - rightSmaller
            res += leftSmaller * rightLarger + leftLarger * rightSmaller
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_teams(rating: Vec<i32>) -> i32 {
        let n = rating.len();
        let mut res = 0;

        for j in 1..n - 1 {
            let mut left_smaller = 0;
            for i in 0..j {
                if rating[i] < rating[j] {
                    left_smaller += 1;
                }
            }

            let mut right_smaller = 0;
            for k in j + 1..n {
                if rating[k] < rating[j] {
                    right_smaller += 1;
                }
            }

            let left_larger = j - left_smaller;
            let right_larger = (n - 1 - j) - right_smaller;
            res += left_smaller * right_larger + left_larger * right_smaller;
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating: number[]): number {
        const n = rating.length;
        let res = 0;

        for (let j = 1; j < n - 1; j++) {
            let leftSmaller = 0;
            for (let i = 0; i < j; i++) {
                if (rating[i] < rating[j]) {
                    leftSmaller++;
                }
            }

            let rightSmaller = 0;
            for (let k = j + 1; k < n; k++) {
                if (rating[k] < rating[j]) {
                    rightSmaller++;
                }
            }

            const leftLarger = j - leftSmaller;
            const rightLarger = n - 1 - j - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n^2)$
- Space complexity: $O(1)$

> Where $n$ is the length of `rating`.

---

## 3. Binary Indexed Tree (Fenwick Tree)

### Intuition

Scanning left and right for every middle element takes $O(n)$ per index. We can speed this up to $O(\log n)$ per index by coordinate-compressing the ratings into ranks `1` through `n` and maintaining a Binary Indexed Tree (BIT) of seen ranks as we sweep from left to right.

Because all `n` ratings are distinct, an element with rank `r` has exactly `r - 1` smaller elements in the entire array. Querying the BIT gives `leftSmaller = query(r - 1)`, which immediately determines the other three counts without needing a second BIT:
- `leftLarger = j - leftSmaller`
- `rightSmaller = (r - 1) - leftSmaller`
- `rightLarger = (n - 1 - j) - rightSmaller`

### Algorithm

1. Copy and sort `rating`, then map each rating value to its 1-indexed rank in `[1, n]`.
2. Initialize a Binary Indexed Tree `bit` of size `n + 1` with zeros, and set `res = 0`.
3. For each index `j` from `0` to `n - 1`:
    - Look up `r = rank[rating[j]]`.
    - Compute `leftSmaller = query(r - 1)` from the BIT.
    - Compute `leftLarger = j - leftSmaller`, `rightSmaller = (r - 1) - leftSmaller`, and `rightLarger = (n - 1 - j) - rightSmaller`.
    - Add `leftSmaller * rightLarger + leftLarger * rightSmaller` to `res`.
    - Call `update(r, 1)` to record rank `r` in the BIT.
4. Return `res`.

::tabs-start

```python
class Solution:
    def numTeams(self, rating: List[int]) -> int:
        n = len(rating)
        rank = {val: i + 1 for i, val in enumerate(sorted(rating))}
        bit = [0] * (n + 1)

        def update(i: int) -> None:
            while i <= n:
                bit[i] += 1
                i += i & -i

        def query(i: int) -> int:
            total = 0
            while i > 0:
                total += bit[i]
                i -= i & -i
            return total

        res = 0
        for j, val in enumerate(rating):
            r = rank[val]
            left_smaller = query(r - 1)
            left_larger = j - left_smaller
            right_smaller = (r - 1) - left_smaller
            right_larger = (n - 1 - j) - right_smaller
            res += left_smaller * right_larger + left_larger * right_smaller
            update(r)

        return res
```

```java
class Solution {
    public int numTeams(int[] rating) {
        int n = rating.length;
        int[] sorted = rating.clone();
        Arrays.sort(sorted);
        Map<Integer, Integer> rank = new HashMap<>();
        for (int i = 0; i < n; i++) {
            rank.put(sorted[i], i + 1);
        }

        int[] bit = new int[n + 1];
        int res = 0;

        for (int j = 0; j < n; j++) {
            int r = rank.get(rating[j]);
            int leftSmaller = query(bit, r - 1);
            int leftLarger = j - leftSmaller;
            int rightSmaller = (r - 1) - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
            update(bit, r);
        }

        return res;
    }

    private void update(int[] bit, int i) {
        while (i < bit.length) {
            bit[i]++;
            i += i & -i;
        }
    }

    private int query(int[] bit, int i) {
        int total = 0;
        while (i > 0) {
            total += bit[i];
            i -= i & -i;
        }
        return total;
    }
}
```

```cpp
class Solution {
public:
    int numTeams(vector<int>& rating) {
        int n = rating.size();
        vector<int> sorted = rating;
        sort(sorted.begin(), sorted.end());
        unordered_map<int, int> rank;
        for (int i = 0; i < n; i++) {
            rank[sorted[i]] = i + 1;
        }

        vector<int> bit(n + 1, 0);
        int res = 0;

        for (int j = 0; j < n; j++) {
            int r = rank[rating[j]];
            int leftSmaller = query(bit, r - 1);
            int leftLarger = j - leftSmaller;
            int rightSmaller = (r - 1) - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
            update(bit, r);
        }

        return res;
    }

private:
    void update(vector<int>& bit, int i) {
        int n = bit.size();
        while (i < n) {
            bit[i]++;
            i += i & -i;
        }
    }

    int query(const vector<int>& bit, int i) {
        int total = 0;
        while (i > 0) {
            total += bit[i];
            i -= i & -i;
        }
        return total;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating) {
        const n = rating.length;
        const sorted = [...rating].sort((a, b) => a - b);
        const rank = new Map();
        for (let i = 0; i < n; i++) {
            rank.set(sorted[i], i + 1);
        }

        const bit = new Array(n + 1).fill(0);
        const update = (i) => {
            while (i <= n) {
                bit[i]++;
                i += i & -i;
            }
        };
        const query = (i) => {
            let total = 0;
            while (i > 0) {
                total += bit[i];
                i -= i & -i;
            }
            return total;
        };

        let res = 0;
        for (let j = 0; j < n; j++) {
            const r = rank.get(rating[j]);
            const leftSmaller = query(r - 1);
            const leftLarger = j - leftSmaller;
            const rightSmaller = r - 1 - leftSmaller;
            const rightLarger = n - 1 - j - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
            update(r);
        }

        return res;
    }
}
```

```csharp
public class Solution {
    public int NumTeams(int[] rating) {
        int n = rating.Length;
        int[] sorted = (int[])rating.Clone();
        Array.Sort(sorted);
        var rank = new Dictionary<int, int>(n);
        for (int i = 0; i < n; i++) {
            rank[sorted[i]] = i + 1;
        }

        int[] bit = new int[n + 1];
        int res = 0;

        for (int j = 0; j < n; j++) {
            int r = rank[rating[j]];
            int leftSmaller = Query(bit, r - 1);
            int leftLarger = j - leftSmaller;
            int rightSmaller = (r - 1) - leftSmaller;
            int rightLarger = (n - 1 - j) - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
            Update(bit, r);
        }

        return res;
    }

    private void Update(int[] bit, int i) {
        while (i < bit.Length) {
            bit[i]++;
            i += i & -i;
        }
    }

    private int Query(int[] bit, int i) {
        int total = 0;
        while (i > 0) {
            total += bit[i];
            i -= i & -i;
        }
        return total;
    }
}
```

```go
func numTeams(rating []int) int {
    n := len(rating)
    sorted := make([]int, n)
    copy(sorted, rating)
    sort.Ints(sorted)

    rank := make(map[int]int, n)
    for i, val := range sorted {
        rank[val] = i + 1
    }

    bit := make([]int, n+1)
    update := func(i int) {
        for i <= n {
            bit[i]++
            i += i & -i
        }
    }
    query := func(i int) int {
        total := 0
        for i > 0 {
            total += bit[i]
            i -= i & -i
        }
        return total
    }

    res := 0
    for j, val := range rating {
        r := rank[val]
        leftSmaller := query(r - 1)
        leftLarger := j - leftSmaller
        rightSmaller := (r - 1) - leftSmaller
        rightLarger := (n - 1 - j) - rightSmaller
        res += leftSmaller*rightLarger + leftLarger*rightSmaller
        update(r)
    }

    return res
}
```

```kotlin
class Solution {
    fun numTeams(rating: IntArray): Int {
        val n = rating.size
        val sorted = rating.copyOf()
        sorted.sort()
        val rank = HashMap<Int, Int>(n)
        for (i in 0 until n) {
            rank[sorted[i]] = i + 1
        }

        val bit = IntArray(n + 1)
        fun update(idx: Int) {
            var i = idx
            while (i <= n) {
                bit[i]++
                i += i and -i
            }
        }
        fun query(idx: Int): Int {
            var i = idx
            var total = 0
            while (i > 0) {
                total += bit[i]
                i -= i and -i
            }
            return total
        }

        var res = 0
        for (j in 0 until n) {
            val r = rank[rating[j]]!!
            val leftSmaller = query(r - 1)
            val leftLarger = j - leftSmaller
            val rightSmaller = (r - 1) - leftSmaller
            val rightLarger = (n - 1 - j) - rightSmaller
            res += leftSmaller * rightLarger + leftLarger * rightSmaller
            update(r)
        }

        return res
    }
}
```

```swift
class Solution {
    func numTeams(_ rating: [Int]) -> Int {
        let n = rating.count
        let sorted = rating.sorted()
        var rank: [Int: Int] = [:]
        for (i, val) in sorted.enumerated() {
            rank[val] = i + 1
        }

        var bit = Array(repeating: 0, count: n + 1)
        func update(_ idx: Int) {
            var i = idx
            while i <= n {
                bit[i] += 1
                i += i & -i
            }
        }
        func query(_ idx: Int) -> Int {
            var i = idx
            var total = 0
            while i > 0 {
                total += bit[i]
                i -= i & -i
            }
            return total
        }

        var res = 0
        for (j, val) in rating.enumerated() {
            let r = rank[val]!
            let leftSmaller = query(r - 1)
            let leftLarger = j - leftSmaller
            let rightSmaller = (r - 1) - leftSmaller
            let rightLarger = (n - 1 - j) - rightSmaller
            res += leftSmaller * rightLarger + leftLarger * rightSmaller
            update(r)
        }

        return res
    }
}
```

```rust
impl Solution {
    pub fn num_teams(rating: Vec<i32>) -> i32 {
        let n = rating.len();
        let mut sorted = rating.clone();
        sorted.sort_unstable();
        let mut rank = std::collections::HashMap::with_capacity(n);
        for (i, &val) in sorted.iter().enumerate() {
            rank.insert(val, i + 1);
        }

        let mut bit = vec![0usize; n + 1];
        let update = |bit: &mut [usize], mut i: usize| {
            while i <= n {
                bit[i] += 1;
                i += i & i.wrapping_neg();
            }
        };
        let query = |bit: &[usize], mut i: usize| -> usize {
            let mut total = 0;
            while i > 0 {
                total += bit[i];
                i -= i & i.wrapping_neg();
            }
            total
        };

        let mut res = 0usize;
        for (j, &val) in rating.iter().enumerate() {
            let r = rank[&val];
            let left_smaller = query(&bit, r - 1);
            let left_larger = j - left_smaller;
            let right_smaller = (r - 1) - left_smaller;
            let right_larger = (n - 1 - j) - right_smaller;
            res += left_smaller * right_larger + left_larger * right_smaller;
            update(&mut bit, r);
        }

        res as i32
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} rating
     * @return {number}
     */
    numTeams(rating: number[]): number {
        const n = rating.length;
        const sorted = [...rating].sort((a, b) => a - b);
        const rank = new Map<number, number>();
        for (let i = 0; i < n; i++) {
            rank.set(sorted[i], i + 1);
        }

        const bit: number[] = new Array(n + 1).fill(0);
        const update = (i: number): void => {
            while (i <= n) {
                bit[i]++;
                i += i & -i;
            }
        };
        const query = (i: number): number => {
            let total = 0;
            while (i > 0) {
                total += bit[i];
                i -= i & -i;
            }
            return total;
        };

        let res = 0;
        for (let j = 0; j < n; j++) {
            const r = rank.get(rating[j])!;
            const leftSmaller = query(r - 1);
            const leftLarger = j - leftSmaller;
            const rightSmaller = r - 1 - leftSmaller;
            const rightLarger = n - 1 - j - rightSmaller;
            res += leftSmaller * rightLarger + leftLarger * rightSmaller;
            update(r);
        }

        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$

> Where $n$ is the length of `rating`.

---

## Common Pitfalls

### Counting Only Increasing Teams

A valid team can be either strictly increasing (`rating[i] < rating[j] < rating[k]`) or strictly decreasing (`rating[i] > rating[j] > rating[k]`). Forgetting to accumulate the decreasing direction (`leftLarger * rightSmaller` or `dec[j]`) misses half of the valid teams.

### Sorting Numbers Lexicographically in JavaScript/TypeScript

Calling `rating.sort()` without a comparator in JavaScript or TypeScript sorts numbers as strings (for example, `10` before `2`), breaking coordinate compression. Always pass `(a, b) => a - b` when sorting numeric arrays.

### Using $O(n^3)$ Brute Force

Checking every triple `(i, j, k)` with three nested loops takes roughly $n^3 / 6 \approx 1.67 \times 10^8$ iterations when `n = 1000`, which risks Time Limit Exceeded in slower languages. Fixing the middle element or using dynamic programming reduces the work to $O(n^2)$ or $O(n \log n)$.
