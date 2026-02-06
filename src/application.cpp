//
// Created by Michael on 1/26/2026.
//

#include "../include/application.hpp"

#include <stdexcept>

#include "SDL3/SDL_init.h"
#include "SDL3/SDL_log.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_video.h"

application::application(const std::string& filePath): cpu(filePath) {
    SDL_Init(INIT_FLAGS);

    if (!SDL_CreateWindowAndRenderer("Chip-48", WIDTH, HEIGHT, 0, &window, &renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window and renderer %s\n", SDL_GetError());
        return;
    }

    if (!SDL_SetRenderLogicalPresentation(renderer, 64, 32, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE)) {
        SDL_LogError(SDL_LOG_CATEGORY_RENDER, "Could not set logical presentation %s\n", SDL_GetError());
        return;
    }

    isRunning = true;
    startLoop();
}

application::~application() {
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
}

void application::startLoop() {
    while (isRunning) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT: isRunning = false;
                break;
                default: ;
            }
        }

        cpu.instructionCycle();
        clear();
        draw();
    }
}

void application::draw() {
    createSDLPoints(cpu.getDisplay());
    SDL_SetRenderDrawColor(renderer, 255, 255,255 ,255);
    SDL_RenderPoints(renderer, &points.front(), static_cast<int>(points.size()));
    SDL_RenderPresent(renderer);
}


void application::clear() {
    clearSDLPoints();
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
}

void application::createSDLPoints(const DisplayArray &display) {
    for (int i = 0; i < display.size(); i++) {
        if (display[i] == 1) {
            auto x = static_cast<float>(i % 64);
            auto y = static_cast<float>(i / 64);
            SDL_FPoint point = { x, y };
            points.push_back(point);
        }
    }
}

void application::clearSDLPoints() {
    points.clear();
}
