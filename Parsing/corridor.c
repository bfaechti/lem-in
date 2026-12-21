/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   corridor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:37:30 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/21 14:38:07 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_lem-in.h"

int connect_Rooms(Room *a, Room *b)
{
    Corridor *ab;
    Corridor *ba;
    Corridor *current;

    if (!a || !b || a == b)
        return (-1);

    current = a->corridors;
    while (current)
    {
        if (current->destination == b)
            return (0);
        current = current->next;
    }

    ab = malloc(sizeof(Corridor));
    ba = malloc(sizeof(Corridor));

    if (!ab || !ba)
    {
        free(ab);
        free(ba);
        return (-1);
    }

    ab->destination = b;
    ab->next = a->corridors;

    ba->destination = a;
    ba->next = b->corridors;

    a->corridors = ab;
    b->corridors = ba;

    return (0);
}
