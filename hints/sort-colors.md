<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>With just three possible colors, can you grow a block of zeros on the left and twos on the right?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep a scan index between the two boundaries. Everything from the left boundary up to the scan index is already 1.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Swap a 0 to the left and advance both left and scan. Skip a 1. Swap a 2 to the right and shrink that boundary, then inspect the value that just arrived.</p>
</details>
