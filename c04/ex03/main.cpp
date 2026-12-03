/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:21:22 by ralhoura          #+#    #+#             */
/*   Updated: 2026/12/03 14:21:22 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "AMateria.hpp"
#include "Ice.hpp"
#include "Cure.hpp"
#include "ICharacter.hpp"
#include "Character.hpp"
#include "IMateriaSource.hpp"
#include "MateriaSource.hpp"
#include <iostream>

int main()
{
    std::cout << "===== MateriaSource test =====" << std::endl;

    MateriaSource src;

    Ice ice;
    Cure cure;
    Ice extraIce;
    Cure extraCure;
    Ice fifthIce;

    src.learnMateria(&ice);
    src.learnMateria(&cure);

    // NULL test
    src.learnMateria(NULL);

    // Fill MateriaSource
    src.learnMateria(&extraIce);
    src.learnMateria(&extraCure);

    // Full MateriaSource test
    src.learnMateria(&fifthIce);

    std::cout << "\n===== Create Materia =====" << std::endl;

    AMateria* tmp1 = src.createMateria("ice");
    AMateria* tmp2 = src.createMateria("cure");
    AMateria* tmp3 = src.createMateria("fire");

    std::cout << "ice: "
              << (tmp1 ? tmp1->getType() : "not found")
              << std::endl;

    std::cout << "cure: "
              << (tmp2 ? tmp2->getType() : "not found")
              << std::endl;

    std::cout << "fire: "
              << (tmp3 ? tmp3->getType() : "not found")
              << std::endl;

    std::cout << "\n===== Character test =====" << std::endl;

    Character me("me");
    Character bob("bob");

    me.equip(tmp1);
    me.equip(tmp2);

    // NULL equip test
    me.equip(NULL);

    // Fill inventory
    AMateria* tmp4 = src.createMateria("ice");
    AMateria* tmp5 = src.createMateria("cure");

    me.equip(tmp4);
    me.equip(tmp5);

    // Full inventory test
    AMateria* tmp6 = src.createMateria("ice");
    me.equip(tmp6);

    std::cout << "\n===== Character use test =====" << std::endl;

    me.use(0, bob);
    me.use(1, bob);
    me.use(2, bob);
    me.use(3, bob);

    std::cout << "\n===== Invalid slot test =====" << std::endl;

    me.use(-1, bob);
    me.use(4, bob);

    std::cout << "\n===== Unknown Materia test =====" << std::endl;

    if (!tmp3)
        std::cout << "Unknown Materia correctly returned 0" << std::endl;

    std::cout << "\n===== Character copy test =====" << std::endl;

    Character copy(me);

    copy.use(0, bob);
    copy.use(1, bob);

    std::cout << "\n===== Assignment test =====" << std::endl;

    Character assigned("assigned");
    assigned = me;

    assigned.use(0, bob);
    assigned.use(1, bob);

    std::cout << "\n===== Self assignment test =====" << std::endl;

    Character* assignedPtr = &assigned;
    assigned = *assignedPtr;

    assigned.use(0, bob);

    std::cout << "\n===== Unequip test =====" << std::endl;

    // Keep the pointer before unequipping.
    AMateria* dropped = tmp4;

    me.unequip(2);

    // The slot should now be empty.
    me.use(2, bob);

    // Invalid unequip indices
    me.unequip(-1);
    me.unequip(4);

    // Caller is responsible for deleting unequipped Materia.
    delete dropped;
    dropped = NULL;

    std::cout << "\n===== Empty slot test =====" << std::endl;

    me.use(2, bob);
    me.unequip(2);

    std::cout << "\n===== Cleanup =====" << std::endl;

    // tmp6 was not equipped because inventory was full.
    delete tmp6;

    // tmp3 is NULL when fire is unknown.
    delete tmp3;

    std::cout << "\n===== End of Tests =====" << std::endl;

    return 0;
}


