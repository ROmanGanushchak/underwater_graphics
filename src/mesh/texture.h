#pragma once
#include <map>
#include <string>
#include "types.h"

class TextureMapper;

enum class TextureType {
    DIFFUSE,
    SPECULAR,
    NORMAL,
    HEIGHT
};
std::string to_string(TextureType t);

struct Texture {
public:
    std::string path;
    TextureType type;
    u32 id;
    bool has_alpha;

    static TextureMapper mapper;
    Texture(u32 id, TextureType type, std::string path, bool has_alpha=false) : 
        path(path), type(type), id(id), has_alpha(has_alpha) {}
};

class TextureMapper {
public:
    std::map<std::string, Texture> mp;
    bool remove_texture(const std::string& s);
    Texture* get(const char* s);
    void clean_up();
};
