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

#ifndef VoidStoragePackets_h__
#define VoidStoragePackets_h__

#include "Packet.h"

#include <vector>

namespace WorldPackets
{
    namespace VoidStorage
    {
        class VoidStorageUnlock final : public ClientPacket
        {
        public:
            VoidStorageUnlock(WorldPacket&& packet) : ClientPacket(CMSG_UNLOCK_VOID_STORAGE, std::move(packet)) { }

            void Read() override;

            ObjectGuid NpcGuid;
        };

        class VoidStorageQuery final : public ClientPacket
        {
        public:
            VoidStorageQuery(WorldPacket&& packet) : ClientPacket(CMSG_QUERY_VOID_STORAGE, std::move(packet)) { }

            void Read() override;

            ObjectGuid NpcGuid;
        };

        class VoidStorageTransfer final : public ClientPacket
        {
        public:
            VoidStorageTransfer(WorldPacket&& packet) : ClientPacket(CMSG_VOID_STORAGE_TRANSFER, std::move(packet)) { }

            void Read() override;

            ObjectGuid NpcGuid;
            uint32 CountDeposit = 0;
            std::vector<ObjectGuid> ItemGuids;
            uint32 CountWithdraw = 0;
            std::vector<ObjectGuid> ItemIds;
        };

        class VoidSwapItem final : public ClientPacket
        {
        public:
            VoidSwapItem(WorldPacket&& packet) : ClientPacket(CMSG_SWAP_VOID_ITEM, std::move(packet)) { }

            void Read() override;

            uint32 NewSlot = 0;
            ObjectGuid NpcGuid;
            ObjectGuid ItemId;
        };

        struct VoidItem
        {
            ObjectGuid Guid;
            ObjectGuid Creator;
            uint32 Slot = 0;
            uint32 ItemEntry = 0;
            uint32 ItemRandomPropertyId = 0;
            uint32 ItemSuffixFactor = 0;
            uint32 ItemUpgradeId = 0;
        };

        class VoidTransferResult final : public ServerPacket
        {
        public:
            VoidTransferResult(int32 result) : ServerPacket(SMSG_VOID_TRANSFER_RESULT, 4), Result(result) { }

            WorldPacket const* Write() override;

            int32 Result;
        };

        class VoidStorageContents final : public ServerPacket
        {
        public:
            VoidStorageContents() : ServerPacket(SMSG_VOID_STORAGE_CONTENTS, 0) { }

            WorldPacket const* Write() override;

            std::vector<VoidItem> Items;
        };

        class VoidStorageTransferChanges final : public ServerPacket
        {
        public:
            VoidStorageTransferChanges() : ServerPacket(SMSG_VOID_STORAGE_TRANSFER_CHANGES, 0) { }

            WorldPacket const* Write() override;

            std::vector<VoidItem> AddedItems;
            std::vector<ObjectGuid> RemovedItems;
        };

        class VoidItemSwapResponse final : public ServerPacket
        {
        public:
            VoidItemSwapResponse() : ServerPacket(SMSG_VOID_ITEM_SWAP_RESPONSE, 0) { }

            WorldPacket const* Write() override;

            ObjectGuid VoidItemA;
            uint32 VoidItemSlotA = 0;
            ObjectGuid VoidItemB;
            uint32 VoidItemSlotB = 0;
            bool UsedSrcSlot = false;
            bool UsedDestSlot = false;
        };
    }
}

#endif // VoidStoragePackets_h__
