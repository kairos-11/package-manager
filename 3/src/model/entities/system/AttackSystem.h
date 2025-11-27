#pragma once


#include "stdexcept"
#include "../../repository/level/Level.h"
#include "../components/AttackerMark.h"
#include "../components/VictimMark.h"
#include "../components/Shooting.h"
#include "../components/Carrying.h"
#include "../components/CountableInside.h"
#include "../components/MeleeAttacking.h"
#include "../components/Tile.h"
#include "../components/GlassTile.h"
#include "../components/SplitterTile.h"
#include "../components/Character.h"
#include "../components/Position.h"
#include "../components/Alive.h"
#include "../components/Dead.h"




class AttackSystem {
public:


    double update(Level& level){
        auto attackers = level.query<AttackerMark>();
        auto victims = level.query<VictimMark>();

        if (attackers.empty() || victims.empty()){
            throw std::invalid_argument("No attackers or victims in repository");
        }
        double damage;
        size_t time;
        size_t* ammo = nullptr;
        for (auto& attacker : attackers){

            for (auto& victim : victims){

                if (level.get<Shooting>(attacker) && level.get<Carrying>(attacker)->item_carried){
                    auto weapon = level.get<Carrying>(attacker)->item_carried;
                    ammo = &weapon->get_component<CountableInside>()->current_count;
                    if (ammo != 0){
                        auto weapon_stats = weapon->get_component<Shootable>();
                        auto attacker_stats = level.get<Shooting>(attacker);

                        time = weapon_stats->time_for_shot;
                    }
                    
                } else if (level.get<MeleeAttacking>) {
                    auto attacker_coords = level.get<Position>(attacker)->position;
                    auto victim_coords = level.get<Position>(victim)->position;

                    if std::max(std::abs(attacker_coords.first - victim_coords.first), std::abs(attacker_coords.second - victim_coords.second)){
                        throw std::invalid_argument("Selected Entity is too far to melee attack")
                    }

                    auto attacker_stats = level.get<MeleeAttacking>(attacker);
                    
                    time = attacker_stats->time_for_melee;

                } else {
                    throw std::invalid_argument("Selected Entity cant attack")
                }

                if (level.get_current_time_left() - time > 0){
                    throw std::invalid_argument("No time for attack")
                }

                damage = attacker_stats->accuracy * attacker_stats->damage;
                
                if (level.get<Tile>(victim) && (level.get<GlassTile>(victim) || level.get<SplitterTile>(victim))){
                    victim->remove_component<GlassTile>();
                    victim->remove_component<Splittertile>();
                    victim->add_component<FloorTile>();

                } else if (level.get<Character>(victim)){
                    auto victim_stats = victim->get_component<Character>();
                    if (level.get<Alive>(victim)){
                        victim_stats->current_health -= damage;
                        if (victim_stats->current_health <= 0) {
                            victim->remove_component<Alive>();
                            victim->add_component<Dead>();
                        }
                    }

                } else {
                    throw std::invalid_argument("Selected Entity cant take damage");
                }

                level.set_current_time_left(level.get_current_time_left - time);
                if (ammo){
                    ammo--;
                }
                
            }

            return damage;
  
        }
    }
};