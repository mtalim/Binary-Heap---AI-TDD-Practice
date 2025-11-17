### Walk through the commit history to follow this attempt at using AI for TDD (Test-Driven Development).

## Google AI prompt used for inital code:
Copied API descriptions from: [Heap_(data_structure) > Operations section on Wikipedia][1]
> Given these Max Heap functions:\
> Basic\
> find-max (or find-min): find a maximum item of a max-heap, or a minimum item of a min-heap, respectively (a.k.a. peek)\
> insert: adding a new key to the heap (a.k.a., push[4])\
> extract-max (or extract-min): returns the node of maximum value from a max heap [or minimum value from a min heap] after removing it from the heap (a.k.a., pop[5])\
> delete-max (or delete-min): removing the root node of a max heap (or min heap), respectively\
> replace: pop root and push a new key. This is more efficient than a pop followed by a push, since it only needs to balance once, not twice, and is appropriate for fixed-size heaps.[6]\
> \
> Creation\
> create-heap: create an empty heap\
> heapify: create a heap out of given array of elements\
> merge (union): joining two heaps to form a valid new heap containing all the elements of both, preserving the original heaps.\
> meld: joining two heaps to form a valid new heap containing all the elements of both, destroying the original heaps.\
> \
> Inspection\
> size: return the number of items in the heap.\
> is-empty: return true if the heap is empty, false otherwise.\
> \
> Internal\
> increase-key or decrease-key: updating a key within a max- or min-heap, respectively\
> delete: delete an arbitrary node (followed by moving last node and sifting to maintain heap)\
> sift-up: move a node up in the tree, as long as needed; used to restore heap condition after insertion. Called "sift" because node moves up the tree until it reaches the correct level, as in a sieve.\
> sift-down: move a node down in the tree, similar to sift-up; used to restore heap condition after deletion or replacement.\
> \
> Create an outline of a Heap class.\
> The element type will be template T.\
> Just have it store a T * pointer; the memory location is provided at instantiation with a regular C array.\
> Make it a max heap.\
> Stub off the implementations to be filled in later within the class declaration.\
> Create a main() function that calls unit tests for each of the prescribed functions.\
> Have the main() accept a size argument to test the heap with; have the heap filled accordingly with random 64-bit values.\

[1]: https://en.wikipedia.org/wiki/Heap_(data_structure)#Operations
