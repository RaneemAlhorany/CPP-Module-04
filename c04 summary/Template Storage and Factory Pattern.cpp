//! Concept 9: Template Storage and Factory Pattern
//!
//! 1. Introduction
//!    A Factory Pattern creates objects without requiring the caller
//!    to know the exact class being instantiated.
//!
//!    Template Storage allows an object to store and manage different
//!    types of objects through a common interface.
//!
//! 2. Why Do We Need It?
//!    We want to create objects by their type name, without directly
//!    constructing their derived classes every time.
//!
//!    This makes the code more flexible and reduces dependency
//!    on concrete classes.
//!
//! 3. Core Idea
//!    A factory stores prototypes of different object types.
//!
//!    When a requested type is found, the factory clones its
//!    stored prototype and returns a new independent object.
//!
//! 4. Example
//!    source.learnMateria(new Ice());
//!
//!    AMateria* materia = source.createMateria("ice");
//!
//!    The factory searches for the requested type.
//!    If it exists, it returns a cloned Ice object.
//!    If it does not exist, it returns 0.
//!
//! 5. Template Storage
//!    MateriaSource stores up to four AMateria pointers.
//!
//!    Each stored pointer refers to a prototype.
//!    The prototypes are used to create new Materia objects.
//!
//!    The source owns its stored prototypes.
//!
//! 6. Relation to the Project
//!    learnMateria():
//!      - Receives a Materia prototype.
//!      - Clones it into the source's storage.
//!
//!    createMateria():
//!      - Searches for a matching type.
//!      - Clones the matching prototype.
//!      - Returns the new object.
//!
//! 7. Common Mistakes
//!    - Returning the stored prototype directly.
//!    - Forgetting to clone the prototype.
//!    - Returning an invalid pointer for an unknown type.
//!    - Forgetting that the source owns its stored objects.
//!
//! 8. Golden Idea
//!    A Factory creates new polymorphic objects from stored
//!    prototypes, using a requested type instead of requiring
//!    direct construction of the concrete class.
//!
//! 9. Key Takeaways
//!    - A factory centralizes object creation.
//!    - Prototypes represent available object types.
//!    - clone() creates independent objects.
//!    - The factory hides concrete construction details.
//!    - Ownership of stored prototypes must be managed safely.

