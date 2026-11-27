#include "t_removing_projectile_system.hpp"

#include "t_shooting_game_scene.hpp"
#include "t_remove_projectile_event.hpp"

#include <iterator>


namespace
{
    class t_remove_projectile_subsystem
    {
    };
}


t_removing_projectile_system::t_removing_projectile_system(t_shooting_game_scene& game_scene)
    : _game_scene { game_scene }
{
}

void t_removing_projectile_system::update(const t_update_delta_time_value delta_time)
{
    (void) delta_time;

    using t_projectile_entry_holder = t_entry_holder<t_projectile_context>;

    t_projectile_entry_holder& projectile_holder = _game_scene.get_mutable_entry_holder<t_projectile_context>();

    t_projectile_entry_holder::t_entry_holder_container& container = projectile_holder.get_mutable_container();

    struct t_sorting_projectile_comparator
    {
        const bool operator()(const t_projectile_context& lhs_projectile, const t_projectile_context& rhs_projectile) const
        {
            return lhs_projectile._is_alive > rhs_projectile._is_alive;
        }
    };

    std::sort(container.begin(), container.end(), std::move(t_sorting_projectile_comparator {}));

    struct t_finding_destroyed_projectile_predicate
    {
        const bool operator()(const t_projectile_context& projectile) const
        {
            return projectile._is_alive == false;
        }
    };

    t_projectile_entry_holder::t_entry_holder_container_constant_iterator found = std::find_if(container.begin(), container.end(), std::move(t_finding_destroyed_projectile_predicate {}));

    container.erase(found, container.cend());
}
