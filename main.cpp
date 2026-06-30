// 这个文件是PvZ Music Player的主文件。

// Copyright (C) 2026 DreamFunction

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <iostream>
#include <vector>
#include <string>

struct MusicEntry {
    std::string name;
    std::string file;
    int startOrder;
};

std::vector<MusicEntry> musicList = {
    {"白天草地关卡", "mainmusic.mo3", 0x00},
    {"黑夜草地关卡", "mainmusic.mo3", 0x30},
    {"黑夜草地关卡(鼓点)", "mainmusic.mo3", 0x4c},
    {"白天泳池关卡", "mainmusic.mo3", 0x5E},
    {"黑夜泳池关卡", "mainmusic.mo3", 0x7D},
    {"屋顶关卡", "mainmusic.mo3", 0xB8},
    {"选卡界面/小游戏界面", "mainmusic.mo3", 0x7A},
    {"主菜单", "mainmusic.mo3", 0x98},
    {"禅境花园", "mainmusic.mo3", 0xDD},
    {"解谜模式", "mainmusic.mo3", 0xB1},
    {"小游戏", "mainmusic.mo3", 0xA6},
    {"传送带关卡", "mainmusic.mo3", 0xD4},
    {"僵王博士关卡(BOSS战)", "mainmusic.mo3", 0x9E},
};

Mix_Music* music = nullptr;

void ShowMenu() {
    std::cout << "\n========== PvZ Music Player ==========" << std::endl;
    for (size_t i = 0; i < musicList.size(); i++) {
        std::cout << "  " << i+1 << ". " << musicList[i].name << std::endl;
    }
    std::cout << "=======================================" << std::endl;
    std::cout << "选择一个数字 (1-" << musicList.size() << "), 或者按 q 退出: ";
}

void PlayMusic(int index) {
    if (index < 0 || index >= (int)musicList.size()) return;
    
    auto& entry = musicList[index];
    if (music) {
        Mix_FreeMusic(music);
        music = nullptr;
    }
    
    music = Mix_LoadMUS(entry.file.c_str());
    if (!music) {
        std::cerr << "Load failed: " << Mix_GetError() << std::endl;
        return;
    }
    
    // 播放
    if (Mix_PlayMusic(music, -1) == -1) {
        std::cerr << "Play failed: " << Mix_GetError() << std::endl;
        return;
    }
    
    // 跳转
    Mix_ModMusicJumpToOrder(entry.startOrder);
    
    std::cout << "\n现在播放: " << entry.name << std::endl;
    std::cout << "命令: m(menu)(返回菜单) q(quit)(退出播放器)" << std::endl;
}

int main() {
    SDL_Init(SDL_INIT_AUDIO);
    Mix_OpenAudio(48000, AUDIO_S16SYS, 2, 2048);
    
    std::cout << "PvZ Music Player 加载成功！" << std::endl;
    
    std::string cmd;
    int choice;
    bool inMenu = true;
    bool running = true;
    
    while (running) {
        if (inMenu) {
            ShowMenu();
            std::cin >> cmd;
            
            if (cmd == "q" || cmd == "Q") {
                running = false;
                break;
            }
            
            try {
                choice = std::stoi(cmd);
            } catch (...) {
                std::cout << "请输入正确指令!" << std::endl;
                continue;
            }
            
            if (choice >= 1 && choice <= (int)musicList.size()) {
                PlayMusic(choice - 1);
                inMenu = false;
            } else {
                std::cout << "请输入正确选择!" << std::endl;
            }
        } else {
            std::cout << "> ";
            std::cin >> cmd;
            
            if (cmd == "m") {
                if (music) {
                    Mix_HaltMusic();
                    Mix_FreeMusic(music);
                    music = nullptr;
                }
                inMenu = true;
                std::cout << "返回菜单中……" << std::endl;
            } else if (cmd == "q") {
                running = false;
            } else {
                std::cout << "命令: Commands: m(menu)(返回菜单) q(quit)(退出播放器)" << std::endl;
            }
        }
    }
    
    if (music) Mix_FreeMusic(music);
    Mix_CloseAudio();
    SDL_Quit();
    return 0;
}
