<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p><code>O(log(n + 1))</code> time and space for column number n.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Ordinary base 26 has a zero digit. Here the first letter is worth one. What should happen at 26 and 27?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>Subtract one before taking the remainder so the letters map to values 0 through 25.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>After that subtraction, save the letter for the remainder and divide the adjusted number by 26 using integer division. Repeat until zero and reverse the letters once.</p>
</details>
