# Performance:

Performance was evaluated for computation time and memory requirement.
The sub-Versions represent different implementations for the same code.
The base code is v3.0.

\- To compile every version, go to the respective folder and run the
"make\" command.

\- To run the code, one can type `./out`.

\- To get visualization, run `../outputs/plot.py` as there is a `plot.py`
file. This will generate `output.png` image.

## Base Case:

All the cases are designed to run for 10000 iterations. One can run
based on the Jacobi or Gauss method. For performance analysis, the user
input for grid size is discarded to be consistent with all models. Only
inputs are boundary conditions.

The below all evaluations are given for following boundary condition:

\- Top Wall: Dirichlet at 150K

\- Bottom Wall: Dirichlet at 50k

\- Right Wall: Dirichlet at 50k

\- Left Wall: Dirichlet at 50k

Time taken by solver: 15.53s


[Results 1](./resultPerformance1.png)
(click the link to see the screenshot)


Major calls are for std::vector\<std::vector\<\>\> (Domain Matrix) and
std::vector\<\> (boundary) vectors to access values of domain points.
Also, RMS value is calculated for every iteration.

## Solver Methods Comparison:

As mentioned above, two solver methods are used, namely Gauss\_Siedel
and Jacobi. The Jacobi method requires previous iteration values of grid
to update current iteration. Hence it requires two matrices for each
step. On the other hand, Gauss\_Siedel requires only current iteration
steps. Hence it requires less memory. The above case is shown for
gauss\_seidel method. Below are the results for jacobi methods for base
case.

Time taken by solver: 15.8 s

[Results 2](./resultPerformance2.png)
(click the link to see the screenshot)

It is not much expensive compared to Gauss implementation, but one can
observe that Solver::iterateJacobi() takes significantly more time for
this case compared to Solver::iterateGauss() in previous base case due
to copying of Matrix. To change solver method, change "gauss" to
"jacobi" in line 11 in Solver.cpp file.

To analyze memory requirements, valgrind profiling tool is used. The
peak utilization for base case is given below:

Gauss Method: 284,728 B

Jacobi Method: 359,248 B

The profiling is implemented in folder GaussVsJacobi. To analyze this,
one needs to install and run with valgrind. Following commands can be
used.

For Installation: sudo apt-get install valgrind

For Compiling: make

For Run: valgrind \--tool=massif ./out

For Analysis: ms\_print massif.out.\<pid\>

The \<pid\> needs to be changed according to the name of the generated
file. As can be seen, the memory requirement for Jacobi is significantly
higher than Gauss method. Further implementations are done based on
Gauss method.

## Performance Implementation 1:

In the first implementation in v3.1, the RMS calculations are done using
STL algorithms such as std::for\_each() and std::accumulate(). Not much
difference is observed for small domains as algorithms may be optimized
but require stack for each call, which is not the case for base case for
loop. Also, division by constant value (i.e 4, from formula) is
converted to multiplication but it is not necessary as it is already
handled by compiler.

Time taken by solver: 16s


[Results 3](./resultPerformance3.png)
(click the link to see the screenshot)

As can be seen, the call for std::vector\<std::vector\<\>\>(Matrix) is
not the top time consuming call. Rather we have std::accumulate call
appearing in top 5 calls. The advantage of STL algorithms is balanced
out due to these calls. This optimization is discarded.

## Performance Implementation 2:
(click the link to see the screenshot)

In v3.2, the consideration of functional calls to get number of columns
and rows from Grid class is considered. As can be seen in above
implementations, Top 5 calls also include calls Grid::Get\_Columns(),
which gets number of columns from grid class. Similarly, one can see
Get\_Rows() call as well. To optimize this, the number of rows and
columns are only taken in Solver constructor and stored in private
variables \_rows and \_columns (can be seen in Solver.h). Now, no need
to call functions, rather variables can be accessed by solver object.

Time taken by solver: 13.5 s

[Results 4](./resultPerformance4.png)
(click the link to see the screenshot)

As can be seen, now there is no call Get\_Columns. The performance has
increased due to this.

## Performance Implementation 3:

As can be seen in above implementations, calculate\_RMS() is also taking
time as RMS is calculated at every iteration. Also, square root is taken
in above, which is computationally expensive. For this implementation
(v3.3), the RMS is calculated every 30 iterations, and the square root
is removed. Also, this implementation is built on Implementation 2.

Time taken by solver: 9.62 s

[Results 5](./resultPerformance5.png)
(click the link to see the screenshot)

Significant performance improvement can be observed because of the above
implementation. Also, values are streamed out every 30 iterations rather
than every iteration. Also, due to less calls to calculate RMS, the code
also access matrix less. **This is the most optimized version.**

## Performance Implementation 4:

To implement resource management, for implementation v3.4, shared
pointer is used to manage domain matrix (std::vector\<std::vector\<\>\>)
to address Matrix access. In all previous implementations, Grid is
passed as reference. This implementation is built on top of the base
case.

Time taken by solver: 28.5 s

[Results 6](./resultPerformance6.png)
(click the link to see the screenshot)

As can be seen, the Matrix access is not the most expensive, but since
the pointer is pointing to whole matrix, it requires dereferencing
whenever one point needs to access. This version is the worst in its
performance.

## Further Consideration:

-   Most of the operations are row operations. Ghost layers are stored
    in vectors.

-   Loop unroll is not feasible as domain can have different size.
    Unrolling implementation can result in out of bound calculation.
    Proper implementation requires complicated structure.

-   Blocking and cache line optimization is not implemented as cache
    memory is enough to hold a row of domain. Further, implementation of
    blocking is possible but may require complicated integration as each
    point calculation requires 4 neighbors.

## Conclusion:

-   The Performance is analyzed based on memory usage and computation
    time.

-   The Jacobi method uses more memory due to the requirement of 2 grid
    domains for one iteration. Contrary, Gauss-Seidel requires less
    memory.

-   STL algorithms can result in faster computation, but for small
    domains such as those analyzed in this project, these algorithms do
    not contribute enough.

-   Avoiding function calls can result in better performance. Instead,
    variable calls are implemented in the same class. This results in
    less stacks.

-   Ignoring square root and avoiding frequent residual calculation
    resulted in even better performance.

-   The shared pointers have some advantages in terms of memory
    management and access, but for small domains, the dereferencing
    every time resulted in poor performance.

-   The best performance was achieved with implementation v3.3, overall
    increase of 35% in computation time can be observed.
