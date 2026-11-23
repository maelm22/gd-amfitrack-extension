#include "amfi_track_node.h"
#include "amfi_track_origin.h"
#include "godot_cpp/classes/global_constants.hpp"
#include "godot_cpp/core/class_db.hpp"
#include "godot_cpp/core/object.hpp"
#include "godot_cpp/core/property_info.hpp"
#include "godot_cpp/variant/callable.hpp"
#include "godot_cpp/variant/quaternion.hpp"
#include "godot_cpp/variant/variant.hpp"
#include "godot_cpp/variant/vector3.hpp"
#include "lib_AmfiProt_Amfitrack.hpp"
#include <cmath>
#include <godot_cpp/variant/quaternion.hpp>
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
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "threshold"), "set_threshold", "get_threshold");

	ClassDB::bind_method(D_METHOD("set_movement_type", "movement_type"), &AmfiTrackNode::setMovementType);
	ClassDB::bind_method(D_METHOD("get_movement_type"), &AmfiTrackNode::getMovementType);

	ADD_PROPERTY(PropertyInfo(Variant::INT, "movement_type", PROPERTY_HINT_ENUM, "Teleport:0, MoveToward:1"), "set_movement_type", "get_movement_type");
}

void AmfiTrackNode::UpdatePositionandRotation(double delta) {
	if (origin == nullptr) {
		return;
	}
	lib_AmfiProt_Amfitrack_Pose_t pose = origin->getDevicePosition(static_cast<int>(id));
	UpdatePosition(pose, delta);
	UpdateRotation(pose);
}

void AmfiTrackNode::UpdatePosition(
		const lib_AmfiProt_Amfitrack_Pose_t &pose,
		double delta) {
	Vector3 next_position(
			pose.position_y_in_m,
			pose.position_z_in_m,
			pose.position_x_in_m);
	if (!next_position.is_finite()) {
		return;
	}
	if (origin != nullptr) {
		const float world_scale = origin->get_world_scale();
		if (!std::isfinite(world_scale)) {
			return;
		}
		next_position *= world_scale;
	}
	real_t distance = get_position().distance_to(next_position);
	if (distance <= threshold) {
		return;
	}
	
	switch (movementType) {
		case MovementType::MoveToward:
			set_position(get_position().move_toward(next_position, delta * 2.0));
			break;

		case MovementType::Teleport:
			set_position(next_position);
			break;
	}
}

void AmfiTrackNode::UpdateRotation(
		const lib_AmfiProt_Amfitrack_Pose_t &pose) {
	Quaternion q(
			pose.orientation_y,
			pose.orientation_z,
			pose.orientation_x,
			pose.orientation_w);

	if (!q.is_finite() || q.length_squared() < 1e-12) {
		return;
	}

	set_quaternion(q.normalized());
}

void AmfiTrackNode::_ready() {
	AmfiTrackOrigin *parent =
			Object::cast_to<AmfiTrackOrigin>(get_parent());

	if (parent == nullptr) {
		UtilityFunctions::push_error(
				"AmfiTrackNode must be a child of an AmfiTrackOrigin.");
		return;
	}
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	origin = parent;
	//origin->connect("updatedMainLoop",callable_mp(this, &AmfiTrackNode::UpdatePositionandRotation));

	set_rotation_edit_mode(Node3D::ROTATION_EDIT_MODE_QUATERNION);
}

void AmfiTrackNode::_process(double delta){
	if (Engine::get_singleton()->is_editor_hint()) {
		return;
	}
	UpdatePositionandRotation(delta);
}

void AmfiTrackNode::_exit_tree() {
	origin = nullptr;
}

void AmfiTrackNode::setThreshold(float nextThreshold) {
	threshold = nextThreshold;
}

float AmfiTrackNode::getThreshold() const {
	return threshold;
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
void AmfiTrackNode::setMovementType(int newMovementType) {
	if (newMovementType < 0 ||
			newMovementType > static_cast<int>(MovementType::MoveToward)) {
		return;
	}
	movementType = static_cast<MovementType>(newMovementType);
}

Ref<AmfitrackPose> AmfiTrackNode::getPose() const {
    if (origin == nullptr) {
        return {};
    }

    const lib_AmfiProt_Amfitrack_Pose_t native_pose =
            origin->getDevicePosition(static_cast<int>(id));

    Ref<AmfitrackPose> pose;
    pose.instantiate();

    pose->set_position_x_in_m(native_pose.position_x_in_m);
    pose->set_position_y_in_m(native_pose.position_y_in_m);
    pose->set_position_z_in_m(native_pose.position_z_in_m);
    pose->set_orientation_x(native_pose.orientation_x);
    pose->set_orientation_y(native_pose.orientation_y);
    pose->set_orientation_z(native_pose.orientation_z);
    pose->set_orientation_w(native_pose.orientation_w);

    return pose;
}

Ref<AmfitrackImu> AmfiTrackNode::getImu() const {
    if (origin == nullptr) {
        return {};
    }

    const lib_AmfiProt_Amfitrack_IMU_t native_imu =
            origin->getDeviceIMU(static_cast<int>(id));

    Ref<AmfitrackImu> imu;
    imu.instantiate();

    imu->set_acceleration_x_in_mg(native_imu.acceleration_x_in_mg);
    imu->set_acceleration_y_in_mg(native_imu.acceleration_y_in_mg);
    imu->set_acceleration_z_in_mg(native_imu.acceleration_z_in_mg);
    imu->set_rotation_x_in_rad_per_sec(native_imu.rotation_x_in_rad_per_sec);
    imu->set_rotation_y_in_rad_per_sec(native_imu.rotation_y_in_rad_per_sec);
    imu->set_rotation_z_in_rad_per_sec(native_imu.rotation_z_in_rad_per_sec);

    return imu;
}

Ref<AmfitrackSensorMeasurement> AmfiTrackNode::getSensor() const {
    if (origin == nullptr) {
        return {};
    }

    const lib_AmfiProt_Amfitrack_Sensor_Measurement_t native_sensor =
            origin->getDeviceSensor(static_cast<int>(id));

    Ref<AmfitrackSensorMeasurement> sensor;
    sensor.instantiate();
    sensor->set_native(native_sensor);

    return sensor;
}

PackedStringArray AmfiTrackNode::_get_configuration_warnings() const {
	PackedStringArray warning;

	Node *parent = get_parent();

	if (Object::cast_to<AmfiTrackOrigin>(parent) == nullptr) {
		warning.append("AmfiTrackNode must be a child of an AmfiTrackOrigin");
	}

	return warning;
}

} // namespace godot
