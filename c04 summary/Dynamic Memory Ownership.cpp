//! Dynamic Memory Ownership

/*
============================================================
1. INTRODUCTION
============================================================

Dynamic Memory Ownership describes the responsibility an object has for 
managing the lifetime of a dynamically allocated resource.

In CPP04/ex01, Dog and Cat each own a Brain object through a private Brain pointer.

The object that owns a resource is responsible for managing it and ensuring that it 
is properly released when it is no longer needed.

Main concepts:
- Object Lifetime
- Dynamic Memory Allocation
- Memory Ownership
- Memory Leak
- Constructor and Destructor relationship
- Stack vs Heap
- Resource Management
*/

/*
============================================================
2. UNDERSTANDING THROUGH A GAME
============================================================

Imagine that every character in a game has its own inventory bag.

- Each character creates its own bag.
- Each character owns its own bag.
- Each character is responsible for managing its bag.
- When a character leaves the game, its bag must be released.

If Character A leaves the game, Character B's bag must remain untouched.

The same idea applies to Dog and Cat:

Each Dog or Cat owns its own Brain object.

A Dog must release its own Brain, not another Dog's Brain.
*/

/*
============================================================
3. OBJECT LIFETIME
============================================================

Every object has a lifetime.

An object's lifetime begins when it is created and ends when it is destroyed.

For example:

Dog dog1;

The object's lifetime:
1. Dog constructor is called.
2. The object exists and can be used.
3. Its scope ends.
4. Dog destructor is called.
5. The object is destroyed.

Object Lifetime means the period during which an object exists and can be used.
*/

/*
============================================================
4. DYNAMIC MEMORY ALLOCATION
============================================================

Dynamic Memory Allocation allows us to create objects in dynamic memory using new.

Example:

Dog* dog = new Dog();

What happens?

1. new allocates memory for a Dog object.
2. The Dog constructor is called.
3. A pointer containing the object's address is returned.
4. The pointer stores that address.

The object exists in dynamic memory (Heap).

IMPORTANT:

The pointer and the object are two different things.

- The pointer may have a local lifetime.
- The dynamically allocated object remains alive until it is explicitly destroyed.

When we use new, we must ensure that the allocated object is eventually 
released with delete, unless ownership is transferred to another responsible manager.

*/

/*
============================================================
5. MEMORY OWNERSHIP
============================================================

Memory Ownership means responsibility for managing a resource's lifetime.

In CPP04/ex01:

Dog has a private Brain pointer:

private:
    Brain* brain;

The Dog object owns the Brain object that this pointer refers to.

The Dog is responsible for:
- Creating its Brain.
- Keeping track of its Brain.
- Releasing its Brain when it is destroyed.

The same applies to Cat.

IMPORTANT DISTINCTION:

Having a pointer does not automatically mean owning the resource.

Ownership means being responsible for managing and releasing that resource.
*/

/*
============================================================
6. ALLOCATION AND RELEASE
============================================================

A resource must be allocated and released correctly.

A) ALLOCATION IN THE CONSTRUCTOR

Dog::Dog() : Animal(), brain(new Brain())
{
    type = "Dog";
}

Explanation:

- new Brain() creates a Brain object in dynamic memory.
- The returned address is stored in brain.
- Dog now owns this Brain object.

B) RELEASE IN THE DESTRUCTOR

Dog::~Dog()
{
    delete brain;
}

Explanation:

- delete releases the dynamically allocated Brain object.
- The Brain destructor is called.
- Its allocated memory is released.

RELATIONSHIP:

brain(new Brain());  -> Allocate the resource.
delete brain;        -> Release the resource.

Every dynamically allocated resource owned by an object must be properly released.
*/

/*
============================================================
7. STACK VS HEAP
============================================================

A) STACK ALLOCATION

Example:

{
    Dog dog1;
    Dog dog2;
}

What happens?

1. dog1 is constructed.
2. dog2 is constructed.
3. The scope ends.
4. dog2 is destroyed.
5. dog1 is destroyed.

Objects created directly in this scope are automatically destroyed when their lifetime ends.

We do not write delete for these objects.

B) DYNAMIC ALLOCATION (HEAP)

Example:

{
    Dog* dog = new Dog();
}

What happens when the scope ends?

1. The local pointer dog goes out of scope.
2. The dynamically allocated Dog object is NOT destroyed.
3. Its Brain is NOT released.
4. The allocation becomes unreachable if no other pointer holds its address.

This causes a Memory Leak.

Correct version:

{
    Dog* dog = new Dog();
    delete dog;
}

Now the Dog object is explicitly destroyed.

Its destructor releases its Brain.

MAIN DIFFERENCE:

Stack object:
- Automatically destroyed when its scope ends.

Dynamically allocated object:
- Must be explicitly destroyed with delete.
*/

/*
============================================================
8. CONSTRUCTOR AND DESTRUCTOR RELATIONSHIP
============================================================

The constructor and destructor work together to manage a resource's lifetime.

Example:

Dog::Dog() : Animal(), brain(new Brain())
{
    type = "Dog";
}

Dog::~Dog()
{
    delete brain;
}

The sequence is:

1. Dog constructor starts.
2. Brain is dynamically allocated.
3. Dog owns the Brain.
4. Dog is used.
5. Dog destructor starts.
6. Brain is released.
7. Dog destruction continues.

The constructor acquires the resource.
The destructor releases the resource.

This is a fundamental resource-management pattern.
*/

/*
============================================================
9. INDEPENDENT OWNERSHIP
============================================================

Each Dog owns its own Brain.

Example:

Dog* dog1 = new Dog();
Dog* dog2 = new Dog();

Memory representation:

dog1 ---> Dog 1 ---> Brain A

dog2 ---> Dog 2 ---> Brain B

Brain A and Brain B are separate objects.

When we execute:

delete dog1;

Only Dog 1 and Brain A are destroyed.

Dog 2 and Brain B remain alive.

Each object is responsible for its own resource.

This independence is important because one object must not release another object's resource.
*/

/*
============================================================
10. DESTRUCTION AT THE END OF A SCOPE
============================================================

Example:

Dog dog1;

{
    Dog dog2(dog1);
}

// End of inner scope

What happens?

1. dog2 is destroyed when the inner scope ends.
2. Dog 2's destructor releases its Brain.
3. dog1 remains alive.
4. When the outer scope ends, dog1 is destroyed.
5. Dog 1's destructor releases its Brain.

The destruction of one object does not destroy another independent object.

IMPORTANT:

The lifetime of each object is managed independently.
*/

/*
============================================================
11. MEMORY LEAK
============================================================

A Memory Leak happens when dynamically allocated memory is no longer 
reachable or cannot be properly released because the program loses track of the allocation.

Example:

{
    Dog* dog = new Dog();
}

What happens?

1. A Dog object is allocated using new.
2. The pointer dog stores its address.
3. The scope ends.
4. The local pointer disappears.
5. The Dog object remains allocated.
6. Its Brain also remains allocated.
7. The program has lost its access to the Dog object.

This causes a Memory Leak.

CORRECT VERSION:

{
    Dog* dog = new Dog();
    delete dog;
}

The Dog destructor is called and releases its Brain.

IMPORTANT:

Forgetting delete for an owned dynamic resource can cause a Memory Leak.
*/

/*
============================================================
12. POLYMORPHIC DELETION AND OWNERSHIP
============================================================

In CPP04/ex01, we create an array of Animal pointers:

Animal* animals[10];

Some elements point to Dog objects and others point to Cat objects.

Example:

animals[0] = new Dog();
animals[5] = new Cat();

We can delete them through their base-class pointers:

delete animals[0];
delete animals[5];

Because Animal has a virtual destructor:

virtual ~Animal();

Deleting a derived object through an Animal pointer invokes the correct destructor chain.

For a Dog:

1. Dog destructor is called.
2. Dog releases its Brain.
3. Animal destructor is called.

For a Cat:

1. Cat destructor is called.
2. Cat releases its Brain.
3. Animal destructor is called.

This is why the virtual destructor is essential for correct resource cleanup 
when deleting derived objects through base-class pointers.


*/

/*
============================================================
13. RELATIONSHIP WITH DEEP COPY
============================================================

Deep Copy and Memory Ownership work together.

Example:

Dog dog1;
Dog dog2(dog1);

With Deep Copy:

- dog1 owns Brain A.
- dog2 owns Brain B.
- Brain A and Brain B are independent.

When dog2 is destroyed:
- Its destructor releases Brain B.
- Brain A remains untouched.

When dog1 is destroyed:
- Its destructor releases Brain A.

Each copied object must own and manage its own independent resource.

Deep Copy prevents multiple objects from incorrectly sharing the same owned resource.
*/

/*
============================================================
14. COMMON MISTAKES
============================================================

1. FORGETTING DELETE

Allocating with new but never releasing the resource can cause a Memory Leak.

2. CONFUSING POINTER LIFETIME WITH OBJECT LIFETIME

A local pointer can disappear while the dynamically allocated object remains alive.

3. ASSUMING ALL OBJECTS NEED MANUAL DELETE

Stack objects are automatically destroyed when their scope ends.

4. DELETING ANOTHER OBJECT'S RESOURCE

Each independently owning object must release only its own resource.

5. FORGETTING RESOURCE CLEANUP IN THE DESTRUCTOR

If Dog or Cat does not delete its Brain, the Brain allocation remains in memory.

6. FORGETTING THE VIRTUAL BASE DESTRUCTOR

Deleting a derived object through a base pointer without a virtual base 
destructor causes undefined behavior and prevents reliable derived-resource cleanup.

*/

/*
============================================================
15. KEY TAKEAWAYS
============================================================

1. Every object has a lifetime that begins with construction and ends with destruction.

2. new allocates an object in dynamic memory.

3. delete destroys the dynamically allocated object and releases its memory.

4. A pointer and the object it points to have separate lifetimes.

5. Memory Ownership means responsibility for managing and releasing a resource.

6. An object that owns a resource must ensure that the resource is released correctly.

7. Stack objects are automatically destroyed when their scope ends.

8. Dynamically allocated objects require explicit deletion or another responsible ownership mechanism.

9. The constructor allocates the resource, and the destructor releases it.

10. Deep Copy gives each copied object its own independent resource.

11. A virtual destructor ensures correct destruction when deleting derived objects 
through base-class pointers.

12. Forgetting to release owned dynamic memory can cause a Memory Leak.

*/
