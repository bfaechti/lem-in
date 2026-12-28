/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:02:14 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/22 12:40:37 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Parsing/parsing_lem-in.h"
#include "Visual/visual.h"

/* Main  de test a suppr pour la version final */
int main(int argc, char **argv)
{
    FILE *file;
    Farm *farm;
    Room *room;
    Corridor *corridor;

    if (argc != 2)
    {
        printf("Usage: ./test_parsing map.txt\n");
        return (1);
    }

    file = fopen(argv[1], "r");
    if (!file)
    {
        perror("fopen");
        return (1);
    }

    farm = parse_Farm(file);
    fclose(file);

    if (!farm)
    {
        printf("Parsing failed!\n");
        return (1);
    }

    printf("Parsing successful!\n\n");
    printf("Ant count: %d\n", farm->ant_count);
    printf("Start room: %s\n", farm->start->name);
    printf("End room: %s\n\n", farm->end->name);

    room = farm->rooms;
    while (room)
    {
        printf("Room: %s (%d, %d)\n",
            room->name, room->coord_x, room->coord_y);

        corridor = room->corridors;
        while (corridor)
        {
            printf("  -> %s\n", corridor->destination->name);
            corridor = corridor->next;
        }

        printf("\n");
        room = room->next;
    }

	display_Farm(farm);

    free_Farm(farm);
    printf("Memory freed successfully.\n");

    return (0);
}
