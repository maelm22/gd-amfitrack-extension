#pragma once

#include "Origin/amfi_track_origin.h"
#include "Variables/variables.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/ref.hpp>

namespace godot {

enum class DeviceId : int {
	Device2 = 2,
	Device3 = 3,
	Device4 = 4,
	Device5 = 5,
	Device6 = 6,
	Device7 = 7,
	Device8 = 8,
	Device9 = 9,
	Device10 = 10,
	Device11 = 11,
	Device12 = 12,
	Device13 = 13,
	Device14 = 14,
	Device15 = 15,
	Device16 = 16
};

enum class MovementType : int {
	Teleport,
	MoveToward,
};

// Per-sensor tracker. Must be a direct child of an AmfiTrackOrigin, which
// owns the SDK session and the snapshot this node reads each frame.
class AmfiTrackNode : public Node3D {
	GDCLASS(AmfiTrackNode, Node3D);

protected:
	static void _bind_methods();

private:
	AmfiTrackOrigin *origin = nullptr;
	DeviceId id = DeviceId::Device2;
	MovementType movementType = MovementType::Teleport;
	float threshold = 0.01f;
	float move_speed = 2.0f;

	// Tracks whether the device was in POSE_STATE_TRACKING on the previous
	// processed frame, to emit tracking_lost/tracking_recovered on transitions.
	bool was_tracking = false;

	void setId(int new_id);
	int getID() const;
	void setThreshold(float next_threshold);
	float getThreshold() const;
	void setMoveSpeed(float value);
	float getMoveSpeed() const;
	int getMovementType() const;
	void setMovementType(int new_movement_type);

	void UpdatePosition(const Pose_t &pose, double delta);
	void UpdateRotation(const Pose_t &pose);

public:
	void _ready() override;
	void _process(double delta) override;
	void _exit_tree() override;

	Ref<AmfitrackImu> getImu() const;
	Ref<AmfitrackPose> getPose() const;
	Ref<AmfitrackSensorMeasurement> getSensor() const;
};

} // namespace godot