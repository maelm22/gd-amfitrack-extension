#include "variables.h"

using namespace godot;

#define BIND_FLOAT_FIELD(Class, field) \
    ClassDB::bind_method(D_METHOD("get_" #field), &Class::get_##field); \
    ClassDB::bind_method(D_METHOD("set_" #field, "value"), &Class::set_##field); \
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, #field), \
                 "set_" #field, "get_" #field)

void AmfitrackPose::_bind_methods() {
    BIND_FLOAT_FIELD(AmfitrackPose, position_x_in_m);
    BIND_FLOAT_FIELD(AmfitrackPose, position_y_in_m);
    BIND_FLOAT_FIELD(AmfitrackPose, position_z_in_m);
    BIND_FLOAT_FIELD(AmfitrackPose, orientation_x);
    BIND_FLOAT_FIELD(AmfitrackPose, orientation_y);
    BIND_FLOAT_FIELD(AmfitrackPose, orientation_z);
    BIND_FLOAT_FIELD(AmfitrackPose, orientation_w);
}

void AmfitrackImu::_bind_methods() {
    BIND_FLOAT_FIELD(AmfitrackImu, acceleration_x_in_mg);
    BIND_FLOAT_FIELD(AmfitrackImu, acceleration_y_in_mg);
    BIND_FLOAT_FIELD(AmfitrackImu, acceleration_z_in_mg);
    BIND_FLOAT_FIELD(AmfitrackImu, rotation_x_in_rad_per_sec);
    BIND_FLOAT_FIELD(AmfitrackImu, rotation_y_in_rad_per_sec);
    BIND_FLOAT_FIELD(AmfitrackImu, rotation_z_in_rad_per_sec);
}

#undef BIND_FLOAT_FIELD


#define BIND_INT_PROPERTY(Class, property) \
    ClassDB::bind_method(D_METHOD("get_" #property), &Class::get_##property); \
    ClassDB::bind_method(D_METHOD("set_" #property, "value"), &Class::set_##property); \
    ADD_PROPERTY(PropertyInfo(Variant::INT, #property), \
                 "set_" #property, "get_" #property)

void AmfitrackSensorMeasurement::_bind_methods() {
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, sensor_status);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, source_id);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, calculation_id);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, temperature_raw);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, sensor_state);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, metal_distortion);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, gpio_state);
    BIND_INT_PROPERTY(AmfitrackSensorMeasurement, rssi);
}

#undef BIND_INT_PROPERTY
