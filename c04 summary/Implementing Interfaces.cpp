/*
# //! 04 — Implementing Interfaces

## 1. What Does It Mean to Implement an Interface?

Implementing an Interface means that a concrete class provides the required implementations for the Pure Virtual Functions declared by the Interface.

Example:

```cpp
class IMateriaSource
{
public:
    virtual ~IMateriaSource() {}

    virtual void learnMateria(AMateria* m) = 0;
    virtual AMateria* createMateria(std::string const& type) = 0;
};
```

A concrete class implements this contract:

```cpp
class MateriaSource : public IMateriaSource
{
public:
    void learnMateria(AMateria* m);
    AMateria* createMateria(std::string const& type);
};
```

The derived class must implement every inherited Pure Virtual Function to become instantiable.

---

## 2. Interface vs Implementation

The Interface defines the required operations.

The concrete class defines how those operations work internally.

For example, `IMateriaSource` declares:

```cpp
virtual void learnMateria(AMateria* m) = 0;
```

But `MateriaSource` decides how to store learned Materias, how to manage its slots, and how to search for a requested type.

The Interface defines the contract, not the internal storage or algorithm.

---

## 3. Implementing All Pure Virtual Functions

A class that fails to implement an inherited Pure Virtual Function remains Abstract.

Example:

```cpp
class MateriaSource : public IMateriaSource
{
public:
    void learnMateria(AMateria* m);
};
```

Here, `createMateria()` has not been implemented.

Therefore, `MateriaSource` remains Abstract, and we cannot instantiate it.

A concrete class must implement all required functions with matching signatures.

---

## 4. Function Signatures and Overriding

The implementation must match the original function signature.

Interface:

```cpp
virtual void learnMateria(AMateria* m) = 0;
```

Incorrect implementation:

```cpp
void learnMateria(AMateria const* m);
```

The parameter types differ, so the second function does not override the original Pure Virtual Function.

The original function remains unimplemented.

**Previous Concept: Virtual Functions**

The `virtual` property is inherited. In C++98, we do not need to write `virtual` again in the derived class to override the function.

C++98 does not have the `override` keyword; it was introduced in C++11.

---

## 5. Working Through an Interface Pointer or Reference

Consider:

```cpp
IMateriaSource* source = new MateriaSource();
```

The pointer's static type is `IMateriaSource*`.

The object's dynamic type is `MateriaSource`.

When we call:

```cpp
source->learnMateria(&ice);
```

Virtual Dispatch selects:

```cpp
MateriaSource::learnMateria()
```

The Interface provides the access contract, while the actual object provides the implementation.

---

## 6. Programming to an Interface

Instead of depending on a specific concrete class:

```cpp
void prepareSource(MateriaSource& source);
```

We can depend on the Interface:

```cpp
void prepareSource(IMateriaSource& source);
```

Now the function can work with any concrete class that implements `IMateriaSource`.

For example:

```cpp
MateriaSource basic;
AdvancedMateriaSource advanced;

prepareSource(basic);
prepareSource(advanced);
```

The function does not need to know the internal implementation of either class.

This makes the code more flexible and easier to extend.

---

## 7. Extensibility and Replaceability

When code depends on an Interface:

- A new concrete implementation can be added.
- Existing code can work with the new implementation.
- The caller does not need to know the implementation details.
- One implementation can be replaced with another that satisfies the same contract.

This reduces dependency on specific concrete classes.

**Important:** The Interface does not automatically manage adding or removing objects from containers. It provides a common contract through which different implementations can be used.

---

## 8. Previous Concepts Connected to This Topic

**Previous Concept: Abstract Classes**

An Interface in C++98 is commonly represented by an Abstract Class.

**Previous Concept: Pure Virtual Functions**

Concrete classes must implement inherited Pure Virtual Functions.

**Previous Concept: Virtual Functions**

Virtual Dispatch selects the appropriate implementation at runtime.

**Previous Concept: Static Type vs Dynamic Type**

The pointer or reference may have a base Interface type while referring to a concrete derived object.

**Previous Concept: Inheritance**

Public inheritance allows a concrete class to implement the Interface contract.

---

## 9. Common Mistakes

- Assuming inheritance automatically implements the Interface.
- Forgetting to implement one of the Pure Virtual Functions.
- Changing a function signature and expecting it to override the original.
- Thinking the Interface defines the internal implementation.
- Making code depend unnecessarily on concrete classes.
- Assuming the Interface itself manages object storage or ownership.

---

## 10. Golden Idea

An Interface allows different concrete classes to provide different implementations while remaining accessible through a common contract.

Code that depends on the Interface can work with multiple implementations without knowing their internal details.

## Key Takeaways

- Implementing an Interface means fulfilling its contract.
- Every inherited Pure Virtual Function must be implemented for the class to become concrete.
- Function signatures must match for overriding.
- Interface pointers and references provide a common access point.
- Virtual Dispatch selects the implementation belonging to the actual object.
- Programming to an Interface reduces dependency on concrete classes.
- This design supports extensibility and replaceability.

*/