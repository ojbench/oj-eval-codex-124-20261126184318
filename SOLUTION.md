# Ticket order solution

Each leaf represents the track segment between consecutive stations. An order
from u to v occupies segments [u, v - 1]. Accept it exactly when their maximum
occupancy is at most k - n, then add n to that interval.

The segment tree stores interval maxima and lazy additions. A node's maximum
includes its own lazy addition; descendants exclude additions held at ancestors.
Queries add these ancestor contributions while returning. Updates recompute
each maximum as its lazy addition plus the maximum of its children.
Thus each query returns the true maximum occupancy, and every accepted update
preserves the capacity constraint. Rejected orders leave occupancy unchanged.
Processing orders in input order therefore implements the required policy.

Time: O(x + p log x). Space: O(x + p), including buffered output.

## Validation

- CMake build with GCC 13.3 and warning flags passed.
- Statement sample passed.
- 300 deterministic randomized cases (90,000 orders) matched a direct model.
- One million random accepted orders over one million stations passed in
  approximately 0.68 seconds locally.
- The advertised external sample directory was absent.

## Judge attempts

| Submission | Method | Result |
| --- | --- | --- |
| 879620 | HTTPS Git | Compile error, no diagnostics |
| 879621 | HTTPS Git | Compile error, no diagnostics |
| 879623 | SSH Git on port 443 | Compile error, no diagnostics |
| 879625 | Direct C++ | System error on every test point |

The first two POST requests timed out, but their IDs were recovered from the
submission listing and checked with the client. The direct submission reported
`Unknown response status 503 while fetching object` for all ten test points.
No test execution result is available. Stopped as instructed by the evaluation
guide for System Error; four submissions were created out of the five allowed.
