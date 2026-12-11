#include "CollisionManager.h"
#include "Collision.h"
#include "MathUtility.h"
#include "Logger.h"


using namespace Logger;
using namespace std;

CollisionManager::CollisionManager() {}

CollisionManager::~CollisionManager() {
	collisionTarget.clear();
	collisionObject.clear();
	m_collisionObjectAABB.clear();
}

void CollisionManager::Initialize() {
	m_penetration = { 0.0f, 0.0f, 0.0f };
	collisionTarget.clear();
	collisionObject.clear();
	m_collisionObjectAABB.clear();
}

void CollisionManager::Update(const std::string& targetName) {

	m_collisionObjectAABB.clear();
	m_penetrationPre = m_penetration;
	m_penetration = { 0.0f, 0.0f, 0.0f };
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		Math::Vector3 centerA = Math::CenterAABB(collisionTarget[targetName]);
		Math::Vector3 centerB = Math::CenterAABB(object->GetAABB());
		Math::Vector3 d = centerA - centerB;
		float targetDistance = Math::Dot(d, d);

		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		Math::Vector3 objectD = objectAABB.min - objectAABB.max;
		float objectSize = Math::Dot(objectD, objectD);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (targetDistance < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
			{
				AABB target = collisionTarget[targetName];

				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(target, terrainAABB))
				{
					m_collisionObjectAABB.push_back(terrainAABB);
					Math::Vector3 penetration = GetPenetrationDepth(target, terrainAABB);
					float minDepth = std::min(penetration.x, std::min(penetration.z, penetration.y));
					if (minDepth == penetration.x)
					{
						penetration.y = 0.0f;
						penetration.z = 0.0f;
					}
					else if (penetration.z == minDepth)
					{
						penetration.x = 0.0f;
						penetration.y = 0.0f;
					}
					else if (penetration.y == minDepth)
					{
						penetration.x = 0.0f;
						penetration.z = 0.0f;
					}

					// 方向に応じて押し出す方向が変わるので確認する
					Math::Vector3 center = Math::CenterAABB(terrainAABB);
					if (Math::CenterAABB(collisionTarget[targetName]).x > center.x)
					{
						penetration.x *= -1.0f;
					}
					if (Math::CenterAABB(collisionTarget[targetName]).z > center.z)
					{
						penetration.z *= -1.0f;
					}
					if (collisionTarget[targetName].min.y > center.y)
					{
						penetration.y *= -1.0f;
					}

					// 既に累積された押し出し量と逆向きの成分は無視する（隣接オブジェクト同士で打ち消し合うのを防ぐ）
					if (m_penetration.x <= -m_penetrationPre.x && m_penetration.x != 0.0f) {
						penetration.x = 0.0f; }
					if (m_penetration.y <= -m_penetrationPre.y && m_penetration.y != 0.0f) {
						penetration.y = 0.0f; }
					if (m_penetration.z <= -m_penetrationPre.z && m_penetration.z != 0.0f) {
						penetration.z = 0.0f; }

                    // 最大の押し出し量を保存する
					if (fabs(penetration.x) > fabs(m_penetration.x))
					{
						m_penetration.x = penetration.x;
					}
					if (fabs(penetration.y) > fabs(m_penetration.y))
					{
						m_penetration.y = penetration.y;
                    }
					if (fabs(penetration.z) > fabs(m_penetration.z))
					{
						m_penetration.z = penetration.z;
					}
				}
			}
		}
		else
		{
			// 離れていればcontinue
			continue;
		}
	}
}

const Math::Vector3 CollisionManager::GetPenetrationForAABB(const AABB& aabb)
{
	Math::Vector3 result = Math::Vector3::Zero;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		Math::Vector3 centerA = Math::CenterAABB(aabb);
		Math::Vector3 centerB = Math::CenterAABB(object->GetAABB());
		Math::Vector3 d = centerA - centerB;
		float targetDistance = Math::Dot(d, d);

		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		Math::Vector3 objectD = objectAABB.min - objectAABB.max;
		float objectSize = Math::Dot(objectD, objectD);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (targetDistance < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
			{
				AABB target = aabb;

				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(target, terrainAABB))
				{
					Math::Vector3 penetration = GetPenetrationDepth(target, terrainAABB);
					float minDepth = std::min(penetration.x, std::min(penetration.z, penetration.y));
					if (minDepth == penetration.x)
					{
						penetration.y = 0.0f;
						penetration.z = 0.0f;
					}
					else if (penetration.z == minDepth)
					{
						penetration.x = 0.0f;
						penetration.y = 0.0f;
					}
					else if (penetration.y == minDepth)
					{
						penetration.x = 0.0f;
						penetration.z = 0.0f;
					}

					// 方向に応じて押し出す方向が変わるので確認する
					Math::Vector3 center = Math::CenterAABB(terrainAABB);
					if (Math::CenterAABB(aabb).x > center.x)
					{
						penetration.x *= -1.0f;
					}
					if (Math::CenterAABB(aabb).z > center.z)
					{
						penetration.z *= -1.0f;
					}
					if (aabb.min.y > center.y)
					{
						penetration.y *= -1.0f;
					}

					// 既に累積された押し出し量と逆向きの成分は無視する（隣接オブジェクト同士で打ち消し合うのを防ぐ）
					if (result.x <= -m_penetrationPre.x && result.x != 0.0f) {
						penetration.x = 0.0f;
					}
					if (result.y <= -m_penetrationPre.y && result.y != 0.0f) {
						penetration.y = 0.0f;
					}
					if (result.z <= -m_penetrationPre.z && result.z != 0.0f) {
						penetration.z = 0.0f;
					}

					result += penetration;
				}
			}
		}
		else
		{
			// 離れていればcontinue
			continue;
		}
	}
	return result;
}

const Math::Vector3 CollisionManager::GetAllPenetrationForAABB(const AABB& aabb)
{
	Math::Vector3 result = Math::Vector3::Zero;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		Math::Vector3 centerA = Math::CenterAABB(aabb);
		Math::Vector3 centerB = Math::CenterAABB(object->GetAABB());
		Math::Vector3 d = centerA - centerB;
		float targetDistance = Math::Dot(d, d);

		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		Math::Vector3 objectD = objectAABB.min - objectAABB.max;
		float objectSize = Math::Dot(objectD, objectD);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (targetDistance < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
			for (const AABB& terrainAABB : terrains)
			{
				AABB target = aabb;

				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(target, terrainAABB))
				{
					Math::Vector3 penetration = GetPenetrationDepth(target, terrainAABB);
					float minDepth = std::min(penetration.x, std::min(penetration.z, penetration.y));

					// 方向に応じて押し出す方向が変わるので確認する
					Math::Vector3 center = Math::CenterAABB(terrainAABB);
					if (Math::CenterAABB(aabb).x > center.x)
					{
						penetration.x *= -1.0f;
					}
					if (Math::CenterAABB(aabb).z > center.z)
					{
						penetration.z *= -1.0f;
					}
					if (aabb.min.y > center.y)
					{
						penetration.y *= -1.0f;
					}

					// 既に累積された押し出し量と逆向きの成分は無視する（隣接オブジェクト同士で打ち消し合うのを防ぐ）
					if (result.x <= -m_penetrationPre.x && result.x != 0.0f) {
						penetration.x = 0.0f;
					}
					if (result.y <= -m_penetrationPre.y && result.y != 0.0f) {
						penetration.y = 0.0f;
					}
					if (result.z <= -m_penetrationPre.z && result.z != 0.0f) {
						penetration.z = 0.0f;
					}

					result += penetration;
				}
			}
		}
		else
		{
			// 離れていればcontinue
			continue;
		}
	}
	return result;
}

const float CollisionManager::GetGroundDistance(const std::string& targetName) const {
	auto target = collisionTarget.find(targetName);

	if (target != collisionTarget.end()) {
		// obj を使って処理
	}
	else {
		Log("対象のキーが存在しません Error:CollisionManager/GetGrpimdDistance\n");
	}

	float distance = 100.0f;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, target->second.min);
		const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
		for (AABB terrainAABB : terrains)
		{
			AABB target = collisionTarget.at(targetName);

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				float dist = target.min.y - terrainAABB.max.y;
				if (distance == 0.0f && dist < 0.0f)
				{
					break;
				}
				distance = std::min(distance, dist);
			}
		}
	}
	return distance;
}

const float CollisionManager::GetGroundDistanceForAABB(const AABB& aabb) const
{

	float distance = 100.0f;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, aabb.min);
		for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
		{
			AABB target = aabb;

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				float dist = target.min.y - terrainAABB.max.y;
				if (distance == 0.0f)
				{
					break;
				}
				distance = std::min(distance, dist);
			}
		}
	}
	return distance;
}

const std::vector<AABB> CollisionManager::GetCollisionObjectAABBsForAABB(const AABB& aabb) const
{
	std::vector<AABB> result;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		Math::Vector3 centerA = Math::CenterAABB(aabb);
		Math::Vector3 centerB = Math::CenterAABB(object->GetAABB());
		Math::Vector3 d = centerA - centerB;
		float targetDistance = Math::Dot(d, d);

		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		Math::Vector3 objectD = objectAABB.min - objectAABB.max;
		float objectSize = Math::Dot(objectD, objectD);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (targetDistance < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
			{
				AABB target = aabb;

				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(target, terrainAABB))
				{
					result.push_back(terrainAABB);
				}
			}
		}
		else
		{
			// 離れていればcontinue
			continue;
		}
	}
	return result;
}

const float CollisionManager::GetGroundMAXDistance(const std::string& targetName) const
{
	auto target = collisionTarget.find(targetName);

	if (target != collisionTarget.end()) {
		// obj を使って処理
	}
	else {
		Log("対象のキーが存在しません Error:CollisionManager/GetGrpimdDistance\n");
	}

	float distance = 100.0f;
	float maxDistance = -100.0f;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, target->second.min);
		for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
		{
			AABB target = collisionTarget.at(targetName);

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				float dist = target.min.y - terrainAABB.max.y;
				distance = std::min(distance, dist);
				maxDistance = max(distance, maxDistance);
				if (distance == 0.0f)
				{
					maxDistance = 0.0f;
					break;
				}
			}
		}
	}
	return maxDistance;
}

const float CollisionManager::GetMaxGroundDistanceForAABB(const AABB& aabb) const
{
	float distance = 100.0f;
	float maxDistance = -100.0f;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, aabb.min);
		for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
		{
            // 座標をAABBに変換
            AABB target = aabb;

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				float dist = target.min.y - terrainAABB.max.y;
				distance = std::min(distance, dist);
				maxDistance = max(distance, maxDistance);
				if (distance == 0.0f)
				{
					maxDistance = 0.0f;
					break;
				}
			}
		}
	}
	if (maxDistance < 0.0f)
	{
		maxDistance = 10.0f;
	}
	return maxDistance;
}

const bool CollisionManager::IsCollisionObjectForAABB(const AABB& aabb, const AABB& noSearchAABB) const
{
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		Math::Vector3 centerA = Math::CenterAABB(aabb);
		Math::Vector3 centerB = Math::CenterAABB(object->GetAABB());
		Math::Vector3 d = centerA - centerB;
		float targetDistance = Math::Dot(d, d);

		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		Math::Vector3 objectD = objectAABB.min - objectAABB.max;
		float objectSize = Math::Dot(objectD, objectD);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (targetDistance < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
			for (AABB terrainAABB : terrains)
			{
				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(aabb, terrainAABB) && (noSearchAABB.min != terrainAABB.min && noSearchAABB.max != terrainAABB.max))
				{
					return true;
				}
			}
		}
	}
	return false;
}

const float CollisionManager::GetHeightToTopForAABB(const AABB& aabb)
{
	float maxHeight = 0.0f;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, aabb.min);
		const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
		for (AABB terrainAABB : terrains)
		{
			// 座標をAABBに変換
			AABB target = aabb;

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				// 高さを計算して0.0f未満なら代入
				float height = target.min.y - terrainAABB.max.y;
				if (height < 0.0f && maxHeight > height)
				{
					maxHeight = height;
				}
			}
		}
	}
	
	return maxHeight;
}

const Math::Vector3 CollisionManager::GetCollisionObjectDirectionForAABB(const AABB& aabb)
{
	Math::Vector3 direction = Math::Vector3::Zero;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, aabb.min);
		const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
		for (AABB terrainAABB : terrains)
		{
			// 座標をAABBに変換
			AABB target = aabb;

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				// オブジェクトとaabbの方向を求める
				Math::Vector3 a = Math::CenterAABB(aabb);
				a.y = aabb.min.y;
				Math::Vector3 b;
				// aabbとの最近接点を求める
				b.x = clamp(a.x, terrainAABB.min.x, terrainAABB.max.x);
				b.y = clamp(a.y, terrainAABB.min.y, terrainAABB.max.y);
				b.z = clamp(a.z, terrainAABB.min.z, terrainAABB.max.z);
				
				Math::Vector3 dir = b - a;
				if (dir.x != 0.0f && dir.z != 0.0f)
				{
					if (a.x >= terrainAABB.min.x && a.x <= terrainAABB.max.x)
					{
						dir.z = 0.0f;
					}
					else
					{
						dir.x = 0.0f;
					}
					if (a.z >= terrainAABB.min.z && a.z <= terrainAABB.max.z)
					{
						dir.x = 0.0f;
					}
					else
					{
						dir.z = 0.0f;
					}
				}

				// 計算した最近接点を使って方向を求める
				direction += dir;

				
			}
		}
	}
	// 詳しい数値はいらないのでSign関数で(-1, 1 or 0)にする
	return { Math::Sign(direction) };
}

const AABB CollisionManager::GetObjectForCollisionDirection(const AABB& aabb, const Math::Vector3& direction)
{
	Math::Vector3 dir = Math::Vector3::Zero;
	std::vector<Object3d*> colObj = collisionObject;
	for (const auto& object : colObj) {
		// オブジェクトのメッシュごとのAABBを取得する
		float serchDistance = Math::Distance(object->GetAABB().max, aabb.min);
		const std::vector<AABB> terrains = object->GetAABBMultiMeshed();
		for (AABB terrainAABB : terrains)
		{
			// 座標をAABBに変換
			AABB target = aabb;

			// ターゲットとオブジェクトが貫通していたら実行
			if (CollisionAABBXZ(target, terrainAABB))
			{
				// オブジェクトとaabbの方向を求める
				Math::Vector3 a = Math::CenterAABB(aabb);
				a.y = aabb.min.y;
				Math::Vector3 b;
				// aabbとの最近接点を求める
				b.x = clamp(a.x, terrainAABB.min.x, terrainAABB.max.x);
				b.y = clamp(a.y, terrainAABB.min.y, terrainAABB.max.y);
				b.z = clamp(a.z, terrainAABB.min.z, terrainAABB.max.z);
				// 計算した最近接点を使って方向を求める
				dir = b - a;

				if (Math::Sign(dir) == direction)
				{
					return terrainAABB;
				}
			}
		}
	}
	// 詳しい数値はいらないのでSign関数で(-1, 1 or 0)にする
	return AABB::Zero;
}

const Math::Vector3 CollisionManager::CheckPenetrationAmount(const AABB& aabb)
{
	Math::Vector3 result = { 0.0f, 0.0f, 0.0f };
	for (const auto& object : collisionObject) {
		// ターゲット(プレイヤーなど)とオブジェクトの距離を全体のAABBから求めて離れていればcontinue
		float dist = Math::Distance(Math::CenterAABB(aabb), Math::CenterAABB(object->GetAABB()));
		// オブジェクトの大きさを求める
		AABB objectAABB = object->GetAABB();
		// 最近接点とオブジェクトの中心座標の距離を取ってプレイヤーからオブジェクトまでの直線の距離を求める
		float objectSize = Math::Distance(objectAABB.min, objectAABB.max);
		// オブジェクトサイズよりも距離が近かったら処理をする(余裕をもって少しだけ広く)
		if (dist < objectSize + 0.0f)
		{
			// オブジェクトのメッシュごとのAABBを取得する
			for (const AABB& terrainAABB : object->GetAABBMultiMeshed())
			{
				AABB target = aabb;

				// ターゲットとオブジェクトが貫通していたら実行
				if (CollisionAABB(target, terrainAABB))
				{
					Math::Vector3 penetration = GetPenetrationDepth(target, terrainAABB);
					float minDepth = std::min(penetration.x, std::min(penetration.z, penetration.y));
					if (minDepth == penetration.x)
					{
						penetration.y = 0.0f;
						penetration.z = 0.0f;
					}
					else if (penetration.z == minDepth)
					{
						penetration.x = 0.0f;
						penetration.y = 0.0f;
					}
					else if (penetration.y == minDepth)
					{
						penetration.x = 0.0f;
						penetration.z = 0.0f;
					}

					// 方向に応じて押し出す方向が変わるので確認する
					Math::Vector3 center = Math::CenterAABB(terrainAABB);
					if (Math::CenterAABB(aabb).x > center.x)
					{
						penetration.x *= -1.0f;
					}
					if (Math::CenterAABB(aabb).z > center.z)
					{
						penetration.z *= -1.0f;
					}
					if (aabb.min.y > center.y)
					{
						penetration.y *= -1.0f;
					}

					// 既に累積された押し出し量と逆向きの成分は無視する（隣接オブジェクト同士で打ち消し合うのを防ぐ）
					if (result.x != 0.0f && penetration.x * result.x < 0.0f) { penetration.x = 0.0f; }
					if (result.y != 0.0f && penetration.y * result.y < 0.0f) { penetration.y = 0.0f; }
					if (result.z != 0.0f && penetration.z * result.z < 0.0f) { penetration.z = 0.0f; }

					// 押し出しの量を格納する
					result += penetration;
				}
			}
		}
		else
		{
			// 離れていればcontinue
			continue;
		}
	}
	return result;
}

// 障害物の追加
void CollisionManager::AddCollision(Object3d* object3d) {
	if (std::find(collisionObject.begin(), collisionObject.end(), object3d) == collisionObject.end())
	{
		collisionObject.push_back(object3d);
	}
	else
	{
		Log("既に登録されているキーが指定されています\n実行 : AddCollision\n CollisionManager.cpp\n");
	}
}

// 衝突対象の追加
void CollisionManager::AddCollisionTarget(AABB aabb, const std::string key)
{
	if (!collisionTarget.contains(key))
	{
		collisionTarget[key] = aabb;
	}
	else
	{
		Log("既に登録されているキーが指定されています\n実行 : AddCollisionTarget コード : CollisionManager.cpp\n");
	}
}

void CollisionManager::UpdateCollisionTarget(AABB aabb, const std::string key)
{
	if (collisionTarget.contains(key))
	{
		collisionTarget[key] = aabb;
	}
	else
	{
		Log("指定されたキーは登録されていません\n実行 : AddCollisionTarget コード : CollisionManager.cpp\n");
	}
}

void CollisionManager::DeleteCollision(Object3d* object3d)
{
	if (std::find(collisionObject.begin(), collisionObject.end(), object3d) == collisionObject.end())
	{
		Log("指定されたキーは現在登録されていません\n実行 : DeleteCollision コード : CollisionManager.cpp\n");
	}
	collisionObject.erase(std::remove(collisionObject.begin(), collisionObject.end(), object3d), collisionObject.end());
}

void CollisionManager::DeleteCollisionTarget(const std::string key)
{
	if (!collisionTarget.contains(key))
	{
		Log("指定されたキーは現在登録されていません\n実行 : DeleteCollisionTarget コード : CollisionManager.cpp\n");
	}
	collisionTarget.erase(key);
}

const Math::Vector3 CollisionManager::GetPenetrationDepth(const AABB& target, const AABB& object)
{
	Math::Vector3 result = { 0.0f, 0.0f, 0.0f };

	result.x = std::min(object.max.x, target.max.x) - max(object.min.x, target.min.x);
	result.y = std::min(object.max.y, target.max.y) - max(object.min.y, target.min.y);
	result.z = std::min(object.max.z, target.max.z) - max(object.min.z, target.min.z);

	// 貫通していない場合は0にする
	if (result.x < 0) { result.x = 0; }
	if (result.y < 0) { result.y = 0; }
	if (result.z < 0) { result.z = 0; }

	return result;
}

CollisionDirection CollisionManager::GetVerticalCollisionDirection(const AABB& target, const AABB& object)
{
	if (object.max.y > target.min.y && object.min.y < target.min.y) {
		return CollisionDirection::FromBelow;
	}
	else if (object.min.y < target.max.y && object.max.y > target.max.y) {
		return CollisionDirection::FromAbove;
	}
	return CollisionDirection::None;
}
