<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(n)</code> space for n operations.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>When a score is canceled, what information do you need to recover the previous record?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Keep only scores that still count, in the order they were recorded.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Use a stack. A number adds a score, <code>C</code> removes the latest, <code>D</code> appends twice the latest, and <code>+</code> appends the sum of the latest two. Sum the surviving scores.</p>
</details>
