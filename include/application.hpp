//
// Created by Michael on 1/26/2026.
//

#pragma once
#include <array>
#include <vector>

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
    std::vector<SDL_FPoint> points = {};
    SDL_AudioStream *audioStream = nullptr;
    int currentAudioSample = 0;
    cpu cpu;

    void initAudioStream();
    void bufferAudio();
    void playAudio();
    void startLoop();
    void draw();
    void clear();
    void createSDLPoints(const DisplayArray& display);
    void clearSDLPoints();
    void handleKeyDown(const SDL_KeyboardEvent& event);
    void handleKeyUp(const SDL_KeyboardEvent& event);
    uint8_t translateScancode(const SDL_Scancode& scancode);


public:
    explicit application(const std::string& filePath);
    ~application();
};
