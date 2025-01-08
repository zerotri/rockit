#include <cstdio>
#include <filesystem>
#include <rockit/core/application.h>

#define CUTE_PNG_IMPLEMENTATION
#include <cute_png.h>
#include "rockit/platform/platform.h"
//#include <rockit/graphics/renderer_cmds.h>

#define ROCKIT_EXTERN extern "C"

using namespace Rockit;

//using Vec3Array = Rockit::MutableArray<Vec3>;

struct gameState {
};

extern "C" int init(void* game_state) {
    gameState* state = new (game_state) gameState();

    Platform::LogInfo("Game", "Loaded plugin");

    auto instance = Application::GetApplicationInstance();

    auto working_dir = std::filesystem::current_path();
    Platform::LogInfo("Demo", "Working dir: %s", working_dir.c_str());
    auto sprite = cp_load_png("assets/Spooky_Bits.png");

    if(sprite.pix == nullptr) {
        Platform::LogError("Demo", "Failed to load sprite");
    }

    auto spookyGirlSprite = cp_load_png("assets/witch.png");
    if(spookyGirlSprite.pix == nullptr) {
        Platform::LogError("Demo", "Failed to load sprite");
    }

    return 1;
}

ROCKIT_EXTERN int update(void* game_state) {
    return 0;
}

ROCKIT_EXTERN int render(void* game_state) {
    auto instance = Application::GetApplicationInstance();

    if(game_state == nullptr) {
        Platform::LogError("Game", "State is null");
    }
    gameState& state = *(gameState*) game_state;

    return 0;
}

extern "C" int shutdown(void* game_state) {
    Platform::LogInfo("Game", "Unloaded plugin");
    return 0;
}