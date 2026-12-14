#pragma once

#include "AmfitrackDeviceTypes.h"

#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>

namespace godot {

// The macros below generate getter/setter pairs for GDScript properties. Each
// pairs a snake_case GDScript-facing name with the PascalCase field of the
// wrapped SDK struct, so the script API keeps Godot naming conventions while
// the SDK structs stay untouched.

#define EXPOSE_FLOAT_PROPERTY(method_name, native_field) \
	double get_##method_name() const { \
		return static_cast<double>(data.native_field); \
	} \
	void set_##method_name(double value) { \
		data.native_field = static_cast<float>(value); \
	}

// Same as above, but converts through a unit scale (e.g. g -> mg).
#define EXPOSE_SCALED_FLOAT_PROPERTY(method_name, native_field, scale) \
	double get_##method_name() const { \
		return static_cast<double>(data.native_field) * (scale); \
	} \
	void set_##method_name(double value) { \
		data.native_field = static_cast<float>((value) / (scale)); \
	}

#define EXPOSE_INT_PROPERTY(method_name, native_field) \
	int64_t get_##method_name() const { \
		return static_cast<int64_t>(data.native_field); \
	} \
	void set_##method_name(int64_t value) { \
		data.native_field = \
			static_cast<decltype(data.native_field)>(value); \
	}

#define EXPOSE_BOOL_PROPERTY(method_name, native_field) \
	bool get_##method_name() const { return data.native_field; } \
	void set_##method_name(bool value) { data.native_field = value; }

// Snapshot of a sensor's position and orientation (SDK Pose_t).
class AmfitrackPose : public RefCounted {
	GDCLASS(AmfitrackPose, RefCounted);

	Pose_t data{};

protected:
	static void _bind_methods();

public:
	void set_native(const Pose_t &value) { data = value; }
	const Pose_t &get_native() const { return data; }

	EXPOSE_FLOAT_PROPERTY(position_x_in_m, Position_X)
	EXPOSE_FLOAT_PROPERTY(position_y_in_m, Position_Y)
	EXPOSE_FLOAT_PROPERTY(position_z_in_m, Position_Z)
	EXPOSE_FLOAT_PROPERTY(orientation_x, Orientation_X)
	EXPOSE_FLOAT_PROPERTY(orientation_y, Orientation_Y)
	EXPOSE_FLOAT_PROPERTY(orientation_z, Orientation_Z)
	EXPOSE_FLOAT_PROPERTY(orientation_w, Orientation_W)
};

// Snapshot of a sensor's IMU (SDK IMU_t). The SDK reports acceleration in g;
// the *_in_mg properties convert to milli-g to match the previous API.
class AmfitrackImu : public RefCounted {
	GDCLASS(AmfitrackImu, RefCounted);

	IMU_t data{};

protected:
	static void _bind_methods();

public:
	void set_native(const IMU_t &value) { data = value; }
	const IMU_t &get_native() const { return data; }

	EXPOSE_SCALED_FLOAT_PROPERTY(
			acceleration_x_in_mg, Acceleration_X, 1000.0)
	EXPOSE_SCALED_FLOAT_PROPERTY(
			acceleration_y_in_mg, Acceleration_Y, 1000.0)
	EXPOSE_SCALED_FLOAT_PROPERTY(
			acceleration_z_in_mg, Acceleration_Z, 1000.0)
	EXPOSE_FLOAT_PROPERTY(rotation_x_in_rad_per_sec, Rotation_X)
	EXPOSE_FLOAT_PROPERTY(rotation_y_in_rad_per_sec, Rotation_Y)
	EXPOSE_FLOAT_PROPERTY(rotation_z_in_rad_per_sec, Rotation_Z)
};

// Snapshot of a sensor's status fields (SDK Sensor_Status_t) plus the device's
// calculation id. Tracking-state fields (pose_state, b_field_status, app_state)
// are exposed as ints with enum property hints so the editor shows their names.
class AmfitrackSensorMeasurement : public RefCounted {
	GDCLASS(AmfitrackSensorMeasurement, RefCounted);

	Sensor_Status_t data{};
	uint16_t device_calc_id = 0;

protected:
	static void _bind_methods();

public:
	void set_native(const Sensor_Status_t &status, uint16_t calc_id) {
		data = status;
		device_calc_id = calc_id;
	}

	const Sensor_Status_t &get_native() const { return data; }

	int64_t get_calculation_id() const {
		return static_cast<int64_t>(device_calc_id);
	}
	void set_calculation_id(int64_t value) {
		device_calc_id = static_cast<uint16_t>(value);
	}

	EXPOSE_INT_PROPERTY(rssi, RSSI)
	EXPOSE_FLOAT_PROPERTY(temperature, Temperature)
	EXPOSE_INT_PROPERTY(field_quality, Field_Quality)
	EXPOSE_INT_PROPERTY(battery_soc, Battery_SOC)
	EXPOSE_BOOL_PROPERTY(battery_charging, Battery_Charging)
	EXPOSE_BOOL_PROPERTY(source_connected, Source_Connected)
	EXPOSE_INT_PROPERTY(pose_state, Pose_state)
	EXPOSE_INT_PROPERTY(b_field_status, B_Field_Status)
	EXPOSE_INT_PROPERTY(app_state, App_state)
};

#undef EXPOSE_FLOAT_PROPERTY
#undef EXPOSE_SCALED_FLOAT_PROPERTY
#undef EXPOSE_INT_PROPERTY
#undef EXPOSE_BOOL_PROPERTY

} // namespace godot