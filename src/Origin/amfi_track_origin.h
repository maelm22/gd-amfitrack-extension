#pragma once

#include "Amfitrack.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node3d.hpp>

#include <atomic>

namespace godot {

// Owns the process-wide AMFITRACK SDK session.
//
// The SDK is a singleton: the first AmfiTrackOrigin to enter the tree calls
// AMFITRACK::init() and AMFITRACK::start_task(), which runs the SDK's own
// background polling thread (the extension never creates a second one). When
// the last origin leaves the tree - game stopped, scene changed, or extension
// unloaded - AMFITRACK::stop_task() joins that thread and closes the USB
// handles. The next origin to enter the tree re-initializes from scratch.
class AmfiTrackOrigin : public Node3D {
	GDCLASS(AmfiTrackOrigin, Node3D);

	AMFITRACK &amfi_track;

	static std::atomic<int> live_origins;

	float world_scale = 1.0f;

protected:
	static void _bind_methods();

public:
	AmfiTrackOrigin();

	void _ready() override;
	void _exit_tree() override;

	void set_world_scale(float value);
	float get_world_scale() const;

	bool is_device_active(int id) const;

	// Copies the SDK's snapshot of the given sensor device into [p_sensor].
	// Returns false when the device is not present; the SDK then zero-fills
	// [p_sensor], so the caller always receives a valid struct. All SDK reads
	// are mutex-protected internally (USE_THREAD_BASED), making this safe to
	// call from the main thread while the SDK thread polls USB.
	bool get_device(int id, AMFITRACK_Sensor &p_sensor) const;
};

} // namespace godot