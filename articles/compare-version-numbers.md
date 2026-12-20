## Prerequisites

- **String parsing** — Split a string on a delimiter and convert digit sequences to integers.

---

## 1. Compare Revisions

### Intuition

A version is a sequence of integers. The first unequal pair decides the comparison. Reading a missing revision as zero lets us treat every version as if it had an unlimited suffix of zeros.

### Walkthrough

Compare `3.007.2` with `3.7.12`. The first revisions are both `3`, and converting `007` to an integer turns it into `7`. We reach `2` and `12`. Since `2` is smaller, the result is `-1`. If the second string were `3.7`, we would compare `2` with a missing revision valued at `0` and return `1`.

### Algorithm

1. Split both strings at the dots.
2. Visit each revision index through the end of the longer list.
3. Convert each present revision to an integer. Use zero for a missing revision.
4. Return the sign of the first difference. Return zero if all pairs match.

::tabs-start

```python
class Solution:
    def compareVersion(self, version1: str, version2: str) -> int:
        a, b = version1.split("."), version2.split(".")
        for i in range(max(len(a), len(b))):
            x = int(a[i]) if i < len(a) else 0
            y = int(b[i]) if i < len(b) else 0
            if x != y:
                return 1 if x > y else -1
        return 0
```

```java
class Solution {
    public int compareVersion(String version1, String version2) {
        String[] a = version1.split("\\."), b = version2.split("\\.");
        for (int i = 0; i < Math.max(a.length, b.length); i++) {
            int x = i < a.length ? Integer.parseInt(a[i]) : 0;
            int y = i < b.length ? Integer.parseInt(b[i]) : 0;
            if (x != y) return Integer.compare(x, y);
        }
        return 0;
    }
}
```

```cpp
class Solution {
public:
    int compareVersion(string version1, string version2) {
        istringstream a(version1), b(version2);
        string left, right;
        while (a.good() || b.good()) {
            int x = getline(a, left, '.') ? stoi(left) : 0;
            int y = getline(b, right, '.') ? stoi(right) : 0;
            if (x != y) return x > y ? 1 : -1;
        }
        return 0;
    }
};
```

```javascript
class Solution {
    /**
     * @param {string} version1
     * @param {string} version2
     * @return {number}
     */
    compareVersion(version1, version2) {
        const a = version1.split('.'),
            b = version2.split('.');
        for (let i = 0; i < Math.max(a.length, b.length); i++) {
            const x = Number(a[i] ?? 0),
                y = Number(b[i] ?? 0);
            if (x !== y) return x > y ? 1 : -1;
        }
        return 0;
    }
}
```

```csharp
public class Solution {
    public int CompareVersion(string version1, string version2) {
        string[] a = version1.Split('.'), b = version2.Split('.');
        for (int i = 0; i < Math.Max(a.Length, b.Length); i++) {
            int x = i < a.Length ? int.Parse(a[i]) : 0;
            int y = i < b.Length ? int.Parse(b[i]) : 0;
            if (x != y) return x > y ? 1 : -1;
        }
        return 0;
    }
}
```

```go
func compareVersion(version1 string, version2 string) int {
	a, b := strings.Split(version1, "."), strings.Split(version2, ".")
	for i := 0; i < len(a) || i < len(b); i++ {
		x, y := 0, 0
		if i < len(a) {
			x, _ = strconv.Atoi(a[i])
		}
		if i < len(b) {
			y, _ = strconv.Atoi(b[i])
		}
		if x < y {
			return -1
		}
		if x > y {
			return 1
		}
	}
	return 0
}
```

```kotlin
class Solution {
    fun compareVersion(version1: String, version2: String): Int {
        val a = version1.split('.')
        val b = version2.split('.')
        for (i in 0 until maxOf(a.size, b.size)) {
            val x = a.getOrNull(i)?.toInt() ?: 0
            val y = b.getOrNull(i)?.toInt() ?: 0
            if (x != y) return x.compareTo(y)
        }
        return 0
    }
}
```

```swift
class Solution {
    func compareVersion(_ version1: String, _ version2: String) -> Int {
        let a = version1.split(separator: ".")
        let b = version2.split(separator: ".")
        for i in 0..<max(a.count, b.count) {
            let x = i < a.count ? Int(a[i])! : 0
            let y = i < b.count ? Int(b[i])! : 0
            if x != y { return x > y ? 1 : -1 }
        }
        return 0
    }
}
```

```rust
impl Solution {
    pub fn compare_version(version1: String, version2: String) -> i32 {
        let mut a = version1.split('.');
        let mut b = version2.split('.');
        loop {
            let (left, right) = (a.next(), b.next());
            if left.is_none() && right.is_none() {
                return 0;
            }
            let x = left.unwrap_or("0").parse::<i32>().unwrap();
            let y = right.unwrap_or("0").parse::<i32>().unwrap();
            if x != y {
                return if x > y { 1 } else { -1 };
            }
        }
    }
}
```

```typescript
class Solution {
    /**
     * @param {string} version1
     * @param {string} version2
     * @return {number}
     */
    compareVersion(version1: string, version2: string): number {
        const a = version1.split('.'),
            b = version2.split('.');
        for (let i = 0; i < Math.max(a.length, b.length); i++) {
            const x = Number(a[i] ?? 0),
                y = Number(b[i] ?? 0);
            if (x !== y) return x > y ? 1 : -1;
        }
        return 0;
    }
}
```

::tabs-end

### Time & Space Complexity

- **Time complexity:** $O(m + n)$ for strings of lengths $m$ and $n$.
- **Space complexity:** $O(m + n)$ for the split strings. Iterators over borrowed slices can reduce auxiliary space to $O(1)$.

---

## Common Pitfalls

Comparing text would place `12` before `2`. Converting an entire version to a decimal would also conflate `1.10` and `1.1`, although their second revisions differ.
