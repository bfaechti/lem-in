/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkieffer <nkieffer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 14:07:38 by nkieffer          #+#    #+#             */
/*   Updated: 2026/12/21 15:23:53 by nkieffer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


Room	*find_path(Farm farm)
{
	Room	*actual_room = farm->start
	Room	*trail = copy_room(actual_room);
	Room	*trail_start = trail;
	Corridor new_corridor;

	while (actual_room != farm->end && actual_room->corridor != NULL)
	{
		if (actual_room->corridor->destination->distance == trail->distance - 1)
		{
			new_corridor = malloc(sizeof(Corridor));
			new_corridor->destination = copy_room(actual_room->corridor->destination);
			new_corridor->next = NULL;
			trail->corridor = &new_corridor;
			*trail = trail->corridor->destination;
			*actual_room = actual_room->corridor->destination;
		}
	}

	return (trail_start);
}

Room	*copy_room(Room *room)
{
	Room	duplicate = malloc(sizeof(Room));

	duplicate->name = room->name;
	duplicate->coord_x = room->coord_x;
	duplicate->coord_y = room->coord_y;
	duplicate->distance = room->distance;
	duplicate->corridor = NULL;

	return (&duplicate);
}













typedef struct	Corridor {
	Room	*destination;
	struct Corridor *next;
}				Corridor;

struct Room {
	char name[64];

	int coord_x;
	int coord_y;

	int distance;

	Corridor *corridor;
};

struct Farm
{
	int ant_count;

	Room *start;
	Room *end;

	Room *rooms
};