<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Which two characters exchange places in a reversal?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>After swapping the ends, can you treat the interior as a smaller copy of the same problem?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Move both indices inward after each swap. Stop when they meet or cross. An odd-length string's middle character stays in place.</p>
</details>
