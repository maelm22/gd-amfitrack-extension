#include "amfi_track_origin.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/property_info.hpp>

namespace godot {

std::atomic<int> AmfiTrackOrigin::live_origins{0};

AmfiTrackOrigin::AmfiTrackOrigin() :
		amfi_track(AMFITRACK::getInstance()) {
}

void AmfiTrackOrigin::_bind_methods() {
	ClassDB::bind_method(
			D_METHOD("set_world_scale", "value"),
			&AmfiTrackOrigin::set_world_scale);
	ClassDB::bind_method(
			D_METHOD("get_world_scale"),
			&AmfiTrackOrigin::get_world_scale);
	ClassDB::bind_method(
			D_METHOD("is_device_active", "id"),
			&AmfiTrackOrigin::is_device_active);

	ADD_PROPERTY(
			PropertyInfo(Variant::FLOAT, "world_scale"),
			"set_world_scale",
			"get_world_scale");
}

void AmfiTrackOrigin::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		set_process(false);
		return;
	}

	// The first origin to enter the tree owns the process-wide SDK session.
	if (live_origins.fetch_add(1) == 0) {
		// Initializes the USB monitor and protocol layer.
		amfi_track.init();
		// Starts the SDK's own background polling thread. The extension must
		// not create a competing thread or poll the SDK itself.
		amfi_track.start_task();
	}
}

void AmfiTrackOrigin::_exit_tree() {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	// The last origin leaving the tree stops the SDK background thread and
	// closes the USB handles, so stopping the game fully releases the devices.
	// HIDMonitor::shutdown() resets its state, so a later re-entry to the tree
	// re-initializes cleanly via _ready().
	if (live_origins.fetch_sub(1) == 1) {
		amfi_track.stop_task();
	}
}

void AmfiTrackOrigin::set_world_scale(float value) {
	world_scale = value;
}

float AmfiTrackOrigin::get_world_scale() const {
	return world_scale;
}

bool AmfiTrackOrigin::is_device_active(int id) const {
	AMFITRACK_Sensor sensor;
	return amfi_track.get_sensor(
			static_cast<uint8_t>(id), &sensor) && sensor.active;
}

bool AmfiTrackOrigin::get_device(int id, AMFITRACK_Sensor &p_sensor) const {
	return amfi_track.get_sensor(
			static_cast<uint8_t>(id), &p_sensor);
}

} // namespace godot