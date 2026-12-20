/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

// Heart of Fear strategy "mop-hof" - trigger context.

#ifndef PLAYERBOTS_MOPHOFTRIGGERCONTEXT_H
#define PLAYERBOTS_MOPHOFTRIGGERCONTEXT_H

#include "AiObjectContext.h"
#include "MopHofTriggers.h"
#include "NamedObjectContext.h"

class MopHofTriggerContext : public NamedObjectContext<Trigger>
{
public:
    MopHofTriggerContext()
    {
        creators["mop hof zl pheromones"] = &MopHofTriggerContext::mop_hof_zl_pheromones;
        creators["mop hof zl noise zone"] = &MopHofTriggerContext::mop_hof_zl_noise_zone;
        creators["mop hof zl sonic ring"] = &MopHofTriggerContext::mop_hof_zl_sonic_ring;
        creators["mop hof ty tornado"] = &MopHofTriggerContext::mop_hof_ty_tornado;
        creators["mop hof ty unseen stack"] = &MopHofTriggerContext::mop_hof_ty_unseen_stack;
        creators["mop hof gl underneath"] = &MopHofTriggerContext::mop_hof_gl_underneath;
        creators["mop hof gl trail"] = &MopHofTriggerContext::mop_hof_gl_trail;
        creators["mop hof mj blade"] = &MopHofTriggerContext::mop_hof_mj_blade;
        creators["mop hof mj wind bomb"] = &MopHofTriggerContext::mop_hof_mj_wind_bomb;
        creators["mop hof mj resin"] = &MopHofTriggerContext::mop_hof_mj_resin;
        creators["mop hof us scalpel"] = &MopHofTriggerContext::mop_hof_us_scalpel;
        creators["mop hof us burning amber"] = &MopHofTriggerContext::mop_hof_us_burning_amber;
        creators["mop hof sz cry of terror"] = &MopHofTriggerContext::mop_hof_sz_cry_of_terror;
        creators["mop hof sz consuming terror"] = &MopHofTriggerContext::mop_hof_sz_consuming_terror;
        creators["mop hof sz vision"] = &MopHofTriggerContext::mop_hof_sz_vision;
        creators["mop hof focus target"] = &MopHofTriggerContext::mop_hof_focus_target;
    }

private:
    static Trigger* mop_hof_zl_pheromones(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl pheromones", MopHof::HazardKind::ZlPheromones);
    }

    static Trigger* mop_hof_zl_noise_zone(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl noise zone", MopHof::HazardKind::ZlNoiseZone);
    }

    static Trigger* mop_hof_zl_sonic_ring(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof zl sonic ring", MopHof::HazardKind::ZlSonicRing);
    }

    static Trigger* mop_hof_ty_tornado(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof ty tornado", MopHof::HazardKind::TyTornado);
    }

    static Trigger* mop_hof_ty_unseen_stack(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof ty unseen stack", MopHof::HazardKind::TyUnseenStack);
    }

    static Trigger* mop_hof_gl_underneath(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof gl underneath", MopHof::HazardKind::GlUnderneath);
    }

    static Trigger* mop_hof_gl_trail(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof gl trail", MopHof::HazardKind::GlTrail);
    }

    static Trigger* mop_hof_mj_blade(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof mj blade", MopHof::HazardKind::MjBlade);
    }

    static Trigger* mop_hof_mj_wind_bomb(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof mj wind bomb", MopHof::HazardKind::MjWindBomb);
    }

    static Trigger* mop_hof_mj_resin(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof mj resin", MopHof::HazardKind::MjResin);
    }

    static Trigger* mop_hof_us_scalpel(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof us scalpel", MopHof::HazardKind::UsScalpel);
    }

    static Trigger* mop_hof_us_burning_amber(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof us burning amber", MopHof::HazardKind::UsBurningAmber);
    }

    static Trigger* mop_hof_sz_cry_of_terror(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof sz cry of terror", MopHof::HazardKind::SzCryOfTerror);
    }

    static Trigger* mop_hof_sz_consuming_terror(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof sz consuming terror", MopHof::HazardKind::SzConsumingTerror);
    }

    static Trigger* mop_hof_sz_vision(PlayerbotAI* botAI)
    {
        return new MopHofHazardTrigger(botAI, "mop hof sz vision", MopHof::HazardKind::SzVision);
    }

    static Trigger* mop_hof_focus_target(PlayerbotAI* botAI) { return new MopHofFocusTrigger(botAI); }
};

#endif
