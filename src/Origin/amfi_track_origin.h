#pragma once

#include "godot_cpp/variant/signal.hpp"
#pragma pack(push)
#pragma pack(1)
#include "lib_AmfiProt_Amfitrack.hpp"
#pragma pack(pop)
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/classes/thread.hpp>
#pragma pack(push)
#pragma pack(1)
#include "Amfitrack.h"
#pragma pack(pop)
#include <atomic>
#include <chrono>
#include <thread>
class AMFITRACK;

namespace godot {
class AmfiTrackOrigin : public Node3D {
	GDCLASS(AmfiTrackOrigin, Node3D);

	AMFITRACK &amfi_track;

private:
	Ref<Thread> worker;
	bool previous_device_active[17] = {};

	void update_device_state_signals();

protected:
	static void _bind_methods();
	void _notification(int p_what);

public:
	AmfiTrackOrigin();
	~AmfiTrackOrigin() override = default;
	Signal UpdatedMainLoop;

	void AmfitrackUpdate();

	float world_scale = 1;
	void _ready() override;
	void _process(double delta) override;
	void _exit_tree() override;

	lib_AmfiProt_Amfitrack_Pose_t getDevicePosition(int id) const;
	lib_AmfiProt_Amfitrack_IMU_t getDeviceIMU(int id) const;
	lib_AmfiProt_Amfitrack_Sensor_Measurement_t getDeviceSensor(int id) const;
	bool isDeviceActive(int id) const;

	void set_current(const bool &value);
	bool get_current() const;

	void set_world_scale(const float &value);
	float get_world_scale() const;

	std::atomic_bool active{false};
	std::atomic_bool current{false};
};
} // namespace godot
