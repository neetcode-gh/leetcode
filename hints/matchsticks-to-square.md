<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(4ⁿ)</code> worst-case search time and <code>O(n)</code> stack space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Four sides must be equal. Which total lengths or individual stick lengths make that impossible?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Sort the sticks longest first. Try placing each into a side with enough remaining room.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Track four side totals and undo a placement when it fails. If two sides have the same current total, trying the stick in both explores equivalent cases.</p>
</details>
