
//! 02 — Polymorphic Copying
/*

## 1. What Is Polymorphic Copying?

Polymorphic Copying is the process of creating a new object while preserving its actual derived type, even when we access it through a base-class pointer.

For example:

```cpp
AMateria* original = new Ice();
AMateria* copy = original->clone();
```

Although both pointers have the static type `AMateria*`, both objects have the dynamic type `Ice`.

The important point is that `copy` refers to a new `Ice` object, not the original one.

---

## 2. Pointer Copying vs Object Copying

Consider:

```cpp
AMateria* original = new Ice();
AMateria* copy = original;
```

This does not create a new object.

It only copies the pointer address.

As a result:

- Both pointers refer to the same object.
- There is only one actual `Ice` object.
- Deleting the object through one pointer leaves the other pointer dangling.

This is commonly called **Pointer Copying** or a shallow copy of the pointer.

### Visual Representation

```text
original ──┐
           ├──> Ice Object
copy ──────┘
```

Both pointers refer to the same memory location.

---

## 3. Shallow Copy vs Deep Copy

### Shallow Copy

A shallow copy duplicates references or pointer values instead of creating independent copies of the resources they refer to.

For example:

```cpp
AMateria* original = new Ice();
AMateria* copy = original;
```

Both pointers refer to the same object.

### Deep Copy

A deep copy creates a separate object with its own memory allocation.

For example:

```cpp
AMateria* original = new Ice();
AMateria* copy = original->clone();
```

Now:

- `original` points to the original object.
- `copy` points to a newly created object.
- Both objects have the same dynamic type.
- Each object has an independent lifetime.

```text
original ──> Ice Object A

copy ──────> Ice Object B
```

Deleting Object A does not destroy Object B.

---

## 4. Dangling Pointer

A dangling pointer is a pointer that refers to memory that has already been released or whose object lifetime has ended.

Example:

```cpp
AMateria* original = new Ice();
AMateria* copy = original;

delete original;
```

After deleting `original`, the memory occupied by the Ice object is released.

However, `copy` still contains the old address.

Using `copy` after this point results in undefined behavior.

**Important distinction:**

- Dangling Pointer: A pointer refers to an object whose lifetime has ended.
- Memory Leak: Allocated memory is no longer properly reachable or released.

These are different memory-management problems.

---

## 5. Why Can't We Copy Through the Base Class?

Consider:

```cpp
AMateria* original = new Ice();
AMateria* copy = new AMateria(*original);
```

This is invalid because `AMateria` is an abstract class.

It contains a pure virtual function:

```cpp
virtual AMateria* clone() const = 0;
```

Therefore, we cannot instantiate it directly.

There is another important design consideration: we want to preserve the actual derived type.

If we copied an object by value through a base-class type, we could lose its derived-specific part. This is known as **Object Slicing**.

Instead, each derived class implements its own cloning behavior.

---

## 6. How Does clone() Solve This?

The abstract base class defines the cloning contract:

```cpp
class AMateria
{
public:
    virtual AMateria* clone() const = 0;
};
```

Each derived class implements the function using its own copy constructor.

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

When we call:

```cpp
AMateria* copy = original->clone();
```

C++ uses virtual dispatch to select the implementation according to the object's dynamic type.

If the original object is an `Ice`, `Ice::clone()` is called.

If it is a `Cure`, `Cure::clone()` is called.

This preserves the actual derived type.

---

## 7. Polymorphic Copying and Extensibility

Imagine adding a new Materia type called `Fire`.

```cpp
class Fire : public AMateria
{
public:
    AMateria* clone() const;
};
```

Its implementation:

```cpp
AMateria* Fire::clone() const
{
    return new Fire(*this);
}
```

The existing `MateriaSource` can use `clone()` to copy a `Fire` object without needing to know how `Fire` is implemented.

This makes the design extensible.

### Open/Closed Principle (OCP)

- **Open for Extension:** We can introduce new derived classes.
- **Closed for Modification:** Existing code that depends on the base interface does not need to be modified just to support a new derived type.

---

## 8. Previous Concepts Connected to This Topic

**Previous Concept: Inheritance**

Derived classes such as `Ice` and `Cure` inherit from `AMateria`.

**Previous Concept: Virtual Functions**

Virtual dispatch selects the appropriate derived implementation at runtime.

**Previous Concept: Abstract Classes**

`AMateria` cannot be instantiated because it contains a pure virtual function.

**Previous Concept: Copy Constructors**

The derived `clone()` implementation uses the corresponding derived copy constructor.

**Previous Concept: Dynamic Memory Allocation**

The cloned object is created using `new`, so its lifetime must be managed by the caller.

---

## 9. Common Mistakes

- Confusing copying a pointer with copying an object.
- Assuming two pointers represent two independent objects.
- Deleting an object and continuing to use another pointer that refers to it.
- Forgetting that `clone()` returns a dynamically allocated object.
- Trying to instantiate an abstract base class.
- Losing the derived type when copying through a base-class value.
- Assuming that Deep Copy and Polymorphic Copying are interchangeable terms in every context. Polymorphic Copying specifically emphasizes preserving the dynamic type.

---

## 10. Golden Idea

Polymorphic Copying allows us to create an independent copy of an object while preserving its actual dynamic type.

Instead of copying the pointer or trying to construct the base class, we let the actual object determine how it should be copied through `clone()`.

## Key Takeaways

- Pointer assignment copies an address, not an object.
- Shallow copying pointers can create shared ownership and dangling-pointer problems.
- Deep Copy creates independent objects.
- `clone()` preserves the derived type through virtual dispatch.
- Abstract base classes define contracts, not directly instantiable objects.
- Polymorphic Copying makes systems easier to extend with new derived classes.
- The caller remains responsible for managing the cloned object's lifetime.

*/