/*
# //! Abstract Base Class and Polymorphism

## 1. Abstract Classes as Base Types

An Abstract Class cannot be instantiated directly, but it can still be used as a base type for pointers and references.

```cpp
class Animal
{
public:
    virtual void makeSound() const = 0;
    virtual ~Animal();
};
```

The following is invalid:

```cpp
Animal animal; // Compilation Error
```

However, the following is valid:

```cpp
Animal* animal = new Dog();
```

The pointer uses the base class type, while the actual object is a derived class object.

## 2. Static Type vs Dynamic Type

```cpp
Animal* animal = new Dog();
```

- Static Type: `Animal*`
- Dynamic Type: `Dog`
- Actual Object: `Dog`

The Abstract Class provides a common interface for accessing derived objects.

## 3. Runtime Polymorphism Still Works

```cpp
Animal* animal = new Dog();

animal->makeSound();
```

Because `makeSound()` is virtual, the function implementation is selected according to the actual object type.

The `Dog::makeSound()` implementation is called.

The same applies to other derived classes such as `Cat`.

## 4. Abstract Classes and Polymorphic Deletion

Making a class abstract does not change the rules of object destruction.

```cpp
Animal* animal = new Dog();

delete animal;
```

If the base class has a virtual destructor, destruction happens in the following order:

1. The derived class destructor runs first.
2. The base class destructor runs afterward.

For example:

- `Dog::~Dog()` releases the owned Brain.
- `Animal::~Animal()` destroys the inherited base-class part.

## 5. Important Rules

- Abstract Classes cannot be instantiated directly.
- Abstract Classes can be used as pointer and reference types.
- Runtime polymorphism still works through Abstract Base Class pointers and references.
- Virtual functions continue to dispatch according to the actual object type.
- Abstract status does not change inheritance or destruction order.
- A virtual destructor is still necessary when deleting derived objects through base-class pointers.

## 6. Key Takeaways

An Abstract Class can provide a common interface for different derived classes without allowing direct creation of its own objects.

**Golden Idea:**

An Abstract Base Class prevents direct instantiation while preserving inheritance, runtime polymorphism, and proper polymorphic destruction.
*/