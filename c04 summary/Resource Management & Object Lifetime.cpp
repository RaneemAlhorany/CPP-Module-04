//! Resource Management & Object Lifetime

/*
1. WHAT IS RESOURCE OWNERSHIP?

Resource Ownership means that an object is responsible for managing the lifetime of a resource.

In CPP04 Ex01:
- Dog owns a Brain object.
- Cat owns a Brain object.
- Each class is responsible for allocating and releasing its Brain.

Example:

class Dog
{
private:
    Brain* brain;
};

The pointer represents ownership of a dynamically allocated resource.

2. RESOURCE ALLOCATION

Dog::Dog() : brain(new Brain())
{
}

When a Dog is constructed:
- A Dog object is created.
- Its constructor allocates a Brain object using new.
- The brain pointer stores the address of that Brain.
- Dog becomes responsible for releasing that resource.

3. RESOURCE DESTRUCTION

Dog::~Dog()
{
    delete brain;
}

When Dog is destroyed:
- Its destructor is called.
- The Brain object is deleted.
- The Brain memory is released.
- The Dog object can finish its destruction safely.

4. POINTER LIFETIME VS POINTED OBJECT LIFETIME

A pointer and the object it points to are two different things.

Example:

Brain* brain = new Brain();

There are two separate entities:
- The pointer variable.
- The dynamically allocated Brain object.

Destroying the pointer does NOT automatically delete the pointed object.

If the pointer disappears without deleting the Brain:
- The Brain remains allocated.
- Its address may become inaccessible.
- The program has a memory leak.

Golden Rule:

Destroying a pointer is not the same as deleting the object it points to.

5. STACK VS HEAP

Stack allocation:

Dog dog1;

- Dog is created on the Stack.
- Its lifetime is managed automatically by its scope.
- Its destructor is called automatically when the scope ends.
- We must NOT use delete on this object.

Heap allocation:

Dog* dog2 = new Dog();

- Dog is created on the Heap.
- Its lifetime is managed manually.
- We must use delete dog2 when we are finished with it.

6. AN OBJECT CAN OWN A RESOURCE ON ANOTHER MEMORY REGION

Consider:

Dog dog1;

Inside its constructor:

Dog::Dog() : brain(new Brain())
{
}

Here:
- dog1 is created on the Stack.
- brain is a pointer member inside dog1.
- The Brain object is created on the Heap.

The object's memory location does not determine the memory location of its resources.

7. VIRTUAL DESTRUCTORS AND POLYMORPHIC DELETION

Consider:

Animal* animal = new Dog();

delete animal;

Animal must have a virtual destructor:

virtual ~Animal();

This ensures that deleting a derived object through a base-class pointer invokes the correct destruction sequence.

The order is:

1. Dog destructor.
2. Brain is deleted inside Dog destructor.
3. Animal destructor.

Without a virtual base destructor, deleting a derived object through a base pointer causes undefined behavior.

8. OWNERSHIP AND LIFETIME

Ownership answers:

Who is responsible for releasing the resource?

Lifetime answers:

When does the resource begin and end its existence?

In this exercise:
- Dog owns Brain.
- Cat owns Brain.
- Brain is allocated during construction.
- Brain is released during destruction.
- The Brain lifetime is managed through its owning object.

9. MEMORY LEAK

A memory leak occurs when dynamically allocated memory is not released and the program loses access to it.

Example:

Dog::~Dog()
{
    // Missing delete brain;
}

When Dog is destroyed:
- The pointer member disappears.
- The Brain object remains allocated.
- The program loses access to the Brain.
- A memory leak occurs.

Correct implementation:

Dog::~Dog()
{
    delete brain;
}

10. KEY TAKEAWAYS

- Ownership means responsibility for resource management.
- A pointer and its pointed object have separate lifetimes.
- Destroying a pointer does not automatically delete its resource.
- Stack objects are destroyed automatically when their scope ends.
- Heap objects require explicit resource management in this manual-memory approach.
- A Stack object can own a Heap resource.
- Constructors allocate resources.
- Destructors release owned resources.
- Virtual destructors are essential for safe polymorphic deletion.
- Every dynamically allocated resource must have a clear ownership and release strategy.
*/


