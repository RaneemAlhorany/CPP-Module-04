//! Concept 10: Final Integration
//!
//! 1. Introduction
//!    Final Integration means connecting all project components
//!    so they work together as one complete system.
//!
//! 2. Why Do We Need It?
//!    Individual classes may work correctly on their own,
//!    but the project must also work correctly when combined.
//!
//!    Integration verifies that:
//!      - Interfaces are respected.
//!      - Objects interact correctly.
//!      - Ownership is consistent.
//!      - Polymorphism works across the system.
//!
//! 3. Core Idea
//!    Each class has a specific responsibility, while the complete
//!    program combines these responsibilities through interfaces.
//!
//!    The system should depend on abstractions rather than requiring
//!    every component to know the concrete implementation.
//!
//! 4. Example
//!    IMateriaSource* source = new MateriaSource();
//!    ICharacter* character = new Character("player");
//!
//!    source->learnMateria(new Ice());
//!
//!    AMateria* materia = source->createMateria("ice");
//!    character->equip(materia);
//!    character->use(0, *character);
//!
//!    Each component performs its own responsibility while interacting
//!    through the project's interfaces.
//!
//! 5. Object Ownership
//!    Every dynamically allocated object must have a clear owner.
//!
//!    MateriaSource owns its stored prototypes.
//!    Character owns its equipped Materia.
//!    Unequipped Materia is not deleted by Character.
//!    The caller must handle the dropped Materia.
//!
//! 6. Relation to the Project
//!    The final system combines:
//!      - Abstract classes and interfaces.
//!      - Polymorphic behavior.
//!      - clone() and deep copying.
//!      - Copy constructors and assignment operators.
//!      - Dynamic resource management.
//!      - Factory-based object creation.
//!
//! 7. Common Mistakes
//!    - Testing classes separately but not together.
//!    - Confusing ownership between objects.
//!    - Forgetting virtual destructors.
//!    - Sharing dynamically owned resources unintentionally.
//!    - Ignoring edge cases such as empty slots or unknown types.
//!
//! 8. Golden Idea
//!    A well-integrated object-oriented system combines independent
//!    responsibilities through clear interfaces, correct polymorphism,
//!    and consistent ownership rules.
//!
//! 9. Key Takeaways
//!    - Each class should have a clear responsibility.
//!    - Interfaces connect components without exposing implementation.
//!    - Polymorphism allows different derived objects to be used uniformly.
//!    - Ownership determines who releases dynamic resources.
//!    - Integration testing verifies the complete system.

