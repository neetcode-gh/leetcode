## Prerequisites

Before attempting this problem, you should be comfortable with:

- **Sorting** - Normalizing two arrays into canonical order to compare their elements
- **Hash Maps / Frequency Counting** - Counting element occurrences to verify whether two arrays are permutations of each other
- **Fixed-Size Counting Arrays** - Using an array indexed by value when element bounds are small

---

## 1. Sorting

### Intuition

Reversing a subarray of length $2$ swaps two adjacent elements, and repeated adjacent swaps can rearrange `arr` into any permutation of its elements (just like bubble sort). At the same time, reversals never change which values are present or how often they appear. Therefore, `arr` can be transformed into `target` if and only if both arrays contain the exact same multiset of elements, which holds if and only if their sorted forms are identical.

### Algorithm

1. Sort `target` in ascending order.
2. Sort `arr` in ascending order.
3. Compare both sorted arrays element by element and return `true` if every position matches, or `false` otherwise.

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

### Intuition

Checking whether `arr` is a permutation of `target` does not require sorting. We can count how many times each value appears in `target` using a hash map, and then decrement those counts while scanning `arr`. Since both arrays have the same length, encountering any element in `arr` whose remaining count is `0` immediately proves the frequencies differ.

### Algorithm

1. Create a hash map `count` and increment `count[num]` for each `num` in `target`.
2. Iterate through each `num` in `arr`:
    - If `count[num]` is missing or `0`, return `false`.
    - Decrement `count[num]` by `1`.
3. If all elements of `arr` are matched, return `true`.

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

### Intuition

The problem constraints guarantee that every element in `target` and `arr` lies in $[1, 1000]$. Instead of using a hash map, we can store element frequencies in a fixed-size array of length $1001$, eliminating hashing overhead while keeping the same linear-time verification logic.

### Algorithm

1. Initialize an integer array `count` of size `1001` filled with zeros.
2. For each `num` in `target`, increment `count[num]`.
3. For each `num` in `arr`:
    - If `count[num] == 0`, return `false`.
    - Decrement `count[num]` by `1`.
4. Return `true`.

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

---

## Common Pitfalls

### Simulating Subarray Reversals Directly

Trying to search for a sequence of subarray reversals or greedily flip prefixes adds unnecessary complexity. Because reversing length-2 subarrays is equivalent to swapping adjacent elements, any permutation of `arr` is reachable, so only element frequencies matter.

### Comparing Sets Instead of Frequencies

Converting both arrays to sets ignores duplicate counts and fails on inputs like `target = [1, 1, 2]` and `arr = [1, 2, 2]`, which share the same unique elements but have different frequencies.

### Off-by-One Size on the Counting Array

Because element values can reach $1000$ ($1 \le \text{target}[i], \text{arr}[i] \le 1000$), allocating `count` with size `1000` causes an out-of-bounds access for the value `1000`. Allocate size `1001` so index `1000` is valid.
