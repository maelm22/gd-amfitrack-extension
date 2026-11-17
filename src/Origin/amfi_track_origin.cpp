#include "amfi_track_origin.h"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/signal.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "lib_AmfiProt_Amfitrack.hpp"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// The SDK's protocol headers force #pragma pack(1) without restoring it.
// Preset pack(1) so their pragma is a no-op (suppresses -Wpragma-pack) and
// pop the previous alignment afterwards so godot-cpp layouts stay default.

namespace godot {
AmfiTrackOrigin::AmfiTrackOrigin() :
		amfi_track(AMFITRACK::getInstance()) {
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

	ClassDB::bind_method(
			D_METHOD("is_device_active", "id"),
			&AmfiTrackOrigin::isDeviceActive);

	ADD_PROPERTY(PropertyInfo(
						 Variant::FLOAT,
						 "world_scale"),
			"set_world_scale", "get_world_scale");

	ADD_PROPERTY(PropertyInfo(
						 Variant::BOOL,
						 "current"),
			"set_current", "get_current");

	ADD_SIGNAL(MethodInfo(
			"device_connected",
			PropertyInfo(Variant::INT, "device_id")));

	ADD_SIGNAL(MethodInfo(
			"device_disconnected",
			PropertyInfo(Variant::INT, "device_id")));

	ADD_SIGNAL(MethodInfo(
			"updatedMainLoop",
			PropertyInfo(Variant::FLOAT, "delta")));
}

void AmfiTrackOrigin::_ready() {
	if (Engine::get_singleton()->is_editor_hint()) {
		set_process(false);
		return;
	}

	if (!initialized) {
		amfi_track.initialize_amfitrack();
		//amfi_track.start_amfitrack_task();
		initialized = true;
		active = true;
		worker.instantiate();
		worker->start(callable_mp(this, &AmfiTrackOrigin::AmfitrackUpdate), Thread::PRIORITY_NORMAL);
	}

	for (int device_id = 2; device_id <= 16; ++device_id) {
		previous_device_active[device_id] = amfi_track.getDeviceActive(device_id);
	}

	// You could initialise AMFITRACK here later.
}


void AmfiTrackOrigin::_notification(int p_what) {
	// Prevents this from running in the editor, only during game mode. In Godot 4.3+ use Runtime classes.
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}

	switch (p_what) {
		case NOTIFICATION_READY: {
			
		} break;
		case NOTIFICATION_EXIT_TREE: { // Thread must be disposed (or "joined"), for portability.
			
		} break;
	}
}

void AmfiTrackOrigin::_process(double delta) {
	// Suppress the unused-variable warning until delta is needed.
	(void)delta;

	if (initialized && current) {
		update_device_state_signals();
	}
}

void AmfiTrackOrigin::update_device_state_signals() {
	for (int device_id = 2; device_id <= 16; ++device_id) {
		const bool active_now = amfi_track.getDeviceActive(device_id);

		if (active_now && !previous_device_active[device_id]) {
			emit_signal("device_connected", device_id);
		} else if (!active_now && previous_device_active[device_id]) {
			emit_signal("device_disconnected", device_id);
		}

		previous_device_active[device_id] = active_now;
	}
}

void AmfiTrackOrigin::AmfitrackUpdate(){
	while (active) {
		if (current && initialized) {
			amfi_track.amfitrack_main_loop();
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(4));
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

void AmfiTrackOrigin::_exit_tree() {
	// The AMFITRACK SDK is a process-wide singleton (AMFITRACK::getInstance()).
	// We intentionally leave `initialized` set so that re-entering the tree or
	// adding another origin reuses the already-initialized SDK instead of
	// re-opening USB. The singleton is released automatically at process exit.
	// 
	active = false;
	// Wait until it exits.
	if (worker.is_valid()) {
		worker->wait_to_finish();
	}

	worker.unref();
}

bool AmfiTrackOrigin::isDeviceActive(int id) const {
	return amfi_track.getDeviceActive(id);
}

lib_AmfiProt_Amfitrack_Pose_t AmfiTrackOrigin::getDevicePosition(int id) const {
	lib_AmfiProt_Amfitrack_Pose_t Pose = lib_AmfiProt_Amfitrack_Pose_t();
	/* Get the pose from AMFITRACK Sensor device ID 2 */
	if (current && initialized) {
		amfi_track.getDevicePose(id, &Pose);
	}
	return Pose;
}

lib_AmfiProt_Amfitrack_IMU_t AmfiTrackOrigin::getDeviceIMU(int id) const {
	lib_AmfiProt_Amfitrack_IMU_t Imu = lib_AmfiProt_Amfitrack_IMU_t();
	if (current && initialized) {
		amfi_track.getDeviceIMU(id, &Imu);
	}
	return Imu;
}

lib_AmfiProt_Amfitrack_Sensor_Measurement_t AmfiTrackOrigin::getDeviceSensor(int id) const {
	lib_AmfiProt_Amfitrack_Sensor_Measurement_t Sensor = lib_AmfiProt_Amfitrack_Sensor_Measurement_t();
	if (current && initialized) {
		amfi_track.getSensorMeasurements(id, &Sensor);
	}
	return Sensor;
}
} // namespace godot
