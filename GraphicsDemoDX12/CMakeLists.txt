add_executable(
	GraphicsDemoDX12
	main.cpp
	blBoxDemoScene.h
	blBoxDemoScene.cpp
	blShapesDemoScene.cpp
	blShapesDemoScene.h
	ShapesWithPassDemoScene.cpp
	ShapesWithPassDemoScene.h
	CylinderDemoScene.cpp
	CylinderDemoScene.h
	GeosphereDemoScene.cpp
	GeosphereDemoScene.h
	blMaterialAndLightingDemoScene.cpp
	blMaterialAndLightingDemoScene.h
	blDemoImguiDropdown.cpp
	blDemoImguiDropdown.h
	MeshDemoSceneBase.h
	blTerrainDemo.h
	blTerrainDemo.cpp
	DemoScene.cpp
	DemoScene.h
	DemoImgui.h
	DemoImgui.cpp
	Config/resourceManager.xml
	)

source_group("Config"
	FILES 
	Config/resourceManager.xml)

target_link_libraries(
	GraphicsDemoDX12
	PRIVATE
	DX12
	Metrics
	Graphics
	Imgui
	CoreApplication
)

target_include_directories(GraphicsDemoDX12
	PRIVATE
	./
	../Graphics
)

add_compile_definitions(Debug=1)

#TODO: install directory based on build type
install(TARGETS GraphicsDemoDX12 CONFIGURATIONS Debug DESTINATION Debug)

bl_copy_configs_to_brinary_dir(
	${CMAKE_CURRENT_SOURCE_DIR}/../Graphics/Config
	${CMAKE_CURRENT_SOURCE_DIR}/Config)

bl_copy_content_to_binary_dir(
	${CMAKE_CURRENT_SOURCE_DIR}/Content
	${CMAKE_CURRENT_SOURCE_DIR}/../Graphics/Content)