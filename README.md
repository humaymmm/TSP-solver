TSP (Traveling Salesman Problem) is a NP-hard problem in computer science that pushes the boundaries of computers.
There are several algorithms like 2-opt, 3-opt, concorde, LKH, nearest neighbor, but because ginding the exact shortest 
route for 500 cities takes billions of years via brute force (o(n!)) or held karp (o(2^n * n^2)), we have to rely on 
approximations. For example:
Nearest neighbor algorithm - typically 20% off.
2-opt: typically 12% off.
2-opt + nearest neighbor: typically 10% off and faster.
3-opt: slow, but error is only 3%.
Modern navigation apps typically use modern LKH for speed and good approximation (99.9% ideal) within a second for the
best possible results.
