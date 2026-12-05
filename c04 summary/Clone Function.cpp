/*
# //! 01 — Clone Function

## 1. What Is `clone()`?

The `clone()` function creates a new object that is a copy of the object that calls it.

In CPP04 Ex03, `clone()` is declared inside the abstract class `AMateria`:

```cpp
virtual AMateria* clone() const = 0;
```

This declaration makes `clone()` a **pure virtual function**.

Every concrete Materia class must implement its own cloning behavior.

---

## 2. Why Do We Need `clone()`?

We need to create copies of objects without knowing their exact derived type.

For example, a `MateriaSource` stores objects through pointers of type:

```cpp
AMateria*
```

The source may store an `Ice`, a `Cure`, or another future Materia type.

If the source had to know how to copy every possible derived class, its code would need to be modified whenever a new Materia type was introduced.

The `clone()` function solves this problem by allowing each object to define how it creates a copy of itself.

---

## 3. The Core Idea

Each concrete class implements `clone()` using its own copy constructor.

### Ice

```cpp
AMateria* Ice::clone() const
{
    return new Ice(*this);
}
```

### Cure

```cpp
AMateria* Cure::clone() const
{
    return new Cure(*this);
}
```

The expression:

```cpp
new Ice(*this);
```

creates a new `Ice` object by calling the `Ice` copy constructor.

The expression:

```cpp
new Cure(*this);
```

creates a new `Cure` object by calling the `Cure` copy constructor.

Both functions return the new object through an `AMateria*` pointer.

---

## 4. Virtual Dispatch and Dynamic Type

Consider:

```cpp
AMateria* materia = new Ice();

AMateria* copy = materia->clone();
```

The pointer's **static type** is:

```cpp
AMateria*
```

The object's **dynamic type** is:

```cpp
Ice
```

Because `clone()` is virtual, C++ selects the implementation belonging to the object's dynamic type.

Therefore:

```cpp
materia->clone();
```

calls:

```cpp
Ice::clone()
```

and creates a new `Ice` object.

This is an example of **runtime polymorphism**.

---

## 5. Encapsulation and Responsibility

The base class defines the cloning contract:

```cpp
virtual AMateria* clone() const = 0;
```

The derived class defines the actual cloning implementation.

Each concrete object is responsible for knowing how to create a copy of its own type.

This follows the idea:

> Each object knows how to create a copy of itself.

The caller does not need to know the internal details of the derived class.

---

## 6. The Important Distinction

`clone()` does not copy the pointer itself.

It creates a **new object**.

For example:

```cpp
AMateria* original = new Ice();
AMateria* copy = original->clone();
```

After cloning:

- `original` points to the original `Ice` object.
- `copy` points to a different `Ice` object.
- Both objects have the same dynamic type.
- Both objects are independent objects in memory.

The caller is responsible for managing the returned pointer and eventually deleting the cloned object.

---

## 7. Common Mistakes

- Returning `this` instead of creating a new object.
- Creating an `AMateria` object directly, even though it is abstract.
- Returning a copy of the base class instead of the actual derived type.
- Forgetting that `clone()` returns a dynamically allocated object.
- Assuming that calling a virtual function through a base pointer means the base implementation will always run.

---

## 8. Previous Concepts Connected to This Topic

**Previous Concept: Inheritance**

`Ice` and `Cure` inherit from `AMateria`.

**Previous Concept: Virtual Functions**

The `virtual` keyword allows the correct derived implementation to be selected at runtime.

**Previous Concept: Abstract Classes**

`AMateria` cannot be instantiated directly because `clone()` is pure virtual.

**Previous Concept: Copy Constructors**

The derived `clone()` implementation uses the class's copy constructor to create the new object.

---

## 9. Golden Idea

`clone()` allows an object to create a new copy of itself while preserving its actual dynamic type.

The caller only needs to know that it is working with an `AMateria*`.

The object itself determines how the copy is created.

---

## 10. Key Takeaways

- `clone()` is a pure virtual function in `AMateria`.
- Every concrete Materia class implements its own `clone()`.
- The implementation uses the derived class's copy constructor.
- Virtual dispatch selects the correct implementation according to the dynamic type.
- `clone()` creates a new object, not a new pointer to the same object.
- The returned object must be managed by the caller.
- This design supports polymorphic copying and makes the system easier to extend.

*/