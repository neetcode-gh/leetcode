## 1. Brute Force

::tabs-start

```python
class Solution:
    def findRLEArray(self, encoded1: List[List[int]], encoded2: List[List[int]]) -> List[List[int]]:
        nums1, nums2 = [], []
        for val, freq in encoded1:
            nums1.extend([val] * freq)
        for val, freq in encoded2:
            nums2.extend([val] * freq)

        res = []
        for a, b in zip(nums1, nums2):
            prod = a * b
            if res and res[-1][0] == prod:
                res[-1][1] += 1
            else:
                res.append([prod, 1])
        return res
```

```java
public class Solution {
    public List<List<Integer>> findRLEArray(int[][] encoded1, int[][] encoded2) {
        List<Integer> nums1 = expand(encoded1);
        List<Integer> nums2 = expand(encoded2);

        List<List<Integer>> res = new ArrayList<>();
        for (int i = 0; i < nums1.size(); i++) {
            int prod = nums1.get(i) * nums2.get(i);
            if (!res.isEmpty() && res.get(res.size() - 1).get(0) == prod) {
                List<Integer> last = res.get(res.size() - 1);
                last.set(1, last.get(1) + 1);
            } else {
                res.add(new ArrayList<>(Arrays.asList(prod, 1)));
            }
        }
        return res;
    }

    private List<Integer> expand(int[][] encoded) {
        List<Integer> nums = new ArrayList<>();
        for (int[] seg : encoded) {
            for (int k = 0; k < seg[1]; k++) {
                nums.add(seg[0]);
            }
        }
        return nums;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> findRLEArray(vector<vector<int>>& encoded1, vector<vector<int>>& encoded2) {
        vector<int> nums1 = expand(encoded1), nums2 = expand(encoded2);

        vector<vector<int>> res;
        for (int i = 0; i < nums1.size(); i++) {
            int prod = nums1[i] * nums2[i];
            if (!res.empty() && res.back()[0] == prod) {
                res.back()[1]++;
            } else {
                res.push_back({prod, 1});
            }
        }
        return res;
    }

private:
    vector<int> expand(vector<vector<int>>& encoded) {
        vector<int> nums;
        for (auto& seg : encoded) {
            for (int k = 0; k < seg[1]; k++) {
                nums.push_back(seg[0]);
            }
        }
        return nums;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} encoded1
     * @param {number[][]} encoded2
     * @return {number[][]}
     */
    findRLEArray(encoded1, encoded2) {
        const expand = (encoded) => {
            const nums = [];
            for (const [val, freq] of encoded) {
                for (let k = 0; k < freq; k++) {
                    nums.push(val);
                }
            }
            return nums;
        };
        const nums1 = expand(encoded1);
        const nums2 = expand(encoded2);

        const res = [];
        for (let i = 0; i < nums1.length; i++) {
            const prod = nums1[i] * nums2[i];
            if (res.length > 0 && res[res.length - 1][0] === prod) {
                res[res.length - 1][1]++;
            } else {
                res.push([prod, 1]);
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<int>> FindRLEArray(int[][] encoded1, int[][] encoded2) {
        List<int> nums1 = Expand(encoded1);
        List<int> nums2 = Expand(encoded2);

        var res = new List<IList<int>>();
        for (int i = 0; i < nums1.Count; i++) {
            int prod = nums1[i] * nums2[i];
            if (res.Count > 0 && res[res.Count - 1][0] == prod) {
                res[res.Count - 1][1]++;
            } else {
                res.Add(new List<int> { prod, 1 });
            }
        }
        return res;
    }

    private List<int> Expand(int[][] encoded) {
        var nums = new List<int>();
        foreach (var seg in encoded) {
            for (int k = 0; k < seg[1]; k++) {
                nums.Add(seg[0]);
            }
        }
        return nums;
    }
}
```

```go
func findRLEArray(encoded1 [][]int, encoded2 [][]int) [][]int {
    expand := func(encoded [][]int) []int {
        nums := []int{}
        for _, seg := range encoded {
            for k := 0; k < seg[1]; k++ {
                nums = append(nums, seg[0])
            }
        }
        return nums
    }
    nums1, nums2 := expand(encoded1), expand(encoded2)

    res := [][]int{}
    for i := range nums1 {
        prod := nums1[i] * nums2[i]
        if len(res) > 0 && res[len(res)-1][0] == prod {
            res[len(res)-1][1]++
        } else {
            res = append(res, []int{prod, 1})
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findRLEArray(encoded1: Array<IntArray>, encoded2: Array<IntArray>): List<List<Int>> {
        val nums1 = expand(encoded1)
        val nums2 = expand(encoded2)

        val res = mutableListOf<MutableList<Int>>()
        for (i in nums1.indices) {
            val prod = nums1[i] * nums2[i]
            if (res.isNotEmpty() && res.last()[0] == prod) {
                res.last()[1]++
            } else {
                res.add(mutableListOf(prod, 1))
            }
        }
        return res
    }

    private fun expand(encoded: Array<IntArray>): List<Int> {
        val nums = mutableListOf<Int>()
        for (seg in encoded) {
            repeat(seg[1]) {
                nums.add(seg[0])
            }
        }
        return nums
    }
}
```

```swift
class Solution {
    func findRLEArray(_ encoded1: [[Int]], _ encoded2: [[Int]]) -> [[Int]] {
        func expand(_ encoded: [[Int]]) -> [Int] {
            var nums = [Int]()
            for seg in encoded {
                nums.append(contentsOf: repeatElement(seg[0], count: seg[1]))
            }
            return nums
        }
        let nums1 = expand(encoded1), nums2 = expand(encoded2)

        var res = [[Int]]()
        for i in 0..<nums1.count {
            let prod = nums1[i] * nums2[i]
            if !res.isEmpty && res[res.count - 1][0] == prod {
                res[res.count - 1][1] += 1
            } else {
                res.append([prod, 1])
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_rle_array(encoded1: Vec<Vec<i32>>, encoded2: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let expand = |encoded: &Vec<Vec<i32>>| -> Vec<i32> {
            let mut nums = Vec::new();
            for seg in encoded {
                for _ in 0..seg[1] {
                    nums.push(seg[0]);
                }
            }
            nums
        };
        let nums1 = expand(&encoded1);
        let nums2 = expand(&encoded2);

        let mut res: Vec<Vec<i32>> = Vec::new();
        for i in 0..nums1.len() {
            let prod = nums1[i] * nums2[i];
            match res.last_mut() {
                Some(last) if last[0] == prod => last[1] += 1,
                _ => res.push(vec![prod, 1]),
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[][]} encoded1
     * @param {number[][]} encoded2
     * @return {number[][]}
     */
    findRLEArray(encoded1: number[][], encoded2: number[][]): number[][] {
        const expand = (encoded: number[][]): number[] => {
            const nums: number[] = [];
            for (const [val, freq] of encoded) {
                for (let k = 0; k < freq; k++) {
                    nums.push(val);
                }
            }
            return nums;
        };
        const nums1 = expand(encoded1);
        const nums2 = expand(encoded2);

        const res: number[][] = [];
        for (let i = 0; i < nums1.length; i++) {
            const prod = nums1[i] * nums2[i];
            if (res.length > 0 && res[res.length - 1][0] === prod) {
                res[res.length - 1][1]++;
            } else {
                res.push([prod, 1]);
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(L)$
- Space complexity: $O(L)$

> Where $L$ is the length of the expanded arrays $nums1$ and $nums2$.

---

## 2. Two Pointers

::tabs-start

```python
class Solution:
    def findRLEArray(self, encoded1: List[List[int]], encoded2: List[List[int]]) -> List[List[int]]:
        n, m = len(encoded1), len(encoded2)
        i = j = 0
        f1, f2 = encoded1[0][1], encoded2[0][1]
        res = []

        while i < n and j < m:
            prod = encoded1[i][0] * encoded2[j][0]
            cnt = min(f1, f2)
            if res and res[-1][0] == prod:
                res[-1][1] += cnt
            else:
                res.append([prod, cnt])

            f1 -= cnt
            f2 -= cnt
            if f1 == 0:
                i += 1
                if i < n:
                    f1 = encoded1[i][1]
            if f2 == 0:
                j += 1
                if j < m:
                    f2 = encoded2[j][1]
        return res
```

```java
public class Solution {
    public List<List<Integer>> findRLEArray(int[][] encoded1, int[][] encoded2) {
        int n = encoded1.length, m = encoded2.length;
        int i = 0, j = 0;
        int f1 = encoded1[0][1], f2 = encoded2[0][1];
        List<List<Integer>> res = new ArrayList<>();

        while (i < n && j < m) {
            int prod = encoded1[i][0] * encoded2[j][0];
            int cnt = Math.min(f1, f2);
            if (!res.isEmpty() && res.get(res.size() - 1).get(0) == prod) {
                List<Integer> last = res.get(res.size() - 1);
                last.set(1, last.get(1) + cnt);
            } else {
                res.add(new ArrayList<>(Arrays.asList(prod, cnt)));
            }

            f1 -= cnt;
            f2 -= cnt;
            if (f1 == 0 && ++i < n) {
                f1 = encoded1[i][1];
            }
            if (f2 == 0 && ++j < m) {
                f2 = encoded2[j][1];
            }
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<vector<int>> findRLEArray(vector<vector<int>>& encoded1, vector<vector<int>>& encoded2) {
        int n = encoded1.size(), m = encoded2.size();
        int i = 0, j = 0;
        int f1 = encoded1[0][1], f2 = encoded2[0][1];
        vector<vector<int>> res;

        while (i < n && j < m) {
            int prod = encoded1[i][0] * encoded2[j][0];
            int cnt = min(f1, f2);
            if (!res.empty() && res.back()[0] == prod) {
                res.back()[1] += cnt;
            } else {
                res.push_back({prod, cnt});
            }

            f1 -= cnt;
            f2 -= cnt;
            if (f1 == 0 && ++i < n) {
                f1 = encoded1[i][1];
            }
            if (f2 == 0 && ++j < m) {
                f2 = encoded2[j][1];
            }
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[][]} encoded1
     * @param {number[][]} encoded2
     * @return {number[][]}
     */
    findRLEArray(encoded1, encoded2) {
        const n = encoded1.length, m = encoded2.length;
        let i = 0, j = 0;
        let f1 = encoded1[0][1], f2 = encoded2[0][1];
        const res = [];

        while (i < n && j < m) {
            const prod = encoded1[i][0] * encoded2[j][0];
            const cnt = Math.min(f1, f2);
            if (res.length > 0 && res[res.length - 1][0] === prod) {
                res[res.length - 1][1] += cnt;
            } else {
                res.push([prod, cnt]);
            }

            f1 -= cnt;
            f2 -= cnt;
            if (f1 === 0 && ++i < n) {
                f1 = encoded1[i][1];
            }
            if (f2 === 0 && ++j < m) {
                f2 = encoded2[j][1];
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public IList<IList<int>> FindRLEArray(int[][] encoded1, int[][] encoded2) {
        int n = encoded1.Length, m = encoded2.Length;
        int i = 0, j = 0;
        int f1 = encoded1[0][1], f2 = encoded2[0][1];
        var res = new List<IList<int>>();

        while (i < n && j < m) {
            int prod = encoded1[i][0] * encoded2[j][0];
            int cnt = Math.Min(f1, f2);
            if (res.Count > 0 && res[res.Count - 1][0] == prod) {
                res[res.Count - 1][1] += cnt;
            } else {
                res.Add(new List<int> { prod, cnt });
            }

            f1 -= cnt;
            f2 -= cnt;
            if (f1 == 0 && ++i < n) {
                f1 = encoded1[i][1];
            }
            if (f2 == 0 && ++j < m) {
                f2 = encoded2[j][1];
            }
        }
        return res;
    }
}
```

```go
func findRLEArray(encoded1 [][]int, encoded2 [][]int) [][]int {
    n, m := len(encoded1), len(encoded2)
    i, j := 0, 0
    f1, f2 := encoded1[0][1], encoded2[0][1]
    res := [][]int{}

    for i < n && j < m {
        prod := encoded1[i][0] * encoded2[j][0]
        cnt := min(f1, f2)
        if len(res) > 0 && res[len(res)-1][0] == prod {
            res[len(res)-1][1] += cnt
        } else {
            res = append(res, []int{prod, cnt})
        }

        f1 -= cnt
        f2 -= cnt
        if f1 == 0 {
            i++
            if i < n {
                f1 = encoded1[i][1]
            }
        }
        if f2 == 0 {
            j++
            if j < m {
                f2 = encoded2[j][1]
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun findRLEArray(encoded1: Array<IntArray>, encoded2: Array<IntArray>): List<List<Int>> {
        val n = encoded1.size
        val m = encoded2.size
        var i = 0
        var j = 0
        var f1 = encoded1[0][1]
        var f2 = encoded2[0][1]
        val res = mutableListOf<MutableList<Int>>()

        while (i < n && j < m) {
            val prod = encoded1[i][0] * encoded2[j][0]
            val cnt = minOf(f1, f2)
            if (res.isNotEmpty() && res.last()[0] == prod) {
                res.last()[1] += cnt
            } else {
                res.add(mutableListOf(prod, cnt))
            }

            f1 -= cnt
            f2 -= cnt
            if (f1 == 0) {
                i++
                if (i < n) {
                    f1 = encoded1[i][1]
                }
            }
            if (f2 == 0) {
                j++
                if (j < m) {
                    f2 = encoded2[j][1]
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func findRLEArray(_ encoded1: [[Int]], _ encoded2: [[Int]]) -> [[Int]] {
        let n = encoded1.count, m = encoded2.count
        var i = 0, j = 0
        var f1 = encoded1[0][1], f2 = encoded2[0][1]
        var res = [[Int]]()

        while i < n && j < m {
            let prod = encoded1[i][0] * encoded2[j][0]
            let cnt = min(f1, f2)
            if !res.isEmpty && res[res.count - 1][0] == prod {
                res[res.count - 1][1] += cnt
            } else {
                res.append([prod, cnt])
            }

            f1 -= cnt
            f2 -= cnt
            if f1 == 0 {
                i += 1
                if i < n {
                    f1 = encoded1[i][1]
                }
            }
            if f2 == 0 {
                j += 1
                if j < m {
                    f2 = encoded2[j][1]
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn find_rle_array(encoded1: Vec<Vec<i32>>, encoded2: Vec<Vec<i32>>) -> Vec<Vec<i32>> {
        let (n, m) = (encoded1.len(), encoded2.len());
        let (mut i, mut j) = (0, 0);
        let (mut f1, mut f2) = (encoded1[0][1], encoded2[0][1]);
        let mut res: Vec<Vec<i32>> = Vec::new();

        while i < n && j < m {
            let prod = encoded1[i][0] * encoded2[j][0];
            let cnt = f1.min(f2);
            match res.last_mut() {
                Some(last) if last[0] == prod => last[1] += cnt,
                _ => res.push(vec![prod, cnt]),
            }

            f1 -= cnt;
            f2 -= cnt;
            if f1 == 0 {
                i += 1;
                if i < n {
                    f1 = encoded1[i][1];
                }
            }
            if f2 == 0 {
                j += 1;
                if j < m {
                    f2 = encoded2[j][1];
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
     * @param {number[][]} encoded1
     * @param {number[][]} encoded2
     * @return {number[][]}
     */
    findRLEArray(encoded1: number[][], encoded2: number[][]): number[][] {
        const n = encoded1.length,
            m = encoded2.length;
        let i = 0,
            j = 0;
        let f1 = encoded1[0][1],
            f2 = encoded2[0][1];
        const res: number[][] = [];

        while (i < n && j < m) {
            const prod = encoded1[i][0] * encoded2[j][0];
            const cnt = Math.min(f1, f2);
            if (res.length > 0 && res[res.length - 1][0] === prod) {
                res[res.length - 1][1] += cnt;
            } else {
                res.push([prod, cnt]);
            }

            f1 -= cnt;
            f2 -= cnt;
            if (f1 === 0 && ++i < n) {
                f1 = encoded1[i][1];
            }
            if (f2 === 0 && ++j < m) {
                f2 = encoded2[j][1];
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(n + m)$ for the output array.

> Where $n$ is the length of $encoded1$ and $m$ is the length of $encoded2$.
