/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   AMateria.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:15:13 by ralhoura          #+#    #+#             */
/*   Updated: 2026/12/03 14:15:13 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "AMateria.hpp"
#include "ICharacter.hpp"

AMateria::AMateria(std::string const & type)
    : type(type)
{
}

AMateria::AMateria(AMateria const & other)
    : type(other.type)
{
}

AMateria& AMateria::operator=(AMateria const & other)
{
    (void)other;
    return *this;
}


AMateria::~AMateria()
{
}

std::string const & AMateria::getType() const
{
    return type;
}

void AMateria::use(ICharacter& target)
{
    (void)target;
}
