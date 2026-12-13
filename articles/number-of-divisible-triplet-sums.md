## 1. Brute Force

::tabs-start

```python
class Solution:
    def divisibleTripletCount(self, nums: List[int], d: int) -> int:
        n = len(nums)
        res = 0
        for i in range(n):
            for j in range(i + 1, n):
                for k in range(j + 1, n):
                    if (nums[i] + nums[j] + nums[k]) % d == 0:
                        res += 1
        return res
```

```java
public class Solution {
    public int divisibleTripletCount(int[] nums, int d) {
        int n = nums.length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
                    }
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
    int divisibleTripletCount(vector<int>& nums, int d) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
                    }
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
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums, d) {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    if ((nums[i] + nums[j] + nums[k]) % d === 0) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int DivisibleTripletCount(int[] nums, int d) {
        int n = nums.Length;
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    if (((long) nums[i] + nums[j] + nums[k]) % d == 0) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

```go
func divisibleTripletCount(nums []int, d int) int {
    n := len(nums)
    res := 0
    for i := 0; i < n; i++ {
        for j := i + 1; j < n; j++ {
            for k := j + 1; k < n; k++ {
                if (nums[i]+nums[j]+nums[k])%d == 0 {
                    res++
                }
            }
        }
    }
    return res
}
```

```kotlin
class Solution {
    fun divisibleTripletCount(nums: IntArray, d: Int): Int {
        val n = nums.size
        var res = 0
        for (i in 0 until n) {
            for (j in i + 1 until n) {
                for (k in j + 1 until n) {
                    if ((nums[i].toLong() + nums[j] + nums[k]) % d == 0L) {
                        res++
                    }
                }
            }
        }
        return res
    }
}
```

```swift
class Solution {
    func divisibleTripletCount(_ nums: [Int], _ d: Int) -> Int {
        let n = nums.count
        var res = 0
        for i in 0..<n {
            for j in (i + 1)..<n {
                for k in (j + 1)..<n {
                    if (nums[i] + nums[j] + nums[k]) % d == 0 {
                        res += 1
                    }
                }
            }
        }
        return res
    }
}
```

```rust
impl Solution {
    pub fn divisible_triplet_count(nums: Vec<i32>, d: i32) -> i32 {
        let n = nums.len();
        let d = d as i64;
        let mut res = 0;
        for i in 0..n {
            for j in i + 1..n {
                for k in j + 1..n {
                    if (nums[i] as i64 + nums[j] as i64 + nums[k] as i64) % d == 0 {
                        res += 1;
                    }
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
     * @param {number[]} nums
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums: number[], d: number): number {
        const n = nums.length;
        let res = 0;
        for (let i = 0; i < n; i++) {
            for (let j = i + 1; j < n; j++) {
                for (let k = j + 1; k < n; k++) {
                    if ((nums[i] + nums[j] + nums[k]) % d === 0) {
                        res++;
                    }
                }
            }
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 3)$
- Space complexity: $O(1)$

> Where $n$ is the length of the array $nums$.

---

## 2. Hash Map

::tabs-start

```python
class Solution:
    def divisibleTripletCount(self, nums: List[int], d: int) -> int:
        n = len(nums)
        count = {}
        res = 0
        for j in range(n):
            for k in range(j + 1, n):
                need = -(nums[j] + nums[k]) % d
                res += count.get(need, 0)
            rem = nums[j] % d
            count[rem] = count.get(rem, 0) + 1
        return res
```

```java
public class Solution {
    public int divisibleTripletCount(int[] nums, int d) {
        int n = nums.length;
        Map<Integer, Integer> count = new HashMap<>();
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2L * d - nums[j] % d - nums[k] % d) % d);
                res += count.getOrDefault(need, 0);
            }
            count.merge(nums[j] % d, 1, Integer::sum);
        }
        return res;
    }
}
```

```cpp
class Solution {
public:
    int divisibleTripletCount(vector<int>& nums, int d) {
        int n = nums.size();
        unordered_map<int, int> count;
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2LL * d - nums[j] % d - nums[k] % d) % d);
                auto it = count.find(need);
                if (it != count.end()) {
                    res += it->second;
                }
            }
            count[nums[j] % d]++;
        }
        return res;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums, d) {
        const n = nums.length;
        const count = new Map();
        let res = 0;
        for (let j = 0; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const need = (2 * d - (nums[j] % d) - (nums[k] % d)) % d;
                res += count.get(need) || 0;
            }
            const rem = nums[j] % d;
            count.set(rem, (count.get(rem) || 0) + 1);
        }
        return res;
    }
}
```

```csharp
public class Solution {
    public int DivisibleTripletCount(int[] nums, int d) {
        int n = nums.Length;
        Dictionary<int, int> count = new Dictionary<int, int>();
        int res = 0;
        for (int j = 0; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int need = (int) ((2L * d - nums[j] % d - nums[k] % d) % d);
                if (count.TryGetValue(need, out int c)) {
                    res += c;
                }
            }
            int rem = nums[j] % d;
            count[rem] = count.GetValueOrDefault(rem, 0) + 1;
        }
        return res;
    }
}
```

```go
func divisibleTripletCount(nums []int, d int) int {
    n := len(nums)
    count := map[int]int{}
    res := 0
    for j := 0; j < n; j++ {
        for k := j + 1; k < n; k++ {
            need := (2*d - nums[j]%d - nums[k]%d) % d
            res += count[need]
        }
        count[nums[j]%d]++
    }
    return res
}
```

```kotlin
class Solution {
    fun divisibleTripletCount(nums: IntArray, d: Int): Int {
        val n = nums.size
        val count = HashMap<Int, Int>()
        var res = 0
        for (j in 0 until n) {
            for (k in j + 1 until n) {
                val need = ((2L * d - nums[j] % d - nums[k] % d) % d).toInt()
                res += count.getOrDefault(need, 0)
            }
            val rem = nums[j] % d
            count[rem] = count.getOrDefault(rem, 0) + 1
        }
        return res
    }
}
```

```swift
class Solution {
    func divisibleTripletCount(_ nums: [Int], _ d: Int) -> Int {
        let n = nums.count
        var count = [Int: Int]()
        var res = 0
        for j in 0..<n {
            for k in (j + 1)..<n {
                let need = (2 * d - nums[j] % d - nums[k] % d) % d
                res += count[need, default: 0]
            }
            count[nums[j] % d, default: 0] += 1
        }
        return res
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn divisible_triplet_count(nums: Vec<i32>, d: i32) -> i32 {
        let n = nums.len();
        let d = d as i64;
        let mut count: HashMap<i64, i32> = HashMap::new();
        let mut res = 0;
        for j in 0..n {
            for k in j + 1..n {
                let need = (2 * d - nums[j] as i64 % d - nums[k] as i64 % d) % d;
                res += count.get(&need).copied().unwrap_or(0);
            }
            *count.entry(nums[j] as i64 % d).or_insert(0) += 1;
        }
        res
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} nums
     * @param {number} d
     * @return {number}
     */
    divisibleTripletCount(nums: number[], d: number): number {
        const n = nums.length;
        const count = new Map<number, number>();
        let res = 0;
        for (let j = 0; j < n; j++) {
            for (let k = j + 1; k < n; k++) {
                const need = (2 * d - (nums[j] % d) - (nums[k] % d)) % d;
                res += count.get(need) || 0;
            }
            const rem = nums[j] % d;
            count.set(rem, (count.get(rem) || 0) + 1);
        }
        return res;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n ^ 2)$
- Space complexity: $O(n)$

> Where $n$ is the length of the array $nums$.
