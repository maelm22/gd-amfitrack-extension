#include "amfi_track_node.h"

#include "Origin/amfi_track_origin.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/method_info.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/core/property_info.hpp>
#include <godot_cpp/variant/quaternion.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace godot {

void AmfiTrackNode::_bind_methods() {
	ClassDB::bind_method(
			D_METHOD("set_id", "value"),
			&AmfiTrackNode::setId);
	ClassDB::bind_method(
			D_METHOD("get_id"),
			&AmfiTrackNode::getID);
	ClassDB::bind_method(
			D_METHOD("set_threshold", "threshold"),
			&AmfiTrackNode::setThreshold);
	ClassDB::bind_method(
			D_METHOD("get_threshold"),
			&AmfiTrackNode::getThreshold);
	ClassDB::bind_method(
			D_METHOD("set_move_speed", "value"),
			&AmfiTrackNode::setMoveSpeed);
	ClassDB::bind_method(
			D_METHOD("get_move_speed"),
			&AmfiTrackNode::getMoveSpeed);
	ClassDB::bind_method(
			D_METHOD("set_movement_type", "movement_type"),
			&AmfiTrackNode::setMovementType);
	ClassDB::bind_method(
			D_METHOD("get_movement_type"),
			&AmfiTrackNode::getMovementType);

	ClassDB::bind_method(D_METHOD("get_pose"), &AmfiTrackNode::getPose);
	ClassDB::bind_method(D_METHOD("get_imu"), &AmfiTrackNode::getImu);
	ClassDB::bind_method(D_METHOD("get_sensor"), &AmfiTrackNode::getSensor);

	ADD_PROPERTY(
			PropertyInfo(
					Variant::INT,
					"device_id",
					PROPERTY_HINT_ENUM,
					"Device2:2,Device3:3,Device4:4,"
					"Device5:5,Device6:6,Device7:7,Device8:8,"
					"Device9:9,Device10:10,Device11:11,Device12:12,"
					"Device13:13,Device14:14,Device15:15,Device16:16"),
			"set_id",
			"get_id");
	ADD_PROPERTY(
			PropertyInfo(Variant::FLOAT, "threshold"),
			"set_threshold",
			"get_threshold");
	ADD_PROPERTY(
			PropertyInfo(Variant::FLOAT, "move_speed"),
			"set_move_speed",
			"get_move_speed");
	ADD_PROPERTY(
			PropertyInfo(
					Variant::INT,
					"movement_type",
					PROPERTY_HINT_ENUM,
					"Teleport:0,MoveToward:1"),
			"set_movement_type",
			"get_movement_type");

	ADD_SIGNAL(MethodInfo("tracking_lost"));
	ADD_SIGNAL(MethodInfo("tracking_recovered"));
}

void AmfiTrackNode::_ready() {
	AmfiTrackOrigin *parent =
			Object::cast_to<AmfiTrackOrigin>(get_parent());

	if (parent == nullptr) {
		UtilityFunctions::push_error(
				"AmfiTrackNode must be a child of an AmfiTrackOrigin.");
		set_process(false);
		return;
	}
	origin = parent;

	if (Engine::get_singleton()->is_editor_hint()) {
		set_process(false);
		return;
	}

	set_rotation_edit_mode(Node3D::ROTATION_EDIT_MODE_QUATERNION);
}

void AmfiTrackNode::_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	if (origin == nullptr) {
		return;
	}

	// One locked snapshot per frame. When the device is not present the node
	// keeps its last transform instead of snapping to a zeroed pose.
	AMFITRACK_Sensor sensor;
	if (!origin->get_device(getID(), sensor)) {
		return;
	}

	// Emit tracking transitions when crossing the tracking boundary. Only
	// POSE_STATE_TRACKING counts as tracked; every other state (including
	// uncertain tracking) counts as lost.
	const bool tracking =
			sensor.status.Pose_state == POSE_STATE_TRACKING;
	if (tracking != was_tracking) {
		was_tracking = tracking;
		emit_signal(
					tracking ? "tracking_recovered" : "tracking_lost");
	}

	UpdatePosition(sensor.pose, delta);
	UpdateRotation(sensor.pose);
}

void AmfiTrackNode::_exit_tree() {
	origin = nullptr;
}

void AmfiTrackNode::UpdatePosition(
		const Pose_t &pose,
		double delta) {
	// The AmfiTrack frame is Z-up; Godot is Y-up. Re-express the position as
	// (y, z, x) so the tracked axes line up with the scene.
	Vector3 next_position(
			pose.Position_Y,
			pose.Position_Z,
			pose.Position_X);
	if (!next_position.is_finite()) {
		return;
	}
	if (origin != nullptr) {
		next_position *= origin->get_world_scale();
	}

	real_t distance = get_position().distance_to(next_position);
	if (distance <= threshold) {
		return;
	}

	switch (movementType) {
		case MovementType::MoveToward:
			set_position(
					get_position().move_toward(
							next_position, delta * move_speed));
			break;

		case MovementType::Teleport:
			set_position(next_position);
			break;
	}
}

void AmfiTrackNode::UpdateRotation(
		const Pose_t &pose) {
	// Same axis permutation as UpdatePosition: (x, y, z, w) -> (y, z, x, w).
	// A cyclic permutation is a proper rotation, so re-ordering the quaternion
	// components matches the re-ordered position frame.
	Quaternion q(
			pose.Orientation_Y,
			pose.Orientation_Z,
			pose.Orientation_X,
			pose.Orientation_W);

	// A zero or NaN quaternion would poison the node transform permanently;
	// skip the update instead.
	if (!q.is_finite() || q.length_squared() < 1e-12) {
		return;
	}

	set_quaternion(q.normalized());
}

void AmfiTrackNode::setId(int new_id) {
	if (new_id < static_cast<int>(DeviceId::Device2) ||
			new_id > static_cast<int>(DeviceId::Device16)) {
		return;
	}

	id = static_cast<DeviceId>(new_id);
}

int AmfiTrackNode::getID() const {
	return static_cast<int>(id);
}

int AmfiTrackNode::getMovementType() const {
	return static_cast<int>(movementType);
}

void AmfiTrackNode::setMovementType(int new_movement_type) {
	if (new_movement_type < 0 ||
			new_movement_type > static_cast<int>(MovementType::MoveToward)) {
		return;
	}
	movementType = static_cast<MovementType>(new_movement_type);
}

void AmfiTrackNode::setThreshold(float next_threshold) {
	threshold = next_threshold;
}

float AmfiTrackNode::getThreshold() const {
	return threshold;
}

void AmfiTrackNode::setMoveSpeed(float value) {
	// Negative speeds would move the node away from the target.
	move_speed = value < 0.0f ? 0.0f : value;
}

float AmfiTrackNode::getMoveSpeed() const {
	return move_speed;
}

Ref<AmfitrackPose> AmfiTrackNode::getPose() const {
	if (origin == nullptr) {
		return Ref<AmfitrackPose>();
	}

	AMFITRACK_Sensor sensor;
	if (!origin->get_device(getID(), sensor)) {
		return Ref<AmfitrackPose>();
	}

	Ref<AmfitrackPose> pose;
	pose.instantiate();
	pose->set_native(sensor.pose);
	return pose;
}

Ref<AmfitrackImu> AmfiTrackNode::getImu() const {
	if (origin == nullptr) {
		return Ref<AmfitrackImu>();
	}

	AMFITRACK_Sensor sensor;
	if (!origin->get_device(getID(), sensor)) {
		return Ref<AmfitrackImu>();
	}

	Ref<AmfitrackImu> imu;
	imu.instantiate();
	imu->set_native(sensor.imu);
	return imu;
}

Ref<AmfitrackSensorMeasurement> AmfiTrackNode::getSensor() const {
	if (origin == nullptr) {
		return Ref<AmfitrackSensorMeasurement>();
	}

	AMFITRACK_Sensor sensor;
	if (!origin->get_device(getID(), sensor)) {
		return Ref<AmfitrackSensorMeasurement>();
	}

	Ref<AmfitrackSensorMeasurement> sensor_measurement;
	sensor_measurement.instantiate();
	sensor_measurement->set_native(sensor.status, sensor.calcId);
	return sensor_measurement;
}

} // namespace godot