/*
# //! 03 — Interfaces in C++98

## 1. What Is an Interface?

An Interface defines a contract that specifies which functions a class must provide.

It describes **what an object should be able to do**, without defining how those operations are implemented.

In C++98, there is no dedicated `interface` keyword.

Instead, we typically create an Interface using an Abstract Class containing Pure Virtual Functions.

Example:

```cpp
class ICharacter
{
public:
    virtual ~ICharacter() {}

    virtual std::string const& getName() const = 0;
    virtual void equip(AMateria* m) = 0;
    virtual void unequip(int idx) = 0;
    virtual void use(int idx, ICharacter& target) = 0;
};
```

The `= 0` syntax declares a Pure Virtual Function.

---

## 2. Pure Virtual Functions and the Interface Contract

A Pure Virtual Function declares a function that must be implemented by a concrete derived class.

For example:

```cpp
virtual void equip(AMateria* m) = 0;
```

This means that a concrete class inheriting from `ICharacter` must provide an implementation of `equip()`.

The Interface defines the required behavior, but it does not provide the implementation.

---

## 3. Interface vs Regular Class

Consider two examples.

### Regular Class

```cpp
class Character
{
public:
    std::string const& getName() const;
    void equip(AMateria* m);
};
```

This class declares ordinary member functions.

It does not necessarily impose an implementation contract on derived classes.

### Interface

```cpp
class ICharacter
{
public:
    virtual std::string const& getName() const = 0;
    virtual void equip(AMateria* m) = 0;
};
```

This class defines a contract through Pure Virtual Functions.

A concrete derived class must implement the inherited pure virtual functions to become instantiable.

---

## 4. Implementing an Interface

A class implements an Interface through public inheritance.

Example:

```cpp
class Character : public ICharacter
{
public:
    std::string const& getName() const;
    void equip(AMateria* m);
    void unequip(int idx);
    void use(int idx, ICharacter& target);
};
```

`Character` must provide implementations for all inherited Pure Virtual Functions.

The Interface does not dictate the internal implementation.

Each concrete class is responsible for defining how its operations work.

---

## 5. Virtual Destructor in an Interface

An Interface intended for polymorphic use should have a virtual destructor.

Example:

```cpp
virtual ~ICharacter() {}
```

Consider:

```cpp
ICharacter* character = new Character("Player");

delete character;
```

The pointer has the static type `ICharacter*`, but the actual object has the dynamic type `Character`.

A virtual destructor ensures that destruction follows the correct order:

1. `Character::~Character()` is called.
2. `ICharacter::~ICharacter()` is called.

Without a virtual base destructor, deleting a derived object through a base-class pointer results in undefined behavior.

**Important:** A virtual destructor is independent of whether other functions in the class are pure virtual.

---

## 6. Programming to an Interface

Instead of making code depend on a specific concrete class, we can make it depend on an Interface.

Consider:

```cpp
void interact(ICharacter& character)
{
    std::cout << character.getName() << std::endl;
}
```

This function does not need to know whether the actual object is a `Character` or another class implementing `ICharacter`.

It only requires the object to satisfy the `ICharacter` contract.

This makes the code more flexible and easier to extend.

### Concrete Class Dependency

```cpp
void interact(Character& character);
```

This function specifically depends on `Character`.

### Interface Dependency

```cpp
void interact(ICharacter& character);
```

This function depends on the Interface contract.

It can work with different concrete implementations.

---

## 7. Interfaces and Runtime Polymorphism

Consider:

```cpp
ICharacter& character = someCharacter;

character.getName();
```

Although the reference has the static type `ICharacter&`, the actual function implementation is selected according to the object's dynamic type.

If the actual object is a `Character`, C++ calls:

```cpp
Character::getName()
```

This happens because `getName()` is virtual.

This mechanism is called **Virtual Dispatch**.

The Interface provides a common way to access different implementations while preserving their individual behavior.

---

## 8. Previous Concepts Connected to This Topic

**Previous Concept: Abstract Classes**

An Interface in C++98 is commonly represented by an Abstract Class containing Pure Virtual Functions.

**Previous Concept: Pure Virtual Functions**

The `= 0` syntax declares a function that must be implemented by concrete derived classes.

**Previous Concept: Inheritance**

Concrete classes use public inheritance to implement an Interface.

**Previous Concept: Virtual Functions**

Virtual Dispatch selects the appropriate derived implementation at runtime.

**Previous Concept: Virtual Destructors**

A virtual destructor ensures safe polymorphic deletion through a base-class pointer.

**Previous Concept: Static Type vs Dynamic Type**

The static type determines the interface available through the pointer or reference, while the dynamic type determines the actual overridden virtual function called.

---

## 9. Common Mistakes

- Thinking C++98 has a dedicated `interface` keyword.
- Assuming every Abstract Class is necessarily an Interface.
- Forgetting to implement inherited Pure Virtual Functions.
- Confusing a function declaration with a Pure Virtual Function.
- Forgetting to declare a virtual destructor in a polymorphic base class.
- Assuming that inheritance alone guarantees runtime polymorphism.
- Making code depend unnecessarily on concrete classes instead of common interfaces.

---

## 10. Golden Idea

An Interface defines a common contract that different classes can implement independently.

Code that depends on the Interface can interact with different concrete objects without needing to know their internal implementations.

**Program to an interface, not to a concrete implementation.**

## Key Takeaways

- C++98 does not have a dedicated Interface keyword.
- Interfaces are commonly represented using Abstract Classes.
- Pure Virtual Functions define the required contract.
- Concrete derived classes implement the contract.
- Virtual Destructors enable safe polymorphic deletion.
- Programming to an Interface reduces dependency on concrete implementations.
- Virtual Dispatch selects the correct implementation according to the object's dynamic type.

*/