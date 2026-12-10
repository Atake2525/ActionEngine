#include "Sprite.h"
#include "Render2DBase.h"
#include "DirectXBase.h"
#include "TextureManager.h"
#include "SrvManager.h"
#include "AABB.h"
#include "WinApp.h"
#include <cassert>

void Sprite::SetContext(SpriteContext& context) {
	m_pDirectXBase = &context.directXBase;
	m_pSrvManager = &context.srvManager;
	m_pTextureManager = &context.textureManager;
	m_pWinApp = &context.winApp;
}

void Sprite::SetTransform(const Transform& transform){ 
	position.x = transform.position.x;
	position.y = transform.position.y;
	rotation = transform.rotate.z;
	scale.x = transform.scale.x;
	scale.y = transform.scale.y;
}

const Transform Sprite::GetTransform() const {
	Transform result;
	result.position = { position.x, position.y, 0.0f };
	result.rotate = {0.0f, 0.0f, rotation };
	result.scale = { scale.x, scale.y, 1.0f };
	return result;
}

void Sprite::SetTransform(const Math::Vector2& position, const float& rotation, const Math::Vector2& scale) {
	this->position = position;
	this->rotation = rotation;
	this->scale = scale;
}

void Sprite::SetTexture(const std::string& textureFilePath, TextureManager& textureManager) {
	texturefilePath = textureFilePath;
	textureIndex = textureManager.LoadTexture(textureFilePath);
	m_metaData = textureManager.GetMetaData(textureFilePath);
	AdjustTextureSize();
}

void Sprite::SetTexture(const std::string& textureFilePath) {
	assert(m_pTextureManager);
	SetTexture(textureFilePath, *m_pTextureManager);
}

void Sprite::Initialize(std::string textureFilePath) {
	assert(m_pDirectXBase);
	assert(m_pTextureManager);
	Initialize(textureFilePath, *m_pDirectXBase, *m_pTextureManager);
}

void Sprite::Initialize(std::string textureFilePath, DirectXBase& directXBase, TextureManager& textureManager) { 

	// VertexResourceの作成
	CreateVertexResource(directXBase);
	// IndexResourceの作成
	CreateIndexResource(directXBase);
	// MaterialResourceの作成
	CreateMaterialResource(directXBase);
	// TransformationMatrixResourceの作成
	CreateTransformationMatrixResource(directXBase);
	// VertexBufferViewの作成
	CreateVertexBufferView();
	// IndexBufferViewの作成
	CreateIndexBufferView();

	indexResource->Map(0, nullptr, reinterpret_cast<void**>(&indexData));
	vertexResource->Map(0, nullptr, reinterpret_cast<void**>(&vertexData));
	materialResource->Map(0, nullptr, reinterpret_cast<void**>(&materialData));
	transformationMatrixResource->Map(0, nullptr, reinterpret_cast<void**>(&transformationMatrixData));

	// MaterialBufferViewの作成
	SetMaterial();
	// TransformationMatrixBufferViewの作成
	SetTransformatinMatrix();

	texturefilePath = textureFilePath;
	textureIndex = textureManager.LoadTexture(textureFilePath);
	m_metaData = textureManager.GetMetaData(textureFilePath);

	// テクスチャサイズの計算
	AdjustTextureSize();

}

void Sprite::Update() {
	assert(m_pWinApp);
	Update(*m_pWinApp);
}

void Sprite::Update(WinApp& winApp) {

	// アンカーポイントの設定
	float left = 0.0f - anchorPoint.x;
	float right = 1.0f - anchorPoint.x;
	float top = 0.0f - anchorPoint.y;
	float bottom = 1.0f - anchorPoint.y;

	
	// テクスチャ範囲指定の設定
	float tex_left = textureLeftTop.x / m_metaData.width;
	float tex_right = (textureLeftTop.x + textureSize.x) / m_metaData.width;
	float tex_top = textureLeftTop.y / m_metaData.height;
	float tex_bottom = (textureLeftTop.y + textureSize.y) / m_metaData.height;

	// sprite(頂点データ)の設定
	vertexData[0].position = {left, top, 0.0f, 1.0f}; // 左上
	vertexData[0].texcoord = {tex_left, tex_top};
	vertexData[1].position = {right, top, 0.0f, 1.0f}; // 右上
	vertexData[1].texcoord = {tex_right, tex_top};
	vertexData[2].position = {right, bottom, 0.0f, 1.0f}; // 右下
	vertexData[2].texcoord = {tex_right, tex_bottom};
	vertexData[3].position = {left, bottom, 0.0f, 1.0f}; // 左下
	vertexData[3].texcoord = {tex_left, tex_bottom};

	indexData[0] = 0;
	indexData[1] = 1;
	indexData[2] = 3;
	indexData[3] = 3;
	indexData[4] = 1;
	indexData[5] = 2;

	Transform transform{
		{1.0f, 1.0f, 1.0f},
		{0.0f, 0.0f, 0.0f},
		{0.0f, 0.0f, 0.0f}
    };

	Transform uvTransform{
	    {1.0f, 1.0f, 1.0f},
	    {0.0f, 0.0f, 0.0f},
	    {0.0f, 0.0f, 0.0f},
	};

	transform.position = {position.x, position.y, 0.0f};
	transform.rotate = {0.0f, 0.0f, rotation};
	transform.scale = {scale.x, scale.y, 0.1f};



	Math::Matrix4x4 uvTransformMatrix = Math::MakeScaleMatrix(uvTransform.scale);
	uvTransformMatrix = Math::Multiply(uvTransformMatrix, Math::MakeRotateZMatrix(uvTransform.rotate.z));
	uvTransformMatrix = Math::Multiply(uvTransformMatrix, Math::MakeTranslateMatrix(uvTransform.position));
	materialData->uvTransform = uvTransformMatrix;

	// ゲームの処理
	//  Sprite用のWorldViewProjectionMatrixを作る
	//  SpriteのTransform処理
	Math::Matrix4x4 worldMatrix = Math::MakeAffineMatrix(transform.scale, transform.rotate, transform.position);
	Math::Matrix4x4 viewMatrix = Math::MakeIdentity4x4();
	Math::Matrix4x4 projectionMatrix = Math::MakeOrthographicMatrix(0.0f, 0.0f, float(winApp.GetkClientWidth()), float(winApp.GetkClientHeight()), 0.0f, 100.0f);
	Math::Matrix4x4 worldViewProjectionMatrix = Math::Multiply(worldMatrix, Math::Multiply(viewMatrix, projectionMatrix));
	transformationMatrixData->WVP = worldViewProjectionMatrix;
	transformationMatrixData->World = worldMatrix;
}

void Sprite::ChangeTexture(std::string textureFilePath) {
	assert(m_pTextureManager);
	ChangeTexture(textureFilePath, *m_pTextureManager);
}

void Sprite::ChangeTexture(std::string textureFilePath, TextureManager& textureManager) { 
	textureIndex = textureManager.LoadTexture(textureFilePath);
	m_metaData = textureManager.GetMetaData(textureFilePath);
}

void Sprite::Draw() {
	assert(m_pDirectXBase);
	assert(m_pSrvManager);
	Draw(*m_pDirectXBase, *m_pSrvManager);
}

void Sprite::Draw(DirectXBase& directXBase, SrvManager& srvManager) {
	// Spriteの描画。変更が必要なものだけ変更する
	directXBase.GetCommandList()->IASetVertexBuffers(0, 1, &vertexBufferView); // VBVを設定

	directXBase.GetCommandList()->IASetIndexBuffer(&indexbufferView); // IBVを設定

	// マテリアルCBufferの場所を設定
	directXBase.GetCommandList()->SetGraphicsRootConstantBufferView(0, materialResource->GetGPUVirtualAddress());
	// TransformationMatrixCBBufferの場所を設定
	directXBase.GetCommandList()->SetGraphicsRootConstantBufferView(1, transformationMatrixResource->GetGPUVirtualAddress());
	//SpriteBase::GetInstance()->GetDxBase()->GetCommandList()->SetGraphicsRootDescriptorTable(2, TextureManager::GetInstance()->GetSrvHandleGPU(textureIndex));
	srvManager.SetGraphicsRootDescriptorTable(2, textureIndex);
	// 描画
	directXBase.GetCommandList()->DrawIndexedInstanced(6, 1, 0, 0, 0);
}

void Sprite::CreateIndexResource(DirectXBase& directXBase) { 
	indexResource = directXBase.CreateBufferResource(sizeof(uint32_t) * 6);
}

void Sprite::CreateVertexResource(DirectXBase& directXBase) { 
	vertexResource = directXBase.CreateBufferResource(sizeof(VertexData) * 6);
}

void Sprite::CreateMaterialResource(DirectXBase& directXBase) { 
	materialResource = directXBase.CreateBufferResource(sizeof(Material));
}

void Sprite::CreateTransformationMatrixResource(DirectXBase& directXBase) { 
	transformationMatrixResource = directXBase.CreateBufferResource(sizeof(TransformationMatrix));
}

void Sprite::CreateIndexBufferView() {
	// リソースの先頭のアドレスから使う
	indexbufferView.BufferLocation = indexResource->GetGPUVirtualAddress();
	// 使用するリソースのサイズはインデックス6つ分のサイズ
	indexbufferView.SizeInBytes = sizeof(uint32_t) * 6;
	// インデックスはuint32_tとする
	indexbufferView.Format = DXGI_FORMAT_R32_UINT;
}

void Sprite::CreateVertexBufferView() {
	vertexBufferView.BufferLocation = vertexResource->GetGPUVirtualAddress();
	// 使用するリソースのサイズは頂点6つ分のサイズ
	vertexBufferView.SizeInBytes = sizeof(VertexData) * 6;
	// 1頂点あたりのサイズ
	vertexBufferView.StrideInBytes = sizeof(VertexData);
}

void Sprite::SetMaterial() {
	// マテリアルデータの初期値を書き込む
	materialData->color = Math::Vector4{1.0f, 1.0f, 1.0f, 1.0f};
	materialData->enableLighting = false;
	materialData->uvTransform = Math::MakeIdentity4x4();
}

void Sprite::SetTransformatinMatrix() {
	// 単位行列を書き込んでおく
	transformationMatrixData->WVP = Math::MakeIdentity4x4();
	transformationMatrixData->World = Math::MakeIdentity4x4();
}

void Sprite::AdjustTextureSize() {

	textureSize.x = static_cast<float>(m_metaData.width);
	textureSize.y = static_cast<float>(m_metaData.height);
	// 画像サイズをテクスチャサイズに合わせる
	scale = textureSize;
}
