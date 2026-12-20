/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Mogu'shan Vaults strategy "mop-msv" - trigger context.

#ifndef PLAYERBOTS_MOPMSVTRIGGERCONTEXT_H
#define PLAYERBOTS_MOPMSVTRIGGERCONTEXT_H

#include "AiObjectContext.h"
#include "MopMsvTriggers.h"
#include "NamedObjectContext.h"

class MopMsvTriggerContext : public NamedObjectContext<Trigger>
{
public:
    MopMsvTriggerContext()
    {
        creators["mop msv cobalt mine"] = &MopMsvTriggerContext::mop_msv_cobalt_mine;
        creators["mop msv amethyst pool"] = &MopMsvTriggerContext::mop_msv_amethyst_pool;
        creators["mop msv jasper chains"] = &MopMsvTriggerContext::mop_msv_jasper_chains;
        creators["mop msv stone guard pick up"] = &MopMsvTriggerContext::mop_msv_stone_guard_pick_up;
        creators["mop msv stone guard separate"] = &MopMsvTriggerContext::mop_msv_stone_guard_separate;
        creators["mop msv focus target"] = &MopMsvTriggerContext::mop_msv_focus_target;
        creators["mop msv feng velocity"] = &MopMsvTriggerContext::mop_msv_feng_velocity;
        creators["mop msv feng epicenter"] = &MopMsvTriggerContext::mop_msv_feng_epicenter;
        creators["mop msv feng fist"] = &MopMsvTriggerContext::mop_msv_feng_fist;
        creators["mop msv feng spark target"] = &MopMsvTriggerContext::mop_msv_feng_spark_target;
        creators["mop msv feng wildfire"] = &MopMsvTriggerContext::mop_msv_feng_wildfire;
        creators["mop msv feng resonance"] = &MopMsvTriggerContext::mop_msv_feng_resonance;
        creators["mop msv feng tank swap"] = &MopMsvTriggerContext::mop_msv_feng_tank_swap;
        creators["mop msv garajal totem gather"] = &MopMsvTriggerContext::mop_msv_garajal_totem_gather;
        creators["mop msv garajal totem keep out"] = &MopMsvTriggerContext::mop_msv_garajal_totem_keep_out;
        creators["mop msv garajal return soul"] = &MopMsvTriggerContext::mop_msv_garajal_return_soul;
        creators["mop msv garajal tank swap"] = &MopMsvTriggerContext::mop_msv_garajal_tank_swap;
        creators["mop msv sk annihilate"] = &MopMsvTriggerContext::mop_msv_sk_annihilate;
        creators["mop msv sk volley"] = &MopMsvTriggerContext::mop_msv_sk_volley;
        creators["mop msv sk flanking"] = &MopMsvTriggerContext::mop_msv_sk_flanking;
        creators["mop msv sk shadow kite"] = &MopMsvTriggerContext::mop_msv_sk_shadow_kite;
        creators["mop msv sk shadow"] = &MopMsvTriggerContext::mop_msv_sk_shadow;
        creators["mop msv el floorless"] = &MopMsvTriggerContext::mop_msv_el_floorless;
        creators["mop msv el annihilation"] = &MopMsvTriggerContext::mop_msv_el_annihilation;
        creators["mop msv el breath"] = &MopMsvTriggerContext::mop_msv_el_breath;
        creators["mop msv el wall"] = &MopMsvTriggerContext::mop_msv_el_wall;
        creators["mop msv we arc"] = &MopMsvTriggerContext::mop_msv_we_arc;
        creators["mop msv we smash"] = &MopMsvTriggerContext::mop_msv_we_smash;
    }

private:
    static Trigger* mop_msv_cobalt_mine(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv cobalt mine", MopMsv::HazardKind::CobaltMine);
    }

    static Trigger* mop_msv_amethyst_pool(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv amethyst pool", MopMsv::HazardKind::AmethystPool);
    }

    static Trigger* mop_msv_jasper_chains(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv jasper chains", MopMsv::HazardKind::JasperChains);
    }

    static Trigger* mop_msv_stone_guard_pick_up(PlayerbotAI* botAI) { return new MopMsvStoneGuardPickUpTrigger(botAI); }
    static Trigger* mop_msv_stone_guard_separate(PlayerbotAI* botAI) { return new MopMsvStoneGuardSeparateTrigger(botAI); }
    static Trigger* mop_msv_focus_target(PlayerbotAI* botAI) { return new MopMsvFocusTrigger(botAI); }

    static Trigger* mop_msv_feng_velocity(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng velocity", MopMsv::HazardKind::FengVelocity);
    }

    static Trigger* mop_msv_feng_epicenter(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng epicenter", MopMsv::HazardKind::FengEpicenter);
    }

    static Trigger* mop_msv_feng_fist(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng fist", MopMsv::HazardKind::FengFist);
    }

    static Trigger* mop_msv_feng_spark_target(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng spark target", MopMsv::HazardKind::FengSparkTarget);
    }

    static Trigger* mop_msv_feng_wildfire(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng wildfire", MopMsv::HazardKind::FengWildfire);
    }

    static Trigger* mop_msv_feng_resonance(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv feng resonance", MopMsv::HazardKind::FengResonance);
    }

    static Trigger* mop_msv_feng_tank_swap(PlayerbotAI* botAI) { return new MopMsvFengTankSwapTrigger(botAI); }

    static Trigger* mop_msv_garajal_totem_gather(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv garajal totem gather", MopMsv::HazardKind::GarajalTotemGather);
    }

    static Trigger* mop_msv_garajal_totem_keep_out(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv garajal totem keep out", MopMsv::HazardKind::GarajalTotemKeepOut);
    }

    static Trigger* mop_msv_garajal_return_soul(PlayerbotAI* botAI) { return new MopMsvGarajalReturnSoulTrigger(botAI); }
    static Trigger* mop_msv_garajal_tank_swap(PlayerbotAI* botAI) { return new MopMsvGarajalTankSwapTrigger(botAI); }

    static Trigger* mop_msv_sk_annihilate(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv sk annihilate", MopMsv::HazardKind::SkAnnihilate);
    }

    static Trigger* mop_msv_sk_volley(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv sk volley", MopMsv::HazardKind::SkVolley);
    }

    static Trigger* mop_msv_sk_flanking(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv sk flanking", MopMsv::HazardKind::SkFlanking);
    }

    static Trigger* mop_msv_sk_shadow_kite(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv sk shadow kite", MopMsv::HazardKind::SkShadowKite);
    }

    static Trigger* mop_msv_sk_shadow(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv sk shadow", MopMsv::HazardKind::SkShadow);
    }

    static Trigger* mop_msv_el_floorless(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv el floorless", MopMsv::HazardKind::ElFloorless);
    }

    static Trigger* mop_msv_el_annihilation(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv el annihilation", MopMsv::HazardKind::ElAnnihilation);
    }

    static Trigger* mop_msv_el_breath(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv el breath", MopMsv::HazardKind::ElBreath);
    }

    static Trigger* mop_msv_el_wall(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv el wall", MopMsv::HazardKind::ElWall);
    }

    static Trigger* mop_msv_we_arc(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv we arc", MopMsv::HazardKind::WeArc);
    }

    static Trigger* mop_msv_we_smash(PlayerbotAI* botAI)
    {
        return new MopMsvHazardTrigger(botAI, "mop msv we smash", MopMsv::HazardKind::WeSmash);
    }
};

#endif
