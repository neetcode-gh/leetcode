<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p>Allow exponential time and output space. There can be exponentially many valid sentences.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>If the first word ends at index <code>j</code>, which part of the problem remains?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Different word choices can leave the same suffix. Cache all valid completions for each starting index.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Try every dictionary word that matches at the current index. Combine it with each completion of the remaining suffix. Treat the empty suffix as one successful completion with no extra words.</p>
</details>
