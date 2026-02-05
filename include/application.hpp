//
// Created by Michael on 1/26/2026.
//

#pragma once
#include <array>

#include "cpu.hpp"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

class application {
private:
    static constexpr int WIDTH = 640;
    static constexpr int HEIGHT = 480;
    static constexpr SDL_InitFlags INIT_FLAGS = SDL_INIT_AUDIO | SDL_INIT_VIDEO;
    bool isRunning = false;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    std::array<SDL_FPoint, 64 * 32> points = {};
    cpu cpu;

    void startLoop();
    void draw() const;
    void clear() const;

public:
    explicit application(const std::string& filePath);
    ~application();
};
