# CPP-Module-04
# CPP Module 04 — Subtype Polymorphism, Abstract Classes and Interfaces

## Introduction

CPP Module 04 introduces **subtype polymorphism** in C++: one base-class pointer or reference, many real behaviours chosen at runtime.

The module starts with an `Animal` hierarchy and `virtual` functions, adds dynamically owned resources (`Brain`) that must be deep-copied, turns `Animal` into an abstract class, and ends with the **Materia** system: interfaces, polymorphic copying with `clone()`, ownership rules and a factory of prototypes.

The main objective is to understand how a program can work with objects through their base type, how to manage the memory they own safely, and how to design contracts that new classes can plug into without changing existing code.

## Module Structure

| Exercise | Classes                                                          | Main Focus                                   |
| -------- | ---------------------------------------------------------------- | -------------------------------------------- |
| ex00     | `Animal`, `Dog`, `Cat`, `WrongAnimal`, `WrongCat`                | Virtual functions and dynamic binding        |
| ex01     | `Brain`, `Dog`, `Cat`                                            | Resource ownership and deep copy             |
| ex02     | `Animal` (abstract)                                              | Pure virtual functions and abstract classes  |
| ex03     | `AMateria`, `Ice`, `Cure`, `ICharacter`, `Character`, `IMateriaSource`, `MateriaSource` | Interfaces, `clone()`, ownership, factory |

## 📘 The Book: C04

All my notes for this module are collected in one bilingual book (Arabic + English). It follows the module exercise by exercise and explains every new concept from scratch, with working examples, real compiler output, summaries and exercises with answers.

**[Open the book (rendered)](https://htmlpreview.github.io/?https://github.com/RaneemAlhorany/CPP-Module-04/blob/main/C04.html)** · [Source file: `C04.html`](./C04.html)

> Tip: download `C04.html` and open it in any browser to read it offline.

| | |
|---|---|
| Chapters | 10 + glossary + quick reference |
| Code examples | 54, compiled with `-Wall -Wextra -Werror -std=c++98` |
| Exercises | 10, with answers |
| Languages | Arabic, English, or both (toggle at the top) |

**What's inside:**

1. **Polymorphism:** virtual functions, static vs dynamic type, dynamic binding, `WrongAnimal` / `WrongCat`, virtual destructors
2. **Resources and copying:** an object that owns a resource, shallow vs deep copy (with a real double-free crash), copy constructor and assignment with dynamic resources
3. **Abstract classes and interfaces:** pure virtual functions, abstract vs concrete classes, the forgotten-`const` trap, pure virtual functions with a body, interfaces and programming to an interface
4. **The Materia system:** `clone()` and polymorphic copying, slicing, ownership rules for every function, inventory management, `MateriaSource` as a factory of prototypes
5. **Final project:** the complete Materia system with its real output, checked with AddressSanitizer

> **Level 5 of the series.** Concepts already covered in earlier levels are not repeated; each chapter points back to them.
> Level 1, **C00**: [CPP_Module_00](https://github.com/RaneemAlhorany/CPP_Module_00) · [open it](https://htmlpreview.github.io/?https://github.com/RaneemAlhorany/CPP_Module_00/blob/main/C00.html)
> Level 2, **C01**: [CPP_Module_01](https://github.com/RaneemAlhorany/CPP_Module_01) · [open it](https://htmlpreview.github.io/?https://github.com/RaneemAlhorany/CPP_Module_01/blob/main/C01.html)
> Level 3, **C02**: [CPP_Module_02](https://github.com/RaneemAlhorany/CPP_Module_02) · [open it](https://htmlpreview.github.io/?https://github.com/RaneemAlhorany/CPP_Module_02/blob/main/C02.html)
> Level 4, **C03**: [CPP-Module-03](https://github.com/RaneemAlhorany/CPP-Module-03) · [open it](https://htmlpreview.github.io/?https://github.com/RaneemAlhorany/CPP-Module-03/blob/main/C03.html)

## 🗂 Project Structure

```text
CPP-Module-04/
│
├── c04/
│   ├── ex00/          # Polymorphism
│   ├── ex01/          # I don't want to set the world on fire (Brain)
│   ├── ex02/          # Abstract class
│   └── ex03/          # Interface & recap (Materia)
│
├── summary/           # my concept notes (.cpp files)
├── C04.html           # the book built from these notes
└── README.md
```

---

# Concept 01 — Virtual Functions and Subtype Polymorphism

**Exercise:** `ex00 — Polymorphism`

## 1. Introduction

Polymorphism means "one interface, many behaviours". A pointer of type `Animal*` can point to a `Dog` or a `Cat`, and calling `makeSound()` through it runs the sound of the real object.

## 2. Core Idea

```cpp
class Animal
{
public:
    virtual ~Animal();
    virtual void makeSound() const;
};

const Animal* j = new Dog();
j->makeSound();     // Dog::makeSound(), chosen at runtime
delete j;           // ~Dog(), then ~Animal()
```

| Term          | Meaning                                         |
| ------------- | ----------------------------------------------- |
| Static type   | The type written in code (`Animal*`)            |
| Dynamic type  | The real object's type at runtime (`Dog`)       |
| Static binding| Function chosen at compile time (non-virtual)   |
| Dynamic binding | Function chosen at runtime (`virtual`)        |

## 3. WrongAnimal / WrongCat

`WrongAnimal::makeSound()` is **not** `virtual`, so `WrongAnimal* w = new WrongCat(); w->makeSound();` prints the `WrongAnimal` sound. The only difference is one keyword.

## 4. Virtual Destructor

Deleting a derived object through a base pointer requires a `virtual` destructor in the base; otherwise only the base part is destroyed and the behaviour is undefined.

## 5. Key Takeaway

`virtual` makes the call depend on the real object, not on the pointer type. A polymorphic base always has a `virtual` destructor.

---

# Concept 02 — Ownership and Deep Copy

**Exercise:** `ex01 — Brain`

## 1. Introduction

`Dog` and `Cat` now own a `Brain*` created with `new`. The constructor acquires it and the destructor releases it.

## 2. Shallow vs Deep Copy

| Copy     | What is copied           | Result                                   |
| -------- | ------------------------ | ---------------------------------------- |
| Shallow  | The pointer (address)    | Two objects share one Brain, double free |
| Deep     | The Brain itself         | Each object owns its own Brain           |

```cpp
Dog::Dog(const Dog& other) : Animal(other), brain(new Brain(*other.brain)) {}

Dog& Dog::operator=(const Dog& other)
{
    if (this != &other)
    {
        Animal::operator=(other);
        *brain = *other.brain;      // copy the contents, not the pointer
    }
    return *this;
}

Dog::~Dog() { delete brain; }
```

## 3. Key Takeaway

If a class owns a resource, the copy constructor, the assignment operator and the destructor must all handle it (Rule of Three).

---

# Concept 03 — Abstract Classes

**Exercise:** `ex02 — Abstract class`

## 1. Introduction

There is no "generic animal" sound, so `Animal` should not be instantiable.

## 2. Core Idea

```cpp
class Animal
{
public:
    virtual ~Animal();
    virtual void makeSound() const = 0;   // pure virtual
};

Animal a;                 // error: abstract type
Animal* p = new Dog();    // fine
```

- A class with at least one unimplemented pure virtual function is **abstract**.
- A derived class becomes **concrete** only after implementing every pure virtual function.
- The signature must match exactly: a missing `const` creates a new function and leaves the class abstract.

## 3. Key Takeaway

An abstract class is a contract: the base defines **what**, each concrete class defines **how**.

---

# Concept 04 — Interfaces, clone() and Ownership

**Exercise:** `ex03 — Interface & recap`

## 1. Interfaces

C++98 has no `interface` keyword. An interface is an abstract class with only pure virtual functions, no data, and a `virtual` destructor (`ICharacter`, `IMateriaSource`).

## 2. Polymorphic Copying

Constructors are not virtual, so `clone()` copies an object through a base pointer with its real type:

```cpp
AMateria* Ice::clone() const { return new Ice(*this); }
```

Passing a derived object by value to a base parameter **slices** it; polymorphism only works through pointers and references.

## 3. Ownership Rules

| Function          | Ownership afterwards                                  |
| ----------------- | ----------------------------------------------------- |
| `learnMateria(m)` | Source keeps a clone; caller still owns `m`           |
| `createMateria()` | Caller owns the new object (or gets `0`)              |
| `equip(m)`        | Character owns it if a slot was free                  |
| `unequip(i)`      | Not deleted; the address must be kept somewhere       |
| Destructors       | Delete everything they own                            |

## 4. Inventory

- 4 slots initialized to `NULL`.
- `equip` fills the first empty slot and does nothing when full.
- `use` / `unequip` check the index first, then `NULL`.
- Copy and assignment are deep, using `clone()`.

## 5. Factory of Prototypes

`MateriaSource` stores learned prototypes and returns `clone()` of the one whose type matches. Adding a new Materia type needs no change to the factory.

## 6. Key Takeaway

Program to an interface, and at every pointer ask one question: **who will delete this object?**

---

# Final Module Summary

| Exercise | Main Concept           | Essential Understanding                                   |
| -------- | ---------------------- | --------------------------------------------------------- |
| ex00     | Virtual functions      | Behaviour chosen by the real object at runtime            |
| ex01     | Ownership & deep copy  | Each object owns and copies its own resources             |
| ex02     | Abstract classes       | Forbid objects of a general idea; enforce a contract      |
| ex03     | Interfaces & clone()   | Polymorphic copying, clear ownership, factory of prototypes |

## Golden Idea

**Polymorphism lets code depend on contracts instead of concrete types, and clear ownership rules make it safe to use them with dynamic memory.**

## Compilation and Testing

```bash
c++ -Wall -Wextra -Werror -std=c++98 *.cpp -o program
./program
```

Check for leaks and invalid frees:

```bash
c++ -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g *.cpp -o program
./program
```

Verify:

- Correct sounds through base pointers, and the `WrongCat` difference.
- Constructor and destructor order, including through base pointers.
- Deep copies: modifying a copy's Brain does not change the original.
- `Animal` cannot be instantiated after ex02.
- Materia use messages, unknown types returning `0`, full inventory, invalid indexes.
- No leaks and no double frees.

**End of CPP Module 04 Notes**
