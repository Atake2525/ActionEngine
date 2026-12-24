#include "JsonLoader.h"
#include <cassert>
#include "Logger.h"
#include "MathUtility.h"

using namespace Logger;

JsonLoader::JsonLoader() {
    // コンストラクタの実装
}
JsonLoader::~JsonLoader() {
    // デストラクタの実装
}

void JsonLoader::Initialize() {

}

bool JsonLoader::CheckJsonLoaded(const std::string& jsonName)
{
    return levelDatas.contains(jsonName);
}

void JsonLoader::DeleteJson(const std::string& jsonName)
{
    if (levelDatas.contains(jsonName))
    {
        levelDatas.erase(jsonName);
    }
}

// ゲームとエディターで同じ座標変換・移動設定を使う。
JsonData JsonLoader::ReadObject(const nlohmann::ordered_json& object) {
    JsonData data{};
    data.type = object.at("type").get<std::string>();
    data.name = object.at("name").get<std::string>();
    data.file_name = object.at("file_name").get<std::string>();

    const auto xyz = [](const nlohmann::ordered_json& values) -> Math::Vector3 {
        return { values.at(0).get<float>(), values.at(1).get<float>(), values.at(2).get<float>() };
    };
    const auto xzy = [&](const nlohmann::ordered_json& values) -> Math::Vector3 {
        const auto v = xyz(values);
        return { v.x, v.z, v.y };
    };
    const auto& transform = object.at("transform");
    data.transform.position = xzy(transform.at("translation"));
    data.transform.scale = xzy(transform.at("scaling"));
    data.transform.rotate = -Math::SwapRadian(xzy(transform.at("rotation")));
    if (data.type == "CAMERA") data.transform.rotate.x += Math::SwapRadian(90.0f);

    if (!object.contains("moveObject")) return data;
    const auto& motion = object.at("moveObject");
    auto& m = data.moveObject;
    m.move = motion.value("move", "false") == "true";
    if (!m.move) return data;
    m.velocity.position = xyz(motion.at("velocity_translation"));
    m.velocity.rotate = Math::SwapRadian(xyz(motion.at("velocity_rotation")));
    m.velocity.scale = xyz(motion.at("velocity_scale"));
    m.runTime = motion.at("runtime").get<float>();
    m.loop = motion.value("loop", "false") == "true";
    m.reverse = motion.value("reverse", "false") == "true";
    m.spawner = motion.value("enable_spawner", "false") == "true";
    if (m.spawner) {
        const auto& spawn = motion.at("spawner");
        const auto& interval = spawn.at("spawn_time");
        if (spawn.at("type") == "constant") {
            m.spawnerTime = { interval.get<float>(), -1.0f };
        } else {
            m.spawnerTime = { interval.at(0).get<float>(), interval.at(1).get<float>() };
        }
    }
    return data;
}

void JsonLoader::LoadJson(const std::string& path, const std::string& jsonName, const bool overwrite) {
    if (!overwrite && CheckJsonLoaded(jsonName)) return;

    std::ifstream file(path);
    if (!file) {
        Log("ステージJSONを開けません: " + path);
        return;
    }
    try {
        const auto document = nlohmann::ordered_json::parse(file);
        if (document.at("name") != "scene" || !document.at("objects").is_array()) {
            Log("ステージJSONの形式が違います: " + path);
            return;
        }
        LevelData level;
        level.name = "scene";
        for (const auto& object : document.at("objects")) {
            const auto type = object.value("type", "");
            if (type != "MESH" && type != "CAMERA") continue;
            level.datas.push_back(ReadObject(object));
        }
        levelDatas[jsonName] = std::move(level);
    } catch (const nlohmann::json::exception& e) {
        Log(path + ": " + e.what());
    }
}

const std::vector<JsonData> JsonLoader::GetJsonData(const std::string& jsonName, const std::string file_name) {
    std::vector<JsonData> result;
    const auto level = levelDatas.find(jsonName);
    if (level == levelDatas.end()) return result;
    for (const auto& data : level->second.datas) {
        if (data.file_name.starts_with(file_name)) result.push_back(data);
    }
    return result;
}

nlohmann::json JsonLoader::LoadJson(const std::string fullPath) {
    // ファイルストリーム
    std::fstream file;
    // ファイル展開
    file.open(fullPath);
    // Json文字列から解凍したデータ
    nlohmann::json deserialized;
    // 展開失敗のチェック
    if (file.fail())
    {
        Log("ファイル展開に失敗しました。正しい位置にファイルがあるか確認してください。\nファイルの位置 : " + fullPath);
        return nlohmann::json{};
    }

    // 解凍
    file >> deserialized;
    return deserialized;
}
