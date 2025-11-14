#pragma once
#include <map>
#include <string>
#include <GL/glew.h>
#include "../types.h"

class TextureMapper;

enum class TextureType {
    DIFFUSE,
    SPECTACULAR,
    NORMAL,
    HEIGHT
};
std::string to_string(TextureType t);

struct Texture {
public:
    std::string path;
    TextureType type;
    u32 id;

    static TextureMapper mapper;
    Texture(u32 id, TextureType type, std::string path) : 
        path(path), type(type), id(id) {}
};

class TextureMapper {
public:
    std::map<std::string, Texture> mp;
    bool remove_texture(const std::string& s);
    Texture& get(const char* s);
    void clean_up();
};