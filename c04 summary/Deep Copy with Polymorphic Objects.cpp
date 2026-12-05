/*
//! Concept 7: Deep Copy with Polymorphic Objects
//!
//! 1. Introduction
//!    Deep Copy means creating an independent copy of an object instead
//!    of copying only its memory address.
//!
//! 2. Why Do We Need It?
//!    When copying a base-class pointer, both pointers refer to the same
//!    object. This is called Shallow Copy and can cause ownership problems.
//!
//! 3. Core Idea
//!    In polymorphic code, objects are accessed through base-class
//!    pointers, but their actual types may be derived classes.
//!
//!    The virtual clone() function creates a new object while preserving
//!    its actual derived type.
//!
//! 4. Example
//!    AMateria* materia = new Ice();
//!    AMateria* copy = materia->clone();
//!
//!    The original pointer refers to the original Ice object.
//!    The copy pointer refers to a new, independent Ice object.
//!
//! 5. Shallow Copy vs Deep Copy
//!    Shallow Copy:
//!      - Copies the pointer address.
//!      - Both pointers refer to the same object.
//!
//!    Deep Copy:
//!      - Creates a new object.
//!      - Each object has independent memory.
//!      - Preserves the actual derived type through clone().
//!
//! 6. Relation to the Project
//!    In Character's copy constructor:
//!      inventory[i] = other.inventory[i]->clone();
//!
//!    Each occupied inventory slot receives an independent Materia
//!    of the same actual type.
//!
//!    The same principle is used in MateriaSource.
//!
//! 7. Common Mistakes
//!    - Copying the pointer instead of cloning the object.
//!    - Losing the actual derived type during copying.
//!    - Forgetting to handle empty inventory slots.
//!    - Sharing dynamically owned objects between copied instances.
//!
//! 8. Golden Idea
//!    Deep Copy with Polymorphic Objects creates an independent copy
//!    of the actual derived object through a base-class pointer,
//!    while preserving its real type.
//!
//! 9. Key Takeaways
//!    - Shallow Copy duplicates an address.
//!    - Deep Copy creates an independent object.
//!    - clone() preserves the dynamic type.
//!    - Each copied object can have independent ownership.
//!    - Polymorphic copying requires the correct derived implementation.
//```
*/