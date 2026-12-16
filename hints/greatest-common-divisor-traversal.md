<br>
<details class="hint-accordion">
    <summary>Recommended Time & Space Complexity</summary>
    <p>Aim for near-linear time in the array size and maximum value, using a prime-factor sieve and union-find. Allow <code>O(M + n)</code> space for maximum value M and n elements.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 1</summary>
    <p>Two numbers have a common divisor larger than one exactly when they share a prime factor. Can you avoid comparing every pair?</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 2</summary>
    <p>For each prime, remember the first index whose value contains it. Union later indices containing that prime with the first one.</p>
</details>

<br>
<details class="hint-accordion">
    <summary>Hint 3</summary>
    <p>Factor each value into distinct primes using a sieve. Check that all indices share one component. A 1 has no prime factors, so it stays isolated unless it is the only value.</p>
</details>
