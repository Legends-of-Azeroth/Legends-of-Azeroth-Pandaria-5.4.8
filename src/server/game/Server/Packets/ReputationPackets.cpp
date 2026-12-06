/*
 * This file is part of the Legends of Azeroth Pandaria Project. See THANKS file for Copyright information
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

#include "ReputationPackets.h"

WorldPacket const* WorldPackets::Reputation::InitializeFactions::Write()
{
    _worldPacket.reserve(256 * 5 + 32);

    for (uint32 i = 0; i < 256; ++i)
    {
        auto it = Factions.find(i);
        if (it != Factions.end())
        {
            _worldPacket << uint8(it->second.Flags);
            _worldPacket << uint32(it->second.Standing);
        }
        else
        {
            _worldPacket << uint8(0);
            _worldPacket << uint32(0);
        }
    }

    for (uint32 i = 0; i < 256; ++i)
        _worldPacket.WriteBit(0);

    _worldPacket.FlushBits();

    return &_worldPacket;
}

WorldPacket const* WorldPackets::Reputation::SetFactionStanding::Write()
{
    _worldPacket.reserve(3 + Faction.size() * 8 + 8);

    _worldPacket.WriteBit(ShowVisual);
    _worldPacket.WriteBits(Faction.size(), 21);
    _worldPacket.FlushBits();

    for (FactionStandingData const& faction : Faction)
    {
        _worldPacket << uint32(faction.Standing);
        _worldPacket << uint32(faction.ReputationListID);
    }

    _worldPacket << float(0);
    _worldPacket << float(0);

    return &_worldPacket;
}

WorldPacket const* WorldPackets::Reputation::SetFactionVisible::Write()
{
    _worldPacket << uint32(ReputationListID);
    return &_worldPacket;
}
