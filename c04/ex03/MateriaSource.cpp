/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MateriaSource.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ralhoura <ralhoura@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:22:53 by ralhoura          #+#    #+#             */
/*   Updated: 2026/12/03 14:22:53 by ralhoura         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "MateriaSource.hpp"
#include "AMateria.hpp"


MateriaSource::MateriaSource()
{
    for (int i = 0; i < 4; i++)
        materia[i] = 0;
}

MateriaSource::MateriaSource(MateriaSource const & other)
{
    for (int i = 0; i < 4; i++)
    {
        if (other.materia[i])
            materia[i] = other.materia[i]->clone();
        else
            materia[i] = 0;
    }
}

MateriaSource& MateriaSource::operator=(MateriaSource const & other)
{
    if (this != &other)
    {
        for (int i = 0; i < 4; i++)
        {
            delete materia[i];
            materia[i] = 0;
        }

        for (int i = 0; i < 4; i++)
        {
            if (other.materia[i])
                materia[i] = other.materia[i]->clone();
        }
    }

    return *this;
}


MateriaSource::~MateriaSource()
{
    for (int i = 0; i < 4; i++)
    {
        if (materia[i])
            delete materia[i];
    }
}


void MateriaSource::learnMateria(AMateria* m)
{
    if (!m)
        return;

    for (int i = 0; i < 4; i++)
    {
        if (materia[i] == 0)
        {
            materia[i] = m->clone();
            return;
        }
    }
}



AMateria* MateriaSource::createMateria(std::string const & type)
{
    for (int i = 0; i < 4; i++)
    {
        if (materia[i] && materia[i]->getType() == type)
            return materia[i]->clone();
    }

    return 0;
}
