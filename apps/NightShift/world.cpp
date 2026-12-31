#include "world.h"
#include <eng/asset/asset_manager.h>
#include <eng/profiler/profiler.h>
#include <eng/time/stopwatch.h>

namespace night {
namespace {
struct Flight : eng::TickableComponent {
  explicit Flight(Race &race) : race(race) {}
  void FixedTick(const eng::FixedTickContent &tick) override {
    race.update(tick.dt);
    auto &transform = tick.owner.Transform();
    transform.SetPosition({race.x, .68f, -race.distance});
    transform.SetRotation(
        {0, 0, -.085f * (race.lane * Race::laneWidth - race.x)});
  }
  void Tick(const eng::TickContent &) override {}
  Race &race;
};
} // namespace

World::World(eng::EngineContext &ctx, Race &race)
    : Layer("Course"), race(race), window(ctx.GetWindow()),
      scene(ctx, "Night Shift"), ship(scene.CreateEntity("Skimmer")),
      camera(scene.CreateEntity("Chase camera")) {
  if (!viewport.Create(window.GetWidth(), window.GetHeight()))
    throw std::runtime_error("Night Shift failed to create the viewport");
  camera.AddComponent<eng::CameraComponent>(55.f, .1f, 750.f);
  camera.Transform().SetRotation({-.28f, 0, 0});
  auto &sun = scene.CreateEntity("Sun");
  sun.Transform().SetRotation({-.85f, -.5f, 0});
  auto &light = sun.AddComponent<eng::LightComponent>();
  light.ambient = {.43f, .42f, .6f};
  light.diffuse = {.74f, .64f, .52f};

  auto cube = eng::AssetManager::Get().Meshes().Create("primitives::cube");
  auto shader = std::make_shared<eng::ShaderProgram>(
      ENGINE_ASSET_DIR "/shaders/vert.vert", NIGHT_SHIFT_DIR "/city.frag");
  auto paint = [&](glm::vec3 color,
                   eng::TextureLibrary::Color emission = {0, 0, 0, 255}) {
    auto material = std::make_shared<eng::Material>(
        eng::MaterialProperties{color, {}, {}, 16.f});
    material->SetShaderProgram(shader);
    material->SetEmissionMap(
        eng::AssetManager::Get().Textures().GetTexture(emission));
    return material;
  };
  auto box = [&](const char *name, glm::vec3 pos, glm::vec3 size,
                 const std::shared_ptr<eng::Material> &material,
                 eng::Entity *parent = nullptr) -> eng::Entity & {
    auto &entity = scene.CreateEntity(name);
    entity.AddComponent<eng::MeshComponent>(cube, material);
    entity.Transform().SetPosition(pos);
    entity.Transform().SetScale(size);
    if (parent)
      scene.SetParent(entity.GetID(), parent->GetID());
    return entity;
  };
  auto pearl = paint({.91f, .93f, 1});
  auto dark = paint({.08f, .1f, .21f});
  auto paintTower = paint({.12f, .10f, .23f});
  auto cyan = paint({}, {20, 255, 232, 255});
  auto gold = paint({}, {255, 166, 36, 255});
  auto red = paint({.68f, .04f, .09f}, {82, 4, 19, 255});

  ship.AddComponent<Flight>(race);
  ship.Transform().SetPosition({0, .68f, 0});
  box("Hull", {0, 0, 0}, {.85f, .36f, 2}, pearl, &ship);
  box("Canopy", {0, .26f, -.12f}, {.65f, .26f, 1}, dark, &ship);
  box("Tail light", {0, 0, 1}, {.8f, .14f, .06f}, gold, &ship);
  for (float side : {-1.f, 1.f}) {
    box("Wing", {side * .6f, -.04f, .34f}, {.44f, .18f, 1.35f}, pearl, &ship);
    box("Jet", {side * .63f, -.04f, 1.17f}, {.27f, .12f, .4f}, cyan, &ship);
    box("Fin", {side * .72f, .16f, .74f}, {.09f, .48f, .52f}, gold, &ship);
  }

  box("Sky", {0, 0, -240}, {700, 550, 600}, paint({0, 0, 0}));
  box("Road", {0, -.2f, -230}, {9, .4f, 500}, dark);
  for (float side : {-1.f, 1.f}) {
    box("Rail", {side * 4.5f, .06f, -230}, {.16f, .16f, 500}, cyan);
    for (int i = 0; i < 127; ++i)
      box("Divider", {side * 1.5f, .01f, 12.f - 4 * i}, {.065f, .02f, 2},
          pearl);
    for (int i = 0; i < 68; ++i) {
      float height = 8 + (i * 37 + int(side) * 5 + 13) % 19;
      float x = side * (11 + (i * 13) % 9);
      float z = 10.f - 8 * i;
      box("Tower", {x, height * .5f - 14, z}, {6, height, 6}, paintTower);
      box("Roof light", {x, height - 14, z}, {6, .1f, 6}, i % 3 ? cyan : gold);
    }
  }
  for (int i = 0; i < int(Race::gaps.size()); ++i) {
    float z = -(i + 1) * Race::spacing;
    for (int lane = -1; lane <= 1; ++lane) {
      float x = lane * Race::laneWidth;
      if (lane == Race::gaps[i]) {
        box("Opening", {x, .02f, z}, {2.9f, .04f, .6f}, cyan);
        continue;
      }
      box("Barrier", {x, .87f, z}, {2.82f, 1.74f, .48f}, red);
      box("Warning", {x, 1.68f, z}, {2.82f, .12f, .51f}, gold);
    }
  }
  for (int i = 0; i < 12; ++i)
    box("Finish", {(i - 5.5f) * .75f, .025f, -Race::finish}, {.75f, .05f, 1},
        i % 2 ? pearl : cyan);
  ctx.GetLogger().Info("Night Shift loaded ", scene.GetEntities().size(),
                       " entities");
}

void World::Update(float dt) {
  eng::Stopwatch timer;
  scene.Update(dt);
  eng::Profiler::Get().AddCpuUpdateMs(timer.ElapsedMs());
  auto w = window.GetWidth(), h = window.GetHeight();
  if (!w || !h || !viewport.Resize(w, h))
    return;
  eng::Stopwatch renderTimer;
  auto &lens = camera.GetComponent<eng::CameraComponent>();
  lens.SetViewportSize(w, h);
  float back = std::max(7.f, 6.f * h / w);
  camera.Transform().SetPosition(
      {race.x * .35f, .68f + back * .56f, back - race.distance});
  eng::RenderCamera view{glm::inverse(camera.Transform().GetTransform()),
                         lens.GetProjection(),
                         camera.Transform().GetPosition()};
  viewport.SetRenderArea();
  scene.Render(view, viewport.GetSceneTarget(), viewport.GetOutputTarget());
  glBindFramebuffer(GL_READ_FRAMEBUFFER, viewport.GetOutputTarget().GetID());
  glBlitFramebuffer(0, 0, w, h, 0, 0, w, h, GL_COLOR_BUFFER_BIT, GL_NEAREST);
  eng::Framebuffer::BindDefault();
  eng::Profiler::Get().AddCpuRenderMs(renderTimer.ElapsedMs());
}
} // namespace night
