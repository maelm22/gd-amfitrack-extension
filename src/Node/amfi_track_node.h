#pragma once
#include "amfi_track_origin.h"
#include "Variables/variables.h"
#include "godot_cpp/classes/engine.hpp"
#include "godot_cpp/classes/node3d.hpp"
#include "godot_cpp/variant/vector3.hpp"

#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>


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

class AmfiTrackNode : public Node3D {
	GDCLASS(AmfiTrackNode, Node3D);

protected:
	static void _bind_methods();

private:
	AmfiTrackOrigin *origin = nullptr;
	DeviceId id = DeviceId::Device2;
	MovementType movementType = MovementType::Teleport;
	float threshold = 0.01;
	void setId(int newID);
	int getID() const;
	void setThreshold(float nextThreshold);
	float getThreshold() const;
	int getMovementType() const;
	void setMovementType(int newMovementType);
	void UpdatePosition(
			const lib_AmfiProt_Amfitrack_Pose_t &pose,
			double delta);
	void UpdateRotation(
			const lib_AmfiProt_Amfitrack_Pose_t &pose);
	void UpdatePositionandRotation(double delta);

public:
	void _ready() override;
	void _process(double delta) override;
	void _exit_tree() override;

	Ref<AmfitrackImu> getImu() const;
	Ref<AmfitrackPose> getPose() const;
	Ref<AmfitrackSensorMeasurement> getSensor() const;

	virtual PackedStringArray _get_configuration_warnings() const override;

};
} //namespace godot
