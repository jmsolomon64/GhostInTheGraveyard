#pragma once
#include "TileLayer.h"
#include "TileSet.h"
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

class TileMap {
    public:
        int compressionlevel, nextlayerid, nextobjectid;
        float height, width, tileheight, tilewidth;
        std::string orientation, renderorder, tiledversion, type, version;
        
        std::vector<TileSet> tilesets;
        std::vector<TileLayer> layers;

        TileSet& GetTilesetForId(int id) {
            TileSet& set = this->tilesets.back();
            for(int i = this->tilesets.size() - 1; i >= 0; i--) {
                if(set.firstgid <= id) break;
                set = this->tilesets.at(i);
            }
            return set;
        }
};

static void to_json(json& j, const TileMap& tm) {
    j = json{
        {"compressionlevel", tm.compressionlevel},
        {"nextlayerid", tm.nextlayerid},
        {"nextobjectid", tm.nextobjectid},
        {"height", tm.height},
        {"width", tm.width},
        {"tileheight", tm.tileheight},
        {"tilewidth", tm.tilewidth},
        {"orientation", tm.orientation},
        {"renderorder", tm.renderorder},
        {"tiledversion", tm.tiledversion},
        {"type", tm.type},
        {"version", tm.version},
        {"tilesets", tm.tilesets},
        {"layers", tm.layers}
    };
}

static void from_json(const json& j, TileMap& tm) {
    j.at("compressionlevel").get_to<int>(tm.compressionlevel);
    j.at("height").get_to<float>(tm.height);
    j.at("width").get_to<float>(tm.width);
    j.at("tileheight").get_to<float>(tm.tileheight);
    j.at("tilewidth").get_to<float>(tm.tilewidth);
    j.at("nextlayerid").get_to<int>(tm.nextlayerid);
    j.at("nextobjectid").get_to<int>(tm.nextobjectid);
    j.at("orientation").get_to<std::string>(tm.orientation);
    j.at("renderorder").get_to<std::string>(tm.renderorder);
    j.at("tiledversion").get_to<std::string>(tm.tiledversion);
    j.at("type").get_to<std::string>(tm.type);
    j.at("version").get_to<std::string>(tm.version);
    j.at("tilesets").get_to<std::vector<TileSet>>(tm.tilesets);
    j.at("layers").get_to<std::vector<TileLayer>>(tm.layers);
}