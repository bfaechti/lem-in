/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:12:59 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/22 12:19:19 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing_lem-in.h"

void free_Farm(Farm *farm)
{
	Room *current_room;
	Room *next_room;
	Corridor *current_corridor;
	Corridor *next_corridor;

	if (!farm)
		return;

	current_room = farm->rooms;
	while (current_room)
	{
		next_room = current_room->next;
		current_corridor = current_room->corridors;
		while (current_corridor)
		{
			next_corridor = current_corridor->next;
			free(current_corridor);
			current_corridor = next_corridor;
		}
		free(current_room);
		current_room = next_room;
	}
	free(farm);
}
