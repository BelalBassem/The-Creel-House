#pragma once

#include "miniaudio.h"

#include <iostream>
#include <map>
#include <string>

class Audio {
public:
    Audio() = default;
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    bool init() {
        if (ready) return true;

        const ma_result result = ma_engine_init(nullptr, &engine);
        if (result != MA_SUCCESS) {
            std::cerr << "[Audio] Could not initialize audio: " << ma_result_description(result) << '\n';
            return false;
        }
        ready = true;
        return true;
    }

    void play(const std::string& name) {
        if (!ready) return;

        const std::string file = "assets/audio/" + name + ".mp3";
        const ma_result result = ma_engine_play_sound(&engine, file.c_str(), nullptr);
        if (result != MA_SUCCESS) {
            std::cerr << "[Audio] Could not play " << file << ": " << ma_result_description(result) << '\n';
        }
    }

    void loop(const std::string& name, bool on) {
        if (!ready) return;

        if (!on) {
            const auto sound = loops.find(name);
            if (sound != loops.end()) {
                ma_sound_uninit(&sound->second);
                loops.erase(sound);
            }
            return;
        }

        const std::string file = "assets/audio/" + name + ".mp3";
        const auto [sound, added] = loops.try_emplace(name);
        if (!added) return;

        ma_result result = ma_sound_init_from_file(&engine, file.c_str(), MA_SOUND_FLAG_STREAM,
                                                  nullptr, nullptr, &sound->second);
        if (result == MA_SUCCESS) {
            ma_sound_set_looping(&sound->second, MA_TRUE);
            result = ma_sound_start(&sound->second);
            if (result == MA_SUCCESS) return;
            ma_sound_uninit(&sound->second);
        }

        loops.erase(sound);
        std::cerr << "[Audio] Could not loop " << file << ": " << ma_result_description(result) << '\n';
    }

    ~Audio() {
        for (auto& entry : loops) {
            ma_sound_uninit(&entry.second);
        }
        if (ready) ma_engine_uninit(&engine);
    }

private:
    ma_engine engine{};
    bool ready = false;
    std::map<std::string, ma_sound> loops;
};
