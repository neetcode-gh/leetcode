<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> expected time and <code>O(n)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If a value has appeared at several indices, which previous occurrence is closest to the current one?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep the latest index for each value you have seen.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Check the gap to the stored index before replacing it. A gap of exactly <code>k</code> qualifies, but comparing an index with itself would give a false match.</p>
</details>
