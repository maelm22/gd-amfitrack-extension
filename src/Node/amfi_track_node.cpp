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

	ADD_PROPERTY(PropertyInfo(Variant::INT, "movement type", PROPERTY_HINT_ENUM, "Teleport:0, MoveToward:1"), "set_movement_type", "get_movement_type");
}

void AmfiTrackNode::UpdatePositionandRotation(double delta) {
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
			pose.orientation_x,
			pose.orientation_z,
			pose.orientation_y,
			pose.orientation_w);

	if (!q.is_finite() || q.length_squared() < 1e-12) {
		return; // Skip invalid rotation.
	}

	set_quaternion(q.normalized());
}

void AmfiTrackNode::_ready() {
	// Add initialization logic here.
	AmfiTrackOrigin *parent =
			Object::cast_to<AmfiTrackOrigin>(get_parent());

	if (parent == nullptr) {
		UtilityFunctions::push_error(
				"AmfitrackNode must be a child of ExpectedParent.");
		set_process(false);
		return;
	}
	if (Engine::get_singleton()->is_editor_hint()) {
		set_process(false);
		return;
	}
	origin = Object::cast_to<AmfiTrackOrigin>(get_parent());
	origin->connect("updatedMainLoop",
			callable_mp(this, &AmfiTrackNode::UpdatePositionandRotation));

	set_rotation_edit_mode(Node3D::ROTATION_EDIT_MODE_QUATERNION);
}

void AmfiTrackNode::_process(double delta) {
	if (Engine::get_singleton()->is_editor_hint()) {
		AmfiTrackOrigin *parent =
				Object::cast_to<AmfiTrackOrigin>(get_parent());

		if (parent == nullptr) {
			UtilityFunctions::push_error(
					"AmfitrackNode must be a child of ExpectedParent.");
			set_process(false);
			return;
		}
		set_process(false);
		return;
	}

	//UpdatePosition(delta);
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
	movementType = static_cast<MovementType>(newMovementType);
}

} // namespace godot
