#include "Transform.h"
#include "Matrix4x4.h"
#include "MathUtility.h"

// hlslに送るための構造体
struct CameraForGPU {
	Math::Vector3 worldPosition;
};

class WinApp;

#pragma once
// カメラ
class Camera {
public:
	// コンストラクタ
	Camera(WinApp& winApp);

	/// <summary>
	/// 更新
	/// </summary>
	void Update();

	// Getter
	const Math::Matrix4x4 GetWorldMatrix() const {
		return worldMatrix;
	}

	const Math::Vector3 GetWorldPosition() const;
	// Getter
	const Math::Matrix4x4& GetViewMatrix() const { return viewMatrix; }
	// Getter
	const Math::Matrix4x4& GetProjectionMatrix() const { return projectionMatrix; }
	// Getter
	const Math::Matrix4x4& GetViewProjectionMatrix() const { return viewProjectionMatrix; }
	// Getter(Rotate)
	const Math::Vector3& GetRotate() const { return transform.rotate; }
	// Getter(Position)
	const Math::Vector3& GetPosition() const { return transform.position; }
	// Getter(Direction)
	const Math::Vector3& GetDirection() const { return direction; }
    // Getter(nearClipDistance)
    const float& GetNearClipDistance() const { return nearClipDistance; }
	// Getter(farClipDistance)
	const float& GetFarClipDistance() const { return farClipDistance; }
    // Getter(drawHeihgt)
    const float& GetDrawHeihgt() const { return drawHeihgt; }
	// Getter(fovY)
	const float& GetfovY() const { return fovY; }
	// Getter(Transform)
	const Transform& GetTransform() const { return transform; }
	// カメラの水平回転方向
	const Math::Vector3 GetHolizontalDirection() const;

	// Setter(Rotate)
	void SetRotate(const Math::Vector3& rotate) { transform.rotate = rotate; }
	// Setter(Position)
	void SetPosition(const Math::Vector3& position) { transform.position = position; }
	// Setter(farClipDistance)
	void SetFarClipDistance(const float& farClip) { farClipDistance = farClip; }
	// Setter(fovY)
	void SetFovY(const float& fov) { fovY = fov; }
	// Setter(Transform)
	void SetTransform(const Transform& transform) { this->transform = transform; }
	// Setter(Parent)
	void SetParent(const Math::Matrix4x4& worldMatrix) {
		parent = worldMatrix;
		isParent = true;
		isTranslateParent = false;
		isRotateParent = false;
	}
	// Delete Parent(Parent 解除)
	void DeleteParent() {
		isParent = false;
	}
	// Setter(Parent)
	void SetTranslateParent(const Math::Matrix4x4& worldMatrix) {
		translateParent = worldMatrix;
		isTranslateParent = true;
		isParent = false;
		isRotateParent = false;
	}
	// Delete Parent(Parent 解除)
	void DeleteTranslateParent() {
		isTranslateParent = false;
	}
	// Setter(Parent)
	void SetRotateParent(const Math::Matrix4x4& worldMatrix) {
		rotateParent = worldMatrix;
		isRotateParent = true;
		isTranslateParent = false;
		isParent = false;
	}
	// Delete Parent(Parent 解除)
	void DeleteRotateParent() {
		isRotateParent = false;
	}

	int number = 0;

private:
	WinApp* m_pWinApp;

	Transform transform;
	Math::Matrix4x4 worldMatrix;
	Math::Matrix4x4 viewMatrix;
	Math::Vector3 direction;

	Math::Matrix4x4 parent;
	bool isParent = false;
	Math::Matrix4x4 translateParent;
	bool isTranslateParent = false;
	Math::Matrix4x4 rotateParent;
	bool isRotateParent = false;

	Math::Matrix4x4 projectionMatrix;
	float fovY;
	float aspect;
	float nearClipDistance;
	float farClipDistance;

    float drawHeihgt;

	Math::Matrix4x4 viewProjectionMatrix;
};
