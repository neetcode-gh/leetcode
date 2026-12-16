<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space beyond the result.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Write the indices under two copies of <code>[4, 9, 2]</code>. Which two positions hold 9?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>The copies start exactly <code>n</code> positions apart.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Allocate <code>2 * n</code> slots. Each input at index <code>i</code> fills both <code>i</code> and <code>i + n</code>.</p>
</details>
