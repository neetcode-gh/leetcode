<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n + L)</code> space and <code>O(n + d * L)</code> time with buffered fragments, for input length n, output length L and nesting depth d.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>In <code>2[a3[b]]</code>, which repetition must finish first?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>At each opening bracket, save the surrounding fragments and repeat count. Build multi-digit counts one digit at a time.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>On a closing bracket, join the inner fragments, repeat the result, and append it to the saved outer fragments. Append whole chunks to a list to avoid copying the prefix repeatedly.</p>
</details>
