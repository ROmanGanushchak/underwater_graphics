#include "model_mapper.h"
#include <memory>

namespace ModelMapper {
    static std::map<std::string, std::unique_ptr<Model>> models;

    Model* get(const std::string& path) {
        auto it = models.find(path);
        if (it != models.end())
            return it->second.get();

        auto model = std::make_unique<Model>(path);
        Model *ptr = model.get();
        models[path] = std::move(model);
        return ptr;
    }

    void cleanup() {
        models.clear();
    }
};