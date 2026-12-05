//! Copy Assignment with Dynamic Resources

/*
1. WHAT IS COPY ASSIGNMENT?

Copy Assignment copies the data of an existing object into another existing object.

Example:

Dog dog1;
Dog dog2;

dog2 = dog1;

Here:
- dog1 is the source object.
- dog2 is the destination object.
- dog2 already exists before the assignment.
- The assignment operator copies dog1's data into dog2.

2. COPY CONSTRUCTOR VS COPY ASSIGNMENT

Copy Constructor:

Dog dog2(dog1);

- Creates a new Dog object.
- Initializes its inherited Animal part.
- Allocates a new Brain.
- Copies the contents of dog1's Brain into the new Brain.

Copy Assignment:

Dog dog2;
dog2 = dog1;

- dog2 already exists.
- Its Brain has already been allocated by its constructor.
- Copies the contents of dog1's Brain into dog2's existing Brain.
- Does not need to allocate another Brain.

3. POINTER VS OBJECT

Consider:

Brain* brain;
Brain* otherBrain;

brain and otherBrain are pointers.
They hold memory addresses.

*brain and *otherBrain refer to the actual Brain objects.

Pointer assignment:

brain = otherBrain;

Copies the address only.
Both pointers refer to the same Brain object.

Object assignment:

*brain = *otherBrain;

Copies the Brain object's contents using Brain's Copy Assignment Operator.
The destination Brain keeps its existing memory address.

4. WHY NOT COPY THE POINTER?

Incorrect:

brain = other.brain;

This causes shallow copying:
- Both Dogs point to the same Brain.
- The destination's previous Brain becomes unreachable.
- Its memory is leaked.
- Both Dogs may attempt to delete the same Brain.
- This can cause double deletion and undefined behavior.

Correct:

*brain = *other.brain;

This performs deep copying:
- Each Dog keeps its own Brain.
- The destination Brain receives the source Brain's contents.
- Both objects retain independent ownership.

5. WHY NOT USE NEW BRAIN()?

Inside Copy Assignment, the destination already owns a Brain.

Using:

brain = new Brain();

would replace the existing pointer address.
The old Brain would become unreachable without being deleted, causing a memory leak.

Therefore, we assign the contents to the existing object instead.

6. SELF-ASSIGNMENT CHECK

Example:

dog1 = dog1;

The source and destination are the same object.

We use:

if (this != &other)

This checks whether the current object's address differs from the source object's address.

It prevents unnecessary self-assignment and protects resource-management operations from unsafe self-copying.

7. ASSIGNING THE INHERITED PART

In Dog:

Animal::operator=(other);

Copies the inherited Animal data, such as type.

Then:

*brain = *other.brain;

Copies the Dog-specific Brain contents.

Both parts must be handled because Dog contains inherited data and its own dynamically allocated resource.

8. COMPLETE IMPLEMENTATION

Dog& Dog::operator=(const Dog& other)
{
    if (this != &other)
    {
        Animal::operator=(other);
        *brain = *other.brain;
    }
    return *this;
}

Explanation:
- Check for self-assignment.
- Assign the inherited Animal part.
- Copy the Brain contents into the existing Brain.
- Return the current object by reference.

9. KEY TAKEAWAYS

- Copy Constructor creates a new object.
- Copy Assignment modifies an existing object.
- Copy Constructor allocates a new Brain for the new Dog.
- Copy Assignment reuses the destination's existing Brain.
- Assigning pointers copies addresses, not the pointed-to data.
- Dereferencing pointers allows us to assign the actual objects.
- Deep copying preserves independent ownership.
- Self-assignment checks prevent unnecessary or unsafe operations.
*/

//! Concept 8: Copy Assignment with Dynamic Resources
//!
//! 1. Introduction
//!    Copy Assignment allows an existing object to receive the state
//!    of another object through the assignment operator (=).
//!
//! 2. Why Do We Need It?
//!    When a class owns dynamically allocated memory, copying its
//!    pointers directly can cause two objects to share the same memory.
//!
//!    This may lead to:
//!      - Shared ownership.
//!      - Memory leaks.
//!      - Double deletion.
//!      - Dangling pointers.
//!
//! 3. Core Idea
//!    A correct copy assignment operator must:
//!      - Handle self-assignment.
//!      - Release the object's currently owned resources.
//!      - Create independent copies of the new resources.
//!      - Preserve the object's valid state.
//!
//! 4. Example
//!    Character& Character::operator=(Character const& other)
//!    {
//!        if (this != &other)
//!        {
//!            // Release current resources.
//!            // Copy the new state.
//!        }
//!        return *this;
//!    }
//!
//!    The returned *this allows chained assignments:
//!      a = b = c;
//!
//! 5. Self-Assignment
//!    Self-assignment happens when an object is assigned to itself:
//!      character = character;
//!
//!    The check:
//!      if (this != &other)
//!
//!    prevents the object from deleting its resources before
//!    attempting to copy them from itself.
//!
//! 6. Relation to the Project
//!    In Character's copy assignment:
//!      - Existing Materia objects must be deleted.
//!      - Each Materia from the source must be cloned.
//!      - Empty inventory slots must remain empty.
//!      - The name must be copied correctly.
//!
//!    The destination must own its own independent inventory.
//!
//! 7. Common Mistakes
//!    - Copying raw pointers directly.
//!    - Forgetting to delete previously owned resources.
//!    - Ignoring self-assignment.
//!    - Returning by value instead of reference.
//!    - Forgetting to return *this.
//!
//! 8. Golden Idea
//!    Copy Assignment replaces an object's current state with an
//!    independent copy of another object's state, while managing
//!    its previously owned resources safely.
//!
//! 9. Key Takeaways
//!    - Copy assignment affects an existing object.
//!    - Dynamic resources require explicit ownership management.
//!    - Self-assignment must be handled safely.
//!    - Deep copying prevents shared ownership of copied resources.
//!    - Returning Character& supports chained assignment.
//```
