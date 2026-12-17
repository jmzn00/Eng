#ifndef ENTITY_H
#define ENTITY_H

#include <eng/entity/components.h>
#include <glm.hpp>
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "eng/entity/components/tickable_component.h"

namespace eng {
class Scene;
class Entity {
public:
  Entity(const std::string &name = "Unnamed")
      : m_name{name}, m_id{s_nextID++} {}
  Entity(const Entity &) = delete;
  Entity &operator=(const Entity &) = delete;

  TransformComponent &Transform() { return m_transform; }
  const TransformComponent &Transform() const { return m_transform; }
  const BoundsComponent &Bounds() const { return m_bounds; }
  template <typename T, typename... Args> T &AddComponent(Args &&...args) {
    auto component = std::make_shared<T>(std::forward<Args>(args)...);

    if constexpr (std::is_convertible_v<T *, TickableComponent *>) {
      if (auto *previous = TryGetComponent<T>()) {
        std::erase(m_tickableComponents,
                   static_cast<TickableComponent *>(previous));
      }
    }
    m_components[typeid(T)] = component;

    if constexpr (std::is_convertible_v<T *, TickableComponent *>) {
      m_tickableComponents.push_back(component.get());
    }
    NotifyComponentsChanged();
    return *component;
  }
  template <typename T> bool RemoveComponent() {

    auto it = m_components.find(typeid(T));
    if (it == m_components.end()) {
      return false;
    }
    if constexpr (std::is_convertible_v<T *, TickableComponent *>) {
      auto *component = static_cast<T *>(it->second.get());
      std::erase(m_tickableComponents,
                 static_cast<TickableComponent *>(component));
    }
    m_components.erase(it);
    NotifyComponentsChanged();
    return true;
  }
  template <typename T> T &GetComponent() const {
    return *static_cast<T *>(m_components.at(typeid(T)).get());
  }
  template <typename T> bool HasComponent() const {
    return m_components.find(typeid(T)) != m_components.end();
  }
  template <typename T> T *TryGetComponent() const {
    auto it = m_components.find(typeid(T));
    return it == m_components.end() ? nullptr
                                    : static_cast<T *>(it->second.get());
  }
  void SetName(const std::string &name) { m_name = name; }
  const std::string &GetName() const { return m_name; }
  std::uint32_t GetID() const { return m_id; }
  void SetParent(uint32_t parentId) { m_relationship.parent = parentId; }
  void AddChild(uint32_t childId) {
    m_relationship.children.push_back(childId);
  }
  std::optional<uint32_t> GetParent() const { return m_relationship.parent; }
  const std::vector<uint32_t> &GetChildren() { return m_relationship.children; }
  void NotifyComponentsChanged();
  void FixedTick(const FixedTickContent tick) {
    for (auto &c : m_tickableComponents) {
      c->FixedTick(tick);
    }
  }
  void Tick(const TickContent tick) {
    for (auto &c : m_tickableComponents) {
      c->Tick(tick);
    }
  }

private:
  friend class Scene;
  Scene *m_scene = nullptr;
  std::string m_name{"Unnamed"};

  inline static std::uint32_t s_nextID = 0;
  std::uint32_t m_id;

  TransformComponent m_transform{};
  RelationshipComponent m_relationship{};
  BoundsComponent m_bounds{};

  std::vector<TickableComponent *> m_tickableComponents;
  std::unordered_map<std::type_index, std::shared_ptr<void>> m_components;
};
} // namespace eng
#endif // ENTITY_H
