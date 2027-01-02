/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TRINITY_NPCSPACING_H
#define TRINITY_NPCSPACING_H

#include "Position.h"

class Creature;

namespace NpcSpacing
{
    bool IsSpacingEnabled();
    bool IsSpawnSeparationEnabled();
    bool IsMovementSpacingEnabled();

    bool IsScripted(Creature* creature);
    bool IsAIControlled(Creature* creature);
    bool CanMoveForSpacing(Creature* creature);
    bool IsPositionOccupied(Creature* owner, Position const& position);

    void ResolveSpawnOverlap(Creature* creature);
    bool AdjustRandomDestination(Creature* owner, Position const& origin, float distance, float& angle, Position& position);
}

#endif