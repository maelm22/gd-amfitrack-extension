#pragma once
#pragma pack(push)
#pragma pack(1)
#include "lib_AmfiProt_Amfitrack.hpp"
#pragma pack(pop)
#include <godot_cpp/classes/ref_counted.hpp>
#include <godot_cpp/core/class_db.hpp>


namespace godot {

#define EXPOSE_FLOAT_FIELD(field) \
    double get_##field() const { return data.field; } \
    void set_##field(double value) { data.field = static_cast<float>(value); }

class AmfitrackPose : public RefCounted {
    GDCLASS(AmfitrackPose, RefCounted);

    lib_AmfiProt_Amfitrack_Pose_t data{};

protected:
    static void _bind_methods();

public:
    EXPOSE_FLOAT_FIELD(position_x_in_m)
    EXPOSE_FLOAT_FIELD(position_y_in_m)
    EXPOSE_FLOAT_FIELD(position_z_in_m)
    EXPOSE_FLOAT_FIELD(orientation_x)
    EXPOSE_FLOAT_FIELD(orientation_y)
    EXPOSE_FLOAT_FIELD(orientation_z)
    EXPOSE_FLOAT_FIELD(orientation_w)

    const lib_AmfiProt_Amfitrack_Pose_t &get_native() const { return data; }
};

class AmfitrackImu : public RefCounted {
    GDCLASS(AmfitrackImu, RefCounted);

    lib_AmfiProt_Amfitrack_IMU_t data{};

protected:
    static void _bind_methods();

public:
    EXPOSE_FLOAT_FIELD(acceleration_x_in_mg)
    EXPOSE_FLOAT_FIELD(acceleration_y_in_mg)
    EXPOSE_FLOAT_FIELD(acceleration_z_in_mg)
    EXPOSE_FLOAT_FIELD(rotation_x_in_rad_per_sec)
    EXPOSE_FLOAT_FIELD(rotation_y_in_rad_per_sec)
    EXPOSE_FLOAT_FIELD(rotation_z_in_rad_per_sec)

    const lib_AmfiProt_Amfitrack_IMU_t &get_native() const { return data; }
};



#undef EXPOSE_FLOAT_FIELD

#define EXPOSE_INT_FIELD(property, native_field, native_type) \
    int64_t get_##property() const { return data.native_field; } \
    void set_##property(int64_t value) { \
        data.native_field = static_cast<native_type>(value); \
    }

class AmfitrackSensorMeasurement : public RefCounted {
    GDCLASS(AmfitrackSensorMeasurement, RefCounted);

    lib_AmfiProt_Amfitrack_Sensor_Measurement_t data{};

protected:
    static void _bind_methods();

public:
    // C++ helpers for copying the library struct into/out of this wrapper.
    void set_native(const lib_AmfiProt_Amfitrack_Sensor_Measurement_t &value) {
        data = value;
    }

    const lib_AmfiProt_Amfitrack_Sensor_Measurement_t &get_native() const {
        return data;
    }

    EXPOSE_INT_FIELD(sensor_status, sensor_status, uint8_t)
    EXPOSE_INT_FIELD(source_id, source_id, uint8_t)
    EXPOSE_INT_FIELD(calculation_id, calculation_id, uint16_t)
    EXPOSE_INT_FIELD(temperature_raw, temperature, uint8_t)
    EXPOSE_INT_FIELD(sensor_state, sensor_state, uint8_t)
    EXPOSE_INT_FIELD(metal_distortion, metal_distortion, uint8_t)
    EXPOSE_INT_FIELD(gpio_state, gpio_state, uint16_t)
    EXPOSE_INT_FIELD(rssi, rssi, int8_t)
};

#undef EXPOSE_INT_FIELD

} // namespace godot
