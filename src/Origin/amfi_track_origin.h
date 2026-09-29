#pragma once

#include <godot_cpp/classes/node3d.hpp>

namespace godot {

class AmfiTrackOrigin : public Node3D {
	GDCLASS(AmfiTrackOrigin, Node3D);

private:
	Vector3 track_origin;

protected:
	static void _bind_methods();

public:
	AmfiTrackOrigin();
	~AmfiTrackOrigin() override = default;

	void set_track_origin(Vector3 value);
	Vector3 get_track_origin() const;
};

} // namespace godot
