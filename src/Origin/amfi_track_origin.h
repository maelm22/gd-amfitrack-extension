#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/variant/vector3.hpp>

class AMFITRACK;

namespace godot {

class AmfiTrackOrigin : public Node3D {
    GDCLASS(AmfiTrackOrigin, Node3D);

private:
    Vector3 track_origin = Vector3();

protected:
    static void _bind_methods();

public:
    AmfiTrackOrigin();
    ~AmfiTrackOrigin() override = default;
    
    AMFITRACK& amfi_track;
    
    void _ready() override;
    void _process(double delta) override;

    void set_track_origin(const Vector3 &value);
    Vector3 get_track_origin() const;
};

} // namespace godot
