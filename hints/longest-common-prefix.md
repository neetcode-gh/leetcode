<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(s)</code> time for s total input characters and <code>O(1)</code> extra space beyond the result.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>How long could the prefix be if one word is only two letters long?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Compare the words one column at a time, starting with their first characters.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Use the first word as a reference. Stop before the first column where another word ends or differs. If all columns match, keep the whole first word.</p>
</details>
