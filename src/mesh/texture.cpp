#include <cassert>
#include <string>
#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include "texture.h"
u32 texture_from_file(const char* path);

TextureMapper Texture::mapper;

Texture& TextureMapper::get(const char* s) {
    auto it = mp.find(s);
    if (it != mp.end()) 
        return it->second;
    u32 id = texture_from_file(s);
    auto _it = mp.emplace(s, Texture{id, TextureType::NORMAL, s});
    assert(_it.second);
    return _it.first->second;
}

bool TextureMapper::remove_texture(const std::string& s) {
    auto it = mp.find(s);
    if (it == mp.end()) return false;
    glDeleteTextures(1, &it->second.id);
    mp.erase(it);
    return true;
}

void TextureMapper::clean_up() {
    for (auto& e : mp) {
        glDeleteTextures(1, &e.second.id);
    }
}

u32 texture_from_file(const char* path) {
    u32 texture_id;
    glGenTextures(1, &texture_id);

    i32 width, height, nr_components;
    stbi_set_flip_vertically_on_load(false);
    std::cout << "Trying to load a pic\n";
    u8 *data = stbi_load(path, &width, &height, &nr_components, 0);
    std::cout << "Pic loaded\n";
    if (data) {
        u32 format = 0;
        if (nr_components == 1)
            format = GL_RED;
        else if (nr_components == 3)
            format = GL_RGB;
        else if (nr_components == 4)
            format = GL_RGBA;
        std::cout << "Format: " << format << "\n";
        
        std::cout << "glTexImage2D ptr = " << (void*)glTexImage2D << "\n";
        glBindTexture(GL_TEXTURE_2D, texture_id);
        std::cout << "Q1\n";
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        std::cout << "Q2\n";
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "First\n";

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        std::cout << "Second\n";
        stbi_image_free(data);
        std::cout << "Pic processed\n";
    } else {
        std::cout << "Failed to load the texture: " << path << std::endl;
        stbi_image_free(data);
    }

    return texture_id;
}

std::string to_string(TextureType t) {
    switch (t) {
        case TextureType::DIFFUSE:     
            return "texture_diffuse";
        case TextureType::SPECTACULAR: 
            return "texture_specular";
        case TextureType::NORMAL:      
            return "texture_normal";
        case TextureType::HEIGHT:      
            return "texture_height";
    }
    return "unknown"; // World is crumbling
}