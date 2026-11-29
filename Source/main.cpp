#include "EngineRunner.hpp"
#include "ScriptDisasm.hpp"
#include <string>

#if defined(__ANDROID__) || defined(ANDROID)
    #if defined(GTA2_USE_SDL2)
        #include <SDL.h>
    #elif defined(GTA2_USE_SDL3)
        #include <SDL3/SDL.h>
        #include <SDL3/SDL_main.h>
    #endif
#endif

#if defined(__EMSCRIPTEN__)
    #include <emscripten.h>

static void EmscriptenLoop(void* arg) {
    gta2::EngineRunner* runner = static_cast<gta2::EngineRunner*>(arg);
    if (!runner->StepFrame()) {
        emscripten_cancel_main_loop();
        runner->Shutdown();
    }
}
#endif

namespace gta2 {
int ScriptAsm_Main(int argc, char** argv);
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]).size() >= 7 &&
        std::string(argv[1]).substr(std::string(argv[1]).size() - 7) == ".scrasm") {
        char* asm_argv[3] = { argv[0], const_cast<char*>("--assemble-script"), argv[1] };
        return gta2::ScriptAsm_Main(3, asm_argv);
    }

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--extract-script") {
            return gta2::ScriptDisasm_Main(argc, argv);
        }
        if (arg == "--assemble-script") {
            return gta2::ScriptAsm_Main(argc, argv);
        }
    }

    gta2::EngineRunner runner;
    if (!runner.Initialize(argc, argv)) {
        return 1;
    }

#if defined(__EMSCRIPTEN__)
    emscripten_set_main_loop_arg(EmscriptenLoop, &runner, 0, 1);
#else
    while (runner.StepFrame()) {
        // Frame rate limiter / VSync handled by HAL
    }
    runner.Shutdown();
#endif

    return 0;
}