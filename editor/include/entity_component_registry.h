#ifndef ENTITY_COMPONENT_REGISTRY
#define ENTITY_COMPONENT_REGISTRY

#include "component_properties_drawers.h"
#include "editor_context.h"
#include "eng/entity/components.h"
#include "eng/entity/entity.h"

#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace eng {
struct ComponentEditor {
  std::string id;
  std::string label;

  std::function<bool(const Entity &)> has;
  std::function<void(Entity &)> add;
  std::function<void(Entity &)> remove;
  std::function<void(Entity &, EditorContext &context)> draw;
};
class EntityComponentRegistry {
public:
  explicit EntityComponentRegistry() {
    ComponentPropertiesDrawers drawers{};
    ComponentEditor transform;
    transform.id = "engine.transform";
    transform.label = "Transform";
    transform.has = [](const Entity &) { return true; };

    transform.draw = [drawers](Entity &entity, EditorContext &) mutable {
      drawers.DrawTransform(entity.Transform());
    };
    Register(std::move(transform));

    Register<ModelComponent>(
        "engine.model", "Model",
        [](Entity &entity) { entity.AddComponent<ModelComponent>(); },
        [drawers](ModelComponent &component, EditorContext &) mutable {
          drawers.DrawModel(component);
        });
    Register<LightComponent>(
        "engine.light", "Light",
        [](Entity &entity) { entity.AddComponent<LightComponent>(); },
        [drawers](LightComponent &component, EditorContext &) mutable {
          drawers.DrawLight(component);
        });
    Register<PhysicsBodyComponent>(
        "engine.physics_body", "Physics Body",
        [](Entity &entity) { entity.AddComponent<PhysicsBodyComponent>(); },
        [drawers](PhysicsBodyComponent &component, EditorContext &) mutable {
          drawers.DrawPhysicsBody(component);
        });
    Register<CameraComponent>(
        "engine.camera", "Camera",
        [](Entity &entity) { entity.AddComponent<CameraComponent>(); },
        [drawers](CameraComponent &component, EditorContext &) mutable {
          drawers.DrawCamera(component);
        });
    Register<MovementControllerComponent>(
        "engine.movement", "Movement",
        [](Entity &entity) {
          entity.AddComponent<MovementControllerComponent>();
        },
        [drawers](MovementControllerComponent &component,
                  EditorContext &) mutable {
          drawers.DrawMovement(component);
        });
  }
  template <typename T>
  void Register(std::string id, std::string label,
                std::function<void(Entity &)> create,
                std::function<void(T &, EditorContext &)> draw) {
    ComponentEditor entry;
    entry.id = std::move(id);
    entry.label = std::move(label);

    entry.has = [](const Entity &ent) { return ent.HasComponent<T>(); };
    entry.add = [create = std::move(create)](Entity &ent) {
      if (!ent.HasComponent<T>())
        create(ent);
    };
    entry.remove = [](Entity &ent) { ent.RemoveComponent<T>(); };
    entry.draw = [draw = std::move(draw)](Entity &ent, EditorContext &context) {
      draw(ent.GetComponent<T>(), context);
    };
    Register(std::move(entry));
  }
  void Register(ComponentEditor entry) {
    for (const auto &e : m_entries) {
      if (e.id == entry.id)
        throw std::logic_error(
            "[COMPONENT DRAWER] REGISTER DUPLICATE COMPONENT: " + entry.id);
    }
    m_entries.push_back(std::move(entry));
  }
  const std::vector<ComponentEditor> &Entries() const { return m_entries; }

private:
  std::vector<ComponentEditor> m_entries;
};
} // namespace eng
#endif // !ENTITY_COMPONENT_REGISTRY
