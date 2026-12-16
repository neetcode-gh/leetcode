<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(m + n)</code> time for word lengths m and n, with <code>O(m + n)</code> space for the result and its construction.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Read both words in columns. What happens when the shorter word runs out?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>An index can still be valid for one word after it passes the end of the other.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>For each index up to the longer length, append the first word's character if present and then the second's if present. Join the collected characters once.</p>
</details>
