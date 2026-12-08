# Algorithm Design

## 1. Overview of Dynamic Time Warping (DTW)

**Dynamic Time Warping (DTW)** is a sequence alignment algorithm that measures the similarity between two temporal sequences that may vary in speed, phase, or local timing. Whereas Euclidean distance strictly pairs element $i$ of sequence $Q$ with element $i$ of sequence $C$, DTW finds a non-linear monotonic warping path between the two sequences that minimizes the cumulative alignment cost.

In financial return analysis, two historical market patterns (such as a multi-day pullback followed by a rebound) can represent the same underlying price behavior even if one unfolds over 8 trading days and another unfolds over 11 trading days. DTW accommodates these local temporal compressions and expansions.

---

## 2. Why DTW Uses Dynamic Programming

Finding the optimal alignment path between two sequences $Q = (q_0, q_1, \dots, q_{m-1})$ and $C = (c_0, c_1, \dots, c_{n-1})$ by enumerating all valid monotonic warping paths would take exponential time in $m$ and $n$.

DTW satisfies both requirements for **dynamic programming**:

1. **Optimal Substructure:** Any prefix of an optimal warping path ending at cell $(i, j)$ must itself be an optimal warping path from $(0, 0)$ to the preceding cell $(i-1, j)$, $(i, j-1)$, or $(i-1, j-1)$.
2. **Overlapping Subproblems:** Multiple alignment paths share the same prefix cells $(i, j)$. Storing each subproblem's minimum cumulative cost in a 2D table avoids recomputing prefix alignments.

---

## 3. Cumulative Cost Matrix and Recurrence

Let $D$ be an $m \times n$ cumulative cost matrix, where $D(i, j)$ stores the minimum cumulative alignment cost between prefix $(q_0, \dots, q_i)$ and prefix $(c_0, \dots, c_j)$.

### Local Cost Function

For scalar return series, a standard local cost between elements $q_i$ and $c_j$ is either absolute difference or squared difference:

$$\text{local\_cost}(i, j) = |q_i - c_j| \quad \text{or} \quad (q_i - c_j)^2$$

### Boundary Conditions

- Origin:
  $$D(0, 0) = \text{local\_cost}(0, 0)$$
- First column ($i > 0, j = 0$):
  $$D(i, 0) = \text{local\_cost}(i, 0) + D(i - 1, 0)$$
- First row ($i = 0, j > 0$):
  $$D(0, j) = \text{local\_cost}(0, j) + D(0, j - 1)$$

### Dynamic Programming Recurrence

For all interior cells ($1 \le i < m$, $1 \le j < n$):

$$D(i, j) = \text{local\_cost}(i, j) + \min\bigl(D(i-1, j),\; D(i, j-1),\; D(i-1, j-1)\bigr)$$

The final unnormalized DTW alignment distance between $Q$ and $C$ is $D(m - 1, n - 1)$.

---

## 4. Historical Pattern Matching Approach

1. **Simple Return Transformation:** Given chronological prices $P(0), P(1), \dots, P(T)$, compute daily simple returns:
   $$r(t) = \frac{P(t)}{P(t - 1)} - 1, \quad t = 1, \dots, T$$
   Using returns rather than raw price levels makes historical patterns from different price regimes (e.g., \$20 vs. \$200) directly comparable.
2. **Query Window:** Extract the most recent $W$ returns ending at cutoff $T$:
   $$Q = \bigl(r(T - W + 1), \dots, r(T)\bigr)$$
3. **Eligible Candidate Windows (Preventing Future-Data Leakage):**
   A historical candidate window starting at return index $s$ of length $W$ spans $[s, s + W - 1]$ and has subsequent return $r(s + W)$.
   To prevent look-ahead bias, every candidate window must satisfy:
   $$s + W \le T$$
   so that its subsequent return $r(s + W)$ is strictly known at or before the forecasting cutoff $T$.
4. **Top-$K$ Selection:** Compute the DTW distance $d_s = \text{DTW}(Q, C_s)$ for each eligible candidate window $C_s$, and retain the $K$ candidates with the smallest distances.

---

## 5. Prediction Calculation

Let the $K$ closest historical matches have DTW distances $d_1, \dots, d_K$ and known subsequent returns $r_{\text{next}, 1}, \dots, r_{\text{next}, K}$.

1. **Inverse-Distance Weights:** Using a small positive $\varepsilon > 0$ (`ForecastConfig::distance_epsilon`) to avoid division by zero when $d_m = 0$:
   $$w_m = \frac{1}{d_m + \varepsilon}$$
2. **Distance-Weighted Predicted Return:**
   $$\text{PredictedReturn} = \frac{\sum_{m=1}^{K} w_m \, r_{\text{next}, m}}{\sum_{m=1}^{K} w_m}$$
3. **Predicted Next Price:**
   $$\text{PredictedPrice} = \text{CurrentPrice} \times (1 + \text{PredictedReturn})$$

> [!NOTE]
> This model is strictly an academic forecasting formulation. Historical similarity does not guarantee future price direction or magnitude.

---

## 6. Time and Space Complexity

Let $W$ be the historical window length and $N$ be the number of eligible historical candidate windows ($N \approx T - W$).

- **Single DTW Comparison:**
  - Time complexity: $O(W^2)$
  - Space complexity: $O(W^2)$ for the full 2D cost matrix (can be reduced to $O(W)$ using a two-row rolling buffer when explicit warping-path backtracking is not required).
- **Full Historical Scan + Top-$K$ Retention:**
  - Computing DTW across $N$ candidate windows: $O(N \cdot W^2)$
  - Maintaining the $K$ best matches via a size-$K$ max-heap (`std::priority_queue`): $O(N \log K)$ time and $O(K)$ space.
  - Overall query complexity: $O(N \cdot W^2 + N \log K)$ time and $O(W^2 + K)$ (or $O(W + K)$) working space.

---

## 7. Academic References

1. Sakoe, H., & Chiba, S. (1978). Dynamic programming algorithm optimization for spoken word recognition. *IEEE Transactions on Acoustics, Speech, and Signal Processing*, 26(1), 43–49.  
   DOI: <https://doi.org/10.1109/TASSP.1978.1163055>
2. Berndt, D. J., & Clifford, J. (1994). Using dynamic time warping to find patterns in time series. *Proceedings of the AAAI-94 Workshop on Knowledge Discovery in Databases (KDD-94)*, pp. 359–370. AAAI Press.
3. Müller, M. (2007). Dynamic Time Warping. In *Information Retrieval for Music and Motion* (pp. 69–84). Springer, Berlin, Heidelberg.  
   DOI: <https://doi.org/10.1007/978-3-540-74048-3_4>
