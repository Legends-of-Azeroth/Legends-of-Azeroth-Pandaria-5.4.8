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

#include "VoidStoragePackets.h"

void WorldPackets::VoidStorage::VoidStorageUnlock::Read()
{
    NpcGuid[3] = _worldPacket.ReadBit();
    NpcGuid[1] = _worldPacket.ReadBit();
    NpcGuid[5] = _worldPacket.ReadBit();
    NpcGuid[6] = _worldPacket.ReadBit();
    NpcGuid[4] = _worldPacket.ReadBit();
    NpcGuid[0] = _worldPacket.ReadBit();
    NpcGuid[7] = _worldPacket.ReadBit();
    NpcGuid[2] = _worldPacket.ReadBit();

    _worldPacket.ReadByteSeq(NpcGuid[4]);
    _worldPacket.ReadByteSeq(NpcGuid[3]);
    _worldPacket.ReadByteSeq(NpcGuid[6]);
    _worldPacket.ReadByteSeq(NpcGuid[2]);
    _worldPacket.ReadByteSeq(NpcGuid[1]);
    _worldPacket.ReadByteSeq(NpcGuid[5]);
    _worldPacket.ReadByteSeq(NpcGuid[7]);
    _worldPacket.ReadByteSeq(NpcGuid[0]);
}

void WorldPackets::VoidStorage::VoidStorageQuery::Read()
{
    NpcGuid[1] = _worldPacket.ReadBit();
    NpcGuid[5] = _worldPacket.ReadBit();
    NpcGuid[6] = _worldPacket.ReadBit();
    NpcGuid[0] = _worldPacket.ReadBit();
    NpcGuid[7] = _worldPacket.ReadBit();
    NpcGuid[2] = _worldPacket.ReadBit();
    NpcGuid[3] = _worldPacket.ReadBit();
    NpcGuid[4] = _worldPacket.ReadBit();

    _worldPacket.ReadByteSeq(NpcGuid[1]);
    _worldPacket.ReadByteSeq(NpcGuid[6]);
    _worldPacket.ReadByteSeq(NpcGuid[4]);
    _worldPacket.ReadByteSeq(NpcGuid[3]);
    _worldPacket.ReadByteSeq(NpcGuid[7]);
    _worldPacket.ReadByteSeq(NpcGuid[0]);
    _worldPacket.ReadByteSeq(NpcGuid[2]);
    _worldPacket.ReadByteSeq(NpcGuid[5]);
}

void WorldPackets::VoidStorage::VoidStorageTransfer::Read()
{
    NpcGuid[7] = _worldPacket.ReadBit();
    NpcGuid[4] = _worldPacket.ReadBit();

    CountDeposit = _worldPacket.ReadBits(24);

    ItemGuids.resize(CountDeposit);
    for (uint32 i = 0; i < CountDeposit; ++i)
    {
        ItemGuids[i][0] = _worldPacket.ReadBit();
        ItemGuids[i][3] = _worldPacket.ReadBit();
        ItemGuids[i][6] = _worldPacket.ReadBit();
        ItemGuids[i][5] = _worldPacket.ReadBit();
        ItemGuids[i][4] = _worldPacket.ReadBit();
        ItemGuids[i][2] = _worldPacket.ReadBit();
        ItemGuids[i][1] = _worldPacket.ReadBit();
        ItemGuids[i][7] = _worldPacket.ReadBit();
    }

    CountWithdraw = _worldPacket.ReadBits(24);

    ItemIds.resize(CountWithdraw);
    for (uint32 i = 0; i < CountWithdraw; ++i)
    {
        ItemIds[i][4] = _worldPacket.ReadBit();
        ItemIds[i][0] = _worldPacket.ReadBit();
        ItemIds[i][5] = _worldPacket.ReadBit();
        ItemIds[i][7] = _worldPacket.ReadBit();
        ItemIds[i][6] = _worldPacket.ReadBit();
        ItemIds[i][1] = _worldPacket.ReadBit();
        ItemIds[i][2] = _worldPacket.ReadBit();
        ItemIds[i][3] = _worldPacket.ReadBit();
    }

    NpcGuid[6] = _worldPacket.ReadBit();
    NpcGuid[0] = _worldPacket.ReadBit();
    NpcGuid[3] = _worldPacket.ReadBit();
    NpcGuid[1] = _worldPacket.ReadBit();
    NpcGuid[2] = _worldPacket.ReadBit();
    NpcGuid[5] = _worldPacket.ReadBit();

    for (uint32 i = 0; i < CountDeposit; ++i)
    {
        _worldPacket.ReadByteSeq(ItemGuids[i][5]);
        _worldPacket.ReadByteSeq(ItemGuids[i][6]);
        _worldPacket.ReadByteSeq(ItemGuids[i][3]);
        _worldPacket.ReadByteSeq(ItemGuids[i][4]);
        _worldPacket.ReadByteSeq(ItemGuids[i][1]);
        _worldPacket.ReadByteSeq(ItemGuids[i][7]);
        _worldPacket.ReadByteSeq(ItemGuids[i][2]);
        _worldPacket.ReadByteSeq(ItemGuids[i][0]);
    }

    _worldPacket.ReadByteSeq(NpcGuid[5]);

    for (uint32 i = 0; i < CountWithdraw; ++i)
    {
        _worldPacket.ReadByteSeq(ItemIds[i][0]);
        _worldPacket.ReadByteSeq(ItemIds[i][4]);
        _worldPacket.ReadByteSeq(ItemIds[i][1]);
        _worldPacket.ReadByteSeq(ItemIds[i][2]);
        _worldPacket.ReadByteSeq(ItemIds[i][6]);
        _worldPacket.ReadByteSeq(ItemIds[i][3]);
        _worldPacket.ReadByteSeq(ItemIds[i][7]);
        _worldPacket.ReadByteSeq(ItemIds[i][5]);
    }

    _worldPacket.ReadByteSeq(NpcGuid[1]);
    _worldPacket.ReadByteSeq(NpcGuid[7]);
    _worldPacket.ReadByteSeq(NpcGuid[4]);
    _worldPacket.ReadByteSeq(NpcGuid[3]);
    _worldPacket.ReadByteSeq(NpcGuid[2]);
    _worldPacket.ReadByteSeq(NpcGuid[0]);
    _worldPacket.ReadByteSeq(NpcGuid[6]);
}

void WorldPackets::VoidStorage::VoidSwapItem::Read()
{
    _worldPacket >> NewSlot;

    NpcGuid[6] = _worldPacket.ReadBit();
    ItemId[4] = _worldPacket.ReadBit();
    ItemId[7] = _worldPacket.ReadBit();
    ItemId[3] = _worldPacket.ReadBit();
    ItemId[2] = _worldPacket.ReadBit();
    NpcGuid[4] = _worldPacket.ReadBit();
    NpcGuid[2] = _worldPacket.ReadBit();
    ItemId[0] = _worldPacket.ReadBit();
    ItemId[1] = _worldPacket.ReadBit();
    NpcGuid[7] = _worldPacket.ReadBit();
    NpcGuid[1] = _worldPacket.ReadBit();
    ItemId[6] = _worldPacket.ReadBit();
    NpcGuid[3] = _worldPacket.ReadBit();
    NpcGuid[5] = _worldPacket.ReadBit();
    ItemId[5] = _worldPacket.ReadBit();
    NpcGuid[0] = _worldPacket.ReadBit();

    _worldPacket.ReadByteSeq(NpcGuid[3]);
    _worldPacket.ReadByteSeq(NpcGuid[5]);
    _worldPacket.ReadByteSeq(ItemId[6]);
    _worldPacket.ReadByteSeq(NpcGuid[4]);
    _worldPacket.ReadByteSeq(ItemId[4]);
    _worldPacket.ReadByteSeq(NpcGuid[0]);
    _worldPacket.ReadByteSeq(ItemId[5]);
    _worldPacket.ReadByteSeq(ItemId[7]);
    _worldPacket.ReadByteSeq(NpcGuid[7]);
    _worldPacket.ReadByteSeq(NpcGuid[2]);
    _worldPacket.ReadByteSeq(NpcGuid[1]);
    _worldPacket.ReadByteSeq(ItemId[1]);
    _worldPacket.ReadByteSeq(ItemId[3]);
    _worldPacket.ReadByteSeq(NpcGuid[6]);
    _worldPacket.ReadByteSeq(ItemId[0]);
    _worldPacket.ReadByteSeq(ItemId[2]);
}

WorldPacket const* WorldPackets::VoidStorage::VoidTransferResult::Write()
{
    _worldPacket << int32(Result);
    return &_worldPacket;
}

WorldPacket const* WorldPackets::VoidStorage::VoidStorageContents::Write()
{
    _worldPacket.reserve(1 + Items.size() * 38);

    _worldPacket.WriteBits(Items.size(), 7);

    for (VoidItem const& item : Items)
    {
        _worldPacket.WriteBit(item.Creator[1]);
        _worldPacket.WriteBit(item.Creator[3]);
        _worldPacket.WriteBit(item.Guid[1]);
        _worldPacket.WriteBit(item.Creator[2]);
        _worldPacket.WriteBit(item.Guid[2]);
        _worldPacket.WriteBit(item.Creator[5]);
        _worldPacket.WriteBit(item.Creator[0]);
        _worldPacket.WriteBit(item.Guid[6]);
        _worldPacket.WriteBit(item.Guid[5]);
        _worldPacket.WriteBit(item.Creator[4]);
        _worldPacket.WriteBit(item.Guid[7]);
        _worldPacket.WriteBit(item.Guid[3]);
        _worldPacket.WriteBit(item.Guid[4]);
        _worldPacket.WriteBit(item.Guid[0]);
        _worldPacket.WriteBit(item.Creator[6]);
        _worldPacket.WriteBit(item.Creator[7]);
    }

    _worldPacket.FlushBits();

    for (VoidItem const& item : Items)
    {
        _worldPacket.WriteByteSeq(item.Creator[4]);
        _worldPacket.WriteByteSeq(item.Creator[7]);
        _worldPacket.WriteByteSeq(item.Guid[6]);
        _worldPacket.WriteByteSeq(item.Creator[6]);
        _worldPacket.WriteByteSeq(item.Guid[2]);

        _worldPacket << uint32(item.ItemUpgradeId);

        _worldPacket.WriteByteSeq(item.Guid[7]);
        _worldPacket.WriteByteSeq(item.Guid[3]);
        _worldPacket.WriteByteSeq(item.Creator[0]);

        _worldPacket << uint32(item.ItemEntry);

        _worldPacket.WriteByteSeq(item.Guid[0]);

        _worldPacket << uint32(item.ItemRandomPropertyId);

        _worldPacket.WriteByteSeq(item.Creator[2]);
        _worldPacket.WriteByteSeq(item.Creator[5]);
        _worldPacket.WriteByteSeq(item.Creator[3]);

        _worldPacket << uint32(item.Slot);

        _worldPacket.WriteByteSeq(item.Guid[5]);
        _worldPacket.WriteByteSeq(item.Guid[1]);

        _worldPacket << uint32(item.ItemSuffixFactor);

        _worldPacket.WriteByteSeq(item.Guid[4]);
        _worldPacket.WriteByteSeq(item.Creator[1]);
    }

    return &_worldPacket;
}

WorldPacket const* WorldPackets::VoidStorage::VoidStorageTransferChanges::Write()
{
    _worldPacket.reserve(1 + AddedItems.size() * 38 + RemovedItems.size() * 9);

    _worldPacket.WriteBits(RemovedItems.size(), 4);

    for (ObjectGuid const& itemId : RemovedItems)
    {
        _worldPacket.WriteBit(itemId[1]);
        _worldPacket.WriteBit(itemId[6]);
        _worldPacket.WriteBit(itemId[7]);
        _worldPacket.WriteBit(itemId[3]);
        _worldPacket.WriteBit(itemId[2]);
        _worldPacket.WriteBit(itemId[0]);
        _worldPacket.WriteBit(itemId[4]);
        _worldPacket.WriteBit(itemId[5]);
    }

    _worldPacket.WriteBits(AddedItems.size(), 4);

    for (VoidItem const& item : AddedItems)
    {
        _worldPacket.WriteBit(item.Guid[0]);
        _worldPacket.WriteBit(item.Creator[6]);
        _worldPacket.WriteBit(item.Creator[4]);
        _worldPacket.WriteBit(item.Guid[3]);
        _worldPacket.WriteBit(item.Creator[3]);
        _worldPacket.WriteBit(item.Guid[5]);
        _worldPacket.WriteBit(item.Guid[7]);
        _worldPacket.WriteBit(item.Creator[0]);
        _worldPacket.WriteBit(item.Creator[5]);
        _worldPacket.WriteBit(item.Creator[7]);
        _worldPacket.WriteBit(item.Guid[6]);
        _worldPacket.WriteBit(item.Guid[4]);
        _worldPacket.WriteBit(item.Creator[1]);
        _worldPacket.WriteBit(item.Guid[1]);
        _worldPacket.WriteBit(item.Creator[2]);
        _worldPacket.WriteBit(item.Guid[2]);
    }

    _worldPacket.FlushBits();

    for (VoidItem const& item : AddedItems)
    {
        _worldPacket << uint32(item.Slot);

        _worldPacket.WriteByteSeq(item.Creator[5]);

        _worldPacket << uint32(item.ItemEntry);

        _worldPacket.WriteByteSeq(item.Creator[6]);
        _worldPacket.WriteByteSeq(item.Creator[3]);

        _worldPacket << uint32(item.ItemSuffixFactor);

        _worldPacket.WriteByteSeq(item.Creator[2]);
        _worldPacket.WriteByteSeq(item.Guid[5]);

        _worldPacket << uint32(item.ItemRandomPropertyId);

        _worldPacket.WriteByteSeq(item.Guid[3]);
        _worldPacket.WriteByteSeq(item.Creator[7]);
        _worldPacket.WriteByteSeq(item.Creator[4]);
        _worldPacket.WriteByteSeq(item.Creator[1]);
        _worldPacket.WriteByteSeq(item.Guid[0]);
        _worldPacket.WriteByteSeq(item.Guid[4]);
        _worldPacket.WriteByteSeq(item.Guid[6]);

        _worldPacket << uint32(item.ItemUpgradeId);

        _worldPacket.WriteByteSeq(item.Guid[1]);
        _worldPacket.WriteByteSeq(item.Guid[2]);
        _worldPacket.WriteByteSeq(item.Creator[0]);
        _worldPacket.WriteByteSeq(item.Guid[7]);
    }

    for (ObjectGuid const& itemId : RemovedItems)
    {
        _worldPacket.WriteByteSeq(itemId[7]);
        _worldPacket.WriteByteSeq(itemId[3]);
        _worldPacket.WriteByteSeq(itemId[1]);
        _worldPacket.WriteByteSeq(itemId[5]);
        _worldPacket.WriteByteSeq(itemId[4]);
        _worldPacket.WriteByteSeq(itemId[0]);
        _worldPacket.WriteByteSeq(itemId[6]);
        _worldPacket.WriteByteSeq(itemId[2]);
    }

    return &_worldPacket;
}

WorldPacket const* WorldPackets::VoidStorage::VoidItemSwapResponse::Write()
{
    _worldPacket.reserve(27);

    _worldPacket.WriteBit(!UsedSrcSlot);

    _worldPacket.WriteBit(VoidItemA[4]);
    _worldPacket.WriteBit(VoidItemA[1]);
    _worldPacket.WriteBit(VoidItemA[6]);
    _worldPacket.WriteBit(VoidItemA[0]);
    _worldPacket.WriteBit(VoidItemA[3]);
    _worldPacket.WriteBit(VoidItemA[7]);
    _worldPacket.WriteBit(VoidItemA[2]);
    _worldPacket.WriteBit(VoidItemA[5]);

    _worldPacket.WriteBit(!UsedDestSlot);

    _worldPacket.WriteBit(VoidItemB[6]);
    _worldPacket.WriteBit(VoidItemB[0]);
    _worldPacket.WriteBit(VoidItemB[3]);
    _worldPacket.WriteBit(VoidItemB[2]);
    _worldPacket.WriteBit(VoidItemB[1]);
    _worldPacket.WriteBit(VoidItemB[5]);
    _worldPacket.WriteBit(VoidItemB[7]);
    _worldPacket.WriteBit(VoidItemB[4]);

    _worldPacket.WriteBit(!UsedDestSlot);
    _worldPacket.WriteBit(!UsedSrcSlot);

    _worldPacket.FlushBits();

    _worldPacket.WriteByteSeq(VoidItemB[3]);
    _worldPacket.WriteByteSeq(VoidItemB[7]);
    _worldPacket.WriteByteSeq(VoidItemB[2]);
    _worldPacket.WriteByteSeq(VoidItemB[5]);
    _worldPacket.WriteByteSeq(VoidItemB[0]);
    _worldPacket.WriteByteSeq(VoidItemB[1]);
    _worldPacket.WriteByteSeq(VoidItemB[4]);
    _worldPacket.WriteByteSeq(VoidItemB[6]);
    _worldPacket.WriteByteSeq(VoidItemA[0]);
    _worldPacket.WriteByteSeq(VoidItemA[2]);
    _worldPacket.WriteByteSeq(VoidItemA[7]);
    _worldPacket.WriteByteSeq(VoidItemA[5]);
    _worldPacket.WriteByteSeq(VoidItemA[6]);
    _worldPacket.WriteByteSeq(VoidItemA[4]);
    _worldPacket.WriteByteSeq(VoidItemA[3]);
    _worldPacket.WriteByteSeq(VoidItemA[1]);

    if (UsedDestSlot)
        _worldPacket << uint32(VoidItemSlotB);

    if (UsedSrcSlot)
        _worldPacket << uint32(VoidItemSlotA);

    return &_worldPacket;
}
