#include "amfi_track_origin.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// The SDK's protocol headers force #pragma pack(1) without restoring it.
// Preset pack(1) so their pragma is a no-op (suppresses -Wpragma-pack) and
// pop the previous alignment afterwards so godot-cpp layouts stay default.
#pragma pack(push)
#pragma pack(1)
#include "Amfitrack.hpp"
#pragma pack(pop)

namespace godot {

AmfiTrackOrigin::AmfiTrackOrigin()
	: amfi_track(AMFITRACK::getInstance()) {
    set_process(true);
}

void AmfiTrackOrigin::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_track_origin", "value"),
        &AmfiTrackOrigin::set_track_origin
    );

    ClassDB::bind_method(
        D_METHOD("get_track_origin"),
        &AmfiTrackOrigin::get_track_origin
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::VECTOR3,
            "track_origin"
        ),
        "set_track_origin",
        "get_track_origin"
    );
}

void AmfiTrackOrigin::_ready() {
	

  	amfi_track.initialize_amfitrack();
   	
    UtilityFunctions::print("AmfiTrackOrigin is ready");

    // You could initialise AMFITRACK here later.
}

void AmfiTrackOrigin::_process(double delta) {
    // Suppress the unused-variable warning until delta is needed.
    (void)delta;

    // AMFITRACK polling can be added here later.
    amfi_track.amfitrack_main_loop();
}

void AmfiTrackOrigin::set_track_origin(const Vector3 &value) {
    track_origin = value;
}

Vector3 AmfiTrackOrigin::get_track_origin() const {
    return track_origin;
}

} // namespace godot
