<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>How many different values can each occur more than a third of the time?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Cancel triples of distinct values. A qualifying value must survive these cancellations, so track two candidates and their counts.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Check for a candidate match before filling an empty slot. If neither applies, decrement both counts. Recount the distinct survivors against the original threshold.</p>
</details>
