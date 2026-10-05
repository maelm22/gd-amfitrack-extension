#include "amfi_track_origin.h"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/variant.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// The SDK's protocol headers force #pragma pack(1) without restoring it.
// Preset pack(1) so their pragma is a no-op (suppresses -Wpragma-pack) and
// pop the previous alignment afterwards so godot-cpp layouts stay default.
#pragma pack(push)
#pragma pack(1)
#include "Amfitrack.hpp"
#pragma pack(pop)

namespace godot {

AmfiTrackOrigin::AmfiTrackOrigin() : amfi_track(AMFITRACK::getInstance()) {
	set_process(true);
}

static bool initialized = false;

void AmfiTrackOrigin::_bind_methods() {
	ClassDB::bind_method(
			D_METHOD("set_world_scale", "value"),
			&AmfiTrackOrigin::set_world_scale);

	ClassDB::bind_method(
			D_METHOD("get_world_scale"),
			&AmfiTrackOrigin::get_world_scale);

	ClassDB::bind_method(
			D_METHOD("get_current"),
			&AmfiTrackOrigin::get_current);

	ClassDB::bind_method(
			D_METHOD("set_current", "value"),
			&AmfiTrackOrigin::set_current);

	ADD_PROPERTY(PropertyInfo(
						 Variant::FLOAT,
						 "world_scale"),
			"set_world_scale", "get_world_scale");

	ADD_PROPERTY(PropertyInfo(
						 Variant::BOOL,
						 "current"),
			"set_current", "get_current");
}

void AmfiTrackOrigin::_ready() {
	if (!initialized) {
		amfi_track.initialize_amfitrack();
		initialized = true;
	}

	UtilityFunctions::print("AmfiTrackOrigin is ready");

	// You could initialise AMFITRACK here later.
}

void AmfiTrackOrigin::_process(double delta) {
	// Suppress the unused-variable warning until delta is needed.
	(void)delta;

	// AMFITRACK polling can be added here later.
	if (current && initialized) {
		amfi_track.amfitrack_main_loop();
	}
}

void AmfiTrackOrigin::set_current(const bool &value) {
	current = value;
}

bool AmfiTrackOrigin::get_current() const {
	return current;
}

void AmfiTrackOrigin::set_world_scale(const float &value) {
	world_scale = value;
}

float AmfiTrackOrigin::get_world_scale() const {
	return world_scale;
}

} // namespace godot
