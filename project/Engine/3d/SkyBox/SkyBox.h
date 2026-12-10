#pragma once

#include <wrl.h>
#include <d3d12.h>
#include <dxcapi.h>
#include "Model.h"

class Camera;
class DirectXBase;
class SrvManager;
class TextureManager;
class Light;

// SkyBoxのhlslに送るデータ用の構造体
struct SkyBoXData
{
	std::vector<uint32_t> indices;
	std::vector<Math::Vector4> positions;
};

class Light;

// SkyBox Class
class SkyBox {
public:
	// シングルトンパターンを適用
	static SkyBox* instance;

	// コンストラクタ、デストラクタの隠蔽
	SkyBox() = default;
	~SkyBox() = default;
	// コピーコンストラクタ、コピー代入演算子の封印
	SkyBox(SkyBox&) = delete;
	SkyBox& operator=(SkyBox&) = delete;

	/// <summary>
	/// インスタンスの取得
	/// </summary>
	/// <returns></returns>
	static SkyBox* GetInstance();

	/// <summary>
	/// 終了処理
	/// </summary>
	void Finalize();

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize(DirectXBase& directXBase, SrvManager& srvManager, TextureManager& textureManager);

	void SetTexture(const std::string& filePath);

	void SetCamera(Camera* camera);

	void SetColor(const Math::Vector4& color) { materialData->color = color; }

	const uint32_t& GetSrvIndex() const { return srvIndex; }

	/// <summary>
	/// 更新
	/// </summary>
	void Update(Light& light);

	/// <summary>
	/// 描画
	/// </summary>
	void Draw();

private:

	//void CreateSrvDesc();

	void CreateRootSignature();

	void CreateGraphicsPipeLineState();

private:

	D3D12_ROOT_SIGNATURE_DESC descriptionRootSignature{};
	D3D12_DESCRIPTOR_RANGE descriptorRange[1] = {};
	// Samplerの設定
	D3D12_STATIC_SAMPLER_DESC staticSamplers[1] = {};
	// Resource作る度に配列を増やしす
	D3D12_ROOT_PARAMETER rootParameters[4] = {};
	// シリアライズしてバイナリにする
	Microsoft::WRL::ComPtr<ID3DBlob> signatureBlob = nullptr;
	Microsoft::WRL::ComPtr<ID3DBlob> errorBlob = nullptr;
	// InputLayout
	D3D12_INPUT_ELEMENT_DESC inputElementDescs[1] = {};


	// PSO
	D3D12_GRAPHICS_PIPELINE_STATE_DESC graphicsPipelineStateDesc{};
	Microsoft::WRL::ComPtr<ID3D12PipelineState> graphicsPilelineState = nullptr;

	// バイナリをもとに作成
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature = nullptr;

	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc{};

	Microsoft::WRL::ComPtr<IDxcBlob> vertexShaderBlob;

	Microsoft::WRL::ComPtr<IDxcBlob> pixelShaderBlob;

	// BlendStateの設定
	D3D12_BLEND_DESC blendDesc{};
	// RasiterzerStateの設定
	D3D12_RASTERIZER_DESC rasterizerDesc{};

	// DepthStencilStateの設定
	D3D12_DEPTH_STENCIL_DESC depthStencilDesc{};

private:
    DirectXBase* m_pDirectXBase = nullptr;
    SrvManager* m_pSrvManager = nullptr;
    TextureManager* m_pTextureManager = nullptr;

	SkyBoXData modelData;
	VertexData* vertexData = nullptr;
	uint32_t* mappedIndex = nullptr;

	// 座標変換リソースのバッファリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> transformationMatrixResource;
	// 座標変換行列リソース内のデータを指すポインタ
	TransformationMatrix* transformationMatrix = nullptr;

	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource;
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};

	Microsoft::WRL::ComPtr<ID3D12Resource> indexResource;
	D3D12_INDEX_BUFFER_VIEW indexBufferView{};

	uint32_t srvIndex;

	// マテリアルのバッファリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource;
	// マテリアルバッファリソース内のデータを指すポインタ
	Material* materialData = nullptr;

	struct Sun
	{
		float power;
		Math::Vector3 sunDirection;
		Math::Vector3 topColor;
		float pad1;
		Math::Vector3 bottomColor;
		float pad2;
	};

	Microsoft::WRL::ComPtr<ID3D12Resource> sunResource;
	Sun* sunData = nullptr;

	Camera* camera_ = nullptr;

	float rotatez = 0.0f;
};

