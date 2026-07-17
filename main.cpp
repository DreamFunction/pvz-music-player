// 这个文件是PvZ Music Player的主文件。
// Copyright (C) 2026 DreamFunction

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

extern "C" {
    int Mix_ModMusicStreamSetChannelVolume(Mix_Music* music, int channel, int volume);
}

struct MusicEntry {
    std::string name;
    std::string file;
    int startOrder;
    bool hasDrums;
    int drumsStart;
    int drumsEnd;
};

std::vector<MusicEntry> musicList = {
    {"白天草地关卡", "mainmusic.mo3", 0x00, true, 24, 27},
    {"黑夜草地关卡", "mainmusic.mo3", 0x30, false, -1, -1},
    {"黑夜草地关卡(鼓点)", "mainmusic.mo3", 0x4C, false, -1, -1},
    {"白天泳池关卡", "mainmusic.mo3", 0x5E, true, 18, 29},
    {"夜晚泳池关卡(迷雾)", "mainmusic.mo3", 0x7D, true, 16, 23},
    {"屋顶关卡", "mainmusic.mo3", 0xB8, true, 18, 21},
    {"选卡界面/小游戏界面", "mainmusic.mo3", 0x7A, false, -1, -1},
    {"主菜单", "mainmusic.mo3", 0x98, false, -1, -1},
    {"禅境花园", "mainmusic.mo3", 0xDD, false, -1, -1},
    {"解谜模式", "mainmusic.mo3", 0xB1, false, -1, -1},
    {"小游戏", "mainmusic.mo3", 0xA6, false, -1, -1},
    {"传送带关卡", "mainmusic.mo3", 0xD4, false, -1, -1},
    {"僵王博士关卡(BOSS战)", "mainmusic.mo3", 0x9E, false, -1, -1},
};

Mix_Music* music = nullptr;
bool drumsEnabled = false;
int currentIndex = -1;

bool CheckFiles() {
	std::vector<std::string> possibleNames;
	
	#ifdef _WIN32
        possibleNames = {"libSDL2_mixer_ext.a", "SDL2_mixer_ext.a"}; // Windows
    #else
        possibleNames = {"libSDL2_mixer_ext.a"}; // Linux/Mac
    #endif
    
    for (const auto& name : possibleNames) {
        if (!std::ifstream(name).good()) {
            std::cerr << "错误: 找不到 SDL2_mixer.a 文件！" << std::endl;
            return false;
        }
    }
    
    if (!std::ifstream("mainmusic.mo3").good()) {
        std::cerr << "错误: 找不到 mainmusic.mo3 文件！" << std::endl;
        return false;
    }
    return true;
}

void SetDrumsVolume(int volume) {
    if (!music || currentIndex < 0) return;
    
    auto& entry = musicList[currentIndex];
    if (!entry.hasDrums) return;
    
    for (int ch = entry.drumsStart; ch <= entry.drumsEnd; ch++) {
        Mix_ModMusicStreamSetChannelVolume(music, ch, volume);
    }
}

void ShowMenu() {
    std::cout << "\n========== PvZ Music Player ==========" << std::endl;
    std::cout << "鼓点状态: " << (drumsEnabled ? "开" : "关") << " (输入 b 切换)" << std::endl;
    std::cout << "---------------------------------------" << std::endl;
    for (size_t i = 0; i < musicList.size(); i++) {
        std::cout << "  " << i+1 << ". " << musicList[i].name;
        if (musicList[i].hasDrums) {
            std::cout << " [支持鼓点]";
        }
        std::cout << std::endl;
    }
    std::cout << "=======================================" << std::endl;
    std::cout << "选择一个数字 (1-" << musicList.size() << ") ,输入 b 开启或关闭鼓点，或输入 q 退出: ";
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
        std::cerr << "加载失败: " << Mix_GetError() << std::endl;
        return;
    }
    
    if (Mix_PlayMusic(music, -1) == -1) {
        std::cerr << "播放失败: " << Mix_GetError() << std::endl;
        return;
    }
    Mix_ModMusicJumpToOrder(entry.startOrder);
    
    currentIndex = index;
    
    if (entry.hasDrums) {
        SetDrumsVolume(drumsEnabled ? 128 : 0);
    }
    
    std::cout << "\n现在播放: " << entry.name << std::endl;
    if (entry.hasDrums) {
        std::cout << "鼓点状态: " << (drumsEnabled ? "开" : "关") << " (按 b 切换)" << std::endl;
    }
    std::cout << "命令: m(返回菜单) p(暂停/恢复 播放) b(开关鼓点) q(退出)" << std::endl;
}

void ToggleDrums() {
    drumsEnabled = !drumsEnabled;
    std::cout << "鼓点已" << (drumsEnabled ? "开启" : "关闭") << std::endl;
    
    if (currentIndex >= 0 && currentIndex < (int)musicList.size()) {
        auto& entry = musicList[currentIndex];
        if (entry.hasDrums && music) {
            SetDrumsVolume(drumsEnabled ? 128 : 0);
        }
    }
}

int main() {
	if (!CheckFiles()) {
        std::cout << "按回车键退出..." << std::endl;
        std::cin.get();
        return 1;
    }
	
    SDL_Init(SDL_INIT_AUDIO);
    Mix_OpenAudio(48000, AUDIO_S16SYS, 2, 2048);
    
    std::cout << "PvZ Music Player 加载成功！" << std::endl;
    
    std::string cmd;
    int choice;
    bool inMenu = true;
    bool running = true;
    bool pause = false;
    
    while (running) {
        if (inMenu) {
            ShowMenu();
            std::cin >> cmd;
            
            if (cmd == "q" || cmd == "Q") {
                running = false;
                break;
            }
            
            if (cmd == "b" || cmd == "B") {
                ToggleDrums();
                continue;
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
            } else if (cmd == "b") {
                ToggleDrums();
            } else if (cmd == "p") {
                pause = !pause;
                std::cout << "音乐已" << (pause ? "暂停" : "恢复播放") << std::endl;

                pause ? Mix_PauseMusic() : Mix_ResumeMusic();
            } else if (cmd == "q") {
                running = false;
            } else {
                std::cout << "命令: m(返回菜单) p(暂停/恢复 播放) b(开关鼓点) q(退出)" << std::endl;
            }
        }
    }
    
    if (music) Mix_FreeMusic(music);
    Mix_CloseAudio();
    SDL_Quit();
    return 0;
}
