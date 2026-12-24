"""Book structure. Each section: (id, part, [(slug, title, level 1-5, scope)])."""
S = []
def sec(i, part, *ch): S.append((i, part, list(ch)))

A="Foundations"
sec("g01",A,
("complexity","Complexity and Reading Constraints",1,"big-O from scratch, amortised analysis, constraints to intended complexity table, memory estimates"),
("cpp-toolkit","The C++ Contest Toolkit",1,"fast IO, STL containers/algorithms and their costs, overflow, lambdas, structured bindings, custom comparators, common undefined behaviour"),
("bit-manipulation","Bit Manipulation",1,"binary, operators explained one by one, builtins, submask enumeration, Gray code"),
("complete-search","Complete Search and Backtracking",1,"nested loops, subsets, permutations, pruning, n-queens, iterative deepening"),
("stress-testing","Testing and Debugging",1,"generators, brute force, diff loop, sanitizers, checklist per verdict WA/TLE/RE/MLE"))
sec("g02",A,
("sorting","Sorting and Inversions",1,"merge sort, quicksort idea, counting/radix sort, comparators, inversion counting, order-based arguments"),
("prefix-sums","Prefix Sums and Difference Arrays",1,"1D, 2D, higher-D, xor prefix, difference arrays in 1D and 2D, subarray counting"),
("two-pointers","Two Pointers and Sliding Windows",1,"opposite ends, same direction, windows with counts, at most k trick, why pointers never go back"),
("binary-search","Binary Search and Ternary Search",1,"invariants, off by one, search on the answer, real-valued, ternary search with plateaus"),
("coordinate-compression","Coordinate Compression and Event Sweeps",2,"compression, sweeping events, interval union, max overlap, rectangle area idea"))
sec("g03",A,
("greedy","Greedy Algorithms and Exchange Arguments",2,"interval scheduling, exchange proofs, stays ahead, Huffman, deadline scheduling, regret greedy with undo"),
("monotonic-stack-queue","Monotonic Stacks and Queues",2,"next greater, largest rectangle, sliding window min, sum of subarray minima"),
("divide-and-conquer","Divide and Conquer",2,"master theorem derived, counting crossing pairs, closest pair, Karatsuba"),
("meet-in-the-middle","Meet in the Middle",2,"subset sums, 4-sum, bidirectional search, splitting trick"),
("constructive-invariants","Constructive Ideas, Invariants and Parity",2,"invariants, monovariants, pigeonhole, parity, building in blocks, generic toy examples"))
B="Core Data Structures"
sec("g04",B,
("stacks-queues-deques","Stacks, Queues, Deques and Linked Lists",1,"implementation, amortised vector, bracket matching, queue from two stacks with aggregate, linked list with deletion"),
("heaps","Heaps and Priority Queues",2,"binary heap built from scratch, heapify proof, lazy deletion, running median, k-way merge, leftist/pairing mergeable heap"),
("hash-tables","Hash Tables",2,"chaining/open addressing, birthday bound, anti-hack custom hash, zobrist / random hashing of sets"),
("dsu","Disjoint Set Union",2,"path compression, union by size, weighted/parity DSU, rollback, offline tricks, next-pointer trick"),
("sparse-table","Sparse Tables",2,"idempotent queries, O(1) RMQ, disjoint sparse table, 2D table"))
sec("g05",B,
("fenwick-tree","Fenwick Trees",2,"lowbit derived, point update/prefix query, range update/range query, descent for k-th, 2D"),
("segment-tree","Segment Trees",2,"recursive and iterative versions, monoids, non commutative combine, max subarray node"),
("lazy-propagation","Lazy Propagation",3,"tags as function composition, add+assign+sum, general template, order of composition"),
("segment-tree-descent","Segment Tree Searching Tricks",3,"first element with property, k-th, max right, prefix-maximum counting node, storing sweeps"),
("sqrt-decomposition","Square Root Decomposition",2,"blocks, batching queries, heavy/light threshold, block size balancing"),
("mos-algorithm","Mo's Algorithm",3,"ordering and cost proof, odd-even, with updates, rollback Mo, on trees"))
C="Advanced Data Structures"
sec("g06",C,
("dynamic-segment-tree","Dynamic Segment Trees and Merging",3,"sparse nodes, merging with amortised proof, splitting"),
("persistent-segment-tree","Persistent Segment Trees",3,"path copying, versions, k-th in range, persistent arrays"),
("merge-sort-tree-wavelet","Merge Sort Trees and Wavelet Trees",4,"range count less than, k-th, wavelet matrix, fractional cascading"),
("segment-tree-beats","Segment Tree Beats",4,"chmin/chmax with sum, amortised proof, combination with add"),
("li-chao-tree","Li Chao Trees",3,"lines, segments, dynamic, when to use"),
("two-dimensional-trees","2D Range Structures",4,"2D segment tree, segment tree of Fenwicks, offline 2D BIT, compressed"),
("kinetic-segment-tree","Kinetic Segment Trees",5,"linear functions advancing in time, breakpoints, amortised cost discussion"))
sec("g07",C,
("bst-order-statistics","Search Trees and Order Statistics",2,"BST from scratch, rotations, std set, pb_ds ordered set, trie/BIT alternatives"),
("treap","Treaps",3,"split/merge from scratch, expected depth, implicit treap, range reverse with lazy"),
("splay-tree","Splay Trees",4,"zig, zig-zig, zig-zag with pictures, potential proof, sequences"),
("scapegoat-tree","Scapegoat Trees and Global Rebuilding",4,"weight balance, amortised rebuild, logarithmic method for dynamising static structures"),
("persistent-treap","Persistent Treaps and Ropes",4,"copy on split/merge, why priorities need randomised sizes, memory, rope"),
("van-emde-boas","Van Emde Boas Trees and 64-ary Bitset Trees",5,"recursive sqrt universe, recurrence derivation, practical 64-ary tree"))
D="Graphs"
sec("g08",D,
("graph-traversal","Graphs, DFS and BFS",1,"representation, components, bipartite check, grids, multi-source BFS, 0-1 BFS, path recovery"),
("topological-sort","Topological Sorting and DAGs",2,"Kahn, DFS order, cycle detection, DP over DAG order"),
("dijkstra","Dijkstra's Algorithm",2,"proof, heap version, dense version, state graphs, counting shortest paths"),
("bellman-ford-floyd","Bellman-Ford, SPFA, Floyd-Warshall and Johnson",2,"negative cycles, difference constraints, potentials, transitive closure with bitset"),
("mst","Minimum Spanning Trees",2,"cut and cycle property proofs, Kruskal, Prim, Boruvka, second best MST"))
sec("g09",D,
("bridges-articulation","Bridges, Articulation Points and Block-Cut Trees",3,"low-link derived slowly, 2-edge-connected components, bridge tree, biconnected components, block-cut tree"),
("scc","Strongly Connected Components",3,"Kosaraju, Tarjan, condensation"),
("two-sat","2-SAT",3,"implication graph, proof, assignment, at most one encoding"),
("eulerian-paths","Eulerian Paths and Circuits",3,"conditions, Hierholzer, directed/undirected, de Bruijn"),
("functional-graphs","Functional Graphs and Cycle Finding",2,"rho shape, Floyd tortoise, binary lifting, depth and cycle distance, cactus graphs intro"))
E_="Trees"
sec("g10",E_,
("tree-basics","Tree Basics: Rooting, Diameter, Centre and Centroid",2,"properties with proofs, DFS sizes, two-BFS diameter proof, centroid, tree isomorphism hashing"),
("lca","Lowest Common Ancestor and Binary Lifting",3,"jumping, kth ancestor, path aggregates, Euler tour + RMQ, difference on tree"),
("euler-tour-flattening","Flattening Trees with Euler Tours",3,"subtree ranges, subtree/path updates with BIT"),
("tree-dp","Tree DP and Rerooting",3,"subtree dp, tree knapsack O(n^2) proof, rerooting with prefix/suffix"),
("small-to-large","Small to Large and DSU on Tree",3,"n log n proof, merging sets, sack technique"),
("virtual-tree","Virtual Trees",4,"key vertices, stack construction, size bound proof"))
sec("g11",E_,
("heavy-light-decomposition","Heavy-Light Decomposition",3,"log light edges proof, path and subtree queries, edge weights"),
("centroid-decomposition","Centroid Decomposition",4,"counting paths, centroid tree for updates"),
("kruskal-reconstruction-tree","Kruskal Reconstruction Trees",4,"bottleneck queries, ranges of leaves"),
("link-cut-tree","Link-Cut Trees",5,"preferred paths, splay per path, access step by step with pictures, makeroot, link, cut, path aggregates, subtree aggregates, amortised proof. Make this an especially careful chapter"),
("euler-tour-trees","Euler Tour Trees",5,"forest as sequences in balanced BSTs, link/cut/connected, subtree aggregates"),
("top-trees","Top Trees and Static Top Trees",5,"clusters, rake and compress, static top tree for dynamic DP on trees, outline of dynamic top trees"))
F="Dynamic Programming"
sec("g12",F,
("dp-introduction","Introduction to Dynamic Programming",1,"recursion to memo to table, states/transitions, order, reconstruction, rolling arrays, counting vs optimising"),
("knapsack","Knapsack Problems",2,"0/1, unbounded, bounded with binary splitting and monotone queue, bitset, subset sum with sum constraint sqrt trick"),
("sequence-dp","Classic Sequence DPs: LIS, LCS and Edit Distance",2,"LIS n log n with proof, LCS, edit distance, Hirschberg"),
("interval-dp","Interval DP",3,"matrix chain, merging, palindromes, circular handling"),
("bitmask-dp","Bitmask DP",3,"TSP, assignment, set partition, submask 3^n proof"),
("digit-dp","Digit DP",3,"tight/leading zero flags, counting, sum, memo across queries"))
sec("g13",F,
("counting-dp","Counting DP and Partitions",3,"avoiding double count, partitions, prefix-sum speedup, connected components insertion DP"),
("sos-dp","Sum over Subsets DP",3,"dimension by dimension derivation, supersets, inverse"),
("broken-profile-dp","Broken Profile and Connectivity DP",4,"domino tilings, profile per cell, plug DP with connectivity states"),
("probability-expectation-dp","Probability and Expectation",3,"linearity, indicator variables, states with cycles, Gaussian elimination link, geometric waiting"),
("dp-with-data-structures","Speeding Up DP with Data Structures",3,"range max/sum transitions, monotone deque, segment tree over states, line sweep DP"),
("dp-automata-matrix","DP on Automata and DP of DP",4,"finite automata states, matrix form, dp whose states are dp tables"))
sec("g14",F,
("convex-hull-trick","The Convex Hull Trick",4,"derivation of line form, monotone pointers, binary search, LineContainer dynamic"),
("divide-conquer-dp","Divide and Conquer DP Optimisation",4,"monotone opt proof, quadrangle inequality, moving-window cost"),
("knuth-optimisation","Knuth's Optimisation",4,"conditions, n^2 proof"),
("monotone-queue-smawk","Monotone Transitions, 1D/1D DP and SMAWK",5,"binary search + deque method, Monge matrices, SMAWK"),
("aliens-trick","The Aliens Trick (Lagrangian Relaxation)",4,"convexity, penalty, tie handling, reconstruct value carefully"),
("slope-trick","Slope Trick",5,"piecewise linear convex functions in heaps, ops: add |x-a|, prefix min, shift; mergeable on trees"))
G="Strings"
sec("g15",G,
("string-hashing","String Hashing",2,"polynomial hash derived, collision probability, mod 2^61-1, substring compare, LCP by binary search, 2D"),
("prefix-function","The Prefix Function and KMP",3,"borders, amortised proof, periods, automaton"),
("z-function","The Z-Function",3,"Z box, relation to prefix function, matching"),
("manacher","Manacher's Algorithm",3,"odd/even, mirror argument"),
("tries","Tries and Binary Tries",2,"string tries, xor maximum, counts/deletion, persistent trie"),
("aho-corasick","Aho-Corasick",4,"failure links, automaton, output links, DP over automaton, failure tree"))
sec("g16",G,
("suffix-array","Suffix Arrays and LCP",4,"doubling with radix sort, Kasai proof, substring search, distinct substrings, RMQ on LCP; SA-IS overview"),
("suffix-automaton","Suffix Automata",5,"endpos classes, construction with clone step by step, counts, applications, generalised"),
("suffix-tree","Suffix Trees",5,"Ukkonen step by step, relation to SA and SAM"),
("palindromic-tree","Palindromic Trees",4,"eertree construction, counts, series links and palindromic factorisation"),
("lyndon","Lyndon Words and Minimal Rotation",4,"Duval, minimal rotation, Lyndon factorisation proof, runs overview"))
H="Mathematics"
sec("g17",H,
("gcd-euclid","GCD and the Extended Euclidean Algorithm",2,"proof, Bezout, linear Diophantine, complexity via Fibonacci"),
("modular-arithmetic","Modular Arithmetic and Fast Exponentiation",2,"what mod means, mod int, Fermat, inverses, batch inverses, binary exponentiation, overflow with __int128"),
("sieves","Prime Sieves and Factorisation",2,"trial division, Eratosthenes, spf, linear sieve proof, segmented, divisor lists"),
("euler-totient","Divisor Functions and Euler's Totient",3,"tau, sigma, phi formula proof, Euler theorem, sum over divisors, tower exponents"),
("crt","The Chinese Remainder Theorem",3,"two congruences derived, non-coprime, Garner"))
sec("g18",H,
("miller-rabin-pollard","Miller-Rabin and Pollard's Rho",4,"witnesses, deterministic bases, rho cycle birthday, Brent batching"),
("discrete-log-roots","Primitive Roots, Discrete Logs and Modular Roots",4,"order, primitive root search, BSGS, k-th roots, Tonelli-Shanks/Cipolla"),
("mobius-inversion","Mobius Inversion and Dirichlet Convolution",4,"derive from inclusion-exclusion, coprime pairs, floor blocks, gcd convolution"),
("sublinear-sums","Sublinear Prefix Sums: Du and Min_25 Sieves",5,"Du sieve derivation, prime counting Lucy DP, min_25 full derivation"),
("floor-sum-stern-brocot","Floor Sums, Stern-Brocot and Continued Fractions",4,"floor sum recursion, fraction search, best approximation, Pell mention"))
sec("g19",H,
("combinatorics","Counting Basics",2,"binomials, stars and bars, Pascal, Lucas, Catalan with reflection proof, Stirling, derangements"),
("inclusion-exclusion","Inclusion-Exclusion",3,"proof, bitmask, binomial inversion, exactly k vs at least k"),
("burnside-polya","Burnside's Lemma and Polya Counting",4,"group actions gentle intro, necklaces, cubes"),
("matrix-exponentiation","Matrix Exponentiation",3,"recurrences as matrices, paths of length k, affine, min-plus, vector times powers"),
("gaussian-elimination","Gaussian Elimination and Determinants",3,"mod p, real with pivoting, bitset GF(2), rank, inverse, determinant"),
("xor-basis","XOR Basis",3,"linear independence over bits, insertion, max xor, k-th, range queries with positions"),
("linear-recurrences","Berlekamp-Massey and Linear Recurrences",5,"derivation of BM, Kitamasa/Bostan-Mori"),
("matrix-tree","The Matrix-Tree Theorem and LGV Lemma",5,"Kirchhoff, directed version, Lindstrom-Gessel-Viennot, Prufer codes and Cayley"))
sec("g20",H,
("fft","The Fast Fourier Transform",4,"convolution problem, evaluation-interpolation, roots of unity, butterfly, precision"),
("ntt","The Number Theoretic Transform",4,"roots mod 998244353, implementation, arbitrary mod with 3 primes, online/D&C convolution"),
("walsh-hadamard","Walsh-Hadamard and Subset Convolution",4,"xor/and/or transform derivations, subset convolution ranked"),
("polynomial-operations","Formal Power Series Operations",5,"Newton, inverse, log, exp, sqrt, division, multipoint evaluation"),
("generating-functions","Generating Functions",4,"OGF, EGF, partitions, trees, labelled structures, binomial series"),
("lagrange-interpolation","Lagrange Interpolation",3,"formula derivation, consecutive points O(n), power sums"))
I="Network Flow and Matching"
sec("g21",I,
("max-flow","Maximum Flow",4,"flow defined, residual graphs, Ford-Fulkerson, max-flow min-cut proof, Dinic with level/blocking analysis, scaling, push-relabel overview"),
("min-cut-modelling","Modelling with Minimum Cuts",4,"closure/project selection, vertex capacities, disjoint paths, grids, two-choice penalties"),
("bipartite-matching","Bipartite Matching",3,"Kuhn, Hopcroft-Karp, Konig vertex cover, Hall, Dilworth path cover"),
("min-cost-flow","Minimum Cost Flow",4,"successive shortest paths, potentials, proof, convex costs, negative cycles"),
("flow-lower-bounds","Flows with Lower Bounds",4,"circulations, feasible/max/min flow"),
("hungarian","The Hungarian Algorithm",4,"potentials/duality, O(n^3) step-by-step"))
sec("g22","Advanced Graph Theory",
("general-matching","Matching in General Graphs",5,"blossoms with pictures, O(VE alpha)-ish implementation, Tutte matrix random check"),
("global-min-cut","Global Minimum Cut and Gomory-Hu Trees",4,"Stoer-Wagner with proof, Karger, Gusfield"),
("dominator-tree","Dominator Trees",5,"semidominators, Lengauer-Tarjan, DAG easy case"),
("directed-mst","Directed Minimum Spanning Trees",5,"Chu-Liu/Edmonds, mergeable heap with lazy"),
("offline-dynamic-connectivity","Offline Dynamic Connectivity",4,"segment tree over time, rollback DSU, bipartiteness, offline LCT alternative"),
("online-dynamic-connectivity","Online Dynamic Connectivity",5,"Holm-de Lichtenberg-Thorup levels with Euler tour trees"),
("special-graphs","Chordal Graphs, Cliques, Colouring and Independent Sets",4,"perfect elimination order, MCS, Bron-Kerbosch, bitset max clique, triangle/4-cycle counting by degree orientation, edge colouring of bipartite graphs"))
J="Geometry"
sec("g23",J,
("geometry-primitives","Points, Vectors and Lines",2,"dot/cross derived, orientation, segment intersection, distances, integer vs double"),
("polygons","Polygons",3,"shoelace, point in polygon, Pick, centroid, convex point location log n, cut"),
("convex-hull","Convex Hulls",3,"monotone chain, collinear handling, tangents, dynamic hull"),
("rotating-calipers","Rotating Calipers and Minkowski Sums",4,"diameter, width, min rectangle, Minkowski sum merge"),
("sweep-line-geometry","Sweep Line Algorithms in Geometry",4,"segment intersection detection, rectangle union area with segment tree, angular sweep, closest pair"))
sec("g24",J,
("circles","Circles",4,"line-circle, circle-circle, tangents, smallest enclosing circle with expected linear proof, union area"),
("half-plane-intersection","Half-Plane Intersection",4,"sort + deque, degenerate cases, LP in 2D"),
("delaunay-voronoi","Delaunay Triangulation and Voronoi Diagrams",5,"duality, incircle, lifting, Euclidean MST, D&C or incremental"),
("kd-tree","K-D Trees and Quadtrees",4,"build, nearest neighbour, sqrt n range proof, dynamic by log rebuild"),
("geometry-3d-transforms","3D Geometry, Inversion and Manhattan Tricks",4,"3D vectors/planes, 3D hull incremental, inversion, Manhattan to Chebyshev, Manhattan MST"))
K="Games, Randomness and Offline Techniques"
sec("g25",K,
("combinatorial-games","Combinatorial Games and Nim",3,"win/lose positions, strategy stealing, Nim proof, misere, games on graphs retrograde"),
("sprague-grundy","The Sprague-Grundy Theorem",4,"mex, proof, sums, finding patterns, staircase nim, nimbers product intro"),
("cdq-divide-conquer","CDQ Divide and Conquer",4,"3D partial order, turning updates into offline"),
("parallel-binary-search","Parallel Binary Search",4,"whole derivation with example"),
("randomised-algorithms","Randomised Algorithms",3,"probability of error, random sampling, colour coding, hashing checks, Freivalds, shuffles"),
("heuristics","Simulated Annealing and Heuristic Search",3,"hill climbing, annealing temperatures, beam search, A*, IDA*"),
("bitset-tricks","Bitset Optimisation and Low-Level Speed",3,"word parallelism, custom bitset shift, cache, SIMD pragmas, four Russians, bit-parallel LCS"))
sec("g26","The Deep End",
("matroids","Matroids and Matroid Intersection",5,"axioms, greedy proof, exchange graph, intersection algorithm, colourful spanning tree"),
("simplex","Linear Programming and Simplex",5,"standard form, pivots by hand, duality, integrality"),
("permutation-tree","Permutation Trees",5,"common intervals, linear/loglinear build, tree nodes join/cut"),
("sqrt-tree-succinct","Sqrt Trees and O(1) RMQ Structures",5,"sqrt tree, bitmask RMQ in linear memory, Fischer-Heun idea, level ancestor ladder"),
("interactive-communication","Interactive and Communication Problems",3,"protocol, flushing, adaptive judges, information bounds, encoding tricks, generic toy examples"),
("tree-decomposition","Treewidth and Decomposition Techniques",5,"tree decomposition, nice decompositions, DP for independent set, treewidth 2 reductions, series-parallel"),
("offline-range-advanced","Sweep with History and Advanced Offline Range Queries",5,"historic sums, sweeping right end, matrices as lazy tags, segment tree tags of time"))

SLUGS={c[0]:(i,c) for i,_,cs in S for c in cs}
if __name__=="__main__":
    print(len(S),"sections",len(SLUGS),"chapters")
