#ifndef PLAYERBOT_BOT_TRAINER_H
#define PLAYERBOT_BOT_TRAINER_H

#include "Creature.h"
#include "DBCStores.h"
#include "Player.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace BotTrainer
{
inline bool CanTrainClass(Player const& bot, CreatureTemplate const* trainer)
{
    return trainer && (trainer->trainer_type != TRAINER_TYPE_CLASS || !trainer->trainer_class ||
                       trainer->trainer_class == bot.GetClass());
}

inline bool CanLearnSpell(Player const& bot, TrainerSpell const& offer)
{
    if (bot.GetTrainerSpellState(&offer) != TRAINER_SPELL_GREEN)
        return false;

    for (uint32 spellId : offer.learnedSpell)
    {
        if (!spellId)
            continue;

        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info)
            return false;

        if (info->SpecializationIdList.empty())
            continue;

        // The core already checked the race and class for any skill-line learning path.
        // Some MoP abilities only record ownership in SpecializationSpells.dbc.
        auto const bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);
        if (bounds.first != bounds.second)
            continue;

        uint32 classMask = 0;
        for (uint32 specId : info->SpecializationIdList)
            if (auto const* spec = sChrSpecializationStore.LookupEntry(specId))
                if (spec->classId && spec->classId < MAX_CLASSES)
                    classMask |= 1u << (spec->classId - 1);

        if (classMask && !(classMask & bot.GetClassMask()))
            return false;
    }
    return true;
}
}

#endif
