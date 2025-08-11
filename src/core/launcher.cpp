#include <ctime>
#include <cstdlib>
#include <cstdio>
#include <dlfcn.h>
#include <unistd.h>
#include <toml.hpp>

#include <rockit/core/application.h>
#include "rockit/core/coroutine.h"
#include <rockit/graphics/resourcemanager.h>
#include "rockit/platform/platform.h"

using namespace Rockit;
#define PLATFORM_MACOS
const char *plugins[] = {
        "renderer.so",
        "game.so",
};

typedef int (*init_function)(void* game_state);
typedef int (*update_function)(void* game_state);
typedef int (*render_function)(void* game_state);
typedef int (*shutdown_function)(void* game_state);

struct plugin_api {
    void* handle;
    init_function init;
    update_function update;
    render_function render;
    shutdown_function shutdown;
};

#ifdef PLATFORM_LINUX
//int process_swap(const char* process_name) {
//    char *_process_name = strdup(process_name);
//    char *process_file = basename(_process_name);
//    char new_process_file[1024];
//    snprintf(new_process_file, sizeof(new_process_file), "%s_running", process_file);
//
//    printf("moving %s to %s\n", process_file, new_process_file);
//
//    rename(process_file, new_process_file);
//    return 0;
//}
#elif defined(PLATFORM_MACOS)
//int process_swap(const char* process_name) {
//    char *_process_name = strdup(process_name);
//    char *process_file = basename(_process_name);
//    char new_process_file[1024];
//    snprintf(new_process_file, sizeof(new_process_file), "%s_running", process_file);
//
//    printf("moving %s to %s\n", process_file, new_process_file);
//
//    rename(process_file, new_process_file);
//    return 0;
//}

void* hotload_plugin_load(plugin_api* plugin, const char* plugin_name) {
    if(plugin != nullptr && plugin->handle != nullptr) {
        printf("Closing existing plugin\n");
        dlclose(plugin->handle);
    }
    printf("Loading plugin %s\n", plugin_name);
    void* new_handle = dlopen(plugin_name, RTLD_NOW);

    plugin->init = (init_function) dlsym(new_handle, "init");
    plugin->update = (update_function) dlsym(new_handle, "update");
    plugin->render = (render_function) dlsym(new_handle, "render");
    plugin->shutdown = (shutdown_function) dlsym(new_handle, "shutdown");

    return new_handle;
}

void* hotload_plugin_swap(plugin_api* plugin, const char* plugin_name) {
    char buffer[1024];
    printf("Reloading plugin %s\n", plugin_name);
    std::time_t result = std::time(nullptr);
    snprintf(buffer, 1024, "%s.%li", plugin_name, result);
    rename(plugin_name, buffer);
    return hotload_plugin_load(plugin, buffer);
}

void* hotload_reload_if_newer(plugin_api* plugin, const char* plugin_name) {
    if (access(plugin_name, F_OK) == 0) {
        return hotload_plugin_swap(plugin, plugin_name);
    }
    else {
        return nullptr;
    }
}
#endif

//void parseShaderInformation()
//{
//
//}

// std::optional<std::vector<uint8_t>> tryLoadFile(std::string filename)
// {
//     std::ifstream file(filename, std::ios::binary);
//     if (file.fail()) {
//         throw std::runtime_error("Error reading 'shaders' table from game.toml");
//     }
//     file.seekg(0, std::ios::end);
//     int fileSize = file.tellg();
//     file.seekg(0, std::ios::beg);
//     fileSize -= file.tellg();

//     std::vector<uint8_t> buffer(fileSize);
//     file.read((char *)&(buffer[0]), fileSize);
//     file.close();
//     return buffer;
// }

int main(int argc, char** argv)
{

    auto fileData = tryLoadFile("game.toml");

    assert(fileData.has_value());

    std::string dataAsString(fileData->begin(), fileData->end());
    auto data = toml::parse_str(dataAsString);
//    auto data = toml::parse("game.toml");

    int32_t gameMemory = toml::find_or<int32_t>(data, "game", "memory", 1 * 1024 * 1024);

    std::string windowTitle = toml::find_or<std::string>(data, "window", "title", "");
    int32_t windowWidth = toml::find_or<int32_t>(data, "window", "width", 1280);
    int32_t windowHeight = toml::find_or<int32_t>(data, "window", "height", 720);
    int32_t windowScale = toml::find_or<int32_t>(data, "window", "scale", 1);

    if(data.contains("shaders")) {
        auto shaders = data.at("shaders");
        if(!shaders.is_table()) throw std::runtime_error("Error reading 'shaders' table from game.toml");

    }

    void* game_state = malloc(gameMemory);
    auto game_plugin = argv[1];

    plugin_api plugin = {nullptr};
    Scheduler scheduler;
    Application application({
        .name = windowTitle.c_str(),
        .width = windowWidth * windowScale,
        .height = windowHeight * windowScale,
        .onLoad = [&plugin, &game_plugin] {
            plugin.handle = hotload_reload_if_newer(&plugin, game_plugin);
            auto instance = Application::GetApplicationInstance();
            auto renderer = instance->GetRenderer();
        },
        .onStart = [&plugin, &game_state]() mutable {
            plugin.init(&game_state);

            if(game_state == nullptr) {
                Platform::LogError("Game", "game_state null after init");
            }
        },
        .onUpdate = [&scheduler, &plugin, &game_plugin, &game_state](double deltaTime)
        {
            plugin.handle = hotload_reload_if_newer(&plugin, game_plugin);
            const double currentTime = Platform::Time();
            plugin.update(&game_state);
            scheduler.Run(currentTime);
        },
        .onDisplaySwap = [&plugin, &game_state](double deltaTime)
        {
            plugin.render(&game_state);
        }
    });
    application.Run();
    plugin.shutdown(game_state);

    return 0;
}