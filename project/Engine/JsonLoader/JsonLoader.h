#pragma once

#include "Transform.h"
#include "json.hpp"
#include <sstream>
#include <fstream>
#include <Windows.h>
#include <unordered_map>
#include <vector>
#include <memory>
#include "Vector2.h"

struct Children
{
	std::string type;
	std::string name;
	std::string masterName;

	Transform transform;

	std::string	file_name;
};

struct MoveObjectData
{
	bool move;

	Transform velocity;

	bool loop;
	bool reverse;

	float runTime;

	bool spawner;
	float spawnTime;
	Math::Vector2 spawnerTime;
};

struct JsonData
{
	std::string type;
	std::string name;

	Transform transform;
	MoveObjectData moveObject;

	std::string	file_name;

	std::vector<Children> children;
};

struct LevelData
{
	std::string name;

	std::vector<JsonData> datas;
};

class JsonLoader
{
public:
	JsonLoader();
    ~JsonLoader();
    static JsonData ReadObject(const nlohmann::ordered_json& object);
	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize();

    /// <summary>
    /// 指定した名前のJSONが読み込まれているかを確認します。
    /// </summary>
    /// <param name="jsonName">確認対象のJSONの名前または識別子を表す文字列。</param>
    /// <returns>指定したJSONが読み込まれている場合はtrue、そうでない場合はfalse。</returns>
    bool CheckJsonLoaded(const std::string& jsonName);

	/// <summary>
	/// 指定したJSONの削除
	/// </summary>
    void DeleteJson(const std::string& jsonName);

	/// <summary>
	/// 
	/// </summary>
	/// <param name="path">Jsonのパス</param>
	/// <param name="jsonName">保存するJson名</param>
	/// <param name="Overwrite">上書きするか</param>
	void LoadJson(const std::string& path, const std::string& jsonName, const bool Overwrite = false);

	const std::vector<JsonData> GetJsonData(const std::string& jsonName, const std::string file_name);

	nlohmann::json LoadJson(const std::string fullPath);

private:

	std::unordered_map<std::string, LevelData> levelDatas;

};

