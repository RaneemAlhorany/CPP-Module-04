/*
# //! 06 — Inventory Management

## 1. What Is Inventory Management?

Inventory Management is the process of managing a collection of objects stored and accessed through an inventory.

In CPP04 Exercise 03, the `Character` class owns an inventory containing exactly four `AMateria*` slots.

```cpp
class Character : public ICharacter
{
private:
    AMateria* inventory[4];
};
```

Each slot can contain:
- A pointer to an existing `AMateria` object.
- `NULL`, indicating that the slot is empty.

The inventory has a fixed size of four slots.

## 2. Inventory Initialization

When a `Character` is constructed, all inventory slots must be initialized to `NULL`.

```cpp
Character::Character(std::string const& name)
    : name(name)
{
    for (int i = 0; i < 4; i++)
        inventory[i] = NULL;
}
```

### Why Is Initialization Important?

Uninitialized pointers may contain indeterminate values.

Attempting to use or delete such pointers can lead to undefined behavior.

Initializing every slot to `NULL` provides a reliable way to identify empty slots.

**Key Idea:** Every inventory slot must have a known initial state.

## 3. Finding the First Empty Slot

The `equip()` function must find the first available inventory slot.

```cpp
for (int i = 0; i < 4; i++)
{
    if (inventory[i] == NULL)
    {
        // Store the Materia here.
        break;
    }
}
```

The search starts at index `0` and proceeds sequentially.

For example:

| Slot | Content | Status |
|---|---|---|
| 0 | Ice | Occupied |
| 1 | Cure | Occupied |
| 2 | NULL | Empty |
| 3 | NULL | Empty |

The next Materia must be stored in slot `2`, because it is the first empty slot.

The search does not select the last empty slot or an arbitrary slot.

**Key Idea:** `equip()` always searches from the beginning and selects the first available slot.

## 4. Handling a Full Inventory

The inventory has a maximum capacity of four Materias.

If all four slots are occupied, another Materia cannot be added.

According to the exercise requirements:
- Do not replace an existing Materia.
- Do not delete an existing Materia.
- Do not modify the inventory.
- Simply do nothing.

### Ownership Consideration

If the inventory is full, ownership is not transferred to `Character`.

The caller remains responsible for the rejected Materia.

Example:

```cpp
AMateria* fifth = new Ice();

character.equip(fifth);

// The inventory was full.
delete fifth;
```

**Key Idea:** A failed `equip()` operation does not transfer ownership.

## 5. Removing a Materia with unequip()

The `unequip()` function removes a Materia from an inventory slot without deleting the object.

Example:

```cpp
inventory[idx] = NULL;
```

This operation:
- Removes the pointer from the inventory.
- Marks the slot as empty.
- Does not destroy the Materia object.
- Leaves the caller responsible for managing the removed object.

### Why Must We Avoid Deleting It?

The Materia may be reused, transferred to another Character, or deleted later.

Example:

```cpp
AMateria* tmp = new Ice();

character.equip(tmp);
character.unequip(0);

anotherCharacter.equip(tmp);
```

The original pointer remains valid after `unequip()`.

If the removed object is no longer needed, the caller must eventually delete it to prevent a memory leak.

**Key Idea:** Removing an object from the inventory is not the same as destroying the object.

## 6. Using a Materia Through Runtime Polymorphism

The `Character::use()` function accesses the selected Materia through an `AMateria*`.

```cpp
inventory[idx]->use(target);
```

The `use()` function is virtual in `AMateria`.

Therefore, C++ uses Runtime Polymorphism to select the correct implementation according to the object's dynamic type.

Example:

```cpp
AMateria* materia1 = new Ice();
AMateria* materia2 = new Cure();
```

Although both pointers have the static type `AMateria*`:

- `materia1` has dynamic type `Ice`.
- `materia2` has dynamic type `Cure`.

Calling:

```cpp
materia1->use(target);
materia2->use(target);
```

executes the corresponding derived implementations.

The `Character` class does not need to know whether the stored Materia is an `Ice` or a `Cure`.

This keeps the inventory implementation independent of specific Materia types.

**Key Idea:** Virtual dispatch allows the stored object to determine which implementation is executed.

## 7. Index Validation

Before accessing an inventory slot, `use()` must verify that the index is valid.

```cpp
if (idx < 0 || idx >= 4)
    return;
```

### Why Is This Necessary?

A valid inventory index must be between `0` and `3`.

The conditions prevent two problems:

- `idx < 0`: Prevents negative indexing.
- `idx >= 4`: Prevents accessing beyond the array boundaries.

Accessing an invalid index can cause undefined behavior.

This is commonly called an **Out-of-Bounds Access**.

**Key Idea:** Always validate an index before accessing an array element.

## 8. Null Pointer Validation

Even when the index is valid, the selected slot may be empty.

Therefore, another check is required:

```cpp
if (inventory[idx] == NULL)
    return;
```

Without this check, the following expression:

```cpp
inventory[idx]->use(target);
```

would attempt to call a member function through a null pointer.

This results in undefined behavior and may cause a segmentation fault.

The correct execution order is:

```cpp
if (idx < 0 || idx >= 4)
    return;

if (inventory[idx] == NULL)
    return;

inventory[idx]->use(target);
```

**Key Idea:** A valid index does not guarantee that the slot contains a valid object.

## 9. Complete Inventory Management Responsibilities

| Function | Responsibility |
|---|---|
| Constructor | Initialize all four slots to `NULL` |
| `equip()` | Find and fill the first empty slot |
| `equip()` when full | Do nothing |
| `unequip()` | Remove the pointer without deleting the object |
| `use()` | Execute the selected Materia's virtual function |
| Index validation | Prevent out-of-bounds access |
| Null validation | Prevent use of an empty slot |

## 10. Common Mistakes

### Mistake 1: Forgetting to Initialize Inventory

Uninitialized pointers may contain indeterminate values, making later operations unsafe.

### Mistake 2: Selecting the Wrong Empty Slot

The exercise requires selecting the first available slot, not the last available slot.

### Mistake 3: Replacing an Existing Materia

A full inventory must not overwrite an existing Materia.

### Mistake 4: Deleting During unequip()

`unequip()` must not destroy the object. The caller remains responsible for its lifetime.

### Mistake 5: Using an Invalid Index

Accessing an index outside the range `0–3` causes undefined behavior.

### Mistake 6: Calling use() on NULL

A valid index may still point to an empty slot. Always check for `NULL`.

### Mistake 7: Using Type-Specific Conditions

Avoid checking whether a Materia is an `Ice` or `Cure` just to call its `use()` function.

Virtual dispatch already handles this.

## 11. Connection to Previous Concepts

Inventory Management combines several previously learned concepts:

- **Object Ownership:** Character manages the lifetime of Materias stored in its inventory.
- **Polymorphic Copying:** Materias can be cloned while preserving their dynamic types.
- **Interfaces:** Character interacts with Materia through the `AMateria` abstraction.
- **Runtime Polymorphism:** The actual object determines which `use()` implementation runs.
- **Dynamic Memory Management:** Objects must be managed correctly when added, removed, and destroyed.
- **Destructors:** Character must delete the Materias it still owns when destroyed.

## 12. Golden Idea

**An inventory is not just an array of pointers. It is a resource-management system.**

Every operation must preserve three things:

1. Correct slot management.
2. Correct object ownership.
3. Safe access to stored objects.

The inventory must never confuse removing a pointer with deleting an object, and it must always validate access before using a stored pointer.

*/