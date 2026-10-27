
namespace JR {
	class Component {

		virtual ~Component() = default;

		virtual void init() {}
		virtual void update(float deltaTime) {}
	};
}
