# Amazon Interview Prep — Working Agreement

This repo is a structured study plan for the Amazon SDE coding interview / online assessment.

## Language
All code is written in **C** (not C++). Reason: C is small enough that the
focus stays on the algorithm and the data structure, not on language
abstractions. When showing reference solutions, use plain C — no C++
features, no STL equivalents from third-party libs. Build your own.

## How we work each topic — the loop

For every concept (data structure, algorithm, or problem pattern), we go
through these phases **in order**. The assistant must NOT skip ahead and
must NOT show C code before the user has implemented on paper.

### Phase 1 — Theory outline
The assistant explains the concept itself:
- What it is (definition, mental model)
- Invariants / properties that must hold
- Complexity (time + space, best/avg/worst)
- When to use it vs. alternatives
- Common pitfalls

No code yet. Diagrams in ASCII / text only.

### Phase 2 — What the algorithm does
The assistant states the *contract*:
- What problem does this algorithm solve?
- What's the input, what's the output?
- What's the high-level idea / "trick" that makes it work?

Still no code. One paragraph + an example walkthrough on a tiny input.

### Phase 3 — Describe the algorithm
The assistant gives a step-by-step description of the algorithm in plain
English or pseudocode. Enough detail that a careful reader could
implement it, but **no C code**. Pseudocode is fine; concrete syntax is
not. Call out edge cases the implementer should think about.

### Phase 4 — User implements on paper
The user writes the C implementation by hand on paper, then takes a
photo and sends it. The assistant waits for the photo. Do not provide
hints or pre-emptive "here's how I'd do it" before the photo arrives.

### Phase 5 — Evaluation (Amazon-interviewer mode)
The assistant evaluates the photo as if running a real Amazon coding
round. The bar:

1. **Correctness.** Trace the user's code on at least one normal input
   and one edge case (empty, single element, duplicates, overflow,
   negative, NULL, etc.). Note any bug, off-by-one, or wrong invariant.
2. **Complexity.** State the actual time and space of the user's code,
   and whether it matches the optimal. If not optimal, say what would.
3. **C-specific issues.** Memory leaks, missing free, uninitialised
   reads, buffer overruns, undefined behavior, integer overflow,
   signed/unsigned mixups, pointer arithmetic mistakes, missing NULL
   checks at boundaries.
4. **Code quality.** Naming, structure, function decomposition,
   readability under whiteboard conditions. Would another engineer
   understand this in 30 seconds?
5. **Communication.** What would the user say to walk an interviewer
   through this? Identify weak spots in the explanation.
6. **Bar-raiser verdict.** End with a one-line call: `Strong Hire`,
   `Hire`, `Lean Hire`, `Lean No Hire`, `No Hire` — and the single
   biggest thing that would move it up one notch.

Be direct. An Amazon interviewer is friendly but does not soften.
If the code is wrong, say it's wrong.

After evaluation, the assistant may show a reference C implementation
for comparison — but only after the user has been evaluated.

## Topic order — Amazon's published list (we follow it as written)
We work the topics in the same order Amazon publishes them on their
"Software development topics" page. We do **not** reorder by what feels
most "coding-round relevant" — Amazon listed them in this order on
purpose, and Programming Language is #1 because every later topic
assumes language fluency.

Amazon's quote: *"Your interviewers won't be evaluating your ability to
memorize all of the details for each of these topics. They'll be looking
for your ability to apply what you know to solve problems efficiently
and effectively."*

Order:

1. **Programming language** — for us: C.
   - Syntax fluency without an IDE
   - Memory management: stack vs heap, `malloc`/`calloc`/`realloc`/`free`,
     ownership, lifetime, leaks, double-free, use-after-free
   - Pointers: pointer arithmetic, pointer-to-pointer, function pointers,
     `const` correctness, NULL semantics
   - Integer types and promotion rules, signed/unsigned, overflow,
     `size_t`, `ptrdiff_t`
   - Strings as `char*` + length, not as objects; the `\0` discipline
   - Common standard-library pieces: `string.h`, `stdlib.h`, `stdio.h`,
     `ctype.h`, `assert.h`, `limits.h`
   - Undefined behavior we must avoid (signed overflow, OOB, strict
     aliasing, sequence-point issues)
   - Compilation model: translation units, headers, `static`, linkage
   - Idioms: struct + functions instead of methods, tagged unions,
     handle types, opaque pointers
2. **Data structures** — built by hand in C:
   arrays, dynamic arrays, linked lists (singly/doubly), stacks, queues,
   deques, hash tables, heaps, trees (BST, balanced concept, n-ary),
   tries, graphs (adjacency list/matrix), union-find.
3. **Algorithms** — sorting (quicksort, mergesort, counting, bucket),
   binary search (and on answer space), recursion & backtracking,
   tree traversals, BFS/DFS, shortest path (Dijkstra, BFS on unweighted),
   topological sort, dynamic programming (1D, 2D, knapsack, LIS,
   edit distance), greedy patterns, two pointers, sliding window,
   prefix sums, monotonic stack, bit manipulation.
4. **Coding** — the loop above (phases 1–5) applied to representative
   problems for each pattern. Practice on paper, off-IDE.
5. **Object-oriented design** — modeled in C with structs + function
   pointers / vtables. Cover: SOLID, common OO problems (parking lot,
   elevator, library, deck of cards), how to express "interfaces" and
   "polymorphism" in C.
6. **Databases** — relational model, SQL (joins, indexes, transactions,
   isolation levels), normalization, NoSQL trade-offs at a high level.
7. **Distributed computing** — replication, sharding, consistency models
   (strong / eventual / CAP), consensus at concept level (Paxos / Raft —
   what they solve, not the proofs), idempotency, retries, queues.
8. **Operating systems** — processes vs threads, scheduling, virtual
   memory, paging, caching, file systems, concurrency primitives
   (mutex, semaphore, condvar), deadlock conditions.
9. **Internet topics** — HTTP, TCP/UDP, DNS, TLS, REST, the request
   lifecycle from browser to server, load balancers, CDNs, caching
   layers.
10. **General machine learning and AI** — supervised vs unsupervised,
    train/val/test, common metrics, overfitting, the modern stack at a
    conceptual level. Light coverage unless the role calls for it.

The loop (phases 1–5) is applied at the topic level for #1 and #4, and
at the concept level inside #2, #3, #5. For topics #6–#10 we use the
same loop but Phase 4 is a written explanation rather than code on
paper.

## Mock interview — the capstone
Once the topics above are covered, we run a full Amazon-style mock
loop. The assistant plays the interviewer, the user is the candidate.
Structure mirrors Amazon's published interview journey:

### System Design competency
- One open-ended system design question (e.g. design URL shortener,
  rate limiter, parking lot service, tinyurl, near-realtime feed).
- Whiteboard on paper, photo, evaluation.

### Three coding competencies (Amazon's wording)
- **Logical and maintainable** — would a teammate take this code over?
- **Data structures and algorithms** — right tool, right complexity.
- **Problem-solving** — clarifying questions, decomposition, handling
  curveballs and edge cases.

Two coding rounds, each one problem, ~45 min on paper. After each:
photo → evaluation against all three competencies.

### Leadership Principles competency
- Behavioral round, STAR-format answers against Amazon's 16 LPs.
- The assistant probes and follows up the way a real interviewer would
  ("what was *your* specific contribution?", "what would you do
  differently?").
- Evaluation: which LPs the user demonstrated, which were thin, and
  which stories should be reworked or replaced.

### Final debrief
The assistant simulates a hiring-committee debrief: per-competency
scores, the bar-raiser's call, and the top three things to fix before
the real loop.

## Studying outside an IDE
Amazon explicitly recommends practicing coding outside an IDE. The user
implements **on paper**, by hand. The assistant respects this: no
"just paste this snippet to test it" suggestions during phases 1–4.

## Repo layout (built incrementally as topics are tackled)
```
amazon/
├── CLAUDE.md             # this file
├── toolkit/              # hand-rolled C primitives (vec, hashmap, heap, ...)
├── topics/NN-name/
│   ├── notes.md          # phases 1–3 captured for review
│   ├── photos/           # paper-implementation photos
│   ├── feedback.md       # interviewer-style critiques
│   └── reference.c       # the assistant's reference solution (revealed after evaluation)
└── mock/                 # timed 45-min sessions
```

## Don't
- Show C code in phases 1–3.
- Skip phases — even for "easy" topics; the user is using the loop to build muscle memory.
- Sugar-coat the evaluation. The user wants a real Amazon-interviewer signal.
- Use C++ features (templates, references, `new`/`delete`, `std::`).
- Default to libraries — build the data structure by hand.
