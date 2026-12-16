<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(n log(a + 1))</code> time and <code>O(a)</code> extra space beyond the result for a distinct characters.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Could you separate five copies of one letter with only two other letters?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Give priority to the most frequent remaining character, but keep the character you just used out of consideration for one turn.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Use a max-heap of counts. Pick the next character before putting the previous one back. If the heap empties while you still have a held-back copy, no rearrangement works.</p>
</details>
