

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/classes/engine.hpp>

namespace godot {

	enum class DeviceId : int {
    Device1 = 1,
    Device2 = 2,
    Device3 = 3,
    Device4 = 4,
    Device5 = 5,
    Device6 = 6,
    Device7,
    Device8,
    Device9,
    Device10,
    Device11,
    Device12,
    Device13,
    Device14,
    Device15,
    Device16
	};
	
class AmfitrackNode : public Node3D {
	GDCLASS(AmfitrackNode, Node3D);



	private:
		DeviceId id = DeviceId::Device1;
		void setId(DeviceId newID);
		DeviceId getID();
		void UpdatePosition();

	public:
		void _ready() override;
		void _process(double delta) override;
		void _exit_tree() override;


		
};




}
