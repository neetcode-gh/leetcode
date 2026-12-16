<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n + kⁿ)</code> worst-case time and <code>O(n + k)</code> extra space with a recursive assignment of n values.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>What must each group sum to? Check whether the total divides evenly by <code>k</code>.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Try assigning the largest numbers first. Because values are positive, a group that goes over its target cannot recover.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Track the sum of each bucket. Try each placement that fits and undo it on failure. After a failed attempt in an empty bucket, skip the other empty buckets.</p>
</details>
