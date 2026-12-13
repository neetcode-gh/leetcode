## Prerequisites

Before attempting this problem, you should be comfortable with:

- **2D Grid Traversal** - Scanning rows and columns of a character matrix to inspect black pixel positions and compare entire rows.
- **Row and Column Frequency Counting** - Precomputing black pixel counts per row and per column avoids repeating linear scans for every candidate cell.
- **Hash Maps and String Hashing** - Grouping identical rows by their string representation turns row-equality checks into $O(1)$ lookups.

---

## 1. Brute Force

### Intuition

We can directly check the two problem conditions for every black pixel `(r, c)` in the grid. First, we count the number of `'B'` cells in row `r` and in column `c` to verify both equal `target`. If they do, we scan every row `i` that has a `'B'` at column `c` and verify that row `i` is identical to row `r` across all columns.

### Algorithm

1. Initialize `res = 0`.
2. Iterate over every cell `(r, c)` in `picture`:
   - Skip the cell if `picture[r][c] != 'B'`.
   - Count `'B'` pixels in row `r` (`rowCount`) and in column `c` (`colCount`); if either differs from `target`, continue.
   - Check every row `i` from `0` to `m - 1`: if `picture[i][c] == 'B'` and row `i` differs from row `r`, mark `valid = false` and break.
   - If `valid` remains `true`, increment `res`.
3. Return `res`.

::tabs-start

```python
class Solution:
    def findBlackPixel(self, picture: List[List[str]], target: int) -> int:
        m, n = len(picture), len(picture[0])
        res = 0
        for r in range(m):
            for c in range(n):
                if picture[r][c] != 'B':
                    continue
                rowCount = sum(1 for j in range(n) if picture[r][j] == 'B')
                colCount = sum(1 for i in range(m) if picture[i][c] == 'B')
                if rowCount != target or colCount != target:
                    continue
                valid = True
                for i in range(m):
                    if picture[i][c] == 'B' and picture[i] != picture[r]:
                        valid = False
                        break
                if valid:
                    res += 1
        return res
```

```java
public class Solution {
    public int findBlackPixel(char[][] picture, int target) {
        int m = picture.length, n = picture[0].length;
        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                int rowCount = 0, colCount = 0;
                for (int j = 0; j < n; j++) {
                    if (picture[r][j] == 'B') {
                        rowCount++;
                    }
                }
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B') {
                        colCount++;
                    }
                }
                if (rowCount != target || colCount != target) {
                    continue;
                }
                boolean valid = true;
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B' && !Arrays.equals(picture[i], picture[r])) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    res++;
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
    int findBlackPixel(vector<vector<char>>& picture, int target) {
        int m = picture.size(), n = picture[0].size();
        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                int rowCount = 0, colCount = 0;
                for (int j = 0; j < n; j++) {
                    if (picture[r][j] == 'B') {
                        rowCount++;
                    }
                }
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B') {
                        colCount++;
                    }
                }
                if (rowCount != target || colCount != target) {
                    continue;
                }
                bool valid = true;
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B' && picture[i] != picture[r]) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    res++;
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
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture, target) {
        const m = picture.length;
        const n = picture[0].length;
        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (picture[r][c] !== 'B') {
                    continue;
                }
                let rowCount = 0;
                let colCount = 0;
                for (let j = 0; j < n; j++) {
                    if (picture[r][j] === 'B') {
                        rowCount++;
                    }
                }
                for (let i = 0; i < m; i++) {
                    if (picture[i][c] === 'B') {
                        colCount++;
                    }
                }
                if (rowCount !== target || colCount !== target) {
                    continue;
                }
                let valid = true;
                for (let i = 0; i < m; i++) {
                    if (picture[i][c] === 'B' && !picture[i].every((ch, j) => ch === picture[r][j])) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindBlackPixel(char[][] picture, int target) {
        int m = picture.Length, n = picture[0].Length;
        int res = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                int rowCount = 0, colCount = 0;
                for (int j = 0; j < n; j++) {
                    if (picture[r][j] == 'B') {
                        rowCount++;
                    }
                }
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B') {
                        colCount++;
                    }
                }
                if (rowCount != target || colCount != target) {
                    continue;
                }
                bool valid = true;
                for (int i = 0; i < m; i++) {
                    if (picture[i][c] == 'B' && !picture[i].SequenceEqual(picture[r])) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

```go
func findBlackPixel(picture [][]byte, target int) int {
    m, n := len(picture), len(picture[0])
    res := 0
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if picture[r][c] != 'B' {
                continue
            }
            rowCount, colCount := 0, 0
            for j := 0; j < n; j++ {
                if picture[r][j] == 'B' {
                    rowCount++
                }
            }
            for i := 0; i < m; i++ {
                if picture[i][c] == 'B' {
                    colCount++
                }
            }
            if rowCount != target || colCount != target {
                continue
            }
            valid := true
            for i := 0; i < m; i++ {
                if picture[i][c] == 'B' && string(picture[i]) != string(picture[r]) {
                    valid = false
                    break
                }
            }
            if valid {
                res++
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findBlackPixel(picture: Array<CharArray>, target: Int): Int {
        val m = picture.size
        val n = picture[0].size
        var res = 0
        for (r in 0 until m) {
            for (c in 0 until n) {
                if (picture[r][c] != 'B') {
                    continue
                }
                var rowCount = 0
                var colCount = 0
                for (j in 0 until n) {
                    if (picture[r][j] == 'B') {
                        rowCount++
                    }
                }
                for (i in 0 until m) {
                    if (picture[i][c] == 'B') {
                        colCount++
                    }
                }
                if (rowCount != target || colCount != target) {
                    continue
                }
                var valid = true
                for (i in 0 until m) {
                    if (picture[i][c] == 'B' && !picture[i].contentEquals(picture[r])) {
                        valid = false
                        break
                    }
                }
                if (valid) {
                    res++
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findBlackPixel(_ picture: [[Character]], _ target: Int) -> Int {
        let m = picture.count
        let n = picture[0].count
        var res = 0
        for r in 0..<m {
            for c in 0..<n {
                if picture[r][c] != "B" {
                    continue
                }
                var rowCount = 0
                var colCount = 0
                for j in 0..<n {
                    if picture[r][j] == "B" {
                        rowCount += 1
                    }
                }
                for i in 0..<m {
                    if picture[i][c] == "B" {
                        colCount += 1
                    }
                }
                if rowCount != target || colCount != target {
                    continue
                }
                var valid = true
                for i in 0..<m {
                    if picture[i][c] == "B" && picture[i] != picture[r] {
                        valid = false
                        break
                    }
                }
                if valid {
                    res += 1
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_black_pixel(picture: Vec<Vec<char>>, target: i32) -> i32 {
        let (m, n) = (picture.len(), picture[0].len());
        let target = target as usize;
        let mut res = 0;
        for r in 0..m {
            for c in 0..n {
                if picture[r][c] != 'B' {
                    continue;
                }
                let row_count = (0..n).filter(|&j| picture[r][j] == 'B').count();
                let col_count = (0..m).filter(|&i| picture[i][c] == 'B').count();
                if row_count != target || col_count != target {
                    continue;
                }
                let mut valid = true;
                for i in 0..m {
                    if picture[i][c] == 'B' && picture[i] != picture[r] {
                        valid = false;
                        break;
                    }
                }
                if valid {
                    res += 1;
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
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture: string[][], target: number): number {
        const m = picture.length;
        const n = picture[0].length;
        let res = 0;
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (picture[r][c] !== 'B') {
                    continue;
                }
                let rowCount = 0;
                let colCount = 0;
                for (let j = 0; j < n; j++) {
                    if (picture[r][j] === 'B') {
                        rowCount++;
                    }
                }
                for (let i = 0; i < m; i++) {
                    if (picture[i][c] === 'B') {
                        colCount++;
                    }
                }
                if (rowCount !== target || colCount !== target) {
                    continue;
                }
                let valid = true;
                for (let i = 0; i < m; i++) {
                    if (picture[i][c] === 'B' && !picture[i].every((ch, j) => ch === picture[r][j])) {
                        valid = false;
                        break;
                    }
                }
                if (valid) {
                    res++;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m ^ 2 * n ^ 2)$
- Space complexity: $O(1)$ extra space.

> Where $m$ is the number of rows and $n$ is the number of columns of $picture$.

---

## 2. Counting

### Intuition

Precomputing `rowCount[r]` and `colCount[c]` in a single pass removes repeated counting work and lets us process the grid column by column. For any column `c` with `colCount[c] == target`, either **all** `target` black pixels in column `c` satisfy the conditions or **none** of them do: every row `r` with `picture[r][c] == 'B'` must have `rowCount[r] == target` and must match the first such row `first`. Whenever a column passes this check, we can add `target` to `res` all at once instead of re-verifying each pixel in that column.

### Algorithm

1. Compute `rowCount[r]` and `colCount[c]` for all rows and columns in one traversal of `picture`.
2. Initialize `res = 0`.
3. For each column `c` from `0` to `n - 1`:
   - If `colCount[c] != target`, skip this column.
   - Track `first = -1` and `valid = true`, then iterate through each row `r` where `picture[r][c] == 'B'`:
     - If `rowCount[r] != target`, set `valid = false` and break.
     - If `first == -1`, set `first = r`; otherwise if `picture[r]` differs from `picture[first]`, set `valid = false` and break.
   - If `valid` is `true`, add `target` to `res`.
4. Return `res`.

::tabs-start

```python
class Solution:
    def findBlackPixel(self, picture: List[List[str]], target: int) -> int:
        m, n = len(picture), len(picture[0])
        rowCount = [0] * m
        colCount = [0] * n
        for r in range(m):
            for c in range(n):
                if picture[r][c] == 'B':
                    rowCount[r] += 1
                    colCount[c] += 1

        res = 0
        for c in range(n):
            if colCount[c] != target:
                continue
            first = -1
            valid = True
            for r in range(m):
                if picture[r][c] != 'B':
                    continue
                if rowCount[r] != target:
                    valid = False
                    break
                if first == -1:
                    first = r
                elif picture[r] != picture[first]:
                    valid = False
                    break
            if valid:
                res += target
        return res
```

```java
public class Solution {
    public int findBlackPixel(char[][] picture, int target) {
        int m = picture.length, n = picture[0].length;
        int[] rowCount = new int[m];
        int[] colCount = new int[n];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            int first = -1;
            boolean valid = true;
            for (int r = 0; r < m; r++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                if (rowCount[r] != target) {
                    valid = false;
                    break;
                }
                if (first == -1) {
                    first = r;
                } else if (!Arrays.equals(picture[r], picture[first])) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                res += target;
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int findBlackPixel(vector<vector<char>>& picture, int target) {
        int m = picture.size(), n = picture[0].size();
        vector<int> rowCount(m, 0), colCount(n, 0);
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            int first = -1;
            bool valid = true;
            for (int r = 0; r < m; r++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                if (rowCount[r] != target) {
                    valid = false;
                    break;
                }
                if (first == -1) {
                    first = r;
                } else if (picture[r] != picture[first]) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                res += target;
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture, target) {
        const m = picture.length;
        const n = picture[0].length;
        const rows = picture.map((row) => row.join(''));
        const rowCount = new Array(m).fill(0);
        const colCount = new Array(n).fill(0);
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (picture[r][c] === 'B') {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }

        let res = 0;
        for (let c = 0; c < n; c++) {
            if (colCount[c] !== target) {
                continue;
            }
            let first = -1;
            let valid = true;
            for (let r = 0; r < m; r++) {
                if (picture[r][c] !== 'B') {
                    continue;
                }
                if (rowCount[r] !== target) {
                    valid = false;
                    break;
                }
                if (first === -1) {
                    first = r;
                } else if (rows[r] !== rows[first]) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                res += target;
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindBlackPixel(char[][] picture, int target) {
        int m = picture.Length, n = picture[0].Length;
        int[] rowCount = new int[m];
        int[] colCount = new int[n];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            int first = -1;
            bool valid = true;
            for (int r = 0; r < m; r++) {
                if (picture[r][c] != 'B') {
                    continue;
                }
                if (rowCount[r] != target) {
                    valid = false;
                    break;
                }
                if (first == -1) {
                    first = r;
                } else if (!picture[r].SequenceEqual(picture[first])) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                res += target;
            }
        }
        return res;
    }
}
```

```go
func findBlackPixel(picture [][]byte, target int) int {
    m, n := len(picture), len(picture[0])
    rowCount := make([]int, m)
    colCount := make([]int, n)
    for r := 0; r < m; r++ {
        for c := 0; c < n; c++ {
            if picture[r][c] == 'B' {
                rowCount[r]++
                colCount[c]++
            }
        }
    }

    res := 0
    for c := 0; c < n; c++ {
        if colCount[c] != target {
            continue
        }
        first := -1
        valid := true
        for r := 0; r < m; r++ {
            if picture[r][c] != 'B' {
                continue
            }
            if rowCount[r] != target {
                valid = false
                break
            }
            if first == -1 {
                first = r
            } else if string(picture[r]) != string(picture[first]) {
                valid = false
                break
            }
        }
        if valid {
            res += target
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findBlackPixel(picture: Array<CharArray>, target: Int): Int {
        val m = picture.size
        val n = picture[0].size
        val rowCount = IntArray(m)
        val colCount = IntArray(n)
        for (r in 0 until m) {
            for (c in 0 until n) {
                if (picture[r][c] == 'B') {
                    rowCount[r]++
                    colCount[c]++
                }
            }
        }

        var res = 0
        for (c in 0 until n) {
            if (colCount[c] != target) {
                continue
            }
            var first = -1
            var valid = true
            for (r in 0 until m) {
                if (picture[r][c] != 'B') {
                    continue
                }
                if (rowCount[r] != target) {
                    valid = false
                    break
                }
                if (first == -1) {
                    first = r
                } else if (!picture[r].contentEquals(picture[first])) {
                    valid = false
                    break
                }
            }
            if (valid) {
                res += target
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findBlackPixel(_ picture: [[Character]], _ target: Int) -> Int {
        let m = picture.count
        let n = picture[0].count
        var rowCount = [Int](repeating: 0, count: m)
        var colCount = [Int](repeating: 0, count: n)
        for r in 0..<m {
            for c in 0..<n {
                if picture[r][c] == "B" {
                    rowCount[r] += 1
                    colCount[c] += 1
                }
            }
        }

        var res = 0
        for c in 0..<n {
            if colCount[c] != target {
                continue
            }
            var first = -1
            var valid = true
            for r in 0..<m {
                if picture[r][c] != "B" {
                    continue
                }
                if rowCount[r] != target {
                    valid = false
                    break
                }
                if first == -1 {
                    first = r
                } else if picture[r] != picture[first] {
                    valid = false
                    break
                }
            }
            if valid {
                res += target
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_black_pixel(picture: Vec<Vec<char>>, target: i32) -> i32 {
        let (m, n) = (picture.len(), picture[0].len());
        let mut row_count = vec![0; m];
        let mut col_count = vec![0; n];
        for r in 0..m {
            for c in 0..n {
                if picture[r][c] == 'B' {
                    row_count[r] += 1;
                    col_count[c] += 1;
                }
            }
        }

        let mut res = 0;
        for c in 0..n {
            if col_count[c] != target {
                continue;
            }
            let mut first = m;
            let mut valid = true;
            for r in 0..m {
                if picture[r][c] != 'B' {
                    continue;
                }
                if row_count[r] != target {
                    valid = false;
                    break;
                }
                if first == m {
                    first = r;
                } else if picture[r] != picture[first] {
                    valid = false;
                    break;
                }
            }
            if valid {
                res += target;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture: string[][], target: number): number {
        const m = picture.length;
        const n = picture[0].length;
        const rows = picture.map((row) => row.join(''));
        const rowCount: number[] = new Array(m).fill(0);
        const colCount: number[] = new Array(n).fill(0);
        for (let r = 0; r < m; r++) {
            for (let c = 0; c < n; c++) {
                if (picture[r][c] === 'B') {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }

        let res = 0;
        for (let c = 0; c < n; c++) {
            if (colCount[c] !== target) {
                continue;
            }
            let first = -1;
            let valid = true;
            for (let r = 0; r < m; r++) {
                if (picture[r][c] !== 'B') {
                    continue;
                }
                if (rowCount[r] !== target) {
                    valid = false;
                    break;
                }
                if (first === -1) {
                    first = r;
                } else if (rows[r] !== rows[first]) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                res += target;
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m ^ 2 * n)$
- Space complexity: $O(m + n)$ extra space in most languages; JavaScript and TypeScript keep $O(m * n)$ row strings.

> Where $m$ is the number of rows and $n$ is the number of columns of $picture$.

---

## 3. Hash Map

### Intuition

We can eliminate explicit row-by-row comparisons by converting each row into a string and recording in a hash map how many times each row pattern with exactly `target` black pixels appears in `picture`. Now consider any column `c` with `colCount[c] == target`, and let `r` be the first row where `picture[r][c] == 'B'`. Because every copy of `rows[r]` also has a `'B'` in column `c` and column `c` has only `target` black pixels in total, all `target` rows with `'B'` at column `c` are identical (and each has `target` black pixels) if and only if `count[rows[r]] == target`.

### Algorithm

1. Convert each row `r` to a string `rows[r]`, initialize `colCount` of size `n`, and create a hash map `count`.
2. For each row `r`, count its `'B'` pixels while updating `colCount[c]` for every column `c` with `'B'`; if row `r` has exactly `target` black pixels, increment `count[rows[r]]`.
3. Initialize `res = 0`. For each column `c` from `0` to `n - 1`:
   - If `colCount[c] != target`, continue.
   - Find the first row `r` with `picture[r][c] == 'B'`:
     - If `count[rows[r]] == target`, add `target` to `res`.
     - Break out of the row loop so column `c` is counted only once.
4. Return `res`.

::tabs-start

```python
class Solution:
    def findBlackPixel(self, picture: List[List[str]], target: int) -> int:
        m, n = len(picture), len(picture[0])
        rows = ["".join(row) for row in picture]
        count = {}
        colCount = [0] * n
        for r in range(m):
            if rows[r].count('B') == target:
                count[rows[r]] = count.get(rows[r], 0) + 1
            for c in range(n):
                if picture[r][c] == 'B':
                    colCount[c] += 1

        res = 0
        for c in range(n):
            if colCount[c] != target:
                continue
            for r in range(m):
                if picture[r][c] == 'B':
                    if count.get(rows[r], 0) == target:
                        res += target
                    break
        return res
```

```java
public class Solution {
    public int findBlackPixel(char[][] picture, int target) {
        int m = picture.length, n = picture[0].length;
        String[] rows = new String[m];
        Map<String, Integer> count = new HashMap<>();
        int[] colCount = new int[n];
        for (int r = 0; r < m; r++) {
            rows[r] = new String(picture[r]);
            int blacks = 0;
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    blacks++;
                    colCount[c]++;
                }
            }
            if (blacks == target) {
                count.put(rows[r], count.getOrDefault(rows[r], 0) + 1);
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            for (int r = 0; r < m; r++) {
                if (picture[r][c] == 'B') {
                    if (count.getOrDefault(rows[r], 0) == target) {
                        res += target;
                    }
                    break;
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
    int findBlackPixel(vector<vector<char>>& picture, int target) {
        int m = picture.size(), n = picture[0].size();
        vector<string> rows(m);
        unordered_map<string, int> count;
        vector<int> colCount(n, 0);
        for (int r = 0; r < m; r++) {
            rows[r] = string(picture[r].begin(), picture[r].end());
            int blacks = 0;
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    blacks++;
                    colCount[c]++;
                }
            }
            if (blacks == target) {
                count[rows[r]]++;
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            for (int r = 0; r < m; r++) {
                if (picture[r][c] == 'B') {
                    auto it = count.find(rows[r]);
                    if (it != count.end() && it->second == target) {
                        res += target;
                    }
                    break;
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
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture, target) {
        const m = picture.length;
        const n = picture[0].length;
        const rows = picture.map((row) => row.join(''));
        const count = new Map();
        const colCount = new Array(n).fill(0);
        for (let r = 0; r < m; r++) {
            let blacks = 0;
            for (let c = 0; c < n; c++) {
                if (picture[r][c] === 'B') {
                    blacks++;
                    colCount[c]++;
                }
            }
            if (blacks === target) {
                count.set(rows[r], (count.get(rows[r]) || 0) + 1);
            }
        }

        let res = 0;
        for (let c = 0; c < n; c++) {
            if (colCount[c] !== target) {
                continue;
            }
            for (let r = 0; r < m; r++) {
                if (picture[r][c] === 'B') {
                    if (count.get(rows[r]) === target) {
                        res += target;
                    }
                    break;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int FindBlackPixel(char[][] picture, int target) {
        int m = picture.Length, n = picture[0].Length;
        string[] rows = new string[m];
        Dictionary<string, int> count = new Dictionary<string, int>();
        int[] colCount = new int[n];
        for (int r = 0; r < m; r++) {
            rows[r] = new string(picture[r]);
            int blacks = 0;
            for (int c = 0; c < n; c++) {
                if (picture[r][c] == 'B') {
                    blacks++;
                    colCount[c]++;
                }
            }
            if (blacks == target) {
                count[rows[r]] = count.GetValueOrDefault(rows[r], 0) + 1;
            }
        }

        int res = 0;
        for (int c = 0; c < n; c++) {
            if (colCount[c] != target) {
                continue;
            }
            for (int r = 0; r < m; r++) {
                if (picture[r][c] == 'B') {
                    if (count.GetValueOrDefault(rows[r], 0) == target) {
                        res += target;
                    }
                    break;
                }
            }
        }
        return res;
    }
}
```

```go
func findBlackPixel(picture [][]byte, target int) int {
    m, n := len(picture), len(picture[0])
    rows := make([]string, m)
    count := map[string]int{}
    colCount := make([]int, n)
    for r := 0; r < m; r++ {
        rows[r] = string(picture[r])
        blacks := 0
        for c := 0; c < n; c++ {
            if picture[r][c] == 'B' {
                blacks++
                colCount[c]++
            }
        }
        if blacks == target {
            count[rows[r]]++
        }
    }

    res := 0
    for c := 0; c < n; c++ {
        if colCount[c] != target {
            continue
        }
        for r := 0; r < m; r++ {
            if picture[r][c] == 'B' {
                if count[rows[r]] == target {
                    res += target
                }
                break
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findBlackPixel(picture: Array<CharArray>, target: Int): Int {
        val m = picture.size
        val n = picture[0].size
        val rows = Array(m) { String(picture[it]) }
        val count = HashMap<String, Int>()
        val colCount = IntArray(n)
        for (r in 0 until m) {
            var blacks = 0
            for (c in 0 until n) {
                if (picture[r][c] == 'B') {
                    blacks++
                    colCount[c]++
                }
            }
            if (blacks == target) {
                count[rows[r]] = count.getOrDefault(rows[r], 0) + 1
            }
        }

        var res = 0
        for (c in 0 until n) {
            if (colCount[c] != target) {
                continue
            }
            for (r in 0 until m) {
                if (picture[r][c] == 'B') {
                    if (count.getOrDefault(rows[r], 0) == target) {
                        res += target
                    }
                    break
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findBlackPixel(_ picture: [[Character]], _ target: Int) -> Int {
        let m = picture.count
        let n = picture[0].count
        let rows = picture.map { String($0) }
        var count = [String: Int]()
        var colCount = [Int](repeating: 0, count: n)
        for r in 0..<m {
            var blacks = 0
            for c in 0..<n {
                if picture[r][c] == "B" {
                    blacks += 1
                    colCount[c] += 1
                }
            }
            if blacks == target {
                count[rows[r], default: 0] += 1
            }
        }

        var res = 0
        for c in 0..<n {
            if colCount[c] != target {
                continue
            }
            for r in 0..<m {
                if picture[r][c] == "B" {
                    if count[rows[r], default: 0] == target {
                        res += target
                    }
                    break
                }
            }
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn find_black_pixel(picture: Vec<Vec<char>>, target: i32) -> i32 {
        let (m, n) = (picture.len(), picture[0].len());
        let rows: Vec<String> = picture.iter().map(|row| row.iter().collect()).collect();
        let mut count: HashMap<&str, i32> = HashMap::new();
        let mut col_count = vec![0; n];
        for r in 0..m {
            let mut blacks = 0;
            for c in 0..n {
                if picture[r][c] == 'B' {
                    blacks += 1;
                    col_count[c] += 1;
                }
            }
            if blacks == target {
                *count.entry(rows[r].as_str()).or_insert(0) += 1;
            }
        }

        let mut res = 0;
        for c in 0..n {
            if col_count[c] != target {
                continue;
            }
            for r in 0..m {
                if picture[r][c] == 'B' {
                    if count.get(rows[r].as_str()) == Some(&target) {
                        res += target;
                    }
                    break;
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
     * @param {character[][]} picture
     * @param {number} target
     * @return {number}
     */
    findBlackPixel(picture: string[][], target: number): number {
        const m = picture.length;
        const n = picture[0].length;
        const rows = picture.map((row) => row.join(''));
        const count = new Map<string, number>();
        const colCount: number[] = new Array(n).fill(0);
        for (let r = 0; r < m; r++) {
            let blacks = 0;
            for (let c = 0; c < n; c++) {
                if (picture[r][c] === 'B') {
                    blacks++;
                    colCount[c]++;
                }
            }
            if (blacks === target) {
                count.set(rows[r], (count.get(rows[r]) || 0) + 1);
            }
        }

        let res = 0;
        for (let c = 0; c < n; c++) {
            if (colCount[c] !== target) {
                continue;
            }
            for (let r = 0; r < m; r++) {
                if (picture[r][c] === 'B') {
                    if (count.get(rows[r]) === target) {
                        res += target;
                    }
                    break;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(m * n)$
- Space complexity: $O(m * n)$

> Where $m$ is the number of rows and $n$ is the number of columns of $picture$.

---

## Common Pitfalls

### Counting Columns Instead of Qualifying Pixels

The problem asks for the total number of qualifying black pixels, not the number of valid columns. When validating a column `c` in the Counting or Hash Map approaches, every one of its `target` black pixels qualifies, so you must add `target` to `res` rather than `1`.

### Hashing Rows Without Checking Their Black-Pixel Count

In the Hash Map approach, only rows containing exactly `target` black pixels should be inserted into `count`. Counting all rows regardless of their black-pixel total would allow a column with `target` identical rows to pass `count[rows[r]] == target` even when those rows have the wrong number of `'B'` pixels.

### Forgetting to Break After the First Black Pixel in a Column

In the Hash Map approach, once you locate the first row `r` with `picture[r][c] == 'B'` and check `count[rows[r]] == target`, you must `break` out of the row loop. Continuing to scan the remaining rows in column `c` would add `target` once per `'B'` in that column, overcounting by a factor of `target`.
