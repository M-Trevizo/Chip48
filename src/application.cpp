//
// Created by Michael on 1/26/2026.
//

#include "../include/application.hpp"

#include <iostream>
#include <ostream>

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

    initAudioStream();
    isRunning = true;
    startLoop();
}

application::~application() {
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
}

void application::initAudioStream() {
    constexpr SDL_AudioSpec srcSpec = {
        .format = SDL_AUDIO_F32,
        .channels = 1,
        .freq = 8000
    };
    audioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &srcSpec, nullptr, nullptr);
}

// Generate samples for a sine wave and put them into the audio stream
void application::bufferAudio() {
    constexpr int minAudio = (8000 * sizeof(float)) /  2;
    if (SDL_GetAudioStreamQueued(audioStream) < minAudio) {
        float samples[512];
        for (float & sample : samples) {
            const float freq = 293.66f;
            const float phase = currentAudioSample * freq / 8000.0f;
            sample = SDL_sinf(phase * 2 * SDL_PI_F);
            currentAudioSample++;
        }
        currentAudioSample %= 8000;
        SDL_PutAudioStreamData(audioStream, samples, sizeof (samples));
    }
}

void application::playAudio() {
    uint8_t st = cpu.getSoundTimer();
    if (st > 0) {
        // play the audio
        SDL_ResumeAudioStreamDevice(audioStream);
    }
    else {
        // pause the audio
        SDL_PauseAudioStreamDevice(audioStream);
    }
}

void application::startLoop() {
    while (isRunning) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT: isRunning = false;
                    break;
                case SDL_EVENT_KEY_DOWN: handleKeyDown(event.key);
                    break;
                case SDL_EVENT_KEY_UP: handleKeyUp(event.key);
                    break;
                default: ;
            }
        }
        bufferAudio();
        cpu.instructionCycle();
        clear();
        draw();
        playAudio();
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

void application::handleKeyDown(const SDL_KeyboardEvent &event) {
    // const SDL_Scancode scancode = event.scancode;
    // std::cout << "Key Down Scancode: " << std::hex << scancode << std::endl;
    const uint8_t cpuKey = translateScancode(event.scancode);
    cpu.setKey(cpuKey, true);
}

void application::handleKeyUp(const SDL_KeyboardEvent &event) {
    // const SDL_Scancode scancode = event.scancode;
    // std::cout << "Key Up Scancode: " << std::hex << scancode << std::endl;
    const uint8_t cpuKey = translateScancode(event.scancode);
    cpu.setKey(cpuKey, false);
}

uint8_t application::translateScancode(const SDL_Scancode &scancode) {
    uint8_t cpuKey;
    switch (scancode) {
        case SDL_SCANCODE_1: cpuKey = 0x01;
            break;
        case SDL_SCANCODE_2: cpuKey = 0x02;
            break;
        case SDL_SCANCODE_3: cpuKey = 0x03;
            break;
        case SDL_SCANCODE_4: cpuKey = 0x0C;
            break;
        case SDL_SCANCODE_Q: cpuKey = 0x04;
            break;
        case SDL_SCANCODE_W: cpuKey = 0x05;
            break;
        case SDL_SCANCODE_E: cpuKey = 0x06;
            break;
        case SDL_SCANCODE_R: cpuKey = 0x0D;
            break;
        case SDL_SCANCODE_A: cpuKey = 0x07;
            break;
        case SDL_SCANCODE_S: cpuKey = 0x08;
            break;
        case SDL_SCANCODE_D: cpuKey = 0x09;
            break;
        case SDL_SCANCODE_F: cpuKey = 0x0E;
            break;
        case SDL_SCANCODE_Z: cpuKey = 0x0A;
            break;
        case SDL_SCANCODE_X: cpuKey = 0x00;
            break;
        case SDL_SCANCODE_C: cpuKey = 0x0B;
            break;
        case SDL_SCANCODE_V: cpuKey = 0x0F;
            break;
        default:
            cpuKey = 0xFF;
            std::cout << "Scancode: " << std::hex << scancode << " not mapped." << std::dec << std::endl;
    }
    return cpuKey;
}

