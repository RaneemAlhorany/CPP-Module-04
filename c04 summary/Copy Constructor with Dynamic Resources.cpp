//! Copy Constructor with Dynamic Resources

/*
============================================================
1. INTRODUCTION
============================================================

A Copy Constructor creates a new object using an existing object of the same class.

When a class contains pointers to dynamically allocated resources, copying becomes more complicated.

We must ensure that:
- The new object receives the correct data.
- Dynamically allocated resources are copied independently.
- The new object does not share an owned resource with the original object.
- Inherited data is also copied correctly.

In CPP04/ex01, Dog and Cat contain a private Brain pointer:

Brain* brain;

Therefore, their Copy Constructors must create a new Brain object and copy the original Brain's contents into it.

This is how we achieve Deep Copy.
*/

/*
============================================================
2. DEFAULT CONSTRUCTOR VS COPY CONSTRUCTOR
============================================================

A) DEFAULT CONSTRUCTOR

Creates a new object without receiving another object to copy.

Example:

Brain original;
Brain copy;

Both objects are independently created using the Default Constructor.

B) COPY CONSTRUCTOR

Creates a new object using an existing object of the same class.

Example:

Brain original;
Brain copy(original);

The second object is created using the Copy Constructor.

The Copy Constructor receives the original object, usually through a const reference:

Brain::Brain(const Brain& other);

IMPORTANT:

The type of constructor called depends on how the object is initialized and the arguments passed to it.
*/

/*
============================================================
3. POINTER VS OBJECT
============================================================

Consider:

Brain* ptr = new Brain();

There are two important expressions:

A) ptr

- Data Type: Brain*
- Gives us the memory address stored in the pointer.
- Refers to the location of the Brain object.

B) *ptr

- Data Type: Brain
- Dereferences the pointer.
- Gives us access to the actual Brain object stored at that address.

IMPORTANT:

A pointer and the object it points to are not the same thing.

ptr  -> Address of the object.
*ptr -> The object itself.
*/

/*
============================================================
4. UNDERSTANDING DEREFERENCE
============================================================

Consider:

Brain* brain1 = new Brain();

brain1 gives us the address of the Brain object.

*brain1 gives us access to the actual Brain object.

This distinction is essential when passing an existing object to another constructor.

Example:

Brain* brain2 = new Brain(*brain1);

Here:

- brain1 gives us the address.
- *brain1 gives us the actual object.
- The actual object is passed to the Brain Copy Constructor.

We are passing an object to copy, not copying the pointer address.
*/

/*
============================================================
5. CREATING A DYNAMIC COPY
============================================================

Consider:

Brain* original = new Brain();
Brain* copy = new Brain(*original);

What happens?

1. original points to an existing Brain object.
2. *original accesses that Brain object.
3. new allocates memory for another Brain object.
4. The Brain Copy Constructor is called.
5. The contents of the original Brain are copied into the new Brain.
6. copy stores the address of the newly created Brain.

Memory representation:

original -----> Brain A

copy ---------> Brain B

Brain A and Brain B are separate objects.

Their contents can initially be identical, but they occupy independent memory locations.

IMPORTANT:

new determines where the new object is allocated.

The arguments passed to the constructor determine which constructor is called.
*/

/*
============================================================
6. DEFAULT CONSTRUCTOR VS COPY CONSTRUCTOR WITH NEW
============================================================

Example A:

Brain* brain1 = new Brain();

The Default Constructor is called because no existing object is passed.

Example B:

Brain* brain2 = new Brain(*brain1);

The Copy Constructor is called because an existing Brain object is passed.

Comparison:

new Brain()
    -> Default Constructor

new Brain(*brain1)
    -> Copy Constructor

IMPORTANT:

Using new does not automatically mean that the Default Constructor will be called.

The constructor depends on the arguments passed.
*/

/*
============================================================
7. COPY CONSTRUCTOR IN CPP04/ex01
============================================================

Dog contains:

private:
    Brain* brain;

Its Copy Constructor:

Dog::Dog(const Dog& other)
    : Animal(other), brain(new Brain(*other.brain))
{
}

Let's understand the initialization list.

A) Animal(other)

Calls the Copy Constructor of Animal.

It copies the inherited part of Dog.

In our implementation, Animal contains:

protected:
    std::string type;

Therefore, Animal(other) copies the type from the original object.

B) brain(new Brain(*other.brain))

This creates a new Brain object in dynamic memory.

- other.brain accesses the original Brain pointer.
- *other.brain accesses the original Brain object.
- new Brain(...) creates a new Brain object.
- Brain's Copy Constructor copies the original Brain's contents.

The new Dog receives its own independent Brain.

IMPORTANT:

The Dog Copy Constructor must copy both:
1. The inherited Animal part.
2. The Dog-specific Brain resource.
*/

/*
============================================================
8. UNDERSTANDING THE COMPLETE COPY
============================================================

Consider:

Dog dog1;
Dog dog2(dog1);

The original object:

dog1
 |
 +----> type = "Dog"
 |
 +----> Brain A
          |
          +----> ideas[100]

The copied object:

dog2
 |
 +----> type = "Dog"
 |
 +----> Brain B
          |
          +----> ideas[100]

What happened?

1. Animal(other) copied the inherited Animal data.
2. new Brain(*other.brain) created a new Brain.
3. Brain's Copy Constructor copied the ideas.
4. dog2 received its own independent Brain.

Both Dogs have equivalent initial data, but they own separate Brain objects.
*/

/*
============================================================
9. WHY DO WE NEED ANIMAL(other)?
============================================================

Dog inherits from Animal.

Animal contains:

protected:
    std::string type;

Dog contains:

private:
    Brain* brain;

When copying a Dog, we must copy both parts.

Animal(other):

Copies the inherited Animal data, including type.

new Brain(*other.brain):

Creates and copies the Dog-specific Brain resource.

If we only copied Brain, the inherited Animal data would not be copied from the original Dog.

Therefore, both parts are necessary for a complete copy.
*/

/*
============================================================
10. TESTING DEEP COPY
============================================================

Consider:

Dog dog1;
dog1.setIdea(0, "Original idea");

Dog dog2(dog1);

dog2.setIdea(0, "Modified idea");

Expected result:

dog1.getIdea(0) -> "Original idea"
dog2.getIdea(0) -> "Modified idea"

The original Dog's idea remains unchanged.

This demonstrates that both Dogs have independent Brain objects.

The same principle applies to Cat.

Another useful test is destroying the copied object and checking that the original object remains usable.

These tests help verify that the copy does not share the original object's owned Brain.
*/

/*
============================================================
11. COMMON MISTAKES
============================================================

1. CONFUSING POINTER WITH OBJECT

ptr and *ptr are different expressions.

ptr gives the address.
*ptr accesses the object.

2. COPYING ONLY THE POINTER

Copying the pointer address does not create a new resource.

It can cause two objects to share the same owned resource.

3. THINKING NEW ALWAYS CALLS DEFAULT CONSTRUCTOR

new Brain() calls the Default Constructor.

new Brain(*other.brain) calls the Copy Constructor.

4. FORGETTING THE BASE CLASS COPY

When copying a derived object, its inherited data must also be copied correctly.

5. CONFUSING ALLOCATION WITH COPYING

new allocates memory for a new object.

The Copy Constructor copies data from an existing object.

These are related operations, but they are not the same operation.
*/

/*
============================================================
12. RELATIONSHIP WITH PREVIOUS CONCEPTS
============================================================

A) DEEP COPY VS SHALLOW COPY

Deep Copy ensures that the copied object receives its own independent resource.

B) DYNAMIC MEMORY OWNERSHIP

The copied Dog owns the new Brain object and is responsible for releasing it.

C) OBJECT LIFETIME

The new Brain has its own lifetime, managed by its owning Dog.

D) CONSTRUCTOR AND DESTRUCTOR

The Copy Constructor creates the independent resource.

The Destructor releases that resource when the Dog is destroyed.
*/

/*
============================================================
13. KEY TAKEAWAYS
============================================================

1. A Copy Constructor creates a new object using an existing object.

2. A Default Constructor creates an object without copying another object.

3. A pointer stores a memory address.

4. Dereferencing a pointer with * gives access to the object it points to.

5. new Brain() calls the Default Constructor.

6. new Brain(*other.brain) calls the Brain Copy Constructor.

7. new determines dynamic allocation, while the passed arguments determine the constructor being called.

8. A derived class Copy Constructor must correctly copy its inherited data.

9. Animal(other) copies the inherited Animal part.

10. new Brain(*other.brain) creates and copies an independent Brain resource.

11. Deep Copy ensures that the original and copied objects do not share the same owned Brain.

12. Each copied object becomes responsible for managing and releasing its own resource.
*/



