## 1. Sorting

::tabs-start

```python
class Solution:
    def sortTransformedArray(self, nums: List[int], a: int, b: int, c: int) -> List[int]:
        return sorted(a * x * x + b * x + c for x in nums)
```

```java
public class Solution {
    public int[] sortTransformedArray(int[] nums, int a, int b, int c) {
        int n = nums.length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = a * nums[i] * nums[i] + b * nums[i] + c;
        }
        Arrays.sort(res);
        return res;
    }
}
```

```cpp
class Solution {
public:
    vector<int> sortTransformedArray(vector<int>& nums, int a, int b, int c) {
        vector<int> res;
        for (int x : nums) {
            res.push_back(a * x * x + b * x + c);
        }
        sort(res.begin(), res.end());
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} a
     * @param {number} b
     * @param {number} c
     * @return {number[]}
     */
    sortTransformedArray(nums, a, b, c) {
        const res = nums.map((x) => a * x * x + b * x + c);
        res.sort((p, q) => p - q);
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] SortTransformedArray(int[] nums, int a, int b, int c) {
        int n = nums.Length;
        int[] res = new int[n];
        for (int i = 0; i < n; i++) {
            res[i] = a * nums[i] * nums[i] + b * nums[i] + c;
        }
        Array.Sort(res);
        return res;
    }
}
```

```go
func sortTransformedArray(nums []int, a int, b int, c int) []int {
    res := make([]int, len(nums))
    for i, x := range nums {
        res[i] = a*x*x + b*x + c
    }
    sort.Ints(res)
    return res
}
```

```kotlin
class Solution {
    fun sortTransformedArray(nums: IntArray, a: Int, b: Int, c: Int): IntArray {
        val res = IntArray(nums.size) { a * nums[it] * nums[it] + b * nums[it] + c }
        res.sort()
        return res
    }
}
```

```swift
class Solution {
    func sortTransformedArray(_ nums: [Int], _ a: Int, _ b: Int, _ c: Int) -> [Int] {
        return nums.map { a * $0 * $0 + b * $0 + c }.sorted()
    }
}
```

```rust
impl Solution {
    pub fn sort_transformed_array(nums: Vec<i32>, a: i32, b: i32, c: i32) -> Vec<i32> {
        let mut res: Vec<i32> = nums.iter().map(|&x| a * x * x + b * x + c).collect();
        res.sort();
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} a
     * @param {number} b
     * @param {number} c
     * @return {number[]}
     */
    sortTransformedArray(nums: number[], a: number, b: number, c: number): number[] {
        const res = nums.map((x) => a * x * x + b * x + c);
        res.sort((p, q) => p - q);
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(n)$ for the output array.

---

## 2. Two Pointers

::tabs-start

```python
class Solution:
    def sortTransformedArray(self, nums: List[int], a: int, b: int, c: int) -> List[int]:
        def f(x):
            return a * x * x + b * x + c

        n = len(nums)
        res = [0] * n
        l, r = 0, n - 1
        idx = n - 1 if a >= 0 else 0

        while l <= r:
            left, right = f(nums[l]), f(nums[r])
            if a >= 0:
                if left > right:
                    res[idx] = left
                    l += 1
                else:
                    res[idx] = right
                    r -= 1
                idx -= 1
            else:
                if left < right:
                    res[idx] = left
                    l += 1
                else:
                    res[idx] = right
                    r -= 1
                idx += 1
        return res
```

```java
public class Solution {
    public int[] sortTransformedArray(int[] nums, int a, int b, int c) {
        int n = nums.length;
        int[] res = new int[n];
        int l = 0, r = n - 1;
        int idx = a >= 0 ? n - 1 : 0;

        while (l <= r) {
            int left = f(nums[l], a, b, c), right = f(nums[r], a, b, c);
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left;
                    l++;
                } else {
                    res[idx--] = right;
                    r--;
                }
            } else {
                if (left < right) {
                    res[idx++] = left;
                    l++;
                } else {
                    res[idx++] = right;
                    r--;
                }
            }
        }
        return res;
    }

    private int f(int x, int a, int b, int c) {
        return a * x * x + b * x + c;
    }
}
```

```cpp
class Solution {
public:
    vector<int> sortTransformedArray(vector<int>& nums, int a, int b, int c) {
        auto f = [&](int x) { return a * x * x + b * x + c; };
        int n = nums.size();
        vector<int> res(n);
        int l = 0, r = n - 1;
        int idx = a >= 0 ? n - 1 : 0;

        while (l <= r) {
            int left = f(nums[l]), right = f(nums[r]);
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left;
                    l++;
                } else {
                    res[idx--] = right;
                    r--;
                }
            } else {
                if (left < right) {
                    res[idx++] = left;
                    l++;
                } else {
                    res[idx++] = right;
                    r--;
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
     * @param {number[]} nums
     * @param {number} a
     * @param {number} b
     * @param {number} c
     * @return {number[]}
     */
    sortTransformedArray(nums, a, b, c) {
        const f = (x) => a * x * x + b * x + c;
        const n = nums.length;
        const res = new Array(n);
        let l = 0, r = n - 1;
        let idx = a >= 0 ? n - 1 : 0;

        while (l <= r) {
            const left = f(nums[l]), right = f(nums[r]);
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left;
                    l++;
                } else {
                    res[idx--] = right;
                    r--;
                }
            } else {
                if (left < right) {
                    res[idx++] = left;
                    l++;
                } else {
                    res[idx++] = right;
                    r--;
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int[] SortTransformedArray(int[] nums, int a, int b, int c) {
        int F(int x) => a * x * x + b * x + c;
        int n = nums.Length;
        int[] res = new int[n];
        int l = 0, r = n - 1;
        int idx = a >= 0 ? n - 1 : 0;

        while (l <= r) {
            int left = F(nums[l]), right = F(nums[r]);
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left;
                    l++;
                } else {
                    res[idx--] = right;
                    r--;
                }
            } else {
                if (left < right) {
                    res[idx++] = left;
                    l++;
                } else {
                    res[idx++] = right;
                    r--;
                }
            }
        }
        return res;
    }
}
```

```go
func sortTransformedArray(nums []int, a int, b int, c int) []int {
    f := func(x int) int { return a*x*x + b*x + c }
    n := len(nums)
    res := make([]int, n)
    l, r := 0, n-1
    idx := 0
    if a >= 0 {
        idx = n - 1
    }

    for l <= r {
        left, right := f(nums[l]), f(nums[r])
        if a >= 0 {
            if left > right {
                res[idx] = left
                l++
            } else {
                res[idx] = right
                r--
            }
            idx--
        } else {
            if left < right {
                res[idx] = left
                l++
            } else {
                res[idx] = right
                r--
            }
            idx++
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun sortTransformedArray(nums: IntArray, a: Int, b: Int, c: Int): IntArray {
        fun f(x: Int) = a * x * x + b * x + c
        val n = nums.size
        val res = IntArray(n)
        var l = 0
        var r = n - 1
        var idx = if (a >= 0) n - 1 else 0

        while (l <= r) {
            val left = f(nums[l])
            val right = f(nums[r])
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left
                    l++
                } else {
                    res[idx--] = right
                    r--
                }
            } else {
                if (left < right) {
                    res[idx++] = left
                    l++
                } else {
                    res[idx++] = right
                    r--
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func sortTransformedArray(_ nums: [Int], _ a: Int, _ b: Int, _ c: Int) -> [Int] {
        func f(_ x: Int) -> Int { a * x * x + b * x + c }
        let n = nums.count
        var res = [Int](repeating: 0, count: n)
        var l = 0, r = n - 1
        var idx = a >= 0 ? n - 1 : 0

        while l <= r {
            let left = f(nums[l]), right = f(nums[r])
            if a >= 0 {
                if left > right {
                    res[idx] = left
                    l += 1
                } else {
                    res[idx] = right
                    r -= 1
                }
                idx -= 1
            } else {
                if left < right {
                    res[idx] = left
                    l += 1
                } else {
                    res[idx] = right
                    r -= 1
                }
                idx += 1
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn sort_transformed_array(nums: Vec<i32>, a: i32, b: i32, c: i32) -> Vec<i32> {
        let f = |x: i32| a * x * x + b * x + c;
        let n = nums.len();
        let mut res = vec![0; n];
        let (mut l, mut r) = (0, n as i32 - 1);
        let mut idx: i32 = if a >= 0 { n as i32 - 1 } else { 0 };

        while l <= r {
            let left = f(nums[l as usize]);
            let right = f(nums[r as usize]);
            if a >= 0 {
                if left > right {
                    res[idx as usize] = left;
                    l += 1;
                } else {
                    res[idx as usize] = right;
                    r -= 1;
                }
                idx -= 1;
            } else {
                if left < right {
                    res[idx as usize] = left;
                    l += 1;
                } else {
                    res[idx as usize] = right;
                    r -= 1;
                }
                idx += 1;
            }
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} a
     * @param {number} b
     * @param {number} c
     * @return {number[]}
     */
    sortTransformedArray(nums: number[], a: number, b: number, c: number): number[] {
        const f = (x: number): number => a * x * x + b * x + c;
        const n = nums.length;
        const res: number[] = new Array(n);
        let l = 0,
            r = n - 1;
        let idx = a >= 0 ? n - 1 : 0;

        while (l <= r) {
            const left = f(nums[l]),
                right = f(nums[r]);
            if (a >= 0) {
                if (left > right) {
                    res[idx--] = left;
                    l++;
                } else {
                    res[idx--] = right;
                    r--;
                }
            } else {
                if (left < right) {
                    res[idx++] = left;
                    l++;
                } else {
                    res[idx++] = right;
                    r--;
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$ for the output array.
