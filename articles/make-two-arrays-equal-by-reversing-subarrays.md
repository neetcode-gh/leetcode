## 1. Sorting

::tabs-start

```python
class Solution:
    def canBeEqual(self, target: List[int], arr: List[int]) -> bool:
        return sorted(target) == sorted(arr)
```

```java
public class Solution {
    public boolean canBeEqual(int[] target, int[] arr) {
        Arrays.sort(target);
        Arrays.sort(arr);
        return Arrays.equals(target, arr);
    }
}
```

```cpp
class Solution {
public:
    bool canBeEqual(vector<int>& target, vector<int>& arr) {
        sort(target.begin(), target.end());
        sort(arr.begin(), arr.end());
        return target == arr;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target, arr) {
        target.sort((a, b) => a - b);
        arr.sort((a, b) => a - b);
        for (let i = 0; i < target.length; i++) {
            if (target[i] !== arr[i]) {
                return false;
            }
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanBeEqual(int[] target, int[] arr) {
        Array.Sort(target);
        Array.Sort(arr);
        for (int i = 0; i < target.Length; i++) {
            if (target[i] != arr[i]) {
                return false;
            }
        }
        return true;
    }
}
```

```go
func canBeEqual(target []int, arr []int) bool {
    sort.Ints(target)
    sort.Ints(arr)
    for i := range target {
        if target[i] != arr[i] {
            return false
        }
    }
    return true
}
```

```kotlin
class Solution {
    fun canBeEqual(target: IntArray, arr: IntArray): Boolean {
        target.sort()
        arr.sort()
        return target.contentEquals(arr)
    }
}
```

```swift
class Solution {
    func canBeEqual(_ target: [Int], _ arr: [Int]) -> Bool {
        return target.sorted() == arr.sorted()
    }
}
```

```rust
impl Solution {
    pub fn can_be_equal(target: Vec<i32>, arr: Vec<i32>) -> bool {
        let mut target = target;
        let mut arr = arr;
        target.sort();
        arr.sort();
        target == arr
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target: number[], arr: number[]): boolean {
        target.sort((a, b) => a - b);
        arr.sort((a, b) => a - b);
        for (let i = 0; i < target.length; i++) {
            if (target[i] !== arr[i]) {
                return false;
            }
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n \log n)$
- Space complexity: $O(1)$ or $O(n)$ depending on the sorting algorithm.

---

## 2. Hash Map

::tabs-start

```python
class Solution:
    def canBeEqual(self, target: List[int], arr: List[int]) -> bool:
        count = {}
        for num in target:
            count[num] = count.get(num, 0) + 1

        for num in arr:
            if count.get(num, 0) == 0:
                return False
            count[num] -= 1
        return True
```

```java
public class Solution {
    public boolean canBeEqual(int[] target, int[] arr) {
        Map<Integer, Integer> count = new HashMap<>();
        for (int num : target) {
            count.put(num, count.getOrDefault(num, 0) + 1);
        }

        for (int num : arr) {
            if (count.getOrDefault(num, 0) == 0) {
                return false;
            }
            count.put(num, count.get(num) - 1);
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canBeEqual(vector<int>& target, vector<int>& arr) {
        unordered_map<int, int> count;
        for (int num : target) {
            count[num]++;
        }

        for (int num : arr) {
            if (count[num] == 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target, arr) {
        const count = new Map();
        for (const num of target) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        for (const num of arr) {
            if (!count.get(num)) {
                return false;
            }
            count.set(num, count.get(num) - 1);
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanBeEqual(int[] target, int[] arr) {
        var count = new Dictionary<int, int>();
        foreach (int num in target) {
            count[num] = count.GetValueOrDefault(num, 0) + 1;
        }

        foreach (int num in arr) {
            if (count.GetValueOrDefault(num, 0) == 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
}
```

```go
func canBeEqual(target []int, arr []int) bool {
    count := make(map[int]int)
    for _, num := range target {
        count[num]++
    }

    for _, num := range arr {
        if count[num] == 0 {
            return false
        }
        count[num]--
    }
    return true
}
```

```kotlin
class Solution {
    fun canBeEqual(target: IntArray, arr: IntArray): Boolean {
        val count = HashMap<Int, Int>()
        for (num in target) {
            count[num] = count.getOrDefault(num, 0) + 1
        }

        for (num in arr) {
            val c = count.getOrDefault(num, 0)
            if (c == 0) {
                return false
            }
            count[num] = c - 1
        }
        return true
    }
}
```

```swift
class Solution {
    func canBeEqual(_ target: [Int], _ arr: [Int]) -> Bool {
        var count = [Int: Int]()
        for num in target {
            count[num, default: 0] += 1
        }

        for num in arr {
            if count[num, default: 0] == 0 {
                return false
            }
            count[num]! -= 1
        }
        return true
    }
}
```

```rust
use std::collections::HashMap;

impl Solution {
    pub fn can_be_equal(target: Vec<i32>, arr: Vec<i32>) -> bool {
        let mut count: HashMap<i32, i32> = HashMap::new();
        for num in target {
            *count.entry(num).or_insert(0) += 1;
        }

        for num in arr {
            let c = count.entry(num).or_insert(0);
            if *c == 0 {
                return false;
            }
            *c -= 1;
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target: number[], arr: number[]): boolean {
        const count = new Map<number, number>();
        for (const num of target) {
            count.set(num, (count.get(num) || 0) + 1);
        }

        for (const num of arr) {
            const c = count.get(num) || 0;
            if (c === 0) {
                return false;
            }
            count.set(num, c - 1);
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n)$
- Space complexity: $O(n)$

---

## 3. Array

::tabs-start

```python
class Solution:
    def canBeEqual(self, target: List[int], arr: List[int]) -> bool:
        count = [0] * 1001
        for num in target:
            count[num] += 1

        for num in arr:
            if count[num] == 0:
                return False
            count[num] -= 1
        return True
```

```java
public class Solution {
    public boolean canBeEqual(int[] target, int[] arr) {
        int[] count = new int[1001];
        for (int num : target) {
            count[num]++;
        }

        for (int num : arr) {
            if (count[num] == 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
}
```

```cpp
class Solution {
public:
    bool canBeEqual(vector<int>& target, vector<int>& arr) {
        vector<int> count(1001, 0);
        for (int num : target) {
            count[num]++;
        }

        for (int num : arr) {
            if (count[num] == 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
};
```

```javascript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target, arr) {
        const count = new Array(1001).fill(0);
        for (const num of target) {
            count[num]++;
        }

        for (const num of arr) {
            if (count[num] === 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
}
```

```csharp
public class Solution {
    public bool CanBeEqual(int[] target, int[] arr) {
        int[] count = new int[1001];
        foreach (int num in target) {
            count[num]++;
        }

        foreach (int num in arr) {
            if (count[num] == 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
}
```

```go
func canBeEqual(target []int, arr []int) bool {
    count := make([]int, 1001)
    for _, num := range target {
        count[num]++
    }

    for _, num := range arr {
        if count[num] == 0 {
            return false
        }
        count[num]--
    }
    return true
}
```

```kotlin
class Solution {
    fun canBeEqual(target: IntArray, arr: IntArray): Boolean {
        val count = IntArray(1001)
        for (num in target) {
            count[num]++
        }

        for (num in arr) {
            if (count[num] == 0) {
                return false
            }
            count[num]--
        }
        return true
    }
}
```

```swift
class Solution {
    func canBeEqual(_ target: [Int], _ arr: [Int]) -> Bool {
        var count = [Int](repeating: 0, count: 1001)
        for num in target {
            count[num] += 1
        }

        for num in arr {
            if count[num] == 0 {
                return false
            }
            count[num] -= 1
        }
        return true
    }
}
```

```rust
impl Solution {
    pub fn can_be_equal(target: Vec<i32>, arr: Vec<i32>) -> bool {
        let mut count = vec![0; 1001];
        for num in target {
            count[num as usize] += 1;
        }

        for num in arr {
            if count[num as usize] == 0 {
                return false;
            }
            count[num as usize] -= 1;
        }
        true
    }
}
```

```typescript
class Solution {
    /**
     * @param {number[]} target
     * @param {number[]} arr
     * @return {boolean}
     */
    canBeEqual(target: number[], arr: number[]): boolean {
        const count: number[] = new Array(1001).fill(0);
        for (const num of target) {
            count[num]++;
        }

        for (const num of arr) {
            if (count[num] === 0) {
                return false;
            }
            count[num]--;
        }
        return true;
    }
}
```

::tabs-end

### Time & Space Complexity

- Time complexity: $O(n + m)$
- Space complexity: $O(m)$

> Where $n$ is the length of the arrays and $m$ is the maximum value in the arrays ($m = 1000$).
