#include "Vector3.h"
#include "Vector4.h"
#include "Quaternion.h"
#include "Matrix4x4.h"

#pragma once
struct Transform {
	Math::Vector3 scale;
	Math::Vector3 rotate;
	Math::Vector3 position;

	// デフォルト値
    static const Transform Default;
};

inline const Transform Transform::Default = {
	Math::Vector3{1.0f, 1.0f, 1.0f}, // scale
	Math::Vector3{0.0f, 0.0f, 0.0f}, // rotate
	Math::Vector3{0.0f, 0.0f, 0.0f}  // position
};

struct QuaternionTransform
{
	Math::Vector3 scale;
	Math::Quaternion rotate;
	Math::Vector3 position;
};

struct TransformationMatrix {
	Math::Matrix4x4 WVP;
	Math::Matrix4x4 World;
	Math::Matrix4x4 WorldInverseTranspose;
};

inline Transform operator+=(Transform& t, const float& n) { return { t.scale += n, t.rotate += n, t.position += n }; }

inline Transform operator+=(Transform& t1, const Transform& t2) { return { t1.scale += t2.scale, t1.rotate += t2.rotate, t1.position += t2.position }; }

inline Transform operator+(Transform& t1, const Transform& t2) { return { t1.scale + t2.scale, t1.rotate + t2.rotate, t1.position + t2.position }; }

inline Transform operator*=(Transform& t, const float& n) { return { t.scale *= n, t.rotate *= n, t.position *= n }; }

inline Transform operator*=(Transform& t1, const Transform& t2) { return { t1.scale *= t2.scale, t1.rotate *= t2.rotate, t1.position *= t2.position }; }
