#include "variables.h"

namespace godot {

#define BIND_FLOAT_PROPERTY(Class, name) \
	ClassDB::bind_method(D_METHOD("get_" #name), &Class::get_##name); \
	ClassDB::bind_method(D_METHOD("set_" #name, "value"), &Class::set_##name); \
	ADD_PROPERTY(PropertyInfo(Variant::FLOAT, #name), \
			"set_" #name, "get_" #name)

#define BIND_INT_PROPERTY(Class, name) \
	ClassDB::bind_method(D_METHOD("get_" #name), &Class::get_##name); \
	ClassDB::bind_method(D_METHOD("set_" #name, "value"), &Class::set_##name); \
	ADD_PROPERTY(PropertyInfo(Variant::INT, #name), \
			"set_" #name, "get_" #name)

#define BIND_BOOL_PROPERTY(Class, name) \
	ClassDB::bind_method(D_METHOD("get_" #name), &Class::get_##name); \
	ClassDB::bind_method(D_METHOD("set_" #name, "value"), &Class::set_##name); \
	ADD_PROPERTY(PropertyInfo(Variant::BOOL, #name), \
			"set_" #name, "get_" #name)

#define BIND_ENUM_PROPERTY(Class, name, hint) \
	ClassDB::bind_method(D_METHOD("get_" #name), &Class::get_##name); \
	ClassDB::bind_method(D_METHOD("set_" #name, "value"), &Class::set_##name); \
	ADD_PROPERTY(PropertyInfo(Variant::INT, #name, \
			PROPERTY_HINT_ENUM, hint), \
			"set_" #name, "get_" #name)

// Mirrors PoseState_t (AmfitrackDeviceTypes.h).
#define POSE_STATE_HINT \
	"No Tracking:0,Tracking:1,Uncertain Tracking:2," \
	"Potential Startup Position:3,Awaiting Lock:4," \
	"Finding Hemisphere:5,PLL Calibration NPA:6," \
	"PLL Calibration PA:7,Verifying Hemisphere:8"

// Mirrors BFieldStatus_t (AmfitrackDeviceTypes.h).
#define B_FIELD_STATUS_HINT \
	"Tracking:0,Uncertain Tracking:1,No Tracking:2," \
	"Too Low:3,Too High:4,Source Coil Defect:5," \
	"Sensor Coil Defect:6"

// Mirrors AppState_t (AmfitrackDeviceTypes.h).
#define APP_STATE_HINT \
	"Power Up:0,Initialize:1,Running:2,Charging:3," \
	"Power Down:4,Firmware Update:5"

void AmfitrackPose::_bind_methods() {
	BIND_FLOAT_PROPERTY(AmfitrackPose, position_x_in_m);
	BIND_FLOAT_PROPERTY(AmfitrackPose, position_y_in_m);
	BIND_FLOAT_PROPERTY(AmfitrackPose, position_z_in_m);
	BIND_FLOAT_PROPERTY(AmfitrackPose, orientation_x);
	BIND_FLOAT_PROPERTY(AmfitrackPose, orientation_y);
	BIND_FLOAT_PROPERTY(AmfitrackPose, orientation_z);
	BIND_FLOAT_PROPERTY(AmfitrackPose, orientation_w);
}

void AmfitrackImu::_bind_methods() {
	BIND_FLOAT_PROPERTY(AmfitrackImu, acceleration_x_in_mg);
	BIND_FLOAT_PROPERTY(AmfitrackImu, acceleration_y_in_mg);
	BIND_FLOAT_PROPERTY(AmfitrackImu, acceleration_z_in_mg);
	BIND_FLOAT_PROPERTY(AmfitrackImu, rotation_x_in_rad_per_sec);
	BIND_FLOAT_PROPERTY(AmfitrackImu, rotation_y_in_rad_per_sec);
	BIND_FLOAT_PROPERTY(AmfitrackImu, rotation_z_in_rad_per_sec);
}

void AmfitrackSensorMeasurement::_bind_methods() {
	BIND_INT_PROPERTY(AmfitrackSensorMeasurement, calculation_id);
	BIND_INT_PROPERTY(AmfitrackSensorMeasurement, rssi);
	BIND_FLOAT_PROPERTY(AmfitrackSensorMeasurement, temperature);
	BIND_INT_PROPERTY(AmfitrackSensorMeasurement, field_quality);
	BIND_INT_PROPERTY(AmfitrackSensorMeasurement, battery_soc);
	BIND_BOOL_PROPERTY(AmfitrackSensorMeasurement, battery_charging);
	BIND_BOOL_PROPERTY(AmfitrackSensorMeasurement, source_connected);
	BIND_ENUM_PROPERTY(
			AmfitrackSensorMeasurement, pose_state, POSE_STATE_HINT);
	BIND_ENUM_PROPERTY(
			AmfitrackSensorMeasurement, b_field_status, B_FIELD_STATUS_HINT);
	BIND_ENUM_PROPERTY(
			AmfitrackSensorMeasurement, app_state, APP_STATE_HINT);
}

#undef BIND_FLOAT_PROPERTY
#undef BIND_INT_PROPERTY
#undef BIND_BOOL_PROPERTY
#undef BIND_ENUM_PROPERTY
#undef POSE_STATE_HINT
#undef B_FIELD_STATUS_HINT
#undef APP_STATE_HINT

} // namespace godot