## 1. Brute Force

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
