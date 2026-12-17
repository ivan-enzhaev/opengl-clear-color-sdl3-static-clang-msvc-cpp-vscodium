#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_opengl.h>

struct AppState
{
    SDL_Window *window = nullptr;
    SDL_GLContext gl_context = nullptr;
};

constexpr int WIN_WIDTH = 640;
constexpr int WIN_HEIGHT = 480;

SDL_AppResult SDL_AppInit(void **appstate, [[maybe_unused]] int argc, [[maybe_unused]] char *argv[])
{
    auto *state = new AppState {};
    *appstate = state;

    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    state->window = SDL_CreateWindow("SDL3 Static - Minimal OpenGL 3.3 Core",
        WIN_WIDTH, WIN_HEIGHT, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!state->window)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateWindow failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    state->gl_context = SDL_GL_CreateContext(state->window);
    if (!state->gl_context)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GL_CreateContext failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_GL_MakeCurrent(state->window, state->gl_context))
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_GL_MakeCurrent failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_GL_SetSwapInterval(0))
    {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "SDL_GL_SetSwapInterval failed: %s", SDL_GetError());
    }

    SDL_Log("OpenGL Context ready: %s", reinterpret_cast<const char *>(glGetString(GL_VERSION)));

    int w = 0;
    int h = 0;
    SDL_GetWindowSizeInPixels(state->window, &w, &h);
    if (w > 0 && h > 0)
    {
        glViewport(0, 0, w, h);
    }

    glClearColor(0.20f, 0.30f, 0.35f, 1.0f);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent([[maybe_unused]] void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }

    if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
    {
        if (event->window.data1 > 0 && event->window.data2 > 0)
        {
            glViewport(0, 0, event->window.data1, event->window.data2);
        }
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    auto *state = static_cast<AppState *>(appstate);
    if (!state || !state->gl_context)
    {
        return SDL_APP_CONTINUE;
    }

    if (SDL_GetWindowFlags(state->window) & SDL_WINDOW_MINIMIZED)
    {
        SDL_Delay(16);
        return SDL_APP_CONTINUE;
    }

    glClear(GL_COLOR_BUFFER_BIT);
    SDL_GL_SwapWindow(state->window);

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, [[maybe_unused]] SDL_AppResult result)
{
    if (auto *state = static_cast<AppState *>(appstate))
    {
        if (state->gl_context)
        {
            SDL_GL_DestroyContext(state->gl_context);
        }

        if (state->window)
        {
            SDL_DestroyWindow(state->window);
        }

        delete state;
    }

    SDL_Quit();
}
