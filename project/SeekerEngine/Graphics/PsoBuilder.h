#pragma once
#include <d3d12.h>
#include <dxcapi.h>
#include "Graphics.h"
#include <wrl.h>

class PsoBuilder
{
public:
	void Init(Graphics* graphics);

	D3D12_GRAPHICS_PIPELINE_STATE_DESC CreatePsoDesc(
		Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature,
		const D3D12_INPUT_LAYOUT_DESC& inputLayout,
		Microsoft::WRL::ComPtr<IDxcBlob> vsBlob,
		Microsoft::WRL::ComPtr<IDxcBlob> psBlob, 
		const D3D12_BLEND_DESC& blendState,
		const D3D12_RASTERIZER_DESC& rasterizerDesc,
		const D3D12_DEPTH_STENCIL_DESC& depthStencilDesc,
		D3D12_PRIMITIVE_TOPOLOGY_TYPE topologyType
		);

	Microsoft::WRL::ComPtr<ID3D12PipelineState> BuildPso(const D3D12_GRAPHICS_PIPELINE_STATE_DESC& desc);

private:
	Graphics* graphics_;
	D3D12_GRAPHICS_PIPELINE_STATE_DESC desc_ = {};
};

