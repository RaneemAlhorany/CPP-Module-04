/*
# //! Pure Virtual Function with a Definition

## 1. Can a Pure Virtual Function Have a Definition?

Yes. A Pure Virtual Function can have a function definition outside the class.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
};
```

The function can still have an implementation in `Animal.cpp`:

```cpp
void Animal::makeSound() const
{
    std::cout << "Some generic animal sound" << std::endl;
}
```

## 2. Declaration vs Definition

These are two separate concepts:

**Pure Virtual Declaration:**

```cpp
virtual void makeSound() const = 0;
```

- Declares the function as Pure Virtual.
- Makes the containing class abstract.
- Requires derived concrete classes to provide an implementation.

**Function Definition:**

```cpp
void Animal::makeSound() const
{
    std::cout << "Some generic animal sound" << std::endl;
}
```

- Provides the actual function body.
- Can be called explicitly using the scope resolution operator.
- Does not remove the Pure Virtual status.

## 3. Does the Class Remain Abstract?

Yes.

Even if the Pure Virtual Function has a definition, the class remains abstract.

Removing the function definition does not change its Pure Virtual status either.

The `= 0` declaration is what makes the function Pure Virtual.

## 4. Explicitly Calling the Base Implementation

A derived class can explicitly call the base class implementation.

```cpp
void Dog::makeSound() const
{
    Animal::makeSound();
    std::cout << "Woof!" << std::endl;
}
```

Here:
- `Animal::makeSound()` explicitly calls the base class implementation.
- The second statement prints the Dog-specific sound.

## 5. Key Takeaways

- A Pure Virtual Function can have a definition.
- Its definition is optional.
- Having a definition does not make the Abstract Class instantiable.
- Removing the definition does not remove its Pure Virtual status.
- A derived class can explicitly call the base implementation if one exists.

**Golden Idea:**

A Pure Virtual Function remains Pure Virtual because of its declaration with `= 0`, regardless of whether a function definition exists.


*/