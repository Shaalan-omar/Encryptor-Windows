// gui.cpp
#include "gui.h"
#include "gui_utils.h"

#include <imgui.h>
#include <imgui_impl_sdl2.h>
#include <imgui_impl_opengl3.h>
#include <SDL.h>
#include <SDL_opengl.h>
#include <SDL_image.h>

#include <string>
#include <array>
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

static bool encrypt_mode = true; // true = encrypt, false = decrypt
static char path_buffer[1024] = "";
static char quote_buffer[512] = "";
static float progress = 0.0f;
static std::string status_message;
static bool show_progress = false;

void RunGUI() {
    // SDL Init
    SDL_Init(SDL_INIT_VIDEO);
    IMG_Init(IMG_INIT_PNG); // ✅ Initialize SDL2_image

    int window_width = 380;
    int window_height = 140;

    SDL_Window* window = SDL_CreateWindow(
        "USB Encryptor",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        window_width, window_height,
        SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_SHOWN
    );

    SDL_GLContext gl_context = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, gl_context);
    SDL_GL_SetSwapInterval(1);

    // ✅ Set window icon from assets/Logo.png
    SDL_Surface* icon = SDL_LoadBMP("assets/Logo.bmp");
    if (icon) {
        SDL_SetWindowIcon(window, icon);
        SDL_FreeSurface(icon);
    } else {
        SDL_Log("[WARN] Could not load icon: %s", IMG_GetError());
    }

    // ImGui Init
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();
    ImGui_ImplSDL2_InitForOpenGL(window, gl_context);
    ImGui_ImplOpenGL3_Init("#version 130");

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL2_ProcessEvent(&event);
            if (event.type == SDL_QUIT) running = false;
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("USB Encryptor", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

        // Mode toggle
        ImGui::Text("Mode:");
        int mode = encrypt_mode ? 0 : 1;
        if (ImGui::RadioButton("Encrypt", mode == 0)) encrypt_mode = true;
        ImGui::SameLine();
        if (ImGui::RadioButton("Decrypt", mode == 1)) encrypt_mode = false;

        // Path input
        ImGui::InputText("Path (file or folder)", path_buffer, IM_ARRAYSIZE(path_buffer));

        // Quote input
        ImGui::InputText("Quote", quote_buffer, IM_ARRAYSIZE(quote_buffer));

        // Start button
        if (ImGui::Button(encrypt_mode ? "Start Encryption" : "Start Decryption")) {
            status_message = "[INFO] Working...";
            progress = 0.0f;
            show_progress = true;

            if (encrypt_mode) {
                gui_encrypt_path(path_buffer, quote_buffer, true, progress);
                status_message = "[DONE] Encryption complete.";
            } else {
                gui_decrypt_path(path_buffer, quote_buffer, true, progress);
                status_message = "[DONE] Decryption complete.";
            }
        }

        // Progress bar
        if (show_progress) {
            ImGui::ProgressBar(progress, ImVec2(-1.0f, 20.0f));
            ImGui::Text("%s", status_message.c_str());
        }

        ImGui::End();

        ImGui::Render();
        SDL_GL_MakeCurrent(window, gl_context);
        glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
    SDL_GL_DeleteContext(gl_context);
    SDL_DestroyWindow(window);
    IMG_Quit();     // ✅ Cleanup SDL2_image
    SDL_Quit();
}

int run_gui() {
    RunGUI();
    return 0;
}
