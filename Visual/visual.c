/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   visual.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bfaechti <benjamin.faechtig@gmail.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:34:06 by bfaechti          #+#    #+#             */
/*   Updated: 2026/12/22 12:57:57 by bfaechti         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "visual_internal.h"

void display_Farm(Farm *farm)
{
	Canvas canvas;

	if (!farm || !farm->rooms)
		return;

	if (init_canvas(&canvas, farm) == -1)
		return;

	draw_farm(&canvas, farm);
	print_canvas(&canvas);

	free(canvas.data);
}
