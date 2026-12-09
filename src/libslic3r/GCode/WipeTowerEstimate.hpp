#pragma once

#include <optional>
#include <vector>

#include "../BoundingBox.hpp"
#include "../Point.hpp"
#include "../Polygon.hpp"

namespace Slic3r {

class ConfigBase;
enum class PrintSequence;
enum class WipeTowerType;

// Pre-slice footprint of the wipe tower, shared by validation (Print), the GUI's placement
// clamp/preview/arrange and the CLI placement. The arithmetic is shared; the inputs below are
// not, so a change to how one caller derives them has to be mirrored in the others.
struct WipeTowerFootprint
{
    double width      = 0.; // effective width: equals depth for a rib wall, which squares the tower
    double depth      = 0.; // 0 when these inputs imply no tower
    double height     = 0.; // tallest object; drives the stability floor and the auto brim
    double brim_width = 0.; // printed width: auto (-1) resolved by height, laid in whole loops
};

// Which planner builds the tower: Bambu Lab printers always get Type1, the rest follow
// wipe_tower_type. The rule Print::wipe_tower_type() and the CLI apply, read off the config so
// the GUI and CLI placement can resolve it without a Print.
WipeTowerType resolve_wipe_tower_type(const ConfigBase &config);

// First-layer outline of an estimated tower in tower-local scaled coordinates, brim excluded:
// the body box, or for a Type2 cone wall the box unioned with the cone's base. The preview,
// the placement margin and validation all take the outline from here so they cannot disagree
// about whether a cone exists.
Polygon estimate_wipe_tower_first_layer_outline(const ConfigBase &config, WipeTowerType tower_type, double width, double depth, double height);

// filament_ids:  0-based filaments purged on the plate. The config cannot see custom G-code tool
//                changes, so ids derived from the model must include them
//                (Print::extruders(true)) or a real tower is sized as if it were never built.
//                A mixed slot may be passed as itself or already expanded: it is sized as its
//                physical components either way, since those are all the tower ever purges.
// layer_height:  thinnest layer the objects are sliced at. The first layer is folded in here.
//
// A raft is deliberately not a reason: normalize_fdm_2 clears enable_prime_tower for a plate
// purging one filament unless smooth timelapse or wrapping detection is on.
WipeTowerFootprint estimate_wipe_tower_footprint(const ConfigBase                &config,
                                                 WipeTowerType                    tower_type,
                                                 const std::vector<unsigned int> &filament_ids,
                                                 double                           layer_height,
                                                 double                           max_object_height);

// Whether a prime tower is PRINTED for a plate. The footprint estimate above answers how big a
// tower is and never reads enable_prime_tower or print_sequence, so it reports a size for a plate
// that prints no tower at all; the authority is DynamicPrintConfig::normalize_fdm_2(), which clears
// enable_prime_tower before the plate is sliced. This mirrors that rule so pre-slice consumers can
// ask it without mutating a config, and a test pins the two together.
//
// Pass the plate's effective print sequence and its number of printable instances.
// used_filaments: the plate's filament SLOTS as authored - a mixed slot counts once, matching
//                 Print::extruders(), which is what normalize_fdm_2 is handed.
// has_mixed_filament: filament_is_mixed is a PROJECT option, so it is passed rather than read -
//                 `config` only has to carry the print preset's own keys.
bool prime_tower_is_printed(const ConfigBase &config, PrintSequence print_sequence, int used_filaments, int num_instances, bool has_mixed_filament);

// Where to put a tower whose saved position no longer fits: of the anchors (the tower's
// position) inside `anchor_bounds`, the one nearest `target` whose `footprint` touches none of
// the `obstacles`. `footprint` is relative to the anchor, brim included; an obstacle is taken
// as its convex hull. Empty when every anchor in bounds meets an obstacle. All coordinates scaled.
std::optional<Point> nearest_clear_wipe_tower_anchor(const BoundingBox &anchor_bounds, const Polygon &footprint,
                                                     const Polygons &obstacles, const Point &target);

// Rotated, brim-included tower-local footprint polygon (scaled) for an estimated WipeTowerFootprint.
Polygon build_estimated_wipe_tower_local_footprint(const ConfigBase &config, WipeTowerType tower_type,
                                                   const WipeTowerFootprint &footprint, double rotation_deg);

struct PerInstanceWipeTowerInput
{
    Polygon instance_hull;         // bed-frame scaled convex hull of this instance
    double  object_height = 0.;    // object height in mm
    bool    needs_tower   = false; // true if this instance needs a prime tower
    Polygon tower_local_footprint; // rotated, brim-included tower footprint relative to anchor (scaled)
};

struct PerInstanceWipeTowerPlacement
{
    bool  has_tower = false;
    Vec2d position  = Vec2d::Zero(); // bed-frame mm anchor (analogous to wipe_tower_x/y)
    bool  clear     = false;         // true if placed without colliding with any obstacle
};

// Deterministically auto-places one prime tower per instance that has needs_tower == true.
// Each tower is placed near its parent instance (separated by self_gap) while respecting
// seq_clearance from every other instance and already-placed tower, staying inside printable_bbox
// and outside exclusion_areas.
std::vector<PerInstanceWipeTowerPlacement> place_per_instance_wipe_towers(
    const std::vector<PerInstanceWipeTowerInput> &instances,
    const BoundingBox                            &printable_bbox,
    const Polygons                               &exclusion_areas,
    coord_t                                       self_gap,
    coord_t                                       seq_clearance);

} // namespace Slic3r
