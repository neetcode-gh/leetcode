<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which index would keep the array sorted if you inserted the target even when it already exists?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Look for the first element at least as large as the target. Include the position just past the last element as a possible answer.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Start with <code>left = 0</code> and <code>right = n</code>. While they differ, keep <code>mid</code> as the right boundary if its value is large enough. Otherwise set <code>left = mid + 1</code>.</p>
</details>
