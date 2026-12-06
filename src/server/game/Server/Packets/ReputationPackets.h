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

#ifndef ReputationPackets_h__
#define ReputationPackets_h__

#include "Packet.h"

#include <map>
#include <vector>

namespace WorldPackets
{
    namespace Reputation
    {
        struct FactionData
        {
            uint8 Flags = 0;
            int32 Standing = 0;
        };

        class InitializeFactions final : public ServerPacket
        {
        public:
            InitializeFactions() : ServerPacket(SMSG_INITIALIZE_FACTIONS, 0) { }

            WorldPacket const* Write() override;

            std::map<uint32, FactionData> Factions;
        };

        struct FactionStandingData
        {
            int32 Standing = 0;
            uint32 ReputationListID = 0;
        };

        class SetFactionStanding final : public ServerPacket
        {
        public:
            SetFactionStanding() : ServerPacket(SMSG_SET_FACTION_STANDING, 0) { }

            WorldPacket const* Write() override;

            bool ShowVisual = false;
            std::vector<FactionStandingData> Faction;
        };

        class SetFactionVisible final : public ServerPacket
        {
        public:
            SetFactionVisible() : ServerPacket(SMSG_SET_FACTION_VISIBLE, 0) { }

            WorldPacket const* Write() override;

            uint32 ReputationListID = 0;
        };
    }
}

#endif // ReputationPackets_h__
