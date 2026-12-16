<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n)</code> time and <code>O(1)</code> extra space.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Compare mirrored characters. How much of a matching outer pair do you need to reconsider?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>At the first mismatch, you have only two useful choices for the deletion.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Check the remaining interval once without its left character and once without its right character. Use indices to avoid copying. Either interval being a palindrome is enough.</p>
</details>
