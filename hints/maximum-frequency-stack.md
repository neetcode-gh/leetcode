<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(1)</code> expected amortized time per operation and <code>O(n)</code> space for n pushes.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Frequency determines which values qualify. What breaks a tie between them?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep a stack for every frequency. When a push raises a value's count to three, record that push in the stack for three.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Pop from the highest nonempty frequency stack and lower that value's count. The entries for its earlier pushes are still in the lower stacks. Reduce the maximum if its stack empties.</p>
</details>
