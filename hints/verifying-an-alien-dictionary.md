<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(S + A)</code> time and <code>O(A)</code> space for S total characters and alphabet size A.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>In a dictionary, which character decides the order of two words that begin the same way?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Map each letter to its position in the alien alphabet. Only adjacent words need to be compared.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Stop at the first differing pair of letters and compare ranks. If all compared letters match, the shorter word must come first or the lengths must be equal.</p>
</details>
