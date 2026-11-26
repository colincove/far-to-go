#include <blMaterialAndLightingDemoScene.h>
#include <blMeshLibrary.h>
#include <blBufferTypes.h>
#include <blShader.h>
#include <blWindow.h>
#include <blDX12.h>
#include <imgui.h>
#include <algorithm>
#include <blGraphicsXmlParsing.h>

namespace BoulderLeaf::Graphics
{
	blMaterialAndLightingDemoScene::blMaterialAndLightingDemoScene(API* graphicsAPI, Core::blWindow* window, blResourceContainer* resourceContainer)
		: blDemoScene(graphicsAPI, window, resourceContainer), mCamera(1, 1000, 0.25f * PIf, window->AspectRatio())
	{
		// create geosphere mesh resource
		mGeosphereMesh = CreateGeosphereResource(resourceContainer,
			2, // radius
			2  // numSubdivisions
		);

		mSceneResource = resourceContainer->CreateResourceOfType<blSceneResource>(L"Scene");

		{
			// object constant buffer (per-object)
			blResourceHandleOfType<blBufferDescriptionResource> constantBufferDesc = BufferDescriptionResource(
				resourceContainer, { BufferFormat::BoulderLeaf, blObjectElementDescriptions, 256 });

			mObjectConstantBufferResource = CreateArrayBufferResource(
				resourceContainer,
				L"ObjectConstantBuffer",
				constantBufferDesc.GetRef(),
				sizeof(blObject),
				1
			);

			mObjectConstantBufferListResource = resourceContainer->CreateHandleFromRefOfType(mObjectConstantBufferResource->mBufferResourceRef);
		}

		{
			blResourceHandleOfType<blBufferDescriptionResource> materialBufferDesc = BufferDescriptionResource(
				resourceContainer, { BufferFormat::BoulderLeaf, blMaterialDataElementDescriptions, 256 });

			mMaterialConstantBufferResource = CreateArrayBufferResource(
				resourceContainer,
				L"MaterialConstantBuffer",
				materialBufferDesc.GetRef(),
				sizeof(blMaterialData),
				100
			);

			mMaterialConstantBufferListResource = resourceContainer->CreateHandleFromRefOfType(mMaterialConstantBufferResource->mBufferResourceRef);
		}

		{
			// pass constant buffer
			blResourceHandleOfType<blBufferDescriptionResource> passConstantBufferDesc = BufferDescriptionResource(
				resourceContainer, { BufferFormat::BoulderLeaf, cbPassDescription, 256 });

			mPassConstantBufferResource = CreateArrayBufferResource(
				resourceContainer,
				L"PassConstantBuffer",
				passConstantBufferDesc.GetRef(),
				sizeof(cbPass),
				1
			);

			mPassConstantBufferListResource = resourceContainer->CreateHandleFromRefOfType(mPassConstantBufferResource->mBufferResourceRef);
		}

		// create shader/material and hook mesh
		SetMeshAndShaderData(mGeosphereMesh);

		// combine object and pass buffers into constant buffer resource used by draw
		mDrawData.constantBuffers = resourceContainer->CreateResourceOfTypeWithDynamicSize<blConstantBufferResourceV2>(
			L"MaterialAndLighting Constant Buffer",
			std::vector<blConstantBufferResourceV2::ConstantBuffer>
			{ 
				{ mObjectConstantBufferResource.GetRef(), blConstantBufferResourceV2::Semantic::Instance },
				{ mPassConstantBufferResource.GetRef(), blConstantBufferResourceV2::Semantic::Pass },
				{ mMaterialConstantBufferResource.GetRef(), blConstantBufferResourceV2::Semantic::Material }
			}
		);

		// initialize dropdown position/size based on viewport
		const ImGuiViewport* viewport = ImGui::GetMainViewport();
		mMaterialDropdown.SetPosition(ImVec2(viewport->WorkPos.x, viewport->WorkPos.y + 30));
		mMaterialDropdown.SetSize(ImVec2((std::min)(300.0f, viewport->WorkSize.x), 60.0f));
	}

	void blMaterialAndLightingDemoScene::SetMeshAndShaderData(blResourceHandleOfType<blIndexedMeshResource> mesh)
	{
		blResourceContainer* container = mesh.GetContainer();

		mGeosphereMesh = mesh;
		mDrawData.mesh = mGeosphereMesh;

		const blArrayBufferResource& vertexArrayBuffer = *container->CreateHandleFromRefOfType<blArrayBufferResource>(mesh->mArrayBufferResourceRef);

		// prepare shader parameters: object CB and pass CB
		std::vector<blShader::Parameter> params =
		{
			{1, 0, 0, blShader::Parameter::ConstantBuffer},
			{1, 1, 0, blShader::Parameter::ConstantBuffer},
			{1, 2, 0, blShader::Parameter::ConstantBuffer}
		};

		// reuse existing shader name from other demos
		const std::string shaderName = "graphics_dx12_material_and_lighting_demo_01";

		blShader shader;
		XmlParsing::ParseShader(shader, "Shaders/graphics_dx12_material_and_lighting_demo_01.bl_xml_shader");

		blResourceHandleOfType<blShaderResource> handle =
			container->CreateResourceOfTypeWithDynamicSize<blShaderResource>(
				L"ShaderResource",
				shaderName,
				params.data(),
				static_cast<uint32_t>(params.size()),
				vertexArrayBuffer.mDescriptionResourceRef
			);

		std::vector<std::string> dropdownOptions;
		// create three identical material resources for selection
		mMaterials.clear();
		for (int i = 0; i < 3; ++i)
		{
			std::wstring name = L"MaterialResource";
			name += std::to_wstring(i);
			blResourceHandleOfType<blMaterialResource> mat = container->CreateResourceOfType<blMaterialResource>(
				name.c_str(),
				handle.GetRef(),
				true /*instanced*/
			);
			dropdownOptions.push_back("MaterialResource " + std::to_string(i));
			mMaterials.push_back(mat);
		}

		mMaterialDropdown = Imgui::blDemoImguiDropdown(
			dropdownOptions, "MaterialSelector", "Material");

		mDrawData.group = blRenderGroups::Default;
	}

	void blMaterialAndLightingDemoScene::Draw()
	{
		// Use shared dropdown helper (member) to render material selector
		mMaterialDropdown.DrawWindow();

		int selected = mMaterialDropdown.GetSelected();

		if (selected >= 0 && selected < static_cast<int>(mMaterials.size()))
		{
			mDrawData.material = mMaterials[selected];
		}

		mGraphicsAPI->DrawMeshInstancedV3(mDrawData);
	}

	void blMaterialAndLightingDemoScene::Update(const Metrics::blTime& gameTime)
	{
		// simple camera setup similar to terrain/other demos
		mCamera.mTranslation = Math::Vector4::Point3D(0.660871327, -14.8207569, 13.4129944);
		mCamera.LookAt(Math::Vector4::Point3D(0, 0, 0));

		using namespace Math;
		static float rotationSpeed = 0.5f; // radians per second
		float deltaSeconds = gameTime.DeltaSeconds();
		mTheta += gameTime.DeltaSeconds() * rotationSpeed;
		mPhi += gameTime.DeltaSeconds() * rotationSpeed;
		// Convert Spherical to Cartesian coordinates.
		float x = mRadius * sinf(mPhi) * cosf(mTheta);
		float z = mRadius * sinf(mPhi) * sinf(mTheta);
		float y = mRadius * cosf(mPhi);

		Vector4 pos = Vector4(x, y, z, 1.0f);


		//Vector4 pos = Vector4::Point3D(5, 2, 2);
		Vector4 target = Vector4::Zero();
		Vector4 up = Vector4(0.0f, 1.0f, 0.0f, 0.0f);

		const Matrix4x4 translate = Matrix4x4::TranslationMatrix(0, 0, 0);
		const Matrix4x4 view = Matrix4x4::ViewMatrix(pos, target, up)/* * translate*/;
		const Matrix4x4 world = Matrix4x4::TranslationMatrix(Vector3());
		const Matrix4x4 proj = mCamera.GetProjectionMatrix();
		const Matrix4x4 worldViewProj = world * view * proj;

		for (int i = 0; i < mObjectConstantBufferListResource->mCount; ++i)
		{
			mObjectConstantBufferListResource->GetMutable<blObject>(i).World = world;
		}

		mObjectConstantBufferResource.MarkDirty();
		mObjectConstantBufferListResource.MarkDirty();

		cbPass& passData = mPassConstantBufferListResource->GetMutable<cbPass>(0);
		passData = CalculatePassData(mCamera, gameTime);
		passData.viewProj = view * proj;
		mPassConstantBufferListResource.MarkDirty();
		mPassConstantBufferResource.MarkDirty();

		/*blStandardObjectConstants& objectConstants = mObjectConstantBufferListResource->GetMutable<blStandardObjectConstants>(0);
		objectConstants.WorldViewProj = objectConstants.World * passData.viewProj;
		objectConstants.WorldViewProjInverseTranspose = InverseTransposeForNormals(objectConstants.WorldViewProj);
		mObjectConstantBufferListResource.MarkDirty();
		mObjectConstantBufferResource.MarkDirty();*/
	}
}

