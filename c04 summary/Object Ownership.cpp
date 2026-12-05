/*
# //! 05 — Object Ownership

## 1. What Is Object Ownership?

Object Ownership is the responsibility for managing an object's lifetime.

The owner is responsible for ensuring that the object is properly destroyed when it is no longer needed.

In C++, especially when using raw pointers and dynamic memory allocation, having a pointer to an object does not automatically mean that you own that object.

**Important distinction:**
- A pointer provides access to an object.
- Ownership determines who is responsible for the object's lifetime and deletion.

## 2. Pointer vs. Ownership

Consider:

```cpp
AMateria* ice = new Ice();
```

Here:
- `new Ice()` creates an object dynamically.
- `ice` stores the object's address.
- The code that manages this pointer is responsible for ensuring the object is eventually deleted, unless ownership is transferred.

A pointer can refer to an object without being its owner.

This distinction is essential when multiple classes interact with dynamically allocated objects.

## 3. Ownership in MateriaSource

Consider:

```cpp
source.learnMateria(ice);
```

The `MateriaSource` does not take ownership of the original Materia.

Instead, it creates a copy using:

```cpp
m->clone();
```

The result is a separate dynamically allocated object.

Therefore, two independent objects exist:

- Original Materia: owned by the original caller.
- Cloned Materia: owned by `MateriaSource`.

The source is responsible for deleting its stored clones in its destructor.

Consequently:

```cpp
delete ice;
```

deletes only the original object. It does not affect the clone stored inside `MateriaSource`.

## 4. Ownership in createMateria()

Consider:

```cpp
AMateria* created = source.createMateria("ice");
```

`createMateria()` returns a newly cloned object.

The caller receives the pointer and becomes responsible for managing the returned object's lifetime.

For example:

```cpp
AMateria* created = source.createMateria("ice");

delete created;
```

The caller must eventually delete the object or transfer its ownership to another object that will manage its lifetime.

## 5. Ownership in Character::equip()

Consider:

```cpp
character.equip(created);
```

When `equip()` successfully places the Materia into an available inventory slot, ownership transfers to `Character`.

This means:
- `Character` becomes responsible for the Materia's lifetime.
- `Character` must delete it when destroyed.
- The caller must not independently delete the same object while `Character` still owns it.

The `Character` destructor manages the objects currently stored in its inventory.

**Important:** If the inventory is full, `equip()` does nothing. Ownership is not transferred, so the caller remains responsible for the rejected Materia.

## 6. Ownership in Character::unequip()

The subject specifies that `unequip()` must not delete the Materia.

For example:

```cpp
inventory[idx] = NULL;
```

This removes the pointer from the inventory without destroying the object.

After this operation:
- The Materia still exists in memory.
- The Character no longer owns it.
- The caller must retain the pointer and eventually delete the object.

Example:

```cpp
AMateria* tmp = new Ice();

character.equip(tmp);
character.unequip(0);

delete tmp;
```

The pointer `tmp` still refers to the original object after `unequip()`.

If the caller loses that pointer without deleting the object, a memory leak occurs.

## 7. Ownership Summary

| Operation | Ownership responsibility |
|---|---|
| `learnMateria(m)` | MateriaSource owns the clone |
| `createMateria(type)` | Caller owns the returned clone |
| Successful `equip(m)` | Character owns the Materia |
| Failed `equip(m)` | Caller retains ownership |
| `unequip(idx)` | Caller must manage the removed Materia |

## 8. Common Mistakes

### Mistake 1: Assuming a pointer means ownership

Having an address does not necessarily mean that the pointer holder owns the object.

### Mistake 2: Deleting an object still owned by Character

Deleting a Materia while it is still stored in Character's inventory can leave a dangling pointer.

The Character may later attempt to delete it again, causing undefined behavior.

### Mistake 3: Forgetting to delete an unequipped Materia

`unequip()` does not destroy the object. Losing its pointer without deleting it causes a memory leak.

### Mistake 4: Assuming learnMateria() takes the original object

`MateriaSource` stores a clone, not the original object.

The original caller remains responsible for the original Materia.

### Mistake 5: Assuming failed equip() transfers ownership

If no inventory slot is available, the Materia is not stored. The caller remains responsible for it.

## 9. Connection to Previous Concepts

Object Ownership connects directly to:

- **Dynamic Memory Allocation:** Objects created using `new` require proper lifetime management.
- **Deep Copy:** Cloning creates separate objects with independent lifetimes.
- **Polymorphic Copying:** `clone()` creates a copy while preserving the dynamic type.
- **Destructors:** Owners use destructors to release dynamically allocated objects.
- **Copy Assignment:** An object must release resources it owns before replacing them with new resources.

## 10. Golden Idea

**Ownership is responsibility for an object's lifetime, not simply possession of its pointer.**

Every dynamically allocated object must have a clear ownership responsibility.

When ownership transfers, the previous owner must stop managing the object's lifetime, and the new owner must take responsibility for its eventual destruction.
*/